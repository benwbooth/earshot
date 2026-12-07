import AcornKit
import EarshotClient
import SwiftUI

/// Loads a core call when shown (and again when the library changes).
struct Loaded<Content: View>: View {
    @Environment(EarshotModel.self) private var model
    let method: String
    var args: [String: Any] = [:]
    var reloadOnLibrary = false
    @ViewBuilder let content: (J) -> Content
    @State private var data: J?
    @State private var failed = false

    var body: some View {
        Group {
            if let data { content(data) }
            else if failed {
                ContentUnavailableView {
                    Label("Couldn't load", systemImage: "wifi.exclamationmark")
                } description: {
                    Text("Earshot's server didn't answer. Away from home, connect the VPN.")
                } actions: {
                    Button("Try Again") { Task { await load() } }
                }
            } else { ProgressView().frame(maxWidth: .infinity, maxHeight: .infinity) }
        }
        .task(id: reloadOnLibrary ? model.libraryRevision : 0) { await load() }
        .refreshable { await load() }
    }

    private func load() async {
        if let d = await model.call(method, args) { data = d; failed = false } else if data == nil { failed = true }
    }
}

struct EarshotHome: View {
    var body: some View {
        Loaded(method: "home") { home in
            ScrollView {
                VStack(alignment: .leading, spacing: 30) {
                    if let top = home["albums"].array.first { FeaturedAlbum(album: top) }
                    SongShelf(title: "Top Songs", tracks: home["tracks"].array, context: "home")
                    AlbumShelf(title: "New & Popular Albums", albums: Array(home["albums"].array.dropFirst()))
                    VStack(alignment: .leading, spacing: 10) {
                        ShelfHeader(title: "Genres")
                        LazyVGrid(columns: [GridItem(.flexible(), spacing: 12), GridItem(.flexible(), spacing: 12)], spacing: 12) {
                            ForEach(home["genres"].array, id: \.id) { g in
                                NavigationLink(value: EarshotRoute.songs(g["name"].string, [])) {
                                    ZStack(alignment: .bottomLeading) {
                                        Color.clear.overlay { Artwork(url: g["picture"].url, radius: 0) }.clipped()
                                        LinearGradient(colors: [.clear, .black.opacity(0.75)], startPoint: .center, endPoint: .bottom)
                                        Text(g["name"].string).font(.headline).foregroundStyle(.white).padding(10)
                                    }
                                    .frame(height: 96)
                                    .clipShape(.rect(cornerRadius: 12, style: .continuous))
                                }
                                .buttonStyle(.plain)
                                .simultaneousGesture(TapGesture().onEnded { GenreChoice.shared.pick(id: g["id"].string, era: false) })
                            }
                        }
                        .padding(.horizontal)
                    }
                }
                .padding(.vertical)
            }
        }
        .navigationTitle("Earshot")
    }
}

/// Which genre/era chart the songs page should load (set as it's opened).
@MainActor final class GenreChoice {
    static let shared = GenreChoice()
    var id = ""
    var era = false
    func pick(id: String, era: Bool) { self.id = id; self.era = era }
}

/// Songs as pages of four rows that scroll sideways (Apple Music's Top
/// Songs); the header opens them all.
struct SongShelf: View {
    let title: String
    var subtitle = ""
    let tracks: [J]
    let context: String

    var body: some View {
        if !tracks.isEmpty {
            VStack(alignment: .leading, spacing: 10) {
                NavigationLink(value: EarshotRoute.songs(title, tracks)) {
                    ShelfHeader(title: title, subtitle: subtitle, more: true)
                }
                .buttonStyle(.plain)
                ScrollView(.horizontal, showsIndicators: false) {
                    LazyHGrid(rows: Array(repeating: GridItem(.fixed(56), spacing: 8), count: min(4, tracks.count)), spacing: 16) {
                        ForEach(Array(tracks.prefix(20).enumerated()), id: \.offset) { i, t in
                            VStack(spacing: 0) {
                                TrackRow(track: t, list: tracks, index: i, context: context)
                                if i % 4 != 3 && i != min(20, tracks.count) - 1 {
                                    Divider().padding(.leading, 58)
                                }
                            }
                            .containerRelativeFrame(.horizontal) { w, _ in w - 48 }
                        }
                    }
                    .scrollTargetLayout()
                }
                .scrollTargetBehavior(.viewAligned)
                .contentMargins(.horizontal, 16, for: .scrollContent)
            }
        }
    }
}

