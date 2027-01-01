"""Path-dependent MSVC anonymous namespace tokens in strict REL32 calls."""
import csv
import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
from test_link_cycle_identity import emit, TEXT, RDATA

CALLER = "?Caller@@YAXXZ"
LOCAL = "?A0x560ddc26"
OTHER = "?A0x91d07fba"
MID = f"??$Fill@VHelper@{LOCAL}@@@@YAXVHelper@{LOCAL}@@@Z"
LEAF = f"?Line@Helper@{LOCAL}@@QAEXXZ"
CALL = b"\xe8" + bytes(4)
RET = b"\xc3"


def check(tmp_path, monkeypatch, case):
    # The outer call needs a template specialization which itself calls
    # a helper. Only the namespace hash differs between object and ledger.
    names = [CALLER, MID, LEAF]
    rvas = [0x1000, 0x1020, 0x1040]
    rows = [dict(name=n.replace(LOCAL, OTHER), target_rva=hex(rva),
                 target_size=str(size), source="game/Local.cpp", status="matched", notes="")
            for n, rva, size in zip(names, rvas, [6, 6, 1])]
    syms = [dict(name=n, sec=i) for i, n in enumerate(names)]
    sections = [dict(name=".text", flags=TEXT, body=CALL + RET, relocs=[(1, n, build.REL32)])
                for n in names[1:]]
    sections.append(dict(name=".text", flags=TEXT, body=RET))
    target = {0x1000: b"\xe8\x1b\0\0\0\xc3", 0x1020: b"\xe8\x1b\0\0\0\xc3", 0x1040: RET}
    if case == "cross-unit":
        rows[1]["source"] = "game/Other.cpp"
    elif case == "duplicate-row":
        rows.append(dict(rows[1], target_rva="0x1060"))
    elif case == "duplicate-definition":
        syms.append(dict(name=MID.replace(LOCAL, "?A0x11111111"), sec=1))
    elif case == "mixed-tokens":
        rows[1]["name"] = rows[1]["name"].replace(OTHER, "?A0x11111111", 1)
    elif case == "signature":
        rows[2]["name"] += "Z"
    elif case == "alias":
        rows[2]["notes"] = "gen-alias"
    elif case == "object-alias":
        rows.append(dict(rows[1], name="?Other@@YAXXZ", target_rva="0x1060",
                         notes="object-symbol=" + rows[1]["name"]))
    elif case == "unmatched":
        rows[1]["status"] = "unmatched"
    elif case == "undefined":
        syms[1]["sec"] = None
    elif case == "data":
        sections[2]["flags"] = RDATA
    elif case == "leaf-mismatch":
        sections[2]["body"] = b"\x90"
    elif case == "extra-bytes":
        sections[2]["body"] += RET
    elif case == "cycle":
        sections[1]["relocs"] = [(1, MID, build.REL32)]
    elif case == "masked-data":
        sections[1]["relocs"] = [(1, LEAF, 6)]
    elif case == "addend":
        sections[0]["body"] = b"\xe8\x01\0\0\0\xc3"
    elif case == "overlap":
        sections[0]["relocs"].append((2, LEAF, 6))
    elif case == "other-opcode":
        sections[0]["body"] = target[0x1000] = b"\x90" + CALL[1:] + RET
    elif case == "wrong-displacement":
        target[0x1000] = b"\xe8\x1c\0\0\0\xc3"

    obj = tmp_path / "local.obj"
    raw = bytearray(emit(sections, syms))
    if case == "untyped":
        table = struct.unpack_from("<I", raw, 8)[0]
        for i, symbol in enumerate(build.read_object_symbols(raw)):
            if symbol["name"] == MID:
                struct.pack_into("<H", raw, table + i * 18 + 14, 0)
    obj.write_bytes(raw)
    bindings = {r["name"]: [int(r["target_rva"], 16)] for r in rows}
    if case == "strong":
        bindings[MID] = [0x1080]
    if case == "extra-pin":
        bindings[rows[1]["name"]].append(0x1080)
    monkeypatch.setattr(build, "read_target_bytes", lambda rva, size: target[rva])
    ledger = tmp_path / "functions.csv"
    with ledger.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=rows[0].keys())
        writer.writeheader()
        writer.writerows(rows)
    monkeypatch.setattr(build, "FUNCTIONS", ledger)
    patch = build.compile_function(rows[0], bindings, obj)
    assert (MID in bindings) == (case == "strong")
    assert LEAF not in bindings and not patch["masked"]
    return patch


def test_same_object_chain(tmp_path, monkeypatch):
    patch = check(tmp_path, monkeypatch, "valid")
    assert not patch["unresolved"]
    assert patch["bytes"] == patch["target"]


@pytest.mark.parametrize("case", [
    "cross-unit", "duplicate-row", "duplicate-definition", "mixed-tokens", "signature",
    "alias", "unmatched", "undefined", "data", "leaf-mismatch", "extra-bytes", "cycle",
    "masked-data", "addend", "other-opcode", "untyped", "extra-pin", "overlap", "object-alias",
])
def test_unproven_call_stays_unresolved(tmp_path, monkeypatch, case):
    assert check(tmp_path, monkeypatch, case)["unresolved"] == [MID]


@pytest.mark.parametrize("case", ["strong", "wrong-displacement"])
def test_displacement_is_checked(tmp_path, monkeypatch, case):
    patch = check(tmp_path, monkeypatch, case)
    assert not patch["unresolved"]
    assert patch["bytes"] != patch["target"]
