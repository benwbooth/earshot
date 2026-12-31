import QtQuick
import QtCore
import Earshot

// Plays music through Earshot's native libmpv/libvlc audio backend (Backend._audio*),
// supporting YouTube (VISIONOS HLS), Mixcloud (GraphQL), SoundCloud (API v2),
// Bandcamp, Internet Archive, and Reddit direct audio streams.
Item {
    id: engine

    property bool ready: true
    property int playerState: -1    // YouTube's states: -1 unstarted, 0 ended, 1 playing, 2 paused, 3 buffering, 5 cued
    property real position: 0       // seconds
    property real duration: 0       // seconds
    property string videoId: ""
    property bool canDecrypt: false // encrypted songs fall back off SoundCloud via Player.playOffSoundCloud()
    readonly property bool playing: playerState === 1
    readonly property bool buffering: playerState === 3 || playerState === -1

    property bool watchMode: false
    property bool watchAd: false
    property int volume: 80
    property double watchOpened: 0
    property int watchState: -1

    signal ended()
    signal failed(int code, string message)
    signal pageRestarted(real position)

    width: 1
    height: 1
    opacity: 0.0
    enabled: false

    property bool settingsReady: false
    Component.onCompleted: settingsReady = true
    property Settings memory: Settings {
        category: "youtube"
        property string watchOnly: "[]"
    }
    function isWatchOnly(id) { return JSON.parse(memory.watchOnly).indexOf(id) >= 0 }
    function rememberWatchOnly(id) {
        const list = JSON.parse(memory.watchOnly).filter(known => known !== id)
        list.unshift(id)
        memory.watchOnly = JSON.stringify(list.slice(0, 500))
        if (settingsReady && Backend.allowStatePersistence())
            memory.sync()
    }

    property string unreachable: ""
    property double loadedAt: 0
    property double lastAnswer: 0
    property bool begun: false
    property string restartedFor: ""
    property bool reloading: false
    property bool held: false
    onPlayerStateChanged: if (playerState === 1) {
        begun = true
        restartedFor = ""
    }

    function reset(id, start) {
        unreachable = ""
        loadedAt = Date.now()
        lastAnswer = Date.now()
        begun = false
        held = false
        videoId = id
        position = start || 0
        duration = 0
        playerState = 3
    }
    function load(id, start) {
        reset(id, start)
        Backend._audioLoad("yt", String(id), start || 0)
    }
    // A plain audio link (Bandcamp, Internet Archive, Reddit streams).
    function loadAudio(url, start) {
        reset("audio:" + url, start)
        Backend._audioLoad("audio", String(url), start || 0)
    }
    // A song from SoundCloud (falls back to YouTube if encrypted/unresolvable).
    function loadSoundCloud(trackId, start) {
        reset("soundcloud:" + trackId, start)
        Backend._audioLoad("sc", String(trackId), start || 0)
    }
    // A show from Mixcloud (resolved natively via GraphQL + XOR stream decryption).
    function loadMixcloud(key, start) {
        reset("mixcloud:" + key, start)
        Backend._audioLoad("mc", String(key), start || 0)
    }
    function play() {
        held = false
        Backend._audioPlay()
    }
    function pause() {
        held = true
        Backend._audioPause()
    }
    function stop() {
        videoId = ""
        Backend._audioStop()
        playerState = -1
    }
    function seek(seconds) {
        position = seconds
        Backend._audioSeek(seconds)
    }
    function setVolume(percent) {
        volume = Math.round(percent)
        Backend._audioSetVolume(volume)
    }

    Timer {
        interval: 250
        repeat: true
        running: engine.videoId !== ""
        onTriggered: engine.pollEmbedded()
    }

    Timer {
        interval: 1000
        repeat: true
        running: engine.videoId !== ""
        onTriggered: engine.checkStalled()
    }

    function checkStalled() {
        const now = Date.now()
        if (!begun && !held && playerState !== 2 && loadedAt > 0 && now - loadedAt > 45000) {
            loadedAt = 0
            failed(1006, describe(1006))
        }
    }

    function restartPage(reason) {
        const id = videoId
        const at = position
        watchMode = false
        watchAd = false
        videoId = ""
        playerState = -1
        lastAnswer = Date.now()
        if (!id)
            return
        if (restartedFor === id) {
            failed(1005, describe(1005))
            return
        }
        restartedFor = id
        pageRestarted(at)
    }

    function pollEmbedded() {
        const raw = Backend._audioStatus()
        if (!raw)
            return
        lastAnswer = Date.now()
        const status = JSON.parse(raw)
        ready = true
        canDecrypt = false
        if (videoId !== "") {
            playerState = status.state
            position = status.time
            if (status.duration > 0)
                duration = status.duration
            if (status.state === 1)
                begun = true
        }
        if (status.error) {
            failed(status.error, describe(status.error))
        } else if (status.ended && videoId !== "") {
            ended()
        }
    }

    function describe(code) {
        if (code === 2) return "YouTube didn't recognise this video."
        if (code === 5) return "YouTube's player couldn't play this video."
        if (code === 100) return "This video was removed or made private."
        if (code === 101 || code === 150 || code === 153)
            return "This video's owner doesn't allow it to play outside youtube.com."
        if (code === 1001) return "Bandcamp's audio stopped loading."
        if (code === 1002) return "SoundCloud's player couldn't play this song."
        if (code === 1003) return "Mixcloud's player couldn't play this show."
        if (code === 1004) return "Mixcloud's player can't load this show's audio."
        if (code === 1005) return "The player stopped working twice."
        if (code === 1006) return "The player didn't start it within 45 seconds."
        return "The player stopped (error " + code + ")."
    }
}