/// A shelf's title (and "›" when it opens a page of its own).
struct ShelfHeader: View {
    let title: String
    var subtitle = ""
    var more = false

    var body: some View {
        HStack(alignment: .firstTextBaseline, spacing: 4) {
            VStack(alignment: .leading, spacing: 1) {
                Text(title).font(.title2.bold())
                if !subtitle.isEmpty { Text(subtitle).font(.subheadline).foregroundStyle(.secondary).lineLimit(2) }
            }
            if more { Image(systemName: "chevron.right").font(.headline.weight(.bold)).foregroundStyle(.secondary) }
            Spacer(minLength: 0)
        }
        .padding(.horizontal)
        .contentShape(.rect)
    }
}

/// The first new album, large, over its own blurred art.
struct FeaturedAlbum: View {
    @Environment(EarshotModel.self) private var model
    let album: J

    var body: some View {
        NavigationLink(value: EarshotRoute.album(album["id"].string)) {
            HStack(spacing: 16) {
                Artwork(url: album.coverBig ?? album.cover, size: 132, radius: 10)
                    .shadow(color: .black.opacity(0.35), radius: 12, y: 6)
                VStack(alignment: .leading, spacing: 4) {
                    Text("NEW RELEASE").font(.caption2.weight(.bold)).foregroundStyle(.white.opacity(0.75))
                    Text(album.title).font(.title3.bold()).foregroundStyle(.white).lineLimit(2)
                    Text(album.artist).font(.subheadline).foregroundStyle(.white.opacity(0.85)).lineLimit(1)
                    Spacer(minLength: 0)
                    Label("Listen", systemImage: "play.fill").font(.subheadline.weight(.semibold))
                        .padding(.horizontal, 14).padding(.vertical, 7)
                        .background(.white.opacity(0.22), in: .capsule)
                        .foregroundStyle(.white)
                }
                .frame(maxWidth: .infinity, alignment: .leading)
            }
            .frame(height: 132)
            .padding(16)
            .background {
                ZStack {
                    Artwork(url: album.cover, radius: 0).scaleEffect(1.6).blur(radius: 30)
                    Color.black.opacity(0.35)
                }
                .clipped()
            }
            .clipShape(.rect(cornerRadius: 22, style: .continuous))
            .padding(.horizontal)
        }
        .buttonStyle(.plain)
    }
}

/// A list of songs (a genre chart, a mix, a shelf opened up).
struct EarshotSongs: View {
    @Environment(EarshotModel.self) private var model
    let title: String
    let tracks: [J]
    @State private var loaded: [J]?

    var body: some View {
        let list = loaded ?? tracks
        List {
            if !list.isEmpty { PlayButtons(tracks: list, context: "songs:\(title)") }
            ForEach(Array(list.enumerated()), id: \.offset) { i, t in
                TrackRow(track: t, list: list, index: i, context: "songs:\(title)")
            }
        }
        .listStyle(.plain)
        .navigationTitle(title)
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) { DownloadButton(id: "songs:\(title)", name: title, tracks: list) }
        }
        .task {
            // A genre chart: loaded here.
            guard tracks.isEmpty else { return }
            let choice = GenreChoice.shared
            if let chart = await model.call(choice.era ? "era" : "genre", ["id": choice.id]) {
                loaded = chart["tracks"].array
            }
        }
    }
}

/// Play / Shuffle above a list.
struct PlayButtons: View {
    @Environment(EarshotModel.self) private var model
    let tracks: [J]
    let context: String

