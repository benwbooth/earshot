#!/usr/bin/env python3
"""Repeatable end-to-end feature test suite for Earshot (BenUI + CLI).

Exercises:
  - CLI claims: --version, --help, --self-test, --test-ui, --test-server
  - Sidebar tab switching across all 10 primary tabs (Home, Search, Trending,
    YouTube, Reddit radio, Bandcamp, Queue, Albums, Liked songs, History)
  - Search input typing and SearchPage reaction
  - ForYouPage scrolling (Browse by era / Browse by genre) via wheel events
  - AppMenu (MacMenuButton open, menu items visible, Escape closes)
  - Titlebar drag (ChromeTitleArea down + move + up)
  - Window close button decorator
  - Global invariants: 0 crashes (rc == 0, 0 crash files), 0 new JS errors
"""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any

JS_ERROR_RE = re.compile(
    r"\b(TypeError|ReferenceError|SyntaxError|RangeError|Uncaught\s+Error|Unhandled\s+JS)\b",
    re.IGNORECASE,
)

REPO_DIR = Path(__file__).resolve().parent.parent


def resolve_binary() -> Path:
    """Resolve the earshot binary to test (prefer launcher from parity.json)."""
    parity_path = REPO_DIR / "parity.json"
    if parity_path.exists():
        cfg = json.loads(parity_path.read_text())
        launcher = Path(os.path.expanduser(cfg.get("launcher", "~/.local/bin/earshot")))
        if launcher.exists():
            return launcher
    for cand in (Path.home() / ".local/bin/earshot", REPO_DIR / "out/earshot"):
        if cand.exists():
            return cand
    raise FileNotFoundError("Could not locate earshot binary")


def isolated_env(
    td: Path,
    script_path: Path | None = None,
    out_dir: Path | None = None,
    extra_env: dict[str, str] | None = None,
) -> dict[str, str]:
    for sub in ("cfg", "data", "cache", "state", "crashes"):
        (td / sub).mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    for drop_k in ("BENUI_SCREENSHOT", "BENUI_TEST_SCALE", "UIPROBE_SCRIPT", "UIPROBE_OUT"):
        env.pop(drop_k, None)
    env.update(
        {
            "BEN_NO_CRASH_UI": "1",
            "BEN_UI_PERF": "1",
            "BEN_CRASH_DIR": str(td / "crashes"),
            "XDG_CONFIG_HOME": str(td / "cfg"),
            "XDG_DATA_HOME": str(td / "data"),
            "XDG_CACHE_HOME": str(td / "cache"),
            "XDG_STATE_HOME": str(td / "state"),
            "DBUS_SESSION_BUS_ADDRESS": "",
            "BENUI_MULTI_INSTANCE": "1",
        }
    )
    if script_path is not None:
        env["UIPROBE_SCRIPT"] = str(script_path)
    if out_dir is not None:
        env["UIPROBE_OUT"] = str(out_dir)
    if extra_env:
        env.update(extra_env)
    return env


