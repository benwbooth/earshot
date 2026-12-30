import QtQuick
import QtQuick.Controls.Basic

// Momentum scrolling for a Flickable. Each mouse-wheel notch adds speed that
// then glides to a stop, and spinning the wheel quickly builds up speed;
// touchpad swipes follow the fingers 1:1 and keep coasting immediately when
// they lift (axis_stop / Qt.ScrollEnd) with content-scaled deceleration.
// Dragging and touch flicks keep the Flickable's own physics. The view's
// scroll bar shows while it moves and fades out shortly after.
WheelHandler {
    id: kinetic
    required property Flickable view

    property real notchSpeed: 1000        // px/s added per wheel notch
    property real maximumBoost: 3         // fast spins add up to this many times more
    property real maximumSpeed: 12000     // px/s
    property real friction: 3.2           // base decay rate (scaled by scrollable range)
    property real velocity: 0             // px/s, positive scrolls down
    property real boost: 1
    property double lastNotchTime: 0
    property double lastPixelTime: 0
    property real pixelVelocity: 0

    target: null
    orientation: Qt.Vertical
    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad

    function minY() {
        return view.originY - view.topMargin
    }

    function maxY() {
        const top = minY()
        return Math.max(top, view.originY + view.contentHeight - view.height + view.bottomMargin)
    }

    // Scale glide distance gracefully with scrollable content height:
    // short lists settle crisply, long lists glide further.
    function contentScale() {
        const span = Math.max(1, maxY() - minY())
        return Math.max(0.7, Math.min(1.5, Math.sqrt(span / 2400)))
    }

    function moveBy(delta) {
        const top = minY()
        const bottom = maxY()
        const next = Math.max(top, Math.min(bottom, view.contentY + delta))
        const hitEdge = next !== view.contentY + delta
        if (next !== view.contentY)
            showBar()
        view.contentY = next
        return !hitEdge
    }

    // Flickable only lights up its scroll bar for its own drags and flicks.
    readonly property ScrollBar bar: view ? view.ScrollBar.vertical : null
    function showBar() {
        if (!bar)
            return
        bar.active = true
        barTimer.restart()
    }
    property Timer barTimer: Timer {
        interval: 600
        onTriggered: {
            const bar = kinetic.bar
            if (!bar)
                return
            if (kinetic.glide.running || bar.pressed || bar.hovered || kinetic.view.moving)
                restart()
            else
                bar.active = false
        }
    }

    function clamp(speed) {
        const maxV = maximumSpeed * Math.min(1.25, contentScale())
        return Math.max(-maxV, Math.min(maxV, speed))
    }

    function stop() {
        velocity = 0
        boost = 1
        lastPixelTime = 0
        pixelVelocity = 0
        coastTimer.stop()
        glide.stop()
    }

    // Mouse wheel: each notch adds speed; quick notches add more; reversing
    // immediately cancels the old glide and resets boost before applying push.
    function wheelNotches(steps, now) {
        if (maxY() <= minY()) {
            stop()
            return
        }
        coastTimer.stop()
        lastPixelTime = 0
        pixelVelocity = 0
        const dir = -steps
        if (velocity * dir < 0) {
            velocity = 0
            boost = 1
        } else {
            boost = now - lastNotchTime < 160 ? Math.min(maximumBoost, boost + 0.35) : 1
        }
        lastNotchTime = now
        const scale = Math.max(0.85, Math.min(1.2, contentScale()))
        const push = dir * notchSpeed * scale * boost
        velocity = clamp(velocity + push)
        glide.start()
    }

    // Touchpad: follow fingers 1:1 with EMA release velocity; reversals cancel
    // prior glide and momentum immediately without fighting the old direction.
    function touchpadMove(pixels, now, synthesize) {
        if (maxY() <= minY()) {
            stop()
            return
        }
        glide.stop()
        velocity = 0
        boost = 1
        if (pixelVelocity * pixels < 0)
            pixelVelocity = 0
        moveBy(pixels)
        if (!synthesize) {
            coastTimer.stop()
            lastPixelTime = 0
            pixelVelocity = 0
            return
        }
        const dt = lastPixelTime > 0 ? (now - lastPixelTime) / 1000 : 0
        if (dt >= 0.004 && dt <= 0.08) {
            const inst = pixels / dt
            pixelVelocity = pixelVelocity === 0 ? inst : pixelVelocity * 0.65 + inst * 0.35
        } else {
            pixelVelocity = pixels * 18
        }
        pixelVelocity = clamp(pixelVelocity)
        lastPixelTime = now
        coastTimer.restart()
    }

    // Fingers lifted (axis_stop / Qt.ScrollEnd or fallback timer): coast immediately.
    function touchpadLifted() {
        lastPixelTime = 0
        const speed = pixelVelocity
        pixelVelocity = 0
        if (Math.abs(speed) > 40) {
            velocity = clamp(speed)
            glide.start()
        } else {
            velocity = 0
            glide.stop()
        }
    }

    onWheel: event => {
        if (event.modifiers & Qt.ControlModifier)
            return
        if (!view)
            return
        if (typeof view.cancelFlick === "function")
            view.cancelFlick()
        const ang = event.angleDelta.y
        const pix = event.pixelDelta.y
        const isDeviceTouchpad = !!(event.device && event.device.type === PointerDevice.TouchPad)
        const isTouchpad = isDeviceTouchpad || pix !== 0
        const isEnd = event.isEndEvent === true || event.phase === Qt.ScrollEnd
        if (isTouchpad) {
            if (pix === 0 && ang === 0) {
                if (isEnd) {
                    coastTimer.stop()
                    touchpadLifted()
                }
                event.accepted = true
                return
            }
            const deltaPx = pix !== 0 ? -pix : -ang / 8
            touchpadMove(deltaPx, Date.now(), event.phase !== Qt.ScrollMomentum)
            event.accepted = true
            return
        }
        if (ang !== 0) {
            const steps = Math.max(-5, Math.min(5, ang / 120))
            wheelNotches(steps, Date.now())
        }
        event.accepted = true
    }

    // Fallback if a touchpad stream ends without sending axis_stop / ScrollEnd.
    property Timer coastTimer: Timer {
        interval: 45
        onTriggered: kinetic.touchpadLifted()
    }

    property FrameAnimation glide: FrameAnimation {
        onTriggered: {
            if (!kinetic.view) {
                kinetic.stop()
                return
            }
            const dt = Math.min(frameTime, 0.05)
            if (dt <= 0)
                return
            if (!kinetic.moveBy(kinetic.velocity * dt)) {
                kinetic.stop()
                return
            }
            const effFriction = kinetic.friction / kinetic.contentScale()
            kinetic.velocity *= Math.exp(-effFriction * dt)
            if (Math.abs(kinetic.velocity) < 12)
                kinetic.stop()
        }
    }
}