    var body: some View {
        HStack(spacing: 12) {
            Button { model.player.setShuffle(on: false); model.play(tracks, from: 0, context: context) } label: {
                Label("Play", systemImage: "play.fill").frame(maxWidth: .infinity)
            }
            Button { model.player.setShuffle(on: true); model.play(tracks, from: Int.random(in: 0..<tracks.count), context: context) } label: {
                Label("Shuffle", systemImage: "shuffle").frame(maxWidth: .infinity)
            }
        }
        .buttonStyle(.bordered)
        .controlSize(.large)
        .listRowSeparator(.hidden)
    }
}

struct EarshotAlbum: View {
    @Environment(EarshotModel.self) private var model
    @Environment(\.earshotPush) private var push
    let id: String

    var body: some View {
        Loaded(method: "album", args: ["id": id]) { a in
            let tracks = a["tracks"].array
            List {
                VStack(spacing: 10) {
                    Artwork(url: a.coverBig, radius: 12).frame(maxWidth: 260).shadow(radius: 10, y: 4)
                    Text(a.title).font(.title2.bold()).multilineTextAlignment(.center)
                    if !a["artistId"].string.isEmpty {
                        Button { push(.artist(a["artistId"].string)) } label: { Text(a.artist).font(.title3) }
                            .buttonStyle(.borderless).foregroundStyle(Color.accentColor)
                    } else {
                        Text(a.artist).font(.title3).foregroundStyle(.secondary)
                    }
                    Text([a["year"].string, a["kind"].string.capitalized, tracks.isEmpty ? "" : "\(tracks.count) songs"].filter { !$0.isEmpty }.joined(separator: " · "))
                        .font(.caption).foregroundStyle(.secondary)
                }
                .frame(maxWidth: .infinity)
                .listRowSeparator(.hidden)
                if !tracks.isEmpty { PlayButtons(tracks: tracks, context: "album:\(id)") }
                ForEach(Array(tracks.enumerated()), id: \.offset) { i, t in
                    TrackRow(track: t, list: tracks, index: i, context: "album:\(id)", showArt: false, number: t["trackNumber"].int > 0 ? t["trackNumber"].int : i + 1)
                }
            }
            .listStyle(.plain)
            .toolbar {
                ToolbarItem(placement: .topBarTrailing) {
                    SaveAlbumButton(album: a)
                }
                ToolbarItem(placement: .topBarTrailing) {
                    DownloadButton(id: "album:\(id)", name: a.title, tracks: tracks)
                }
            }
        }
        .navigationBarTitleDisplayMode(.inline)
    }
}

struct SaveAlbumButton: View {
    @Environment(EarshotModel.self) private var model
    let album: J
    @State private var saved = false

    var body: some View {
        Button {
            saved.toggle()
            var a = (album.raw as? [String: Any]) ?? [:]
            a["tracks"] = nil
            model.send("setAlbumSaved", ["album": a, "saved": saved])
        } label: { Image(systemName: saved ? "checkmark.circle.fill" : "plus.circle") }
        .accessibilityLabel(saved ? "Remove from Albums" : "Add to Albums")
        .task { saved = await model.call("isAlbumSaved", ["id": album["id"].string])?.bool ?? false }
    }
}

struct EarshotArtist: View {
    let id: String

    var body: some View {
        Loaded(method: "artist", args: ["id": id]) { a in
            ScrollView {
                VStack(alignment: .leading, spacing: 22) {
                    HStack(spacing: 16) {
                        Artwork(url: a["pictureBig"].url ?? a["picture"].url, size: 110, radius: 55)
                        VStack(alignment: .leading) {
                            Text(a["name"].string).font(.title.bold())
                            if a["fans"].int > 0 { Text("\(a["fans"].int.formatted()) fans").font(.subheadline).foregroundStyle(.secondary) }
                        }
                    }
                    .padding(.horizontal)
                    SongShelf(title: "Top Songs", tracks: a["tracks"].array, context: "artist:\(id)")
                    AlbumShelf(title: "Albums", albums: a["albums"].array)
                    AlbumShelf(title: "Similar Artists", albums: a["related"].array)
                }
                .padding(.vertical)
            }
        }
        .navigationBarTitleDisplayMode(.inline)
    }
}

