"""Windows smoke test. Pass a standalone ZIP and the original Czech ISO,
or the installed DATA directory (including INFO.FS) and optional SR cache.
Build Release x64 first. No game files are modified or checked in.
"""
import ctypes as ct
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import zipfile

USER = ct.windll.user32
ROOT = Path(__file__).resolve().parents[1]


def windows(pid):
    result = []

    @ct.WINFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_void_p)
    def visit(hwnd, _):
        owner = ct.c_ulong()
        USER.GetWindowThreadProcessId(hwnd, ct.byref(owner))
        if owner.value == pid:
            title = ct.create_unicode_buffer(1024)
            USER.GetWindowTextW(hwnd, title, len(title))
            result.append((hwnd, title.value))
        return 1

    USER.EnumWindows(visit, 0)
    return result


def controls(hwnd, kind="Button"):
    result = []

    @ct.WINFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_void_p)
    def visit(child, _):
        name = ct.create_unicode_buffer(128)
        USER.GetClassNameW(child, name, len(name))
        if name.value == kind:
            result.append(child)
        return 1

    USER.EnumChildWindows(hwnd, visit, 0)
    return result


def launch(editor, *args, answer=None, iso=None, reject=False):
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = 0
    proc = subprocess.Popen([editor / "spellcross_map_editor.exe", *args],
                            cwd=editor.parent, startupinfo=info)
    deadline = time.monotonic() + 90
    setup = selected = False
    try:
        while time.monotonic() < deadline and proc.poll() is None:
            time.sleep(0.2)
            for hwnd, title in windows(proc.pid):
                if title == "Spellcross Reloaded Editor - game data" and not setup:
                    assert iso, "unexpected setup prompt"
                    # The first choice is the local ISO. Invoke wxID_OK.
                    USER.PostMessageW(hwnd, 0x111, 5100, 0)
                    setup = True
                elif title == "Select an original Spellcross ISO" and not selected:
                    edits = controls(hwnd, "Edit")
                    if not edits:
                        continue
                    assert setup
                    USER.SendMessageW(edits[-1], 0xC, 0, str(iso))  # WM_SETTEXT
                    USER.PostMessageW(hwnd, 0x111, 1, 0)
                    selected = True
                elif title == "Spellcross game data" and reject and selected:
                    # An invalid ISO must return to the chooser, without saving paths.
                    USER.PostMessageW(hwnd, 0x111, 1, 0)
                    for _ in range(50):
                        time.sleep(0.1)
                        for dialog, label in windows(proc.pid):
                            if label == "Spellcross Reloaded Editor - game data" and USER.IsWindowEnabled(dialog):
                                USER.PostMessageW(dialog, 0x111, 5101, 0)  # wxID_CANCEL
                                proc.wait(timeout=10)
                                return
                    raise AssertionError("Source chooser did not recover")
                elif title == "Warning":  # missing tutorial text in original CZ release
                    USER.PostMessageW(hwnd, 0x111, 1, 0)  # WM_COMMAND / IDOK
                elif title == "Spellcross Map Editor" and len(controls(hwnd)) == 2:
                    assert answer is not None, "unexpected repair prompt"
                    USER.PostMessageW(controls(hwnd)[0 if answer else 1], 0xF5, 0, 0)
                    if not answer:
                        proc.wait(timeout=15)
                        return
                    answer = None
                elif title.startswith("Spellcross Map Editor ("):
                    if iso:
                        assert not reject and selected, "editor used external data instead of ISO setup"
                    print(title, flush=True)
                    assert answer is None and "M01_01A.DEF" in title, title
                    USER.PostMessageW(hwnd, 0x10, 0, 0)  # WM_CLOSE
                    assert proc.wait(timeout=15) == 0
                    return
        raise AssertionError((proc.poll(), windows(proc.pid)))
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()


def snapshot(cache):
    return {f: f.stat().st_mtime_ns for f in cache.rglob("*") if f.is_file()}


