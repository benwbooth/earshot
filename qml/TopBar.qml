import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtCore
import Earshot

// The unified title bar: app name, back, search and the window buttons, in
// place of the desktop's own title bar. Drag it to move the window and
// double-click it to maximize.
Rectangle {
    id: bar
    required property var window
    property bool canGoBack: false
    property bool sidebarShown: true
    property real sidebarWidth: 248
    property real sidebarReveal: 1.0
    property alias searchField: search
    property alias menuButton: menuButton
    property alias sidebarToggleButton: sidebarToggleButton
    // Whether the window's menu is open, and when it last closed (a second
    // click on the button closes it).
    property bool menuShown: false
    property real menuClosedAt: 0
    signal backClicked()
    signal menuClicked()
    signal toggleSidebarClicked()

    implicitHeight: 56
    color: Theme.sidebar

    readonly property bool maximized: window.visibility === Window.Maximized
    // "kde", "gnome", "windows" or "mac"; anything else gets the Qt/KDE look.
    readonly property string buttonStyle: {
        const desktop = Backend.desktop()
        return ["gnome", "windows", "mac"].indexOf(desktop) >= 0 ? desktop : "kde"
    }

    property bool ready: false
    Component.onCompleted: ready = true
    // Search history, newest first, kept between runs.
    Settings {
        id: history
        category: "search"
        property string recent: "[]"
    }
    readonly property var historyItems: {
        try { return JSON.parse(history.recent) } catch (error) { return [] }
    }
    readonly property var matchingHistory: {
        const typed = search.text.trim().toLowerCase()
        return historyItems.filter(item => typed === "" || (item.toLowerCase().indexOf(typed) >= 0 && item.toLowerCase() !== typed)).slice(0, 12)
    }
    function addHistory(query) {
        query = (query || "").trim()
        if (query.length < 2)
            return
        const items = historyItems.filter(item => item.toLowerCase() !== query.toLowerCase())
        // A longer search replaces the half-typed one it grew from.
        const kept = items.filter(item => !query.toLowerCase().startsWith(item.toLowerCase()))
        history.recent = JSON.stringify([query].concat(kept).slice(0, 30))
        if (ready && Backend.allowStatePersistence())
            history.sync()
    }
    function removeHistory(query) {
        history.recent = JSON.stringify(historyItems.filter(item => item !== query))
        if (ready && Backend.allowStatePersistence())
            history.sync()
    }
    function clearHistory() {
        history.recent = "[]"
        if (ready && Backend.allowStatePersistence())
            history.sync()
    }
    function pickHistory(query) {
        if (!query)
            return
        search.text = query
        Nav.search(query)
        addHistory(query)
        search.focus = false
    }

    function toggleMaximized() {
        if (maximized)
            window.showNormal()
        else
            window.showMaximized()
    }

    // Moving and maximizing the window from empty parts of the bar, and the
    // window menu on a right-click (the shared ChromeTitleArea, as every app)
    ChromeTitleArea { anchors.fill: parent; window: bar.window; menuDark: true; menuAccent: Theme.accent }

    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.border }

    RowLayout {
        id: topRow
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 8
        spacing: 10

        WindowButtons {
            visible: Qt.platform.os !== "web" && bar.buttonStyle === "mac"
            window: bar.window
            style: "mac"
            Layout.rightMargin: 8
        }

        IconButton {
            id: sidebarToggleButton
            iconName: "sidebar-show-symbolic"
            iconSize: 18
            color: bar.sidebarShown ? Theme.text : Theme.textMuted
            tip: "Toggle Sidebar (Ctrl+Alt+S)"
            onClicked: bar.toggleSidebarClicked()
        }

        // Brand: tracks the sidebar width when open so Back/Search line up with
        // the content column, and collapses cleanly to its natural width when hidden.
        RowLayout {
            id: brandRow
            readonly property real minBrandW: 28 + spacing + Math.ceil(brandLabel.implicitWidth) + 6
            readonly property real leftUsed: 12 + (bar.buttonStyle === "mac" ? 68 : 0) + sidebarToggleButton.implicitWidth + topRow.spacing
            readonly property real targetEdge: Math.min(Math.round(bar.sidebarWidth * bar.sidebarReveal), Math.max(180, bar.width - 520))
            Layout.preferredWidth: Math.max(minBrandW, targetEdge - leftUsed)
            Layout.minimumWidth: minBrandW
            Layout.fillWidth: false
            spacing: 10
            Image {
                source: Theme.icon("earshot-app")
                sourceSize: Qt.size(56, 56)
                Layout.preferredWidth: 28
                Layout.preferredHeight: 28
            }
            Text {
                id: brandLabel
                text: "Earshot"
                color: Theme.text
                font.pixelSize: 18
                font.weight: Font.Bold
                font.letterSpacing: -0.3
            }
            // Keeps the name next to the logo; the row's spare width goes after it.
            Item { Layout.fillWidth: true }
        }

        IconButton {
            iconName: "back"
            iconSize: 18
            enabled: bar.canGoBack
            color: Theme.text
            tip: "Back (Alt+Left)"
            onClicked: bar.backClicked()
        }
        IconButton {
            iconName: "home"
            iconSize: 18
            active: Nav.current === "home"
            tip: "Home"
            onClicked: Nav.open("home")
        }

        TextField {
            id: search
            Layout.fillWidth: true
            Layout.minimumWidth: 220
            Layout.preferredWidth: 420
            Layout.maximumWidth: 480
            implicitHeight: 38
            leftPadding: 40
            rightPadding: 34
            placeholderText: "What do you want to hear?"
            placeholderTextColor: Theme.textFaint
            color: Theme.text
            font.pixelSize: Theme.fontBody + 1
            selectByMouse: true
            onTextEdited: {
                historyPopup.dismissed = false
                Nav.search(text)
                remember.restart()
            }
            onAccepted: {
                Nav.search(text)
                bar.addHistory(text)
                historyPopup.dismissed = true
            }
            onActiveFocusChanged: if (activeFocus) historyPopup.dismissed = false
            Keys.onEscapePressed: { text = ""; focus = false }
            Keys.onDownPressed: if (historyList.count > 0) historyList.forceActiveFocus()

            // A search typed and left alone for a moment counts as a search worth keeping.
            Timer {
                id: remember
                interval: 2000
                onTriggered: bar.addHistory(search.text)
            }

            // Recent searches, each with an ×, under the box while it has focus.
            // A click anywhere else, Escape or a search (Enter) closes them.
            Popup {
                id: historyPopup
                // Closed by Enter until the search changes or the box is clicked again.
                property bool dismissed: false
                readonly property bool wanted: (search.activeFocus || historyList.activeFocus) && !dismissed
                                               && bar.matchingHistory.length > 0
                onWantedChanged: wanted ? open() : close()
                y: search.height + 6
                width: search.width
                padding: 6
                focus: false
                // A press outside the list and the box closes it, and takes the
                // focus out of the box (Qt Quick leaves it there otherwise).
                closePolicy: Popup.CloseOnPressOutsideParent
                onClosed: if (wanted) bar.forceActiveFocus()
                background: Rectangle {
                    color: Theme.surfaceRaised
                    radius: 12
                    border.color: Theme.border
                }
                contentItem: Column {
                    spacing: 2
                    Item {
                        width: parent.width
                        height: 30
                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: "RECENT SEARCHES"
                            color: Theme.textFaint
                            font.pixelSize: Theme.fontSmall - 1
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1
                        }
                        Text {
                            anchors.right: parent.right
                            anchors.rightMargin: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Clear all"
                            color: clearMouse.containsMouse ? Theme.text : Theme.textMuted
                            font.pixelSize: Theme.fontSmall + 1
                            font.weight: Font.DemiBold
                            MouseArea {
                                id: clearMouse
                                anchors.fill: parent
                                anchors.margins: -6
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: bar.clearHistory()
                            }
                        }
                    }
                    ListView {
                        id: historyList
                        width: parent.width
                        height: Math.min(contentHeight, 360)
                        clip: true
                        model: bar.matchingHistory
                        boundsBehavior: Flickable.StopAtBounds
                        ScrollBar.vertical: EarshotScrollBar {}
                        KineticScroll { view: historyList }
                        keyNavigationEnabled: true
                        Keys.onReturnPressed: bar.pickHistory(bar.matchingHistory[currentIndex])
                        Keys.onUpPressed: currentIndex > 0 ? decrementCurrentIndex() : search.forceActiveFocus()
                        Keys.onEscapePressed: search.forceActiveFocus()
                        delegate: Rectangle {
                            id: entry
                            required property string modelData
                            required property int index
                            width: ListView.view.width
                            height: 36
                            radius: 8
                            color: entryHover.hovered || (historyList.activeFocus && historyList.currentIndex === index) ? Theme.surfaceHover : "transparent"
                            HoverHandler { id: entryHover; cursorShape: Qt.PointingHandCursor }
                            TapHandler { onTapped: bar.pickHistory(entry.modelData) }
                            Icon {
                                id: clock
                                anchors.left: parent.left
                                anchors.leftMargin: 10
                                anchors.verticalCenter: parent.verticalCenter
                                name: "history"
                                size: 15
                                color: Theme.textMuted
                            }
                            Text {
                                anchors.left: clock.right
                                anchors.leftMargin: 10
                                anchors.right: removeButton.left
                                anchors.verticalCenter: parent.verticalCenter
                                text: entry.modelData
                                color: Theme.text
                                font.pixelSize: Theme.fontBody
                                wrapMode: Text.Wrap
                            }
                            IconButton {
                                id: removeButton
                                anchors.right: parent.right
                                anchors.rightMargin: 2
                                anchors.verticalCenter: parent.verticalCenter
                                iconName: "close"
                                iconSize: 13
                                tip: "Remove from history"
                                onClicked: bar.removeHistory(entry.modelData)
                            }
                        }
                    }
                }
            }
            background: Rectangle {
                radius: height / 2
                color: search.activeFocus ? Theme.surfaceRaised : Theme.surface
                border.color: search.activeFocus ? Theme.text : (searchHover.hovered ? Theme.textFaint : Theme.border)
                border.width: search.activeFocus ? 2 : 1
                HoverHandler { id: searchHover }
            }
            Icon {
                anchors.left: parent.left
                anchors.leftMargin: 14
                anchors.verticalCenter: parent.verticalCenter
                name: "search"
                size: 17
                color: Theme.textMuted
            }
            IconButton {
                visible: search.text !== ""
                anchors.right: parent.right
                anchors.rightMargin: 4
                anchors.verticalCenter: parent.verticalCenter
                iconName: "close"
                iconSize: 14
                onClicked: { search.text = ""; Nav.search("") }
            }
        }

        Item { Layout.fillWidth: true }

        // Albums as a grid of covers or as a list.
        IconButton {
            iconName: Api.albumList ? "grid" : "list"
            iconSize: 18
            tip: Api.albumList ? "Show albums as a grid" : "Show albums as a list"
            onClicked: Api.albumList = !Api.albumList
        }

        // The menu (the same menus as the desktop's global menu bar, settings
        // included): Main.qml's AppMenu, opened below this button.
        MacMenuButton {
            id: menuButton
            dark: true
            fg: Theme.text
            menuOpen: bar.menuShown
            Layout.rightMargin: 8
            // Was the menu open when you pressed? Then this click only closes
            // it (it may close before or after the click).
            property bool wasOpen: false
            onPressed: wasOpen = bar.menuShown || Date.now() - bar.menuClosedAt < 400
            onClicked: {
                if (!wasOpen)
                    bar.menuClicked()
                wasOpen = false
            }
        }

        // Window buttons in the desktop's own style (macOS puts them on the left).
        WindowButtons {
            visible: Qt.platform.os !== "web" && bar.buttonStyle !== "mac"
            window: bar.window
            style: bar.buttonStyle
            barHeight: bar.height
            Layout.rightMargin: bar.buttonStyle === "windows" ? -8 : 0
        }
    }
}
