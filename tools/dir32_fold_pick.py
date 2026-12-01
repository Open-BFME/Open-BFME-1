#!/usr/bin/env python3
"""Pick the dir32 aliases a folded address can shed, for tools/dir32_record.py.

A `dir32_addresses.csv` address carrying more than one recorded name cannot accept
any reference at all: `build.unrecorded_dir32_problem` refuses it until one name is
left (see targets/game/reverse/attempt_support/20261201-dir32-fold-untying-recipe.md).
This tool recomputes the recipe's steps 1-3 in one pass and writes the picks:

  1. group the record by VA -> the folded addresses;
  2. find the ONE ledger owner per folded address (a data_rows.csv row at that VA,
     a `?j_` functions.csv row at its RVA, the one matched non-generated authored
     row there, or a primary vtable a matched ??_G/??_E row of its class reaches);
  3. screen every remaining alias for the decorated spelling and the bare
     identifier against game/, the shims, the vendored libraries and every file a
     functions.csv row builds. Only a generated dump no row builds is exempt here;
     a gen_asm PROC body that is dead is left to tools/dir32_record.py, which is
     the authority for every retirement.

The JSON it writes carries `problem` (a source-independent refusal, or null) and
`mentions` (the files still spelling the alias) per candidate, so a batch is every
entry with neither. Pass the survivor as NEW:

    python3 tools/dir32_record.py retire OLD --for NEW --msg <message file>

Read-only: this tool never writes a ledger.
"""
import argparse
import csv
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import dir32_record_guard as guard  # noqa: E402

ROOT = Path(guard.root())
IMAGE_BASE = guard.IMAGE_BASE
RECORD = ROOT / guard.REL


def show(rel):
    return subprocess.run(["git", "show", f"HEAD:{rel}"], cwd=ROOT, capture_output=True,
                          text=True).stdout


def data_va_map():
    """{VA: {name}} from data_rows.csv, and the set of those VAs."""
    owners, vas = {}, set()
    for row in csv.DictReader(show(guard.DATA_ROWS).splitlines()):
        try:
            at = int(row["address"], 16)
        except (KeyError, TypeError, ValueError):
            continue
        if row.get("address_kind") == "rva":
            at += IMAGE_BASE
        owners.setdefault(at, set()).add(row["name"])
        vas.add(at)
    return owners, vas


def j_va_map():
    """{VA: {name}} from the `?j_` (ILT thunk) functions.csv rows."""
    owners = {}
    for line in show(guard.FUNCTIONS).splitlines():
        if not line.startswith("?j_"):
            continue
        cols = line.split(",")
        try:
            owners.setdefault(int(cols[2], 16) + IMAGE_BASE, set()).add(cols[0])
        except (IndexError, ValueError):
            continue
    return owners


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", default="build/dir32_fold_pick",
                    help="directory for candidates.json and the needle files")
    args = ap.parse_args()
    out = ROOT / args.out
    out.mkdir(parents=True, exist_ok=True)

    recorded = {r["name"]: int(r["va"], 16) for r in csv.DictReader(RECORD.open(newline=""))}
    data_owners, data_vas = data_va_map()
    owners = {va: set(names) for va, names in data_owners.items()}
    for va, names in j_va_map().items():
        owners.setdefault(va, set()).update(names)

    rows = list(guard.function_rows(":"))
    by_rva, row_sources = {}, set()
    for name, rva, src, st, notes in rows:
        by_rva.setdefault(rva, []).append((name, src, st, notes))
        row_sources.add(src)
    starts = set(recorded.values()) | data_vas

    def authored_owner(name, va):
        """The cheap half of guard.function_owner_problem (vtables go the long way)."""
        if guard.VTABLE_RE.match(name):
            return guard.function_owner_problem(name, va, recorded=recorded, rows=rows,
                                                starts=starts) is None
        rva = va - IMAGE_BASE
        here = [(n, src, st, notes) for n, src, st, notes in by_rva.get(rva, [])
                if st == "matched" and not n.startswith("?j_")]
        mine = [row for row in here if row[0] == name]
        if not mine or guard.read_retail(va, 1) == b"\xE9":
            return False
        _n, src, _st, notes = mine[0]
        return (not guard.is_generated(src)
                and guard.object_symbol(notes) in (None, name)
                and not {n for n, s, _t, _o in here
                         if n != name and not guard.is_generated(s)})

    folded = {}
    for name, va in recorded.items():
        folded.setdefault(va, []).append(name)
    multi = {va: sorted(names) for va, names in folded.items() if len(names) > 1}
    print(f"folded addresses {len(multi)} "
          f"(names {sum(len(v) for v in multi.values())})", file=sys.stderr)

    cands = []
    for va, names in multi.items():
        owned = {n for n in names if n in owners.get(va, ()) or authored_owner(n, va)}
        if len(owned) != 1:
            continue
        new = next(iter(owned))
        code_owner = new not in owners.get(va, ())
        for old in names:
            if old == new:
                continue
            problem = None
            if code_owner and guard.bare_identifier(old) is None:
                problem = "no plain identifier"
            if code_owner and guard.is_placeholder(new) and not guard.is_placeholder(old):
                problem = "owner is a placeholder"
            after = {k: v for k, v in recorded.items() if k != old}
            if new in after and after[new] != va:
                problem = "owner recorded elsewhere"
            cands.append({"old": old, "new": new, "va": va, "code_owner": code_owner,
                          "problem": problem, "bare": guard.bare_identifier(old)})
    print(f"candidates {len(cands)}", file=sys.stderr)

    # ---- bulk screen: decorated spelling, then the bare identifier as a word ----
    live = [c for c in cands if not c["problem"]]
    decorated = sorted({c["old"] for c in live})
    bare = sorted({c["bare"] for c in live if c["bare"]})
    (out / "needles_decorated.txt").write_text("\n".join(decorated) + "\n")
    (out / "needles_bare.txt").write_text("\n".join(bare) + "\n")
    built = sorted(s for s in row_sources if s and not s.startswith(
        guard.SOURCE_ROOTS + guard.VENDOR_ROOTS))

    def grep(needlefile, word):
        """(path, match) pairs: -o keeps the output to the matched text only."""
        cmd = ["git", "grep", "--cached", "-o", "-F"] + (["-w"] if word else [])
        cmd += ["-f", str(needlefile), "--"]
        cmd += list(guard.SOURCE_ROOTS) + ([] if word else list(guard.VENDOR_ROOTS)) + built
        got = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        return [line for line in got.stdout.splitlines() if line]

    hits = {name: set() for name in decorated}
    for line in grep(out / "needles_decorated.txt", False):
        path, _sep, match = line.partition(":")
        if match in hits:
            hits[match].add(path)
    bare_hits = {word: set() for word in bare}
    for line in grep(out / "needles_bare.txt", True):
        path, _sep, match = line.partition(":")
        if match in bare_hits:
            bare_hits[match].add(path)

    for c in cands:
        found = set(hits.get(c["old"], set()))
        if c["bare"]:
            found |= bare_hits.get(c["bare"], set())
        dead = {p for p in found if guard.is_generated(p)} - row_sources
        c["mentions"] = sorted(found - dead)

    passing = [c for c in cands if not c["problem"] and not c["mentions"]]
    (out / "candidates.json").write_text(json.dumps(cands, indent=1))
    print(f"passing screen {len(passing)} "
          f"(over {len({c['va'] for c in passing})} addresses) -> {out/'candidates.json'}",
          file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
