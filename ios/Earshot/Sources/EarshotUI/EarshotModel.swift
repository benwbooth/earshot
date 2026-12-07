import AcornKit
import EarshotClient
import AVFoundation
import Foundation
import MediaPlayer
import Observation
import UIKit

/// The Earshot app's state: the server client and the player (both Rust,
/// earshot-client), and AVPlayer as the player's audio engine. Swift only
/// loads, plays and shows; where songs play from is the player's call.
@MainActor
@Observable
public final class EarshotModel {
    public static let defaultServer = "https://earshot.benwbooth-nixos.duckdns.org"

    var serverURL: String {
        didSet { UserDefaults.standard.set(serverURL, forKey: "earshot.server") }
    }
    private(set) var client: EarshotClient
    @ObservationIgnored private(set) var player: EarshotPlayer!
    @ObservationIgnored private let engine: Engine
    @ObservationIgnored private let controls = Controls()
    /// PlayerSnapshot: queue, index, track, playing, position…
    var now = J(nil)
    var playlists: [J] = []
    var likedKeys: Set<String> = []
    /// Bumped when the library changes (screens reload).
    var libraryRevision = 0
    var message: String?
    /// A search a link asked for (the Search tab runs it).
    var pendingSearch: String?
    /// Songs kept on the phone: OfflineStatus ({collections, active, queued, failed}).
    var offlineStatus = J(nil)
    @ObservationIgnored private(set) var offline: OfflineStore!

    var track: J? { now["track"].isNull ? nil : now["track"] }
    var playing: Bool { now["playing"].bool }
    var queue: [J] { now["queue"].array }
    var index: Int { now["index"].int }

    init() {
        let url = UserDefaults.standard.string(forKey: "earshot.server") ?? Self.defaultServer
        serverURL = url
        client = EarshotClient(baseUrl: url)
        engine = Engine()
        player = EarshotPlayer(api: client, engine: engine, dataDir: Self.dataDir())
        engine.model = self
        engine.player = player
        offline = OfflineStore(api: client, dataDir: Self.dataDir())
        player.setOffline(store: offline)
        offline.setListener(listener: OfflineEvents(model: self))
        now = J(json: player.snapshot())
        controls.player = player
        MediaCenter.shared.register(.earshot, player: controls)
        client.startEvents(listener: LibraryEvents(model: self))
        Task { await refreshLibrary() }
        #if DEBUG
        // Simulator tests (scripts/sim): `-earshotTestSeek S` plays the latest
        // song from History and seeks to S seconds once it plays, logging the
        // position ("EarshotTest"). Debug builds only.
        let seekTo = UserDefaults.standard.double(forKey: "earshotTestSeek")
        if seekTo > 0 { Task { await self.testSeek(to: seekTo) } }
        #endif
    }

    #if DEBUG
    private func testSeek(to seconds: Double) async {
        let pick = UserDefaults.standard.integer(forKey: "earshotTestIndex")
        guard let list = await call("recentlyPlayed"), pick < list.array.count else { NSLog("EarshotTest: no history"); return }
        // `-earshotTestKey K` picks that song; else from N on, the first
        // YouTube song (the server's MP3 path).
        let key = UserDefaults.standard.string(forKey: "earshotTestKey")
        let first = key.flatMap { k in list.array.first { $0["key"].string == k } }
            ?? list.array[pick...].first { ["", "youtube"].contains($0["service"].string) } ?? list.array[pick]
        NSLog("EarshotTest: playing %@ (%@)", first.title, first["service"].string)
        player.playTracks(tracksJson: J.array([first]), start: 0, context: "history")
        for _ in 0..<60 where !playing || now["position"].double < 3 { try? await Task.sleep(for: .milliseconds(500)) }
        NSLog("EarshotTest: at %.1f of %.1f, seeking to %.1f", now["position"].double, now["duration"].double, seconds)
        player.seek(seconds: seconds)
        for _ in 0..<40 {
            try? await Task.sleep(for: .milliseconds(500))
            NSLog("EarshotTest: position %.1f playing %d loading %d", now["position"].double, playing ? 1 : 0, now["loading"].bool ? 1 : 0)
        }
    }
    #endif

    static func dataDir() -> String {
        let base = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!
        let dir = base.appendingPathComponent("Earshot", isDirectory: true)
        try? FileManager.default.createDirectory(at: dir, withIntermediateDirectories: true)
        return dir.path
    }

