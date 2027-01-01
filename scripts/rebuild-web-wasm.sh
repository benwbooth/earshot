#!/usr/bin/env bash
# Build the Leptos client against the Rust branch used for this port.
# Requires wasm32-unknown-unknown and wasm-bindgen-cli 0.2.130.
set -euo pipefail
root=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
target=${1:-"$root/out/web"}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
git -C "$root" archive 7f698480a620d34053b0e9ac3a09cb98be7e756e | tar -xf - -C "$work"
(
  cd "$work"
  # The async search tasks run after their Leptos owner has gone out of
  # scope. Capture the signal while constructing Search.
  sed -i -e '/^    yt_pages: RwSignal<u32>,$/a\    prefer_music: RwSignal<bool>,' \
         -e '/^        yt_pages: RwSignal::new(0),$/a\        prefer_music: app.prefer_music,' \
         -e 's/app().prefer_music.get_untracked()/self.prefer_music.get_untracked()/g' \
         crates/web/src/pages/search.rs
  if [[ -n ${EARSHOT_WEB_VENDOR:-} ]]; then
    mkdir -p .cargo
    cat >.cargo/config.toml <<EOF
[source.crates-io]
replace-with = "vendored-sources"
[source.vendored-sources]
directory = "$EARSHOT_WEB_VENDOR"
EOF
  fi
  CARGO_TARGET_DIR="$work/target" cargo build --locked --profile wasm-release \
    --target wasm32-unknown-unknown -p earshot-web
  wasm-bindgen --target web --no-typescript --out-dir "$work/out" \
    target/wasm32-unknown-unknown/wasm-release/earshot_web.wasm
)
mkdir -p "$target"
cp "$work/out/earshot_web.js" "$work/out/earshot_web_bg.wasm" "$target/"