def check_startup(data, game_cache=None):
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        editor = base / "Editor"
        shutil.copytree(ROOT / "data", editor / "data")
        for f in (ROOT / "builds/x64/Release").iterdir():
            if f.suffix.lower() in (".exe", ".dll"):
                shutil.copy2(f, editor)
        (editor / "config.ini").write_text(
            f"[SPELCROS]\nspell_path={data}\nspellcd_path={data}\n", encoding="utf-8")
        cache = editor / "temp"
        launch(editor)
        assert all((cache / name).is_dir() for name in ("COMMON", "T11", "PUST", "DEVAST"))
        mission = cache / "COMMON/M01_01A.DEF"
        mission.write_bytes(mission.read_bytes() + b"\r\n")
        extra = cache / "COMMON/custom.txt"
        extra.write_bytes(b"keep")
        before = snapshot(cache)
        launch(editor)
        assert snapshot(cache) == before
        print("Clean load and unchanged restart passed", flush=True)

        target = cache / "COMMON/M01_01.DTA"
        original = target.read_bytes()
        partial = target.with_suffix(".DTA.partial")
        target.rename(partial)
        launch(editor, answer=False)
        assert not target.exists()
        launch(editor, answer=True)
        assert target.read_bytes() == partial.read_bytes() == original
        target.write_bytes(original[:10])
        launch(editor, answer=False)
        assert target.read_bytes() == original[:10]
        launch(editor, answer=True)
        assert target.read_bytes() == original
        assert all(f.stat().st_mtime_ns == t for f, t in before.items() if f != target)
        print("Missing, interrupted and truncated recovery passed", flush=True)

        if game_cache:
            shutil.rmtree(cache)
            shutil.copytree(game_cache, cache)
            before = snapshot(cache)
            launch(editor)
            assert snapshot(cache) == before
            print("Existing game cache passed", flush=True)

        # Combined distribution markers. Never execute the marker.
        (base / "Spellcross.exe").touch()
        (base / "data").mkdir()
        (base / "data/units.fsa").touch()
        cache.rename(base / "temp")
        launch(editor, "--open-map", base / "temp/COMMON/M01_01A.DEF")
        assert not cache.exists()
        print("Combined editor --open-map passed")


def check_iso(package, iso):
    with tempfile.TemporaryDirectory() as tmp:
        editor = Path(tmp) / "Editor"
        with zipfile.ZipFile(package) as archive:
            archive.extractall(editor)
        for name in ("config.ini", "game_data", "temp", "Spellcross.exe"):
            assert not (editor / name).exists(), name
        broken = Path(tmp) / "broken.iso"
        # Keep the header and directory records, truncate the DATA payload.
        with iso.open("rb") as source:
            broken.write_bytes(source.read(1024 * 1024))
        launch(editor, iso=broken, reject=True)
        assert not (editor / "config.ini").exists()
        assert not (editor / "temp").exists()
        assert not list((editor / "game_data/imports").glob("*"))
        print("Rejected truncated ISO without activating it", flush=True)
        launch(editor, iso=iso)
        imports = editor / "game_data/imports"
        imported, = imports.iterdir()
        for name in ("COMMON.FS", "T11.FS", "PUST.FS", "DEVAST.FS", "INFO.FS",
                     "SAMPLES.FS", "TEXTS.FS", "UNITS.FSU", "RESEARCH.FS"):
            assert (imported / name).stat().st_size > 0, name
        assert not list(imported.glob("*.iso-import"))
        cache = editor / "temp"
        for name in ("M01_01A.DEF", "M01_01.DTA"):
            assert (cache / "COMMON" / name).stat().st_size > 0
        before = snapshot(imports), snapshot(cache)
        launch(editor)
        assert before == (snapshot(imports), snapshot(cache))
        print("ISO import and unchanged restart passed", len(before[0]), len(before[1]))


if __name__ == "__main__":
    args = [Path(arg).resolve(strict=True) for arg in sys.argv[1:]]
    if args[0].suffix.lower() == ".zip":
        check_iso(*args)
    else:
        check_startup(*args)
