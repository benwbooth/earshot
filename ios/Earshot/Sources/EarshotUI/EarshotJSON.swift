import AcornKit
import Foundation

extension J {
    // A song's common fields.
    var artist: String { self["artist"].string }
    var cover: URL? { self["cover"].url ?? self["picture"].url }
    var coverBig: URL? { self["coverBig"].url ?? self["pictureBig"].url ?? cover }
    var duration: Double { self["duration"].double }
    /// Where a song or album is from, for a small badge.
    var serviceName: String {
        switch self["service"].string {
        case "soundcloud": return "SoundCloud"
        case "bandcamp": return "Bandcamp"
        case "mixcloud": return "Mixcloud"
        case "archive": return "Internet Archive"
        case "reddit": return "Reddit"
        default: return self["youtubeId"].string.isEmpty ? "" : "YouTube"
        }
    }
}
