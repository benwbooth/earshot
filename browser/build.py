"""Package Earshot's native QML graph for the web server."""
import importlib.util
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
root = here.parent
args = [arg for arg in sys.argv[1:] if arg != "--shared"]
if len(args) > 1:
    raise SystemExit("usage: python3 browser/build.py [OUTPUT_DIRECTORY]")
out = Path(args[0]).resolve() if args else root / "out/web"
toolkit = Path(os.getenv("BENUI_RETAINED", root.parent / "benos/benlang/browser"))
spec = importlib.util.spec_from_file_location("benui_retained_build", toolkit / "build.py")
build = importlib.util.module_from_spec(spec)
spec.loader.exec_module(build)
out.parent.mkdir(exist_ok=True, parents=True)
with tempfile.TemporaryDirectory(dir=out.parent) as temporary:
    stage = Path(temporary)
    build.application(root / "qml", stage, here / "native.mjs", "Earshot")
    icons = stage / "resources/qt/qml/Earshot/qml/icons"
    shutil.copytree(root / "assets/icons", icons, dirs_exist_ok=True)
    shutil.copyfile(icons / "earshot-app.svg", stage / "icons/earshot-app.svg")
    # Theme.icon resolves all local SVGs directly. Package only the system
    # symbols referenced by the QML instead of shipping the entire OS theme.
    sources = "\n".join(p.read_text() for p in (root / "qml").glob("*.qml"))
    mapping = json.loads((stage / "icons.json").read_text())
    used = {key: value for key, value in mapping.items() if key in sources and key.endswith("-symbolic")}
    for asset in (stage / "icons").glob("*.svg"):
        if asset.name != "earshot-app.svg" and asset.name not in used.values():
            asset.unlink()
    (stage / "icons.json").write_text(json.dumps(used))
    for name in ("manifest.webmanifest", "earshot-256.png"):
        shutil.copyfile(root / "out/web" / name, stage / name)
    index = stage / "index.html"
    index.write_text(index.read_text().replace("</head>", '<link rel="manifest" href="/manifest.webmanifest"><link rel="icon" href="/earshot-256.png"></head>'))
    out.mkdir(exist_ok=True)
    for asset in stage.iterdir():
        if asset.name == "index.html":
            continue
        if asset.is_dir():
            shutil.copytree(asset, out / asset.name, dirs_exist_ok=True)
        else:
            shutil.copyfile(asset, out / asset.name)
    index.replace(out / "index.html")