struct EarshotSearch: View {
    @Environment(EarshotModel.self) private var model
    @State private var query = ""
    @State private var results: J?
    @State private var youtube: J?
    @State private var searching = false

    var body: some View {
        List {
            if let r = results {
                let tracks = r["tracks"].array
                if !tracks.isEmpty {
                    Section("Songs") {
                        ForEach(Array(tracks.prefix(8).enumerated()), id: \.offset) { i, t in
                            TrackRow(track: t, list: tracks, index: i, context: "search")
                        }
                    }
                }
                if !r["albums"].array.isEmpty {
                    Section("Albums") { AlbumShelf(title: "", albums: r["albums"].array).listRowInsets(EdgeInsets()) }
                }
                if !r["artists"].array.isEmpty {
                    Section("Artists") {
                        ForEach(r["artists"].array.prefix(6), id: \.id) { a in
                            NavigationLink(value: EarshotRoute.artist(a["id"].string)) {
                                HStack(spacing: 12) {
                                    Artwork(url: a["picture"].url, size: 44, radius: 22)
                                    Text(a["name"].string)
                                }
                            }
                        }
                    }
                }
                if let y = youtube, !y["albums"].array.isEmpty || !y["tracks"].array.isEmpty {
                    Section("On YouTube") {
                        AlbumShelf(title: "", albums: y["albums"].array).listRowInsets(EdgeInsets())
                        let yt = y["tracks"].array
                        ForEach(Array(yt.prefix(8).enumerated()), id: \.offset) { i, t in
                            TrackRow(track: t, list: yt, index: i, context: "search-youtube")
                        }
                    }
                }
            } else if searching {
                ProgressView().frame(maxWidth: .infinity)
            } else {
                ContentUnavailableView("Search all of music", systemImage: "magnifyingglass",
                                       description: Text("Songs, albums and artists, plus YouTube, SoundCloud, Bandcamp and more."))
            }
        }
        .listStyle(.insetGrouped)
        .navigationTitle("Search")
        .searchable(text: $query, prompt: "Songs, albums, artists")
        .onSubmit(of: .search) { Task { await search() } }
        .onChange(of: model.pendingSearch, initial: true) { _, q in
            guard let q, !q.isEmpty else { return }
            query = q
            model.pendingSearch = nil
            Task { await search() }
        }
    }

    private func search() async {
        let q = query.trimmingCharacters(in: .whitespaces)
        guard !q.isEmpty else { return }
        searching = true
        results = nil
        youtube = nil
        async let main = model.call("search", ["query": q])
        async let yt = model.call("searchYoutubeAlbums", ["query": q, "next": "", "preferMusic": true])
        results = await main
        youtube = await yt
        searching = false
    }
}

struct EarshotForYou: View {
    var body: some View {
        Loaded(method: "forYou", reloadOnLibrary: true) { f in
            ScrollView {
                VStack(alignment: .leading, spacing: 26) {
                    ForEach(f["daily"].array, id: \.id) { mix in
                        SongShelf(title: mix.title, subtitle: mix["subtitle"].string, tracks: mix["tracks"].array, context: "foryou:\(mix["id"].string)")
                    }
                    let weekly = f["weekly"]
                    if !weekly.isNull {
                        SongShelf(title: weekly.title, subtitle: weekly["subtitle"].string, tracks: weekly["tracks"].array, context: "foryou:weekly")
                    }
                    let radar = f["radar"]
                    AlbumShelf(title: radar.title, subtitle: radar["subtitle"].string, albums: radar["albums"].array)
                    let albums = f["albums"]
                    AlbumShelf(title: albums.title, subtitle: albums["subtitle"].string, albums: albums["albums"].array)
                    if f["daily"].array.isEmpty && weekly.isNull {
                        ContentUnavailableView("Nothing yet", systemImage: "sparkles",
                                               description: Text("Mixes made from what you listen to appear here after a few days of listening."))
                    }
                }
                .padding(.vertical)
            }
        }
        .navigationTitle("For You")
    }
}

