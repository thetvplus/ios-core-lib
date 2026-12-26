"""Check the public index, CLI, isolated C slices and branch tests."""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from ref import ROOT, find, header, records, unit


def verify_index(rows):
    seen, sources = set(), set()
    for r in rows:
        key = r["id"], r["build"], r["device"]
        assert key not in seen, key
        seen.add(key)
        assert re.fullmatch("[a-z]+[.][a-z]+", r["id"]), key
        assert re.fullmatch("[0-9]+([.][0-9]+){1,2}", r["version"]), key
        assert re.fullmatch("iPhone[0-9]+,[0-9]+", r["device"]), key
        assert re.fullmatch("[0-9]+[A-Z][0-9]+", r["build"]), key
        assert re.fullmatch("[0-9a-f]{64}", r["sha256"]), key
        assert r["scope"] in {"kernel", "state", "scalar", "constants", "inferred"}
        base = int(r["va"], 16)
        assert r["size"] > 0 and not (base % 4 or r["size"] % 4), key
        assert r in find(rows, hex(base + r["size"] - 1)), key
        assert r not in find(rows, hex(base + r["size"])), key
        assert r["id"] in header(r["path"])[1], key
        assert f"// @{r['id']}\n" in unit(r, rows), key
        sources.add((r["path"], r["id"]))
    blocks = {(h.relative_to(ROOT).as_posix(), k) for h in (ROOT / "ios").rglob("*.h")
              for k in header(h.relative_to(ROOT).as_posix())[1]}
    assert blocks == sources, blocks ^ sources


def cli(*args, code=0):
    result = subprocess.run([sys.executable, "-B", str(ROOT / "ref.py"), *args],
                            capture_output=True, text=True, encoding="utf8")
    assert result.returncode == code, result.stderr
    return result.stdout


def check_cli():
    hit = json.loads(cli("0x22731af60", "--json", "--source"))
    assert hit["id"] == "duo.battery" and "duo_battery(" in hit["source"]
    assert json.loads(cli("0x22731afcc", "--json"))["id"] == "duo.aux"
    assert json.loads(cli("setProgress:", "--json"))["id"] == "hud.progress"
    assert "0x224851878" in cli("duo.arc", "--build", "24B91020")
    assert "0x1d7ddaca0" in cli("dock.inset", "--device", "iPhone14,6")
    assert "vol_sizes" in cli("volume.size", "--unit")
    cli("duo.arc", "--unit", code=2)
    cli("0xzz", code=2)
    cli("0x1", code=1)


def compile_tests(rows, folder):
    cc = os.environ.get("CC") or next(filter(None, map(shutil.which, ("cc", "clang", "gcc", "zig"))), None)
    if not cc:
        sys.exit("Set CC to a C11 compiler executable (GCC, Clang or Zig).")
    cmd = [cc] + (["cc"] if Path(cc).stem.lower() == "zig" else [])
    cmd += ["-std=c11", "-ffp-contract=off", "-Wall", "-Wextra", "-Werror", "-pedantic"]
    exe = folder / ("test.exe" if os.name == "nt" else "test")
    subprocess.run(cmd + ["-O2", str(ROOT / "tests/check.c"), "-lm", "-o", str(exe)],
                   cwd=folder, check=True)
    subprocess.run([exe], cwd=folder, check=True)
    slices = dict.fromkeys(unit(r, rows) for r in rows)
    for i, source in enumerate(slices):
        (folder / f"slice{i}.h").write_text(source, encoding="utf8")
        (folder / f"check{i}.c").write_text(f'#include "slice{i}.h"\n', encoding="utf8")
    # One invocation per unit also supports drivers that only accept one input.
    for i in range(len(slices)):
        subprocess.run(cmd + ["-c", f"check{i}.c", "-o", f"check{i}.o"], cwd=folder, check=True)
    print(f"{len(rows)} ranges, {len(slices)} isolated C units, CLI and branch tests passed")


if __name__ == "__main__":
    if not __debug__:
        sys.exit("Run without -O")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--index-only", action="store_true", help="skip C compilation and execution")
    args = parser.parse_args()
    items = list(records())
    verify_index(items)
    check_cli()
    if args.index_only:
        print(f"{len(items)} ranges, index and CLI passed (C tests skipped)")
        sys.exit(0)
    with tempfile.TemporaryDirectory() as tmp:
        compile_tests(items, Path(tmp))
