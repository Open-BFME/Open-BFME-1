#!/usr/bin/env python3
"""Name the emitting unit of a dir32 gate-debt row, from the retail image.

WHY. `repair_queue.locate_source` answers the question "which source should I
build to make this row's finding go away" for a datum or a function whose
decorated name some file spells. A DIR32 row is a different shape: the operand is
a *dword retail's code holds*, and C++ never spells the mangled name that dword
names, so the locator answers "no source spells <name>" for rows that do have an
emitter. Three separate shapes defeat it:

  * an STL operand -- `??1?$map@VAsciiString@@H...@_STL@@QAE@XZ` comes from a
    member declaration, not a spelling;
  * a class several matched units declare (`SupplyTruckStateMachine` lives in
    four), which `locate_by_identifier` refuses rather than guesses;
  * a symbol whose file legitimately spells nothing but the type.

The dword itself is the reliable index: scan `.text` for it and report the
matched `functions.csv` row that contains the hit. That row names the unit that
emits the reference -- in a sample of 151 rows it answered where the locator was
silent, and it never points at a unit that does not contain the reference.

WHAT IT DOES NOT DO. It names a site, not an identity: `--from-baseline` reads
what the gate already reported, and the site only says which unit to build. An
address written into a table by a *different* unit than the one whose row is
green still needs `repair_queue.py pass-test` to confirm the finding is gone --
and a comment carrying the decorated spelling is what makes `pass-test` find the
file it now has to build.

    python3 tools/dir32_site.py 0x00423B41 0x00448DD3
    python3 tools/dir32_site.py --from-baseline          # every dir32 row
    python3 tools/dir32_site.py --from-baseline --missing # only the ones with no locator
"""
import argparse
import bisect
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402

REVERSE = build.ROOT / "targets/game/reverse"
BASELINE = REVERSE / "body_guard_baseline.csv"
IMAGE_BASE = 0x400000
FIRST_THUNK = 0x1005        # retail's ILT starts at 0x401005, 5 bytes per slot
THUNK_SIZE = 5


def matched_rows():
    """(start, end, name, source) of every matched functions.csv row, sorted."""
    rows = []
    for row in build.load_all_function_rows():
        if row["status"] != "matched":
            continue
        start = int(row["target_rva"], 16)
        rows.append((start, start + int(row["target_size"]), row["name"], row["source"]))
    rows.sort()
    return rows


class Sites:
    """The `.text` dword scan plus the row lookup it needs."""

    def __init__(self):
        data = build.EXE.read_bytes()
        section = next(s for s in build.pe_sections(data) if s["name"] == ".text")
        self.low = section["rva"]
        self.blob = data[section["raw_pointer"]:section["raw_pointer"] + section["size"]]
        self.rows = matched_rows()
        self.starts = [row[0] for row in self.rows]

    def owner(self, rva):
        """The matched row containing RVA, or None (a gap between proven bodies)."""
        index = bisect.bisect_right(self.starts, rva) - 1
        for here in range(max(0, index - 3), min(len(self.rows), index + 4)):
            start, end, name, source = self.rows[here]
            if start <= rva < end:
                return name, source
        return None

    def hits(self, va):
        """Every `.text` offset whose dword is VA, as (site VA, owner or None)."""
        needle = struct.pack("<I", va)
        found, position = [], self.blob.find(needle)
        while position != -1:
            site = self.low + position
            found.append((IMAGE_BASE + site, self.owner(site)))
            position = self.blob.find(needle, position + 1)
        return found

    def slot_of(self, va):
        """The ILT slot a base VA is, or None when it is not a thunk address."""
        slot, remainder = divmod(va - IMAGE_BASE - FIRST_THUNK, THUNK_SIZE)
        if remainder or slot < 0:
            return None
        return slot if self.blob[va - IMAGE_BASE:va - IMAGE_BASE + 1] == b"\xE9" else None


def baseline_rows():
    """(va, symbol, reason) of every dir32 line, without loading the file whole."""
    out = []
    with BASELINE.open(newline="", encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("dir32,"):
                continue
            fields = line.split(",", 3)
            out.append((int(fields[1], 16), fields[2], fields[3].strip().strip('"') if len(fields) > 3 else ""))
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("va", nargs="*", help="a dir32 base address, 0x-prefixed")
    parser.add_argument("--from-baseline", action="store_true",
                        help="every dir32 row of body_guard_baseline.csv")
    parser.add_argument("--missing", action="store_true",
                        help="with --from-baseline: only rows repair_queue cannot locate")
    parser.add_argument("--limit", type=int, default=0, help="stop after N rows")
    args = parser.parse_args()

    if args.from_baseline:
        todo = baseline_rows()      # locate_source is slow: it greps per row, so it
                                    # runs inside the loop and --limit stops it early
    elif args.va:
        todo = [(int(text, 16), "", "") for text in args.va]
    else:
        parser.error("name at least one address, or --from-baseline")

    locator = None
    if args.missing and args.from_baseline:
        import repair_queue
        locator = repair_queue.locate_source

    sites = Sites()
    silent = shown = 0
    for va, symbol, _reason in todo:
        if locator is not None and locator(symbol) is not None:
            continue
        if args.limit and shown >= args.limit:
            break
        shown += 1
        slot = sites.slot_of(va)
        hits = sites.hits(va)
        head = f"0x{va:08X}"
        if symbol:
            head += f" {symbol[:64]}"
        print(head + (f"  ILT slot {slot}" if slot is not None else ""))
        if not hits:
            silent += 1
            print("    no .text dword holds it: a data reference, not a code one")
        for site, owner in hits[:8]:
            where = f"{owner[0][:60]} [{owner[1]}]" if owner else "NO MATCHED ROW (a gap)"
            print(f"    site 0x{site:08X}  {where}")
        if len(hits) > 8:
            print(f"    ... {len(hits) - 8} more site(s)")
    if args.from_baseline:
        print(f"\n{shown} row(s) reported, {silent} with no .text dword")
    return 0


if __name__ == "__main__":
    sys.exit(main())
