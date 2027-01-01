import importlib.util
import os, sys, subprocess, shutil
from pathlib import Path

here = Path(__file__).resolve().parent
if "--shared" in sys.argv:
    arguments = [arg for arg in sys.argv[1:] if arg != "--shared"]
    if len(arguments) != 1:
        raise SystemExit("usage: python3 browser/build.py --shared PREVIEW_DIRECTORY")
    # The staged backend runs the very same QML as the native application.
    # Keep the existing production build until the shared runtime passes E2E.
    toolkit = Path(os.getenv("BENUI_RETAINED", here.parent.parent / "benos" / "benlang" / "browser"))
    spec = importlib.util.spec_from_file_location("benui_retained_build", toolkit / "build.py")
    build = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(build)
    out = Path(arguments[0]).resolve()
    build.application(here.parent / "qml", out, here / "native.mjs", "Earshot")
    icons = out / "resources" / "qt" / "qml" / "Earshot" / "qml" / "icons"
    shutil.copytree(here.parent / "assets" / "icons", icons, dirs_exist_ok=True)
else:
    shared = Path(os.getenv("BENUI_WEB", here.parent.parent / "home-services" / "benui"))
    subprocess.run([sys.executable, shared / "media.py", here, *sys.argv[1:]], check=True)
