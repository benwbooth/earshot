{
  description = "Earshot: a desktop and web music player for YouTube, Bandcamp, SoundCloud, Mixcloud and the Internet Archive (Rust + Qt Quick)";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs {
          inherit system;
          # Google's Widevine module, for SoundCloud songs offered only encrypted.
          config.allowUnfreePredicate = p: (p.pname or "") == "widevine-cdm";
        };
        lib = pkgs.lib;
        widevine = lib.optionalString (lib.meta.availableOn pkgs.stdenv.hostPlatform pkgs.widevine-cdm)
          "${pkgs.widevine-cdm}/share/google/chrome/WidevineCdm/_platform_specific/linux_${if pkgs.stdenv.hostPlatform.isAarch64 then "arm64" else "x64"}/libwidevinecdm.so";
        qtModules = with pkgs.qt6; [
          qtbase
          qtdeclarative
          qtmultimedia
          qtsvg
          qtwebengine
          qtwebchannel
          qtpositioning
        ] ++ lib.optionals pkgs.stdenv.hostPlatform.isLinux [
          pkgs.qt6.qtwayland
          pkgs.kdePackages.layer-shell-qt
          # Named icons (the tray menu's play, next, quit…) need a platform
          # theme and an icon theme: without them Qt finds no theme icons and
          # the tray menu goes out with none (Kog bundles the same two).
          pkgs.kdePackages.plasma-integration
          pkgs.kdePackages.breeze-icons
        ];
        qtEnv = pkgs.symlinkJoin { name = "earshot-qt-env"; paths = qtModules; };
        # cxx-qt asks qmake where Qt lives; answer with the merged module tree
        # so QtQml/QtQuick headers and tools from every module are found.
        qmake = pkgs.writeShellScriptBin "earshot-qmake6" ''
          if [ "$1" = "-query" ]; then
            case "$2" in
              QT_HOST_LIBEXECS*|QT_INSTALL_LIBEXECS*) echo "${qtEnv}/libexec"; exit 0 ;;
              QT_HOST_BINS*|QT_INSTALL_BINS*) echo "${qtEnv}/bin"; exit 0 ;;
              QT_INSTALL_LIBS*) echo "${qtEnv}/lib"; exit 0 ;;
              QT_INSTALL_PREFIX*) echo "${qtEnv}"; exit 0 ;;
              QT_INSTALL_QML*) echo "${qtEnv}/lib/qt-6/qml"; exit 0 ;;
              QT_INSTALL_HEADERS*) echo "${qtEnv}/include"; exit 0 ;;
            esac
          fi
          exec ${qtEnv}/bin/qmake6 "$@"
        '';
        src = lib.fileset.toSource {
          root = ./.;
          fileset = lib.fileset.unions [ ./Cargo.toml ./Cargo.lock ./build.rs ./src ./crates ./qml ./native ./packaging ./scripts ];
        };

        # Cargo.lock's crates, vendored. The store path only changes with the
        # lock, so the persistent builds below keep their dependencies.
        cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; };
        # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
        # to the sandbox by the system flake) so rebuilds only recompile what
        # changed. Falls back to a throwaway directory when it isn't there.
        # `run` is the build itself, run in the synced source with cargo's
        # environment set (the dev profile, optimized as for everyday use).
        persistentCargo = { name, cargoDeps ? null, cxxqt ? false, mold ? true, run }: ''
          runHook preBuild
          workDir=$TMPDIR/cargo-nix
          if [ -w /var/tmp/cargo-nix ]; then
            workDir=/var/tmp/cargo-nix/${name}
          fi
          ${lib.optionalString (cargoDeps != null) ''
            # The store vendor copy only changes with Cargo.lock; the per-build
            # copy gets new mtimes, which would rebuild every dependency.
            # A fixed path for the vendored crates (a symlink, set under the lock
            # below): cargo fingerprints each dependency by its path, so a new
            # vendor folder in the store (any Cargo.lock change) rebuilt them all.
            sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
          ''}
          (
            # Writable by everyone: each build may run as a different nixbld
            # user. Kept to this subshell so the outputs get normal modes.
            umask 000
            mkdir -p "$workDir/src" "$workDir/target"
            touch "$workDir"
            # One build at a time in this directory: devloop's builds of the
            # working tree (home-services devloop/nix-dev-build) run these
            # same steps, and two syncs into src/ would mix their files.
            exec {lock}>>"$workDir/.lock"
            flock "$lock"
            ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
            # Nix seeds GCC with the output's hash (-frandom-seed), which
            # differs per commit and in devloop's builds; bindgen reruns on
            # any change to its clang flags, and everything above it with
            # it. A fixed seed keeps builds deterministic and reusable.
            for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
              case ''${!v} in *-frandom-seed=*)
                export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
              esac
            done
            # Only rewrite files whose content changed (cargo checks mtimes).
            rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
            ${lib.optionalString mold ''
              # mold links several times faster than the default linker.
              export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
            ''}
            # The linker wrapper rejects output paths outside the build dir.
            export NIX_ENFORCE_PURITY=0
            cd "$workDir/src"
            ${lib.optionalString cxxqt ''
              # cxx-qt copies its QML exports with fs::copy, which also
              # chmods the destination: that fails on a file left by another
              # nixbld user. The exports are regenerated every build anyway.
              rm -rf "$workDir/target/cxxqt"
            ''}
            # Build scripts that copy files out of the read-only store
            # (fs::copy keeps the mode) leave copies another nixbld user
            # can't write. Any build-script run whose out/ holds such a file
            # goes, fingerprint included: with only out/ removed cargo still
            # thinks the script ran and the crate then fails to find its
            # outputs. (Every profile and target: */build/*/out.)
            find "$workDir/target" -type d -path '*/build/*/out' -prune -print 2>/dev/null |
              while IFS= read -r o; do
                d=$(dirname "$o")
                if [ -n "$(find "$o" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                  rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                fi
              done
            # fs::copy also chmods its destination, which only the owner
            # may: a writable file another nixbld user left in a build
            # script's out/ still fails. Copy such files over themselves
            # (mode and times kept) so this user owns them.
            find "$workDir/target" -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
              while IFS= read -r -d "" f; do
                cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
              done
            # A build script that copies a read-only file out of the store
            # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
            # run can't copy over it: make such files writable first.
            find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
              -exec chmod a+rwX {} + 2>/dev/null || true
            # The dev profile for incremental builds, but optimized as for
            # everyday use (it's the installed app), whatever Cargo.toml's
            # dev profile says.
            export CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false
            export CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false
            export CARGO_HOME="''${CARGO_HOME:-$NIX_BUILD_TOP/.cargo}" CARGO_TARGET_DIR="$workDir/target"
            ${run}
            find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
          )
          ln -sfn "$workDir/target" target
          runHook postBuild
        '';

        # The web version's interface: Rust compiled to WebAssembly, with its
        # page, styles, the Qt app's icons and the Inter font.
        # wasm-bindgen-cli at the version Cargo.lock's wasm-bindgen is (they must
        # match; the system's nixpkgs has an older one).
        wasmBindgenCli = pkgs.buildWasmBindgenCli rec {
          src = pkgs.fetchCrate { pname = "wasm-bindgen-cli"; version = "0.2.130"; hash = "sha256-9Og1O/6/VC3sc5hBjoIWBErmLW2UHGMsTQO+6+m/dng="; };
          cargoDeps = pkgs.rustPlatform.fetchCargoVendor { inherit src; inherit (src) pname version; hash = "sha256-j81sUf1m5yXU4FJfGj7GV+hdqVCV8mRmNb0QIsMCjqw="; };
        };
        web = pkgs.rustPlatform.buildRustPackage {
          pname = "earshot-web";
          version = "0.1.6";
          inherit src cargoDeps;
          nativeBuildInputs = [ wasmBindgenCli pkgs.lld pkgs.woff2 pkgs.rsync pkgs.flock ];
          # Size-optimized (the wasm-release profile): phones download it.
          # Dependencies stay compiled in the persistent target directory.
          # (No mold: the wasm target links with rust-lld.)
          buildPhase = persistentCargo {
            name = "earshot-web";
            inherit cargoDeps;
            mold = false;
            run = ''
              CARGO_OFFLINE=1 INTER_TTF=${pkgs.inter}/share/fonts/truetype/InterVariable.ttf \
                bash scripts/build-web.sh "$NIX_BUILD_TOP/web-out" --release
            '';
          };
          installPhase = ''
            runHook preInstall
            mkdir -p $out
            cp -r "$NIX_BUILD_TOP/web-out/." $out/
            runHook postInstall
          '';
          doCheck = false;
        };

        # The desktop app and the web version's server from one incremental
        # cargo build (devloop builds the same pair: -p earshot -p
        # earshot-server). Two outputs, so the server's closure leaves Qt out:
        # out is the desktop app, server the web version's server.
        compiled = pkgs.rustPlatform.buildRustPackage {
          pname = "earshot";
          version = "0.1.6";
          inherit src cargoDeps;

          # PipeWire, to measure this computer's speakers for the waveform;
          # LAME, to stream videos kept on youtube.com as MP3 (see relay.rs).
          nativeBuildInputs = [ qmake pkgs.pkg-config pkgs.qt6.wrapQtAppsHook pkgs.rustPlatform.bindgenHook pkgs.makeWrapper pkgs.rsync pkgs.mold pkgs.flock ];
          buildInputs = qtModules ++ [ pkgs.libglvnd pkgs.pipewire pkgs.alsa-lib pkgs.lame ];

          QMAKE = "${qmake}/bin/earshot-qmake6";
          QT_VERSION_MAJOR = "6";
          # LAME found without pkg-config (crates/server/build.rs): devloop's
          # on-save build of this package didn't find it that way and shipped a
          # server that couldn't make MP3s (2026-12-01).
          EARSHOT_LAME_DIR = "${pkgs.lame.lib}/lib";
          dontWrapQtApps = true;
          # Qt's setup hooks point QMAKE at qtbase alone; use the merged tree.
          preBuild = ''
            export QMAKE=${qmake}/bin/earshot-qmake6
          '';
          buildPhase = persistentCargo {
            name = "earshot";
            inherit cargoDeps;
            cxxqt = true;
            run = ''
              cargo build --profile dev -p earshot -p earshot-server --offline --locked -j "$NIX_BUILD_CORES"
            '';
          };
          installPhase = ''
            runHook preInstall
            install -Dm755 target/debug/earshot $out/bin/earshot
            install -Dm755 target/debug/earshot-server $out/bin/earshot-server
            install -Dm644 packaging/earshot.desktop $out/share/applications/earshot.desktop
            install -Dm644 packaging/earshot.svg $out/share/icons/hicolor/scalable/apps/earshot.svg
            # The web version: for "Open the web version" in the settings
            # menu, and served by the server.
            mkdir -p $out/share/earshot
            ln -s ${web} $out/share/earshot/web
            runHook postInstall
          '';
          doCheck = false;

          postFixup = ''
            wrapQtApp $out/bin/earshot ${lib.optionalString (widevine != "") "--set-default EARSHOT_WIDEVINE ${widevine}"}
            # Its own headless Chromium plays videos kept on youtube.com.
            wrapProgram $out/bin/earshot-server --set-default EARSHOT_CHROMIUM ${pkgs.chromium}/bin/chromium --set-default EARSHOT_YTDLP ${pkgs.yt-dlp}/bin/yt-dlp
          '';

          meta = {
            description = "A music player for all of YouTube's music, plus Bandcamp, SoundCloud, Mixcloud and the Internet Archive";
            license = lib.licenses.mit;
            mainProgram = "earshot";
          };
        };
        # The web version's server (it also serves the interface).
        # (In the app's package: devloop builds one package; Docker images
        # copy just the server binary from it.)
        server = pkgs.runCommand "earshot-server-${compiled.version}" { } ''
          mkdir -p $out/bin $out/share/earshot
          ln -s ${compiled}/bin/earshot-server $out/bin/earshot-server
          ln -s ${web} $out/share/earshot/web
        '';
              in
      {
        packages.web = web;
        packages.server = server;

        # The server as a container image, for ~/src/home-services:
        #   nix build .#docker && docker load < result
        # The library lives in /data; it listens on port 8790. Mount the host's
        # PipeWire socket at /run/pipewire/pipewire-0 for the waveform to hear
        # the speakers (browsers on that computer).
        packages.docker = pkgs.dockerTools.buildLayeredImage {
          name = "earshot";
          tag = "latest";
          # tzdata so TZ (set in docker-compose) gives local time: For You's
          # days start at local midnight, the same as in the app.
          contents = [ pkgs.cacert pkgs.tzdata ];
          extraCommands = "mkdir -p data tmp && chmod 1777 tmp";
          config = {
            # tini reaps the helper processes the relay's Chromium leaves behind.
            Entrypoint = [ "${pkgs.tini}/bin/tini" "--" ];
            Cmd = [ "${server}/bin/earshot-server" ];
            Env = [
              "EARSHOT_LISTEN=0.0.0.0:8790"
              "EARSHOT_DATA_DIR=/data"
              "PIPEWIRE_RUNTIME_DIR=/run/pipewire"
              "XDG_RUNTIME_DIR=/run/pipewire"
              "SSL_CERT_FILE=${pkgs.cacert}/etc/ssl/certs/ca-bundle.crt"
              "TZDIR=${pkgs.tzdata}/share/zoneinfo"
              # For the headless Chromium that plays videos kept on youtube.com.
              "HOME=/tmp"
              "FONTCONFIG_FILE=${pkgs.makeFontsConf { fontDirectories = [ pkgs.dejavu_fonts ]; }}"
            ];
            ExposedPorts."8790/tcp" = { };
            Volumes."/data" = { };
          };
        };

        packages.default = compiled;

        apps.default = {
          type = "app";
          program = "${self.packages.${system}.default}/bin/earshot";
        };

        # The web version on this computer: nix run .#server, then open http://127.0.0.1:8790/
        apps.server = {
          type = "app";
          program = "${server}/bin/earshot-server";
        };

        devShells.default = pkgs.mkShell {
          packages = [ pkgs.cargo pkgs.rustc pkgs.clippy pkgs.rustfmt pkgs.wasm-bindgen-cli pkgs.lld pkgs.woff2 pkgs.pkg-config pkgs.libglvnd pkgs.pipewire pkgs.alsa-lib pkgs.lame pkgs.clang pkgs.mold pkgs.watchexec qmake qtEnv ];
          hardeningDisable = [ "fortify" ];
          shellHook = ''
            export QMAKE=${qmake}/bin/earshot-qmake6
            export QT_VERSION_MAJOR=6
            unset QML2_IMPORT_PATH
            export QT_FORCE_STDERR_LOGGING=1
            ${lib.optionalString (widevine != "") "export EARSHOT_WIDEVINE=${widevine}"}
            export INTER_TTF=${pkgs.inter}/share/fonts/truetype/InterVariable.ttf
            export LIBCLANG_PATH=${pkgs.llvmPackages.libclang.lib}/lib
            export QT_PLUGIN_PATH=${qtEnv}/${pkgs.qt6.qtbase.qtPluginPrefix}
            export QML_IMPORT_PATH=${qtEnv}/${pkgs.qt6.qtbase.qtQmlPrefix}
          '';
        };
      });
}