struct EarshotRadio: View {
    @Environment(EarshotModel.self) private var model
    @State private var saved: [J] = []

    var body: some View {
        Loaded(method: "radioStations") { groups in
            List {
                Section {
                    ForEach(saved, id: \.self) { st in stationRow(st) }
                        .onDelete { o in
                            for i in o { model.send("removeStation", ["subreddit": saved[i]["id"].string]) }
                            saved.remove(atOffsets: o)
                        }
                    AddStation { Task { await loadSaved() } }
                } header: { Text("Your Stations") } footer: { Text("Any subreddit that posts music works as a station.") }
                ForEach(groups.array, id: \.self) { g in
                    Section(g["name"].string) {
                        ForEach(g["stations"].array, id: \.self) { st in stationRow(st) }
                    }
                }
            }
            .task { await loadSaved() }
        }
        .navigationTitle("Radio")
    }

    private func stationRow(_ st: J) -> some View {
        let id = st["id"].string
        let name = st["name"].string.isEmpty ? id : st["name"].string
        return NavigationLink(value: EarshotRoute.station(id, name)) {
            VStack(alignment: .leading, spacing: 2) {
                Text(name)
                if !st["about"].string.isEmpty { Text(st["about"].string).font(.caption).foregroundStyle(.secondary).lineLimit(2) }
            }
        }
    }

    private func loadSaved() async {
        if let s = await model.call("savedStations") { saved = s.array }
    }
}

struct EarshotStation: View {
    let subreddit: String
    let name: String

    var body: some View {
        Loaded(method: "radio", args: ["subreddit": subreddit]) { st in
            let tracks = st["tracks"].array
            List {
                if !tracks.isEmpty { PlayButtons(tracks: tracks, context: "radio:\(subreddit)") }
                ForEach(Array(tracks.enumerated()), id: \.offset) { i, t in
                    TrackRow(track: t, list: tracks, index: i, context: "radio:\(subreddit)")
                }
            }
            .listStyle(.plain)
        }
        .navigationTitle(name)
    }
}

struct EarshotLibrary: View {
    @Environment(EarshotModel.self) private var model
    @State private var newName = ""
    @State private var creating = false
    @State private var settings = false

    var body: some View {
        List {
            Section {
                NavigationLink(value: EarshotRoute.queue) { Label("Queue", systemImage: "list.bullet") }
                NavigationLink(value: EarshotRoute.playlist("liked")) { Label("Liked Songs", systemImage: "heart.fill") }
                NavigationLink(value: EarshotRoute.albums) { Label("Albums", systemImage: "square.stack") }
                NavigationLink(value: EarshotRoute.history) { Label("History", systemImage: "clock") }
                NavigationLink(value: EarshotRoute.downloads) { Label("Downloaded", systemImage: "arrow.down.circle") }
            }
            Section {
                NavigationLink(value: EarshotRoute.browse) { Label("Browse YouTube, Bandcamp, SoundCloud…", systemImage: "square.grid.2x2") }
            }
            Section("Playlists") {
                ForEach(model.playlists.filter { !$0["special"].bool }, id: \.id) { p in
                    NavigationLink(value: EarshotRoute.playlist(p["id"].string)) {
                        HStack(spacing: 12) {
                            Artwork(url: p["covers"][0].url, size: 44)
                            VStack(alignment: .leading) {
                                Text(p["name"].string)
                                Text("\(p["count"].int) songs").font(.caption).foregroundStyle(.secondary)
                            }
                        }
                    }
                }
                Button { creating = true } label: { Label("New Playlist", systemImage: "plus") }
            }
        }
        .navigationTitle("Library")
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) {
                Button { settings = true } label: { Image(systemName: "gearshape") }.accessibilityLabel("Settings")
            }
        }
        .sheet(isPresented: $settings) { EarshotSettings() }
        .alert("New Playlist", isPresented: $creating) {
            TextField("Name", text: $newName)
            Button("Create") {
                let name = newName
                newName = ""
                Task { _ = await model.call("createPlaylist", ["name": name]); await model.refreshLibrary() }
            }
            Button("Cancel", role: .cancel) { newName = "" }
        }
    }
}