    func changeServer(_ url: String) {
        player.pause()
        client.stopEvents()
        serverURL = url.trimmingCharacters(in: .whitespacesAndNewlines)
        client = EarshotClient(baseUrl: serverURL)
        player = EarshotPlayer(api: client, engine: engine, dataDir: Self.dataDir())
        engine.player = player
        controls.player = player
        offline = OfflineStore(api: client, dataDir: Self.dataDir())
        player.setOffline(store: offline)
        offline.setListener(listener: OfflineEvents(model: self))
        client.startEvents(listener: LibraryEvents(model: self))
        Task { await refreshLibrary() }
    }

    // MARK: offline

    func isKept(_ id: String) -> Bool { offlineStatus["collections"].array.contains { $0["id"].string == id } }

    /// Keep a collection's songs on the phone (or stop).
    func setKept(_ id: String, name: String, tracks: [J], _ on: Bool) {
        if on { offline.keep(id: id, name: name, tracksJson: J.array(tracks)); flash("Downloading \(name)") }
        else { offline.remove(id: id); flash("Removed the download") }
    }

    func keptTracks(_ id: String) -> [J] { J(json: offline.tracks(id: id)).array }
    func isSongKept(_ t: J) -> Bool { !offline.localPath(key: t.id).isEmpty }

    // MARK: the core's API

    /// Any core method; nil (and a message) when it fails.
    func call(_ method: String, _ args: [String: Any] = [:]) async -> J? {
        do {
            return J(json: try await client.call(method: method, argsJson: J.object(args)))
        } catch {
            flash(error.localizedDescription)
            return nil
        }
    }

    func send(_ method: String, _ args: [String: Any]) {
        Task { _ = await call(method, args) }
    }

    func refreshLibrary() async {
        if let p = await call("playlists") { playlists = p.array }
        if let liked = await call("playlist", ["id": "liked"]) {
            likedKeys = Set(liked["tracks"].array.map(\.id))
        }
        libraryRevision += 1
    }

    func isLiked(_ t: J) -> Bool { likedKeys.contains(t.id) }

    func setLiked(_ t: J, _ on: Bool) {
        if on { likedKeys.insert(t.id) } else { likedKeys.remove(t.id) }
        Task {
            _ = await call("setLiked", ["track": t.raw, "liked": on])
            await refreshLibrary()
        }
    }

    func addToPlaylist(_ tracks: [J], playlist: String) {
        Task {
            _ = await call("addToPlaylist", ["id": playlist, "tracks": tracks.map(\.raw)])
            flash("Added to playlist")
            await refreshLibrary()
        }
    }

    // MARK: playing

    func play(_ tracks: [J], from index: Int, context: String) {
        player.playTracks(tracksJson: J.array(tracks), start: UInt32(max(0, index)), context: context)
    }
    func playNext(_ tracks: [J]) { player.enqueue(tracksJson: J.array(tracks), next: true); flash("Playing next") }
    func addToQueue(_ tracks: [J]) { player.enqueue(tracksJson: J.array(tracks), next: false); flash("Added to queue") }
    func startRadio(_ t: J) { player.startRadio(trackJson: t.text) }

    func flash(_ text: String) {
        message = text
        Task {
            try? await Task.sleep(for: .seconds(4))
            if message == text { message = nil }
        }
    }

    fileprivate func snapshotChanged(_ text: String) {
        let j = J(json: text)
        if !j["gainDb"].isNull {
            engine.gainDb = j["gainDb"].double
            return
        }
        now = j
        engine.updateNowPlaying(j)
    }

    // MARK: the audio engine

    /// AVPlayer as earshot-client's PlayerEngine, and Earshot's controls for
    /// the shared media session (Lock Screen, Control Center, the folder).
    final class Engine: NSObject, PlayerEngine, @unchecked Sendable {
        weak var model: EarshotModel?
        var player: EarshotPlayer?
        private let av = AVPlayer()
        private var timeObserver: Any?
        private var itemObservers: [NSKeyValueObservation] = []
        private var endObserver: NSObjectProtocol?
        private var started = false
        var gainDb: Double = 0 { didSet { applyVolume() } }
        private var artworkFor = ""

        override init() {
            super.init()
            av.automaticallyWaitsToMinimizeStalling = true
            timeObserver = av.addPeriodicTimeObserver(forInterval: CMTime(seconds: 0.5, preferredTimescale: 600), queue: .main) { [weak self] t in
                guard let self, let item = self.av.currentItem else { return }
                let d = item.duration.seconds
                self.player?.enginePosition(seconds: t.seconds, duration: d.isFinite ? d : 0)
                if !self.started && self.av.timeControlStatus == .playing && t.seconds > 0 {
                    self.started = true
                    self.player?.engineStarted()
                }
            }
        }

        private func applyVolume() {
            // AVPlayer can't go above 1: louder songs are brought down only.
            av.volume = Float(min(1, pow(10, gainDb / 20)))
        }

