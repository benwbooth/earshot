import AcornKit
import EarshotClient
import SwiftUI

/// "Download" in a list's toolbar: keeps its songs on the phone.
struct DownloadButton: View {
    @Environment(EarshotModel.self) private var model
    let id: String
    let name: String
    let tracks: [J]

    var body: some View {
        let kept = model.isKept(id)
        let c = model.offlineStatus["collections"].array.first { $0["id"].string == id }
        Button {
            model.setKept(id, name: name, tracks: tracks, !kept)
        } label: {
            if let c, c["kept"].int < c["total"].int {
                ProgressView(value: Double(c["kept"].int), total: Double(max(1, c["total"].int))).progressViewStyle(.circular).frame(width: 20)
            } else {
                Image(systemName: kept ? "arrow.down.circle.fill" : "arrow.down.circle")
            }
        }
        .disabled(tracks.isEmpty)
        .accessibilityLabel(kept ? "Remove Download" : "Download")
    }
}

/// What's kept on the phone.
struct EarshotDownloads: View {
    @Environment(EarshotModel.self) private var model

    var body: some View {
        let st = model.offlineStatus
        List {
            if !st["active"].isNull {
                Section {
                    HStack { ProgressView(); Text("Downloading \(st["active"].string)…").lineLimit(1) }
                    if st["queued"].int > 0 { Text("\(st["queued"].int) more to go").font(.caption).foregroundStyle(.secondary) }
                }
            }
            if st["failed"].int > 0 {
                Section {
                    Button("Retry \(st["failed"].int) that didn't download") { model.offline.retry() }
                }
            }
            Section {
                ForEach(st["collections"].array, id: \.id) { c in
                    NavigationLink(value: EarshotRoute.songs(c["name"].string, model.keptTracks(c["id"].string))) {
                        VStack(alignment: .leading, spacing: 2) {
                            Text(c["name"].string)
                            Text("\(c["kept"].int) of \(c["total"].int) songs on this phone").font(.caption).foregroundStyle(.secondary)
                        }
                    }
                    .swipeActions { Button(role: .destructive) { model.setKept(c["id"].string, name: c["name"].string, tracks: [], false) } label: { Label("Remove", systemImage: "trash") } }
                }
            } footer: {
                Text("Downloaded songs play without a connection. Use the download button on a playlist, mix or album to keep it here.")
            }
        }
        .navigationTitle("Downloaded")
        .overlay {
            if st["collections"].array.isEmpty {
                ContentUnavailableView("Nothing downloaded", systemImage: "arrow.down.circle", description: Text("Tap the download button on a playlist, mix or album."))
            }
        }
    }
}

/// The services' own pages (featured shelves, genres).
struct EarshotBrowse: View {
    var body: some View {
        List {
            NavigationLink(value: EarshotRoute.service("youtube", "YouTube")) { Label("YouTube", systemImage: "play.rectangle") }
            NavigationLink(value: EarshotRoute.bandcamp) { Label("Bandcamp", systemImage: "tag") }
            NavigationLink(value: EarshotRoute.service("soundcloud", "SoundCloud")) { Label("SoundCloud", systemImage: "cloud") }
            NavigationLink(value: EarshotRoute.service("mixcloud", "Mixcloud")) { Label("Mixcloud", systemImage: "waveform") }
            NavigationLink(value: EarshotRoute.service("archive", "Internet Archive")) { Label("Internet Archive", systemImage: "building.columns") }
        }
        .navigationTitle("Browse")
    }
}

/// A service's featured shelves.
struct EarshotService: View {
    let service: String
    let name: String

    var body: some View {
        Loaded(method: "featured", args: ["service": service]) { f in
            ScrollView {
                VStack(alignment: .leading, spacing: 26) {
                    ForEach(f["sections"].array, id: \.self) { sec in
                        AlbumShelf(title: sec.title, subtitle: sec["subtitle"].string, albums: sec["albums"].array)
                        SongShelf(title: sec["albums"].array.isEmpty ? sec.title : "", tracks: sec["tracks"].array, context: "\(service):\(sec["id"].string)")
                    }
                }
                .padding(.vertical)
            }
        }
        .navigationTitle(name)
    }
}

/// Bandcamp: its picks, and every genre and tag.
struct EarshotBandcamp: View {
    var body: some View {
        Loaded(method: "bandcampTags") { tags in
            List {
                Section {
                    NavigationLink(value: EarshotRoute.service("bandcamp", "Bandcamp Picks")) { Label("Bandcamp's Picks", systemImage: "star") }
                }
                Section("Genres") {
                    ForEach(tags["genres"].array, id: \.self) { g in
                        NavigationLink(value: EarshotRoute.bandcampTag(g["slug"].string, g["label"].string)) { Text(g["label"].string) }
                    }
                }
                Section("Tags") {
                    ForEach(tags["subgenres"].array, id: \.self) { g in
                        NavigationLink(value: EarshotRoute.bandcampTag(g["slug"].string, g["label"].string)) {
                            VStack(alignment: .leading) {
                                Text(g["label"].string)
                                Text(g["parent"].string).font(.caption).foregroundStyle(.secondary)
                            }
                        }
                    }
                }
            }
        }
        .navigationTitle("Bandcamp")
    }
}

/// A Bandcamp tag's albums, more as you scroll.
struct EarshotBandcampTag: View {
    @Environment(EarshotModel.self) private var model
    let slug: String
    let label: String
    @State private var albums: [J] = []
    @State private var next = ""
    @State private var loading = false

    var body: some View {
        ScrollView {
            LazyVGrid(columns: [GridItem(.adaptive(minimum: 150), spacing: 14)], spacing: 18) {
                ForEach(albums, id: \.id) { AlbumTile(album: $0, width: 160) }
                if !next.isEmpty || albums.isEmpty {
                    ProgressView().frame(maxWidth: .infinity).task { await more() }
                }
            }
            .padding()
        }
        .navigationTitle(label)
    }

    private func more() async {
        guard !loading else { return }
        loading = true
        defer { loading = false }
        if let r = await model.call("bandcampTag", ["tag": slug, "slice": "", "next": next]) {
            albums += r["albums"].array.filter { a in !albums.contains { $0.id == a.id } }
            next = r["next"].string
        } else { next = "" }
    }
}

/// Add a subreddit as a station.
struct AddStation: View {
    @Environment(EarshotModel.self) private var model
    @State private var text = ""
    let added: () -> Void

    var body: some View {
        HStack {
            TextField("r/subreddit or a link", text: $text)
                .textInputAutocapitalization(.never).autocorrectionDisabled()
                .onSubmit(add)
            Button("Add", action: add).disabled(text.isEmpty)
        }
    }

    private func add() {
        let t = text
        text = ""
        Task {
            guard let name = await model.call("radioStationName", ["text": t])?.string, !name.isEmpty else { return }
            _ = await model.call("saveStation", ["subreddit": name])
            added()
        }
    }
}