struct EarshotPlaylist: View {
    @Environment(EarshotModel.self) private var model
    let id: String

    var body: some View {
        Loaded(method: "playlist", args: ["id": id], reloadOnLibrary: true) { p in
            let tracks = p["tracks"].array
            List {
                if !tracks.isEmpty { PlayButtons(tracks: tracks, context: "playlist:\(id)") }
                ForEach(Array(tracks.enumerated()), id: \.offset) { i, t in
                    TrackRow(track: t, list: tracks, index: i, context: "playlist:\(id)")
                }
                .onDelete { offsets in
                    for o in offsets.sorted(by: >) {
                        if id == "liked" { model.setLiked(tracks[o], false) }
                        else { model.send("removeFromPlaylist", ["id": id, "index": o]) }
                    }
                }
                if tracks.isEmpty {
                    ContentUnavailableView(id == "liked" ? "No liked songs" : "Empty playlist", systemImage: "music.note.list",
                                           description: Text("Add songs from any list with a long press."))
                }
            }
            .listStyle(.plain)
            .navigationTitle(p["name"].string.isEmpty ? (id == "liked" ? "Liked Songs" : "Playlist") : p["name"].string)
            .toolbar {
                ToolbarItem(placement: .topBarTrailing) {
                    DownloadButton(id: "playlist:\(id)", name: p["name"].string.isEmpty ? (id == "liked" ? "Liked Songs" : "Playlist") : p["name"].string, tracks: tracks)
                }
            }
        }
    }
}

struct EarshotSavedAlbums: View {
    var body: some View {
        Loaded(method: "savedAlbums", reloadOnLibrary: true) { list in
            ScrollView {
                LazyVGrid(columns: [GridItem(.adaptive(minimum: 150), spacing: 14)], spacing: 18) {
                    ForEach(list.array, id: \.id) { AlbumTile(album: $0, width: 160) }
                }
                .padding()
            }
        }
        .navigationTitle("Albums")
    }
}

struct EarshotHistory: View {
    var body: some View {
        Loaded(method: "recentlyPlayed", reloadOnLibrary: true) { list in
            let tracks = list.array
            List {
                ForEach(Array(tracks.enumerated()), id: \.offset) { i, t in
                    TrackRow(track: t, list: tracks, index: i, context: "history")
                }
            }
            .listStyle(.plain)
        }
        .navigationTitle("History")
    }
}

/// The server (rarely changed), off the Library page.
struct EarshotSettings: View {
    @Environment(EarshotModel.self) private var model
    @Environment(\.dismiss) private var dismiss
    @State private var server = ""

    var body: some View {
        NavigationStack {
            Form {
                Section {
                    TextField("Server", text: $server)
                        .keyboardType(.URL).textInputAutocapitalization(.never).autocorrectionDisabled()
                } header: {
                    Text("Server")
                } footer: {
                    Text("Earshot's address. Away from home, connect the VPN first.")
                }
                Section {
                    Button("Use the Default Server") { server = EarshotModel.defaultServer }
                        .disabled(server == EarshotModel.defaultServer)
                }
            }
            .navigationTitle("Settings")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
                ToolbarItem(placement: .confirmationAction) {
                    Button("Done") {
                        if server != model.serverURL { model.changeServer(server) }
                        dismiss()
                    }
                }
            }
            .onAppear { server = model.serverURL }
        }
        .presentationDetents([.medium])
    }
}
