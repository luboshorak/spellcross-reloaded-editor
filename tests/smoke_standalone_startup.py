"""Windows smoke test. Pass the original installed DATA directory (including INFO.FS).
Build Release x64 first. No game files are modified or checked in.
"""
import ctypes as ct
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time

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


def buttons(hwnd):
    result = []

    @ct.WINFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_void_p)
    def visit(child, _):
        name = ct.create_unicode_buffer(128)
        USER.GetClassNameW(child, name, len(name))
        if name.value == "Button":
            result.append(child)
        return 1

    USER.EnumChildWindows(hwnd, visit, 0)
    return result


def launch(editor, *args, answer=None):
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = 0
    proc = subprocess.Popen([editor / "spellcross_map_editor.exe", *args],
                            cwd=editor.parent, startupinfo=info)
    deadline = time.monotonic() + 60
    try:
        while time.monotonic() < deadline and proc.poll() is None:
            time.sleep(0.2)
            for hwnd, title in windows(proc.pid):
                if title == "Warning":  # missing tutorial text in original CZ release
                    USER.PostMessageW(hwnd, 0x111, 1, 0)  # WM_COMMAND / IDOK
                elif title == "Spellcross Map Editor" and len(buttons(hwnd)) == 2:
                    assert answer is not None, "unexpected repair prompt"
                    USER.PostMessageW(buttons(hwnd)[0 if answer else 1], 0xF5, 0, 0)
                    if not answer:
                        proc.wait(timeout=15)
                        return
                    answer = None
                elif title.startswith("Spellcross Map Editor ("):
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


if __name__ == "__main__":
    check_startup(*(Path(arg).resolve(strict=True) for arg in sys.argv[1:]))
