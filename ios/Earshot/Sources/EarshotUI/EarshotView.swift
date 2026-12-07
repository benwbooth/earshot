import AcornKit
import EarshotClient
import SwiftUI
import MediaPlayer

/// The Earshot app: tabs as on the web version's phone layout, a mini player
/// above them, the full player as a sheet.
public struct EarshotView: View {
    @State private var model = EarshotModel()
    @State private var tab = 0
    @State private var showPlayer = false
    /// Each tab's navigation (links push onto these).
    @State private var paths: [[EarshotRoute]] = Array(repeating: [], count: 5)

    public init() {}

    public var body: some View {
        TabView(selection: $tab) {
            Tab("Home", systemImage: "house", value: 0) { EarshotStack(path: $paths[0]) { EarshotHome() } }
            Tab("Search", systemImage: "magnifyingglass", value: 1) { EarshotStack(path: $paths[1]) { EarshotSearch() } }
            Tab("For You", systemImage: "sparkles", value: 2) { EarshotStack(path: $paths[2]) { EarshotForYou() } }
            Tab("Radio", systemImage: "dot.radiowaves.left.and.right", value: 3) { EarshotStack(path: $paths[3]) { EarshotRadio() } }
            Tab("Library", systemImage: "books.vertical", value: 4) { EarshotStack(path: $paths[4]) { EarshotLibrary() } }
        }
        // Only while something's queued (an empty accessory still draws its bar).
        .tabViewBottomAccessory(isEnabled: model.track != nil) {
            MiniPlayer { showPlayer = true }
        }
        .tint(Color(red: 0.85, green: 0.38, blue: 0.75))
        .sheet(isPresented: $showPlayer) { EarshotNowPlaying() }
        .overlay(alignment: .top) {
            if let m = model.message {
                Text(m).font(.subheadline).padding(.horizontal, 14).padding(.vertical, 9)
                    .background(.thickMaterial, in: .capsule).padding(.top, 8)
                    .transition(.move(edge: .top).combined(with: .opacity))
            }
        }
        .animation(.snappy, value: model.message)
        .environment(model)
        .onAcornRoute(route)
    }

    /// acorn://earshot/<route>: home, search[/text], foryou, radio, library,
    /// album/<id>, artist/<id>, playlist/<id>, queue, browse, downloads,
    /// bandcamp, player.
    private func route(_ r: String) {
        let parts = r.split(separator: "/", maxSplits: 1).map(String.init)
        let arg = parts.count > 1 ? parts[1] : ""
        showPlayer = false
        func push(_ t: Int, _ route: EarshotRoute) { tab = t; paths[t] = [route] }
        switch parts.first ?? "" {
        case "home": tab = 0; paths[0] = []
        case "search": tab = 1; paths[1] = []; model.pendingSearch = arg
        case "foryou": tab = 2; paths[2] = []
        case "radio": tab = 3; paths[3] = []
        case "library": tab = 4; paths[4] = []
        case "album": push(0, .album(arg))
        case "artist": push(0, .artist(arg))
        case "playlist": push(4, .playlist(arg))
        case "queue": push(4, .queue)
        case "browse": push(4, .browse)
        case "downloads": push(4, .downloads)
        case "bandcamp": push(4, .bandcamp)
        case "player": showPlayer = true
        default: break
        }
    }
}

/// Each tab's navigation, with Earshot's pages.
struct EarshotStack<Root: View>: View {
    @Binding var path: [EarshotRoute]
    @ViewBuilder var root: Root

    var body: some View {
        NavigationStack(path: $path) {
            root

                .navigationDestination(for: EarshotRoute.self) { route in
                    switch route {
                    case .album(let id): EarshotAlbum(id: id)
                    case .artist(let id): EarshotArtist(id: id)
                    case .playlist(let id): EarshotPlaylist(id: id)
                    case .station(let id, let name): EarshotStation(subreddit: id, name: name)
                    case .songs(let title, let tracks): EarshotSongs(title: title, tracks: tracks)
                    case .history: EarshotHistory()
                    case .albums: EarshotSavedAlbums()
                    case .queue: EarshotQueue()
                    case .downloads: EarshotDownloads()
                    case .browse: EarshotBrowse()
                    case .service(let id, let name): EarshotService(service: id, name: name)
                    case .bandcamp: EarshotBandcamp()
                    case .bandcampTag(let slug, let label): EarshotBandcampTag(slug: slug, label: label)
                    }
                }
                .environment(\.earshotPush, EarshotPush { path.append($0) })
        }
    }
}

