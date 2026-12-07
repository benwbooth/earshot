// swift-tools-version: 6.2

import PackageDescription

let simulator = Context.environment["ACORN_PLATFORM"] == "simulator"
let rustLib = Context.packageDirectory + "/rust/target/" + (simulator ? "aarch64-apple-ios-sim" : "aarch64-apple-ios") + "/release"

let package = Package(
    name: "Earshot",
    platforms: [
        .iOS("26.1"),
        .macOS(.v15),
    ],
    products: [
        .library(name: "Earshot", targets: ["EarshotApp"]),
        .library(name: "EarshotUI", targets: ["EarshotUI"]),
    ],
    dependencies: [
        .package(path: "../../../acorn/AcornKit"),
    ],
    targets: [
        .target(
            name: "EarshotApp",
            dependencies: ["EarshotUI", "AcornKit"],
            swiftSettings: [.swiftLanguageMode(.v5)],
            linkerSettings: [
                .unsafeFlags(["-L", rustLib]),
                .linkedLibrary("earshot_ios"),
                .linkedFramework("Security"),
                .linkedFramework("CoreFoundation"),
                .linkedFramework("AudioToolbox"),
                .linkedFramework("CoreAudio"),
            ]
        ),
        .target(
            name: "EarshotUI",
            dependencies: ["AcornKit", "EarshotClient"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(
            name: "EarshotClient",
            dependencies: ["EarshotClientFFI"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(name: "EarshotClientFFI"),
    ]
)