        // PlayerEngine (called from Rust's threads)

        func load(url: String, startSeconds: Double, gainDb: Double) {
            DispatchQueue.main.async { [self] in
                MainActor.assumeIsolated { MediaCenter.shared.willPlay(.earshot) }
                guard let u = URL(string: url) else { player?.engineFailed(reason: "bad address"); return }
                started = false
                self.gainDb = gainDb
                let item = AVPlayerItem(url: u)
                itemObservers = [item.observe(\.status) { [weak self] item, _ in
                    if item.status == .failed {
                        #if DEBUG
                        NSLog("EarshotTest: item failed %@", item.error?.localizedDescription ?? "")
                        #endif
                        DispatchQueue.main.async { self?.player?.engineFailed(reason: item.error?.localizedDescription ?? "couldn't play") }
                    }
                }]
                if let endObserver { NotificationCenter.default.removeObserver(endObserver) }
                endObserver = NotificationCenter.default.addObserver(forName: .AVPlayerItemDidPlayToEndTime, object: item, queue: .main) { [weak self] _ in
                    #if DEBUG
                    NSLog("EarshotTest: item ended at %.1f of %.1f", self?.av.currentTime().seconds ?? -1, item.duration.seconds)
                    #endif
                    self?.player?.engineEnded()
                }
                av.replaceCurrentItem(with: item)
                if startSeconds > 0.5 {
                    av.seek(to: CMTime(seconds: startSeconds, preferredTimescale: 600))
                }
                av.play()
            }
        }

        func play() { DispatchQueue.main.async { [self] in MainActor.assumeIsolated { MediaCenter.shared.willPlay(.earshot) }; av.play() } }
        func pause() {
            #if DEBUG
            NSLog("EarshotTest: engine pause")
            #endif
            DispatchQueue.main.async { [self] in av.pause() }
        }
        func seek(seconds: Double) {
            #if DEBUG
            NSLog("EarshotTest: engine seek %.1f, item %@", seconds, (av.currentItem?.asset as? AVURLAsset)?.url.absoluteString ?? "none")
            #endif
            DispatchQueue.main.async { [self] in
                av.seek(to: CMTime(seconds: seconds, preferredTimescale: 600)) { [weak self] done in
                    #if DEBUG
                    NSLog("EarshotTest: seek to %.1f finished %d, now %.1f, status %d", seconds, done ? 1 : 0, self?.av.currentTime().seconds ?? -1, self?.av.timeControlStatus.rawValue ?? -1)
                    #endif
                }
            }
        }
        func stop() { DispatchQueue.main.async { [self] in av.replaceCurrentItem(with: nil) } }
        func changed(snapshotJson: String) {
            DispatchQueue.main.async { [weak self] in MainActor.assumeIsolated { self?.model?.snapshotChanged(snapshotJson) } }
        }

        @MainActor func updateNowPlaying(_ snap: J) {
            let t = snap["track"]
            guard !t.isNull else { MediaCenter.shared.stopped(.earshot); return }
            let info = MediaCenter.NowPlaying(title: t.title, artist: t.artist, album: t["album"].string,
                                              duration: snap["duration"].double, position: snap["position"].double,
                                              playing: snap["playing"].bool)
            let key = t.id
            if key != artworkFor, let url = t.coverBig {
                artworkFor = key
                Task.detached {
                    guard let (data, _) = try? await URLSession.shared.data(from: url), let img = UIImage(data: data) else { return }
                    await MainActor.run { MediaCenter.shared.update(.earshot, info, artwork: img) }
                }
            }
            MediaCenter.shared.update(.earshot, info)
        }
    }

    /// Earshot's player as the shell's media session sees it (Lock Screen,
    /// headphones, the folder's Now Playing bar, another app taking the audio).
    @MainActor final class Controls: MediaPlayerControls {
        var player: EarshotPlayer?
        func play() { player?.play() }
        func pause() { player?.pause() }
        func next() { player?.next() }
        func previous() { player?.previous() }
        func seek(to seconds: TimeInterval) { player?.seek(seconds: seconds) }
    }

    final class OfflineEvents: OfflineListener, @unchecked Sendable {
        weak var model: EarshotModel?
        init(model: EarshotModel) { self.model = model }
        func changed(statusJson: String) {
            Task { @MainActor [weak model] in model?.offlineStatus = J(json: statusJson) }
        }
    }

    final class LibraryEvents: LibraryListener, @unchecked Sendable {
        weak var model: EarshotModel?
        init(model: EarshotModel) { self.model = model }
        func libraryChanged() {
            Task { @MainActor [weak model] in await model?.refreshLibrary() }
        }
    }
}