struct MiniPlayer: View {
    @Environment(EarshotModel.self) private var model
    let open: () -> Void

    var body: some View {
        if let t = model.track {
            HStack(spacing: 10) {
                Artwork(url: t.cover, size: 34, radius: 5)
                VStack(alignment: .leading, spacing: 0) {
                    Text(t.title).font(.subheadline.weight(.medium)).lineLimit(1)
                    Text(model.now["loading"].bool ? "Loading…" : t.artist).font(.caption).foregroundStyle(.secondary).lineLimit(1)
                }
                Spacer()
                Button { model.player.toggle() } label: {
                    Image(systemName: model.playing ? "pause.fill" : "play.fill").font(.title3)
                }
                .accessibilityLabel(model.playing ? "Pause" : "Play")
                Button { model.player.next() } label: { Image(systemName: "forward.fill").font(.title3) }
                    .accessibilityLabel("Next")
            }
            .padding(.horizontal, 12)
            .contentShape(.rect)
            .onTapGesture(perform: open)
        }
    }
}

/// The full player.
struct EarshotNowPlaying: View {
    @Environment(EarshotModel.self) private var model
    @Environment(\.dismiss) private var dismiss
    @State private var scrub: Double?
    @State private var showQueue = false

    var body: some View {
        let t = model.track ?? J(nil)
        let duration = max(model.now["duration"].double, 1)
        let position = scrub ?? model.now["position"].double
        NavigationStack {
            VStack(spacing: 22) {
                Artwork(url: t.coverBig, radius: 14)
                    .shadow(color: .black.opacity(0.3), radius: 16, y: 8)
                    .padding(.horizontal, 28)
                    .scaleEffect(model.playing ? 1 : 0.9)
                    .animation(.spring(response: 0.4, dampingFraction: 0.75), value: model.playing)
                HStack(alignment: .top) {
                    VStack(alignment: .leading, spacing: 3) {
                        Text(t.title).font(.title3.bold()).lineLimit(2)
                        Text(t.artist).font(.body).foregroundStyle(.secondary).lineLimit(1)
                        if !t.serviceName.isEmpty { Text(t.serviceName).font(.caption).foregroundStyle(.tertiary) }
                    }
                    Spacer()
                    Button { model.setLiked(t, !model.isLiked(t)) } label: {
                        Image(systemName: model.isLiked(t) ? "heart.fill" : "heart").font(.title2)
                    }
                    .accessibilityLabel(model.isLiked(t) ? "Unlike" : "Like")
                }
                .padding(.horizontal, 28)
                VStack(spacing: 4) {
                    Slider(value: Binding(get: { position }, set: { scrub = $0 }), in: 0...duration) { editing in
                        if !editing, let s = scrub { model.player.seek(seconds: s); scrub = nil }
                    }
                    HStack {
                        Text(formatDuration(seconds: position))
                        Spacer()
                        Text("-" + formatDuration(seconds: max(0, duration - position)))
                    }
                    .font(.caption.monospacedDigit()).foregroundStyle(.secondary)
                }
                .padding(.horizontal, 28)
                if !model.now["error"].string.isEmpty {
                    Text(model.now["error"].string).font(.caption).foregroundStyle(.red).padding(.horizontal, 28)
                }
                HStack(spacing: 44) {
                    Button { model.player.previous() } label: { Image(systemName: "backward.fill").font(.title) }
                    Button { model.player.toggle() } label: {
                        ZStack {
                            if model.now["loading"].bool { ProgressView().controlSize(.large) }
                            else { Image(systemName: model.playing ? "pause.circle.fill" : "play.circle.fill").font(.system(size: 64)) }
                        }
                        .frame(width: 70, height: 70)
                    }
                    Button { model.player.next() } label: { Image(systemName: "forward.fill").font(.title) }
                }
                HStack(spacing: 10) {
                    Image(systemName: "speaker.fill").font(.caption).foregroundStyle(.secondary)
                    SystemVolumeSlider().frame(height: 34)
                    Image(systemName: "speaker.wave.3.fill").font(.caption).foregroundStyle(.secondary)
                }
                .padding(.horizontal, 28)
                .accessibilityElement(children: .contain)
                HStack(spacing: 36) {
                    let shuffle = model.now["shuffle"].bool
                    Button { model.player.setShuffle(on: !shuffle) } label: { Image(systemName: "shuffle") }
                        .foregroundStyle(shuffle ? Color.accentColor : .secondary)
                        .accessibilityLabel(shuffle ? "Shuffle on" : "Shuffle off")
                    let repeatMode = model.now["repeat"].int
                    Button { model.player.setRepeat(mode: UInt8((repeatMode + 1) % 3)) } label: { Image(systemName: repeatMode == 2 ? "repeat.1" : "repeat") }
                        .foregroundStyle(repeatMode > 0 ? Color.accentColor : .secondary)
                        .accessibilityLabel(["Repeat off", "Repeat all", "Repeat one"][repeatMode])
                    let radio = model.now["radio"].bool
                    Button { model.player.setRadio(on: !radio) } label: { Image(systemName: "dot.radiowaves.left.and.right") }
                        .foregroundStyle(radio ? Color.accentColor : .secondary)
                        .accessibilityLabel(radio ? "Radio on" : "Radio off")
                    Button { showQueue = true } label: { Image(systemName: "list.bullet") }
                        .foregroundStyle(.secondary).accessibilityLabel("Queue")
                }
                .font(.title3)
                Spacer(minLength: 0)
            }
            .padding(.top, 8)
            .toolbar {
                ToolbarItem(placement: .topBarLeading) {
                    Button { dismiss() } label: { Image(systemName: "chevron.down") }.accessibilityLabel("Close")
                }
                ToolbarItem(placement: .topBarTrailing) {
                    Menu { TrackMenu(track: t) } label: { Image(systemName: "ellipsis.circle") }
                }
            }
            .sheet(isPresented: $showQueue) { NavigationStack { EarshotQueue() } }
            .navigationDestination(for: EarshotRoute.self) { route in
                switch route {
                case .album(let id): EarshotAlbum(id: id)
                case .artist(let id): EarshotArtist(id: id)
                default: EmptyView()
                }
            }
        }
    }
}

