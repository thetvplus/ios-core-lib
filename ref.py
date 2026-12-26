"""Resolve iOS semantic slices by ID, Objective-C selector or unslid VA."""
import argparse
import json
import re
import sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent
MARKER = re.compile(r"^// @([a-z]+\.[a-z]+)$", re.M)


def records():
    for line in (ROOT / "symbols.jsonl").read_text("utf8").splitlines():
        row = json.loads(line)
        version = row["version"].split(".")[0]
        module = row["id"].split(".")[0]
        row["path"] = f"ios/{version}/{module}.h"
        yield row


@lru_cache(None)
def header(path):
    text = (ROOT / path).read_text("utf8")
    matches = list(MARKER.finditer(text))
    blocks = {}
    for i, match in enumerate(matches):
        key = match[1]
        if key in blocks:
            raise ValueError(f"duplicate {key} in {path}")
        end = matches[i + 1].start() if i + 1 < len(matches) else len(text)
        start = text.count("\n", 0, match.start()) + 1
        blocks[key] = start, text[match.start():end].rstrip()
    return text[:matches[0].start()].rstrip(), blocks


def find(rows, query):
    q = query.casefold()
    if q.startswith("0x"):
        if not re.fullmatch("0x[0-9a-f]+", q):
            raise ValueError("invalid VA")
        va = int(q, 16)
        return [r for r in rows if 0 <= va - int(r["va"], 16) < r["size"]]
    direct = [r for r in rows if r["id"] == q or r["id"].startswith(q + ".")]
    return direct or [r for r in rows if q in r["symbol"].casefold()
                      or q in r["id"] or q == r["image"].casefold()]


def unit(row, rows):
    # Keep file order. Follow only dependencies from the same build and device.
    scope = {r["id"]: r for r in rows if (r["path"], r["build"], r["device"])
             == (row["path"], row["build"], row["device"])}
    pending, keep = [row["id"]], set()
    while pending:
        key = pending.pop()
        if key not in keep:
            keep.add(key)
            pending.extend(scope[key]["needs"])
    base, blocks = header(row["path"])
    parts = [base.removeprefix("#pragma once\n")]
    parts.extend(code for key, (_, code) in blocks.items() if key in keep)
    return "\n\n".join(parts) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("query", nargs="?", default="")
    parser.add_argument("--build")
    parser.add_argument("--device")
    parser.add_argument("--json", action="store_true", help="one object per line")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--source", action="store_true", help="include selected blocks")
    mode.add_argument("--unit", action="store_true", help="emit one self-contained C slice")
    args = parser.parse_args()
    rows = [r for r in records() if (not args.build or args.build == r["build"])
            and (not args.device or args.device == r["device"])]
    try:
        hits = find(rows, args.query)
    except ValueError as error:
        parser.error(str(error))
    if not hits:
        return 1
    if args.unit and len(hits) != 1:
        parser.error("--unit requires one match, narrow by --build or --device")
    if args.unit and not args.json:
        sys.stdout.write(unit(hits[0], rows))
        return 0
    for row in hits:
        start, source = header(row["path"])[1][row["id"]]
        row["lines"] = [start, start + source.count("\n")]
        row["end"] = hex(int(row["va"], 16) + row["size"])
        if args.source or args.unit:
            row["source"] = unit(row, rows) if args.unit else source
        if args.json:
            print(json.dumps(row, separators=(",", ":")))
        else:
            print(f"{row['id']} {row['build']} {row['device']} {row['va']} "
                  f"{row['path']}:{start} {row['symbol']}")
            if args.source:
                print(source)
    return 0


if __name__ == "__main__":
    sys.exit(main())
