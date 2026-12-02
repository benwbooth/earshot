// LAME (libmp3lame), for the relay's MP3 stream and the MP3s made for
// iPhones, comes from the system: EARSHOT_LAME_DIR (the Nix package sets it,
// so devloop's on-save builds and Nix's own agree), else pkg-config. Without
// it the server still builds, it just can't make MP3s.
fn main() {
    println!("cargo::rustc-check-cfg=cfg(earshot_lame)");
    println!("cargo::rerun-if-env-changed=PKG_CONFIG_PATH");
    println!("cargo::rerun-if-env-changed=EARSHOT_LAME_DIR");
    if let Some(dir) = std::env::var_os("EARSHOT_LAME_DIR").map(std::path::PathBuf::from) {
        if dir.join("libmp3lame.so").exists() || dir.join("libmp3lame.a").exists() || dir.join("libmp3lame.dylib").exists() {
            println!("cargo::rustc-link-search=native={}", dir.display());
            println!("cargo::rustc-link-lib=mp3lame");
            println!("cargo::rustc-cfg=earshot_lame");
            return;
        }
    }
    if pkg_config::Config::new().atleast_version("3.99").probe("lame").is_ok() {
        println!("cargo::rustc-cfg=earshot_lame");
    }
}