def run_cli(
    binary: Path, args: list[str], td: Path, timeout: int = 45
) -> tuple[subprocess.CompletedProcess[str], list[str]]:
    env = isolated_env(td)
    try:
        r = subprocess.run([str(binary)] + args, env=env, capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired as exc:
        out = exc.stdout if isinstance(exc.stdout, str) else ""
        err = exc.stderr if isinstance(exc.stderr, str) else ""
        r = subprocess.CompletedProcess([str(binary)] + args, 124, out, f"{err}\ntimeout after {timeout}s".strip())
    crash_dir = td / "crashes"
    crashes = [p.name for p in crash_dir.iterdir() if p.is_file()] if crash_dir.exists() else []
    return r, crashes


def run_probe(
    binary: Path,
    script_lines: list[str],
    td: Path,
    pass_name: str,
    timeout: int = 60,
) -> tuple[subprocess.CompletedProcess[str], Path, list[str], list[str]]:
    pdir = td / pass_name
    pdir.mkdir(parents=True, exist_ok=True)
    spath = pdir / "probe.txt"
    spath.write_text("\n".join(script_lines) + "\n")
    env = isolated_env(td, spath, pdir)
    try:
        r = subprocess.run([str(binary)], env=env, capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired as exc:
        out = exc.stdout if isinstance(exc.stdout, str) else ""
        err = exc.stderr if isinstance(exc.stderr, str) else ""
        r = subprocess.CompletedProcess([str(binary)], 124, out, f"{err}\ntimeout after {timeout}s".strip())
    crash_dir = td / "crashes"
    crashes = [p.name for p in crash_dir.iterdir() if p.is_file()] if crash_dir.exists() else []
    js_errors = [
        line.strip()[:200]
        for line in (r.stderr + "\n" + r.stdout).splitlines()
        if JS_ERROR_RE.search(line)
    ]
    return r, pdir, crashes, js_errors


def load_dump(path: Path) -> dict[str, Any] | None:
    if not path.exists():
        return None
    try:
        data = json.loads(path.read_text(errors="replace"))
        if isinstance(data, list) and data and isinstance(data[0], dict):
            return data[0]
    except Exception:
        return None
    return None


def walk_tree(node: dict[str, Any], path: str = "", out: list[tuple[str, dict[str, Any]]] | None = None) -> list[tuple[str, dict[str, Any]]]:
    if out is None:
        out = []
    tname = str(node.get("t", "Item"))
    nid = node.get("id")
    seg = f"{tname}#{nid}" if nid else tname
    cur = f"{path}/{seg}" if path else seg
    out.append((cur, node))
    for c in node.get("c", []) or []:
        walk_tree(c, cur, out)
    return out


def node_texts(node: dict[str, Any], limit: int = 8) -> list[str]:
    out: list[str] = []
    t = node.get("text")
    if isinstance(t, str) and t.strip():
        out.append(t.strip())
    for c in node.get("c", []) or []:
        if len(out) >= limit:
            break
        out.extend(node_texts(c, limit - len(out)))
    return out[:limit]


def center_of(node: dict[str, Any]) -> tuple[int, int]:
    return (
        round(float(node.get("x", 0.0)) + float(node.get("w", 0.0)) * 0.5),
        round(float(node.get("y", 0.0)) + float(node.get("h", 0.0)) * 0.5),
    )


def find_first(root: dict[str, Any], pred) -> tuple[str, dict[str, Any]] | None:
    for p, n in walk_tree(root):
        if pred(p, n):
            return p, n
    return None


def find_all(root: dict[str, Any], pred) -> list[tuple[str, dict[str, Any]]]:
    return [(p, n) for p, n in walk_tree(root) if pred(p, n)]


def active_stack_page(root: dict[str, Any]) -> tuple[str, dict[str, Any]] | None:
    sv = find_first(root, lambda p, n: str(n.get("t", "")) == "StackView")
    if sv is None:
        return None
    sv_path, sv_node = sv
    kids = sv_node.get("c", []) or []
    # Return the last visible child of StackView (top of stack)
    visible = [k for k in kids if float(k.get("op", 1.0)) > 0.05 and float(k.get("w", 0.0)) > 10]
    if not visible:
        return None
    top = visible[-1]
    return str(top.get("t", "")), top


def all_visible_texts(root: dict[str, Any]) -> list[str]:
    out: list[str] = []
    for _, n in walk_tree(root):
        t = n.get("text")
        if isinstance(t, str) and t.strip():
            out.append(t.strip())
    return out


class TestRunner:
    def __init__(self) -> None:
        self.results: list[tuple[str, bool, str]] = []

    def record(self, name: str, ok: bool, detail: str = "") -> None:
        self.results.append((name, ok, detail))
        tag = "PASS" if ok else "FAIL"
        suffix = f" — {detail}" if detail else ""
        print(f"  [{tag}] {name}{suffix}")

    def summary(self) -> int:
        passed = sum(1 for _, ok, _ in self.results if ok)
        total = len(self.results)
        print(f"\nSummary: {passed}/{total} feature tests passed")
        return 0 if passed == total and total > 0 else 1


def main() -> int:
    t0 = time.monotonic()
    binary = resolve_binary()
    print(f"Earshot Feature Test Suite — binary: {binary}")
    tr = TestRunner()

    # ── 1. CLI Claims ────────────────────────────────────────────────────────
    cli_tests = [
        (
            "CLI --version",
            ["--version"],
            ["earshot 0.1.0"],
            [],
        ),
        (
            "CLI --help",
            ["--help"],
            ["Usage: earshot [OPTIONS]", "--background", "--server", "--self-test", "--test-ui", "EARSHOT_LISTEN"],
            [],
        ),
        (
            "CLI --self-test",
            ["--self-test"],
            ["theme: ok", "loudness: ok", "speakers: ok", "audio: ok", "catalog: ok", "library: ok"],
            ["FAIL", "panic"],
        ),
        (
            "CLI --test-ui",
            ["--test-ui"],
            ["ui_interactive: ok"],
            ["FAIL", "panic"],
        ),
        (
            "CLI --test-server",
            ["--test-server"],
            ["server_test: ok", "/api/home", "/api/forYou", "/styles.css"],
            ["FAIL", "panic"],
        ),
    ]

    for name, args, must_have, must_not in cli_tests:
        with tempfile.TemporaryDirectory(prefix="earshot_cli_") as tdir:
            r, crashes = run_cli(binary, args, Path(tdir), timeout=45)
            combined = r.stdout + "\n" + r.stderr
            missing = [s for s in must_have if s not in combined]
            forbidden = [s for s in must_not if s in combined]
            ok = r.returncode == 0 and not crashes and not missing and not forbidden
            detail = (
                f"rc={r.returncode}"
                if ok
                else f"rc={r.returncode}, crashes={crashes}, missing={missing}, forbidden={forbidden}"
            )
            tr.record(name, ok, detail)

    # ── 2. Interactive UI Discovery ──────────────────────────────────────────
    with tempfile.TemporaryDirectory(prefix="earshot_ui_") as tdir:
        td = Path(tdir)
        r_init, d_init, c_init, js_init = run_probe(
            binary,
            ["wait 600", "paint", "dump init", "quit"],
            td,
            "pass_discover",
            timeout=45,
        )
        baseline_js = set(js_init)
        init_win = load_dump(d_init / "init.json")
        init_ok = r_init.returncode == 0 and not c_init and init_win is not None and isinstance(init_win.get("root"), dict)
        tr.record(
            "UI initial launch & scene tree",
            init_ok,
            f"rc={r_init.returncode}, crashes={len(c_init)}, js_errors={len(js_init)}"
            if init_ok
            else f"rc={r_init.returncode}, crashes={c_init}, stderr={r_init.stderr[:160]!r}",
        )
        if not init_ok:
            return tr.summary()

        root = init_win["root"]

        # Locate sidebar tabs dynamically
        tab_specs = [
            ("Search", "SearchPage"),
            ("Trending", "HomePage"),
            ("YouTube", "ServicePage"),
            ("Reddit radio", "RadioPage"),
            ("Bandcamp", "BandcampPage"),
            ("Queue", "QueuePage"),
            ("Albums", "LibraryAlbumsPage"),
            ("Liked songs", "PlaylistPage"),
            ("History", "HistoryPage"),
            ("Home", "ForYouPage"),
        ]
        sidebar_coords: dict[str, tuple[int, int]] = {}
        for p, n in walk_tree(root):
            if "Sidebar#sidebar" in p and n.get("t") == "Text":
                txt = str(n.get("text", "")).strip()
                if txt in {lbl for lbl, _ in tab_specs} and txt not in sidebar_coords:
                    sidebar_coords[txt] = center_of(n)

        # Locate key controls
        search_entry = find_first(root, lambda p, n: "TopBar" in p and str(n.get("t", "")) == "TextField")
        menu_entry = find_first(root, lambda p, n: "MacMenuButton" in str(n.get("t", "")))
        title_entry = find_first(root, lambda p, n: "ChromeTitleArea" in str(n.get("t", "")))
        foryou_entry = find_first(root, lambda p, n: str(n.get("t", "")) == "ForYouPage")

        # Locate close button inside ChromeButtons or WindowButtons (rightmost button in TopBar)
        close_pt: tuple[int, int] | None = None
        cb_entry = find_first(
            root,
            lambda p, n: "ChromeButtons" in str(n.get("t", "")) or "WindowButtons" in str(n.get("t", "")),
        )
        if cb_entry is not None:
            cb_path, cb_node = cb_entry
            best_x = -1.0
            for sp, sn in walk_tree(cb_node, cb_path)[1:]:
                sw, sh = float(sn.get("w", 0.0)), float(sn.get("h", 0.0))
                sx = float(sn.get("x", 0.0))
                if sw < 6.0 or sh < 6.0 or sn.get("en", True) is False:
                    continue
                txts = " ".join(node_texts(sn, 2))
                if "×" in txts or "✕" in txts or "close" in sp.lower():
                    close_pt = center_of(sn)
                    break
                if any(k in str(sn.get("t", "")) for k in ("Button", "MouseArea", "Rectangle")) and sx + sw > best_x:
                    best_x = sx + sw
                    close_pt = center_of(sn)
            if close_pt is None:
                cx = round(float(cb_node.get("x", 0.0)) + float(cb_node.get("w", 0.0)) - 14.0)
                cy = round(float(cb_node.get("y", 0.0)) + float(cb_node.get("h", 0.0)) * 0.5)
                close_pt = (cx, cy)

        # ── 3. ForYouPage Scrolling (Browse by era / Browse by genre) ────────
        if foryou_entry is not None:
            _, fy_node = foryou_entry
            fx, fy = center_of(fy_node)
            scroll_lines = [
                "wait 600",
                "paint",
                "dump scroll_0",
                f"move {fx} {fy}",
                f"wheel {fx} {fy} -120",
                "wait 100",
                f"wheel {fx} {fy} -120",
                "wait 100",
                f"wheel {fx} {fy} -120",
                "wait 250",
                "paint",
                "dump scroll_down",
                f"wheel {fx} {fy} 120",
                "wait 100",
                f"wheel {fx} {fy} 120",
                "wait 100",
                f"wheel {fx} {fy} 120",
                "wait 250",
                "paint",
                "dump scroll_up",
                "quit",
            ]
            r_sc, d_sc, c_sc, js_sc = run_probe(binary, scroll_lines, td, "pass_scroll", timeout=45)
            new_js_sc = [e for e in js_sc if e not in baseline_js]
            w0 = load_dump(d_sc / "scroll_0.json")
            wd = load_dump(d_sc / "scroll_down.json")
            wu = load_dump(d_sc / "scroll_up.json")

            def fy_state(win: dict[str, Any] | None) -> tuple[float | None, float | None, bool, bool]:
                if not win or not isinstance(win.get("root"), dict):
                    return None, None, False, False
                r_root = win["root"]
                fyn = find_first(r_root, lambda p, n: str(n.get("t", "")) == "ForYouPage")
                cy = float(fyn[1]["contentY"]) if fyn and "contentY" in fyn[1] else None
                era = find_first(r_root, lambda p, n: n.get("t") == "Text" and n.get("text") == "Browse by era")
                genre = find_first(r_root, lambda p, n: n.get("t") == "Text" and n.get("text") == "Browse by genre")
                era_y = float(era[1]["y"]) if era else None
                return cy, era_y, era is not None, genre is not None

            cy0, era_y0, has_era0, has_genre0 = fy_state(w0)
            cyd, era_yd, _, _ = fy_state(wd)
            cyu, era_yu, _, _ = fy_state(wu)
            scrolled_down = (cy0 is not None and cyd is not None and cyd > cy0 + 10.0) or (
                era_y0 is not None and era_yd is not None and era_yd < era_y0 - 10.0
            )
            scrolled_up = (cyd is not None and cyu is not None and cyu < cyd - 10.0) or (
                era_yd is not None and era_yu is not None and era_yu > era_yd + 10.0
            )
            ok_scroll = (
                r_sc.returncode == 0
                and not c_sc
                and not new_js_sc
                and has_era0
                and has_genre0
                and scrolled_down
                and scrolled_up
            )
            tr.record(
                "ForYouPage scroll (Browse by era & Browse by genre)",
                ok_scroll,
                f"contentY: {cy0} -> {cyd} -> {cyu}, era_y: {era_y0} -> {era_yd} -> {era_yu}, crashes={len(c_sc)}, new_js={len(new_js_sc)}",
            )
        else:
            tr.record("ForYouPage scroll (Browse by era & Browse by genre)", False, "ForYouPage not found in initial dump")

        # ── 4. Sidebar Tab Switching (all 10 tabs) ───────────────────────────
        tab_lines = ["wait 500", "paint"]
        for idx, (label, _) in enumerate(tab_specs):
            if label in sidebar_coords:
                tx, ty = sidebar_coords[label]
                tab_lines.extend(
                    [
                        f"move {tx} {ty}",
                        f"click {tx} {ty}",
                        "wait 180",
                        "paint",
                        f"dump tab_{idx}",
                    ]
                )
        tab_lines.append("quit")
        r_tabs, d_tabs, c_tabs, js_tabs = run_probe(binary, tab_lines, td, "pass_tabs", timeout=60)
        new_js_tabs = [e for e in js_tabs if e not in baseline_js]

        for idx, (label, expected_page) in enumerate(tab_specs):
            if label not in sidebar_coords:
                tr.record(f"Sidebar tab '{label}'", False, "tab not found in Sidebar")
                continue
            w_tab = load_dump(d_tabs / f"tab_{idx}.json")
            page_info = active_stack_page(w_tab["root"]) if w_tab and isinstance(w_tab.get("root"), dict) else None
            actual_page = page_info[0] if page_info else "NONE"
            ok_tab = (
                r_tabs.returncode == 0
                and not c_tabs
                and not new_js_tabs
                and actual_page == expected_page
            )
            tr.record(
                f"Sidebar tab '{label}' -> {expected_page}",
                ok_tab,
                f"active={actual_page}" if ok_tab else f"expected={expected_page}, actual={actual_page}, rc={r_tabs.returncode}, crashes={c_tabs}, new_js={new_js_tabs[:1]}",
            )

        # ── 5. Search Input ──────────────────────────────────────────────────
        if search_entry is not None:
            _, sf_node = search_entry
            sx, sy = center_of(sf_node)
            query = "radiohead"
            search_lines = [
                "wait 500",
                "paint",
                f"click {sx} {sy}",
                "wait 80",
                f"type {query}",
                "wait 120",
                "key Return",
                "wait 250",
                "paint",
                "dump after_search",
                "quit",
            ]
            r_sr, d_sr, c_sr, js_sr = run_probe(binary, search_lines, td, "pass_search", timeout=45)
            new_js_sr = [e for e in js_sr if e not in baseline_js]
            w_sr = load_dump(d_sr / "after_search.json")
            sr_root = w_sr["root"] if w_sr and isinstance(w_sr.get("root"), dict) else {}
            sf_after = find_first(sr_root, lambda p, n: "TopBar" in p and str(n.get("t", "")) == "TextField")
            typed_text = str(sf_after[1].get("text", "")) if sf_after else ""
            page_after = active_stack_page(sr_root)
            actual_pg = page_after[0] if page_after else "NONE"
            ok_sr = (
                r_sr.returncode == 0
                and not c_sr
                and not new_js_sr
                and query in typed_text.lower()
                and actual_pg == "SearchPage"
            )
            tr.record(
                "Search input typing & SearchPage activation",
                ok_sr,
                f"text={typed_text!r}, active_page={actual_pg}, crashes={len(c_sr)}, new_js={len(new_js_sr)}",
            )
        else:
            tr.record("Search input typing & SearchPage activation", False, "TopBar TextField not found")

        # ── 6. AppMenu (MacMenuButton open, items visible, Escape closes) ────
        if menu_entry is not None:
            _, mb_node = menu_entry
            mx, my = center_of(mb_node)
            menu_lines = [
                "wait 400",
                "paint",
                f"click {mx} {my}",
                "wait 120",
                "paint",
                "dump menu_open",
                "key Escape",
                "wait 120",
                "paint",
                "dump menu_closed",
                "quit",
            ]
            r_mn, d_mn, c_mn, js_mn = run_probe(binary, menu_lines, td, "pass_menu", timeout=45)
            new_js_mn = [e for e in js_mn if e not in baseline_js]
            w_open = load_dump(d_mn / "menu_open.json")
            w_closed = load_dump(d_mn / "menu_closed.json")

            def count_menu_items(win: dict[str, Any] | None) -> list[str]:
                if not win or not isinstance(win.get("root"), dict):
                    return []
                items: list[str] = []
                for _, n in walk_tree(win["root"]):
                    t = str(n.get("t", ""))
                    if t in ("MacMenuItem", "MenuItem", "T.MenuItem") or t.endswith(".MenuItem"):
                        if float(n.get("w", 0.0)) >= 10.0 and float(n.get("h", 0.0)) >= 8.0 and float(n.get("op", 1.0)) > 0.05:
                            lbl = " ".join(node_texts(n, 2)).strip()
                            items.append(lbl or t)
                return items

            open_items = count_menu_items(w_open)
            closed_items = count_menu_items(w_closed)
            ok_mn = (
                r_mn.returncode == 0
                and not c_mn
                and not new_js_mn
                and len(open_items) > 0
                and len(closed_items) == 0
            )
            tr.record(
                "AppMenu (MacMenuButton open, verify items, Escape close)",
                ok_mn,
                f"open_items={len(open_items)} ({', '.join(open_items[:4])}), closed_items={len(closed_items)}, crashes={len(c_mn)}, new_js={len(new_js_mn)}",
            )
        else:
            tr.record("AppMenu (MacMenuButton open, verify items, Escape close)", False, "MacMenuButton not found")

        # ── 7. Titlebar Drag (ChromeTitleArea down + move + up) ──────────────
        if title_entry is not None:
            _, ta_node = title_entry
            # Pick a safe empty point on ChromeTitleArea (between search field and menu button)
            drag_x = round(float(ta_node.get("x", 0.0)) + float(ta_node.get("w", 1320.0)) * 0.72)
            drag_y = round(float(ta_node.get("y", 0.0)) + float(ta_node.get("h", 56.0)) * 0.5)
            drag_lines = [
                "wait 300",
                "paint",
                f"down {drag_x} {drag_y}",
                "wait 40",
                f"move {drag_x + 40} {drag_y + 12}",
                "wait 40",
                f"up {drag_x + 40} {drag_y + 12}",
                "wait 80",
                "paint",
                "dump after_drag",
                "quit",
            ]
            r_dr, d_dr, c_dr, js_dr = run_probe(binary, drag_lines, td, "pass_drag", timeout=45)
            new_js_dr = [e for e in js_dr if e not in baseline_js]
            w_dr = load_dump(d_dr / "after_drag.json")
            ok_dr = r_dr.returncode == 0 and not c_dr and not new_js_dr and w_dr is not None
            tr.record(
                "Titlebar drag (ChromeTitleArea down + move + up)",
                ok_dr,
                f"pt=({drag_x},{drag_y})->({drag_x+40},{drag_y+12}), rc={r_dr.returncode}, crashes={len(c_dr)}, new_js={len(new_js_dr)}",
            )
        else:
            tr.record("Titlebar drag (ChromeTitleArea down + move + up)", False, "ChromeTitleArea not found")

        # ── 8. Window Close ──────────────────────────────────────────────────
        if close_pt is not None:
            cx, cy = close_pt
            close_lines = [
                "wait 300",
                "paint",
                f"click {cx} {cy}",
                "wait 100",
                "quit",
            ]
            r_cl, _, c_cl, js_cl = run_probe(binary, close_lines, td, "pass_close", timeout=45)
            new_js_cl = [e for e in js_cl if e not in baseline_js]
            ok_cl = r_cl.returncode == 0 and not c_cl and not new_js_cl
            tr.record(
                "Window close decorator",
                ok_cl,
                f"click=({cx},{cy}), rc={r_cl.returncode}, crashes={len(c_cl)}, new_js={len(new_js_cl)}",
            )
        else:
            tr.record("Window close decorator", False, "ChromeButtons/WindowButtons close target not found")

    elapsed = round(time.monotonic() - t0, 2)
    print(f"Elapsed: {elapsed}s")
    return tr.summary()


if __name__ == "__main__":
    sys.exit(main())