/// The phone's own volume (what the side buttons change), as in Music:
/// MPVolumeView is the only control iOS lets an app move it with.
struct SystemVolumeSlider: UIViewRepresentable {
    func makeUIView(context: Context) -> MPVolumeView {
        let v = MPVolumeView(frame: .zero)
        v.tintColor = .label
        return v
    }
    func updateUIView(_ v: MPVolumeView, context: Context) {}
}

/// What's playing and what's next.
struct EarshotQueue: View {
    @Environment(EarshotModel.self) private var model

    var body: some View {
        let queue = model.queue
        let index = model.index
        List {
            if index >= 0, index < queue.count {
                Section("Now Playing") {
                    TrackRow(track: queue[index], list: queue, index: index, context: model.now["context"].string)
                }
            }
            Section("Up Next") {
                ForEach(Array(queue.enumerated()).filter { $0.offset > index }, id: \.offset) { i, t in
                    Button { model.player.jump(index: UInt32(i)) } label: {
                        HStack(spacing: 12) {
                            Artwork(url: t.cover, size: 40)
                            VStack(alignment: .leading) {
                                Text(t.title).lineLimit(1).foregroundStyle(.primary)
                                Text(t.artist).font(.subheadline).foregroundStyle(.secondary).lineLimit(1)
                            }
                        }
                    }
                }
                .onDelete { offsets in
                    let up = Array(queue.indices).filter { $0 > index }
                    for o in offsets.sorted(by: >) where o < up.count { model.player.removeFromQueue(index: UInt32(up[o])) }
                }
                .onMove { from, to in
                    let up = Array(queue.indices).filter { $0 > index }
                    guard let f = from.first, f < up.count else { return }
                    let target = to < up.count ? up[to] : queue.count
                    model.player.moveInQueue(from: UInt32(up[f]), to: UInt32(target))
                }
                if model.now["radioLoading"].bool { HStack { ProgressView(); Text("Finding more songs…").foregroundStyle(.secondary) } }
            }
        }
        .navigationTitle("Queue")
        .toolbar { EditButton() }
    }
}

/// Opens a page in the current tab's stack, for links that can't be a
/// NavigationLink (one inside a list row takes the whole row and a chevron).
struct EarshotPush {
    var push: (EarshotRoute) -> Void = { _ in }
    func callAsFunction(_ route: EarshotRoute) { push(route) }
}

extension EnvironmentValues {
    @Entry var earshotPush = EarshotPush()
}
