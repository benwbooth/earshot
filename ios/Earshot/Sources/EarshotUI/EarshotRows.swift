import AcornKit
import EarshotClient
import SwiftUI

/// Album art (or a placeholder), square, rounded.
struct Artwork: View {
    let url: URL?
    var size: CGFloat? = nil
    var radius: CGFloat = 6

    var body: some View {
        AsyncImage(url: url, transaction: Transaction(animation: .easeOut(duration: 0.2))) { phase in
            if let img = phase.image {
                img.resizable().scaledToFill()
            } else {
                ZStack {
                    Color(.tertiarySystemFill)
                    Image(systemName: "music.note").foregroundStyle(.tertiary)
                }
            }
        }
        .frame(width: size, height: size)
        .aspectRatio(1, contentMode: .fit)
        .clipShape(.rect(cornerRadius: radius, style: .continuous))
    }
}

/// A song in a list: tap plays it (and the songs after it); the menu has
/// the rest.
struct TrackRow: View {
    @Environment(EarshotModel.self) private var model
    let track: J
    let list: [J]
    let index: Int
    let context: String
    var showArt = true
    var number: Int? = nil

    var body: some View {
        let current = model.track?.id == track.id
        Button {
            model.play(list, from: index, context: context)
        } label: {
            HStack(spacing: 12) {
                if showArt {
                    Artwork(url: track.cover, size: 46)
                } else if let number {
                    Text("\(number)").font(.subheadline.monospacedDigit()).foregroundStyle(.secondary).frame(width: 24)
                }
                VStack(alignment: .leading, spacing: 2) {
                    Text(track.title)
                        .font(.body)
                        .foregroundStyle(current ? Color.accentColor : Color.primary)
                        .lineLimit(1)
                    HStack(spacing: 4) {
                        if track["explicit"].bool {
                            Text("E").font(.system(size: 9, weight: .bold)).foregroundStyle(Color(.systemBackground))
                                .frame(width: 13, height: 13).background(.secondary, in: .rect(cornerRadius: 3))
                                .accessibilityLabel("Explicit")
                        }
                        Text(track.artist + (track.serviceName.isEmpty ? "" : " · \(track.serviceName)"))
                            .font(.subheadline).foregroundStyle(.secondary).lineLimit(1)
                    }
                }
                Spacer(minLength: 4)
                if current && model.playing {
                    Image(systemName: "waveform").foregroundStyle(Color.accentColor).symbolEffect(.variableColor.iterative)
                } else if track.duration > 0 {
                    Text(formatDuration(seconds: track.duration)).font(.caption.monospacedDigit()).foregroundStyle(.tertiary)
                }
            }
            .contentShape(.rect)
        }
        .buttonStyle(.plain)
        .contextMenu { TrackMenu(track: track) }
        .swipeActions(edge: .leading) {
            Button { model.playNext([track]) } label: { Label("Play Next", systemImage: "text.insert") }.tint(.indigo)
        }
        .swipeActions(edge: .trailing) {
            Button { model.addToQueue([track]) } label: { Label("Queue", systemImage: "text.append") }.tint(.orange)
        }
    }
}

/// What can be done with a song.
struct TrackMenu: View {
    @Environment(EarshotModel.self) private var model
    let track: J

    var body: some View {
        Button { model.playNext([track]) } label: { Label("Play Next", systemImage: "text.insert") }
        Button { model.addToQueue([track]) } label: { Label("Add to Queue", systemImage: "text.append") }
        Button { model.startRadio(track) } label: { Label("Start Radio", systemImage: "dot.radiowaves.left.and.right") }
        Divider()
        let liked = model.isLiked(track)
        Button { model.setLiked(track, !liked) } label: { Label(liked ? "Unlike" : "Like", systemImage: liked ? "heart.slash" : "heart") }
        Menu {
            ForEach(model.playlists.filter { !$0["special"].bool }, id: \.id) { p in
                Button(p["name"].string) { model.addToPlaylist([track], playlist: p["id"].string) }
            }
        } label: { Label("Add to Playlist", systemImage: "text.badge.plus") }
        if !track["albumId"].string.isEmpty {
            NavigationLink(value: EarshotRoute.album(track["albumId"].string)) { Label("Go to Album", systemImage: "square.stack") }
        }
        if !track["artistId"].string.isEmpty {
            NavigationLink(value: EarshotRoute.artist(track["artistId"].string)) { Label("Go to Artist", systemImage: "music.mic") }
        }
    }
}

/// An album / playlist tile for a horizontal shelf.
struct AlbumTile: View {
    let album: J
    var width: CGFloat = 150

    var body: some View {
        NavigationLink(value: EarshotRoute.album(album["id"].string)) {
            VStack(alignment: .leading, spacing: 4) {
                Artwork(url: album.cover, size: width, radius: 8)
                Text(album.title).font(.subheadline.weight(.medium)).lineLimit(1).foregroundStyle(.primary)
                Text(album.artist.isEmpty ? album["subtitle"].string : album.artist).font(.caption).foregroundStyle(.secondary).lineLimit(1)
            }
            .frame(width: width)
        }
        .buttonStyle(.plain)
    }
}

/// A titled horizontal row of albums.
struct AlbumShelf: View {
    let title: String
    var subtitle = ""
    let albums: [J]

    var body: some View {
        if !albums.isEmpty {
            VStack(alignment: .leading, spacing: 8) {
                ShelfHeader(title: title, subtitle: subtitle)
                ScrollView(.horizontal, showsIndicators: false) {
                    LazyHStack(alignment: .top, spacing: 14) {
                        ForEach(albums, id: \.id) { AlbumTile(album: $0) }
                    }
                    .padding(.horizontal)
                }
            }
        }
    }
}

enum EarshotRoute: Hashable {
    case album(String)
    case artist(String)
    case playlist(String)
    case station(String, String)
    case songs(String, [J])
    case history
    case albums
    case queue
    case downloads
    case browse
    case service(String, String)
    case bandcamp
    case bandcampTag(String, String)
}
