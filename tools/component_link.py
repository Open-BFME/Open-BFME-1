#!/usr/bin/env python3
"""Link one component with a test driver, run it, and account for it.

The byte gates prove one function at a time; the census links everything under
/FORCE. This checks one small component end to end: the objects the census
links for its matched rows (build.row_object, compiled by build.py's own
command and proven current by link_census.object_current), plus a driver in
tools/tests/component_link/, linked by MSVC 7.1 link.exe with /NODEFAULTLIB and an
explicit msvcrt.lib + kernel32.lib. No /FORCE, no /ALTERNATENAME, no alias
object, no weak externals: an unresolved or duplicate name fails the link.
One duplicate is resolved rather than refused, for a component that asks
(`source_owned_imports`): a six-byte import stub recovered as C++ under the
import library's own name. tools/import_binding.py proves each such owner
itself and builds a private copy of the library that supplies only the import
address cell, the way the whole-game strict link does; the map and the linked
image must then show the recovered stub reading the exact DLL export.

  python3 tools/component_link.py zlib      # also: crt, lzhl, lua, string
  python3 tools/component_link.py math      # require every member of math.lib
  python3 tools/component_link.py math --smoke  # four independent members only
  python3 -m pytest -q -s tools/tests/test_math_retail.py  # individual emulated exports

It prints and checks:
  externals   every name the component references that its own objects do
              not define, where the map says it resolved, and whether retail
              imports it (link_census.excused). The driver may not define one
              unless the component lists it as a labelled test double.
  selected    the object the map took each component definition from; a COMDAT
              whose copies differ across the linked objects; any duplicate.
  retail      each section of each component object placed at its retail
              address -- code from its ledger row or a verified PE export,
              everything else DERIVED from
              the relocations retail's own code carries (a static table has no
              name in retail, but the instruction that reads it holds its
              address) -- then compared byte for byte outside relocation
              fields. Two derivations that disagree are a conflict; an import
              reached through a slot other than retail's is a conflict too.
              A CRT initializer-table entry (`.CRT$X..`, `.rtc$...`) is
              referenced by nothing: it is placed at the one run of slots
              between retail's delimiters that holds its pointers, and fails
              when retail's table has no such run, because the linker keeps
              the entry of every object it links.
  run         the driver's PASS/FAIL lines (zlib: plus Python's zlib inflating
              our streams and ours inflating Python's).

Exit status is non-zero on any unresolved, duplicate, differing COMDAT,
driver-defined dependency, stale object, byte mismatch, conflict or test
failure. Artifacts: build/component_link/<component>/.
"""
import argparse
import collections
import csv
import os
import re
import struct
import subprocess
import sys
from pathlib import Path, PureWindowsPath

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build  # noqa: E402
import coffar  # noqa: E402
import link_census  # noqa: E402

HERE = ROOT / "tools" / "tests" / "component_link"  # fixtures: the placement hook allows sources there
OUT = ROOT / "build" / "component_link"
BASE = 0x400000
DIR32, DIR32NB, REL32 = 0x0006, 0x0007, 0x0014
EXTERNAL, STATIC, WEAK_EXTERNAL = 2, 3, 105
SKIP_FLAGS = 0x00000800 | 0x00000200 | 0x02000000  # LNK_REMOVE | LNK_INFO | DISCARDABLE (.drectve, .debug$*)
UNINITIALIZED = 0x00000080
LNK_COMDAT = 0x00001000
JMP_INDIRECT = bytes([0xFF, 0x25])  # an import thunk: jmp [IAT slot]

COMPONENTS = {
    "math": {
        "sources": ["game/Libraries/Source/math/"],
        "driver": "math_harness.cpp",
        # Qualify math/math.h so <math.h> still selects the CRT.
        "include": ["game/Libraries/Source", "game/Libraries/Include/Lib"],
        "doubles": {},
        "archive": "math.lib",
        # Match link_cycle.py. Coord2D and its base have distinct retail
        # assignment addresses even though their instructions are identical.
        "no_icf": True,
        "exported_leaves": True,
        # Exercise selective extraction separately from the full archive test.
        "smoke": ["MathCoord3D.cpp", "MathMatrix4D.cpp", "icoord.cpp", "region.cpp"],
    },
    "zlib": {
        "sources": ["game/Libraries/Source/Compression/ZLib/"],
        "driver": "zlib_harness.c",
        "include": ["game/Libraries/Source/Compression/ZLib"],
        # -TP: the driver is C, but the one double below has a C++ name.
        "flags": ["-TP"],
        "doubles": {
            "?g_Rva0107301CEmptyString@@3QBDB": "the empty string z_errmsg.cpp points two slots at; retail's copy "
                                                "(0x0107301C) is owned by a game file outside the library, "
                                                "so the driver defines an empty string",
        },
    },
    "lzhl": {
        # mem_ops.cpp: retail's LZHL `new`/`delete` call the game's own operators
        # (0x881F30/0x881EB0), not MSVCR71's, so they are part of the closure.
        "sources": ["game/Libraries/Source/Compression/LZHCompress/CompLibSource/",
                    "game/Libraries/Source/Compression/LZHCompress/NoxCompress.cpp",
                    "game/Libraries/Source/WWVegas/WWLib/mem_ops.cpp"],
        "driver": "lzhl_harness.cpp",
        "include": [],
        "doubles": {
            "___gameMemAllocPtr": "retail 0x0130E9B4, set at run time by the game's memory manager; "
                                  "the driver points it at malloc",
            "___gameMemFreePtr": "retail 0x0130E9AC, likewise; the driver points it at free",
        },
    },
    "string": {
        "sources": ["game/Libraries/Source/string/"],
        "driver": "string_harness.cpp",
        "include": ["game/Libraries/Source/string"],
        "flags": ["-EHsc"],
        "doubles": {},
    },
    "crt": {
        # The statically linked part of the VS2003 CRT: the GUI entry point, the
        # initializer tables, the exit table, the security cookie, the vector
        # constructor and destructor iterators, type_info and the run-time
        # checks. Everything it needs beyond Windows and MSVCR71 is in its own
        # directory, except _RTC_CheckEsp: it is assembly in the original (its
        # input is the caller's zero flag), and MASM sources live in masm_dumps.
        "sources": ["game/Libraries/Source/CRT/",
                    "game/masm_dumps/RTC_CheckEsp.asm"],
        "driver": "crt_harness.cpp",
        "include": [],
        "flags": ["-EHsc", "-GS", "-GR"],
        # The program starts at the component's own entry point, not msvcrt.lib's.
        "entry": "WinMainCRTStartup",
        # terminate and _except_handler3 are recovered import stubs.
        "source_owned_imports": True,
        "doubles": {
            "_WinMain@16": "the program's own WinMain, which the entry point calls; retail's is the "
                           "game's (0x000600F0), so the driver's is the test itself",
            "??3@YAXPAX@Z": "the global operator delete, which a program may replace; the CRT only names it "
                            "(type_info's deleting destructor). Retail's program replaces it (0x00881EB0), "
                            "so the driver, as the program, supplies one",
        },
    },
    "lua": {
        "sources": ["game/Libraries/Source/Lua/"],
        "driver": "lua_harness.cpp",
        "include": ["game/Libraries/Source/Lua"],
        # name -> why the driver defines it (reported as a TEST DOUBLE, never as resolved)
        "doubles": {
            "_Rva002E5090ScriptLogMessage": "print()'s game logger (0x002E5090, LuaScriptEngine.cpp); "
                                            "game code, so the driver records the text instead",
            "_io_debug": "the game's debug() callback (0x002E55A0, LuaScriptEngine.cpp), named by liolib.c's "
                         "function table; the driver's is empty and no check calls it",
        },
    },
}


def rows_for(sources):
    """Matched ledger rows whose source starts with one of `sources`, streamed."""
    out = []
    with (ROOT / "targets/game/reverse/functions.csv").open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            if row.get("status") == "matched" and (row.get("target_rva") or "").startswith("0x") \
                    and any(row["source"].startswith(s) for s in sources):
                out.append(row)
    return out


def data_only_sources(sources, rows):
    """Sources under `sources` that own matched data rows but no function row.

    A table recovered in a file of its own (zlib's z_errmsg.cpp) has no row in
    functions.csv, so rows_for never sees it and its object would be left out."""
    have = {row["source"] for row in rows}
    out = []
    with (ROOT / "targets/game/reverse/data_rows.csv").open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            source = row.get("source") or ""
            if row.get("status") == "matched" and source not in have and source not in out \
                    and any(source.startswith(s) for s in sources):
                out.append(source)
    return [{"source": source} for source in out]


def rel(path):
    return Path(path).resolve().relative_to(ROOT.resolve()).as_posix()


def ensure_objects(rows):
    """[object] for the rows, compiled by build.py's command when missing or stale."""
    objs, stale = [], []
    for row in rows:
        obj = build.row_object(row)
        if obj in objs:
            continue
        objs.append(obj)
        source = ROOT / row["source"]
        if not obj.exists() or not link_census.object_current(source, obj):
            build.compile_source(source, obj)
            if not link_census.object_current(source, obj):
                stale.append(obj.name)
    return objs, stale


# ---------------------------------------------------------------- COFF reading

def coff(obj):
    data = obj.read_bytes()
    count, _, table, nsyms, optional = struct.unpack_from("<HIIIH", data, 2)
    sections = []
    for index in range(count):
        at = 20 + optional + index * 40
        name = data[at:at + 8].rstrip(b"\0").decode("latin-1")
        if name[:1] == "/" and name[1:].isdigit():
            # A name longer than eight bytes (.CRT$XCAA) is "/<offset>" into the string table.
            start = table + 18 * nsyms + int(name[1:])
            name = data[start:data.index(b"\0", start)].decode("latin-1")
        size, pointer, relocs = struct.unpack_from("<III", data, at + 16)
        nrelocs = struct.unpack_from("<H", data, at + 32)[0]
        flags = struct.unpack_from("<I", data, at + 36)[0]
        body = data[pointer:pointer + size] if pointer and not flags & UNINITIALIZED else None
        fixups = [struct.unpack_from("<IIH", data, r) for r in range(relocs, relocs + 10 * nrelocs, 10)]
        sections.append({"number": index + 1, "name": name, "size": size, "flags": flags,
                         "body": body, "relocs": fixups})
    symbols = {s["index"]: s for s in link_census._coff_symbols(data)}
    return sections, symbols


def section_members(symbols, number):
    """Named symbols in a section, by offset (external and static)."""
    named = [s for s in symbols.values() if s["section"] == number and s["storage"] in (EXTERNAL, STATIC)
             and not s["name"].startswith((".", "$"))]
    return [s["name"] for s in sorted(named, key=lambda s: (s["value"], s["storage"] != EXTERNAL))]


def section_label(sections, symbols, number):
    members = section_members(symbols, number)
    return members[0] if members else sections[number - 1]["name"]


# ------------------------------------------------------- retail placement check

class Placement:
    """Place every section of the component's objects at its retail address.

    Anchors: a symbol whose ledger row gives an RVA (functions), or a
    dir32_addresses.csv data name. Propagation: a relocation in a placed
    section, read against retail's bytes there, gives the retail address of
    its target, so the target's section is placed too (fixed point).
    """

    def __init__(self, objs, rows):
        self.image, self.pe = build.exe_image()
        self.objs = {obj.name: coff(obj) for obj in objs}
        self.base = {}          # (obj, section) -> retail rva
        self.why = {}           # (obj, section) -> evidence text
        self.conflicts = []
        self.imports = []       # (obj, name, retail slot rva used, expected slots)
        self.defined = {}       # external name -> (obj, section, value)
        for name, (sections, symbols) in self.objs.items():
            for s in symbols.values():
                if s["storage"] == EXTERNAL and s["section"] > 0:
                    self.defined.setdefault(s["name"], (name, s["section"], s["value"]))
        # A row anchors a symbol of ITS object only: two TUs' statics share
        # names (_read_number in liolib.c and llex.c). A gen-alias row claims a
        # second address for another row's body; it names no symbol here.
        self.anchor_obj = collections.defaultdict(lambda: collections.defaultdict(set))
        self.aliases = []
        for row in rows:
            if "gen-alias" in (row.get("notes") or ""):
                self.aliases.append(row)
                continue
            for key in {row["name"], build.ledger_object_symbol(row)}:
                self.anchor_obj[build.row_object(row).name][key].add(int(row["target_rva"], 16))
        self.anchor_ext = collections.defaultdict(set)  # an external COMDAT: every object's copy is one symbol
        for names in self.anchor_obj.values():
            for key, rvas in names.items():
                self.anchor_ext[key] |= rvas
        self.anchors = collections.defaultdict(set)  # external names: dir32 data, other sources' rows
        with (ROOT / "targets/game/reverse/dir32_addresses.csv").open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                self.anchors[row["name"]].add(int(row["va"], 16) - BASE)
        self.slots = collections.defaultdict(set)
        for name, slot in link_census.retail_import_slots():
            self.slots[name].add(slot)
        self.outside = collections.defaultdict(set)  # external name -> retail addresses its references reach
        wanted = {s["name"] for _, symbols in self.objs.values() for s in symbols.values()
                  if s["storage"] == EXTERNAL}
        self.ledger_rows = collections.defaultdict(list)
        with (ROOT / "targets/game/reverse/functions.csv").open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                if row["name"] in wanted and (row.get("target_rva") or "").startswith("0x"):
                    if row["name"] in self.defined:
                        # A header-emitted COMDAT can have a native owner in
                        # another TU. Its matched name proves the body address,
                        # including when both it and its ILT entry are E9 jumps.
                        if row.get("status") != "matched" or "gen-alias" in (row.get("notes") or ""):
                            continue
                        self.anchor_ext[row["name"]].add(int(row["target_rva"], 16))
                    else:
                        self.anchors[row["name"]].add(int(row["target_rva"], 16))
                    self.ledger_rows[row["name"]].append(row)

    def place_exported_leaves(self, target):
        """Check otherwise unplaced code against named exports of the verified PE.

        A matched row in another TU can use a different class key. The export
        proves the exact public spelling, the row proves the extent. Do not
        infer aliases, follow arbitrary jumps or mask any bytes here.
        """
        if target.image_bytes != self.image:
            raise ValueError("component placement and export evidence use different images")
        entries = collections.defaultdict(list)
        for export in target.exports:
            if export.name in self.defined and export.forwarder is None:
                entries[export.name].append(target.follow_ilt(export.rva))
        sizes = {rvas[0]: [] for rvas in entries.values() if len(rvas) == 1}
        with target.ledger_path.open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                if row["status"] != "matched" or "gen-alias" in row["notes"]:
                    continue
                rva = int(row["target_rva"] or "0", 16)
                if rva in sizes:
                    sizes[rva].append(int(row["target_size"]))
        for name, rvas in entries.items():
            if len(rvas) != 1:
                continue
            rva = rvas[0]
            obj, number, offset = self.defined[name]
            key = obj, number
            section = self.objs[obj][0][number - 1]
            if (offset or not section["name"].startswith(".text") or section["relocs"]
                    or not section["body"] or sizes[rva] != [section["size"]]
                    or self.read(rva, section["size"]) != section["body"]):
                continue
            if self.place(key, rva, f"PE export {name}"):
                print(f"  retail export {name} at 0x{rva:08X} ({section['size']} exact bytes)")

    def placed_address(self, obj, symbol):
        """Retail address of a symbol of `obj` whose definition is already placed, else None."""
        if symbol["section"] > 0:
            key, offset = (obj, symbol["section"]), symbol["value"]
        elif symbol["storage"] == EXTERNAL and symbol["name"] in self.defined:
            owner, number, offset = self.defined[symbol["name"]]
            key = (owner, number)
        else:
            known = self.anchors.get(symbol["name"]) or () if symbol["storage"] == EXTERNAL else ()
            return next(iter(known)) if len(known) == 1 else None
        return self.base[key] + offset if key in self.base else None

    def initializer_tables(self):
        """{table: (rva of its first slot, retail's slots up to the end delimiter)}.

        A delimiter the component defines is where retail's own references put
        it. One it does not define is read from its matched data row."""
        import startup_tables
        names = {name for _, begin, end in startup_tables.TABLES.values() for name in (begin, end)}
        rows = collections.defaultdict(set)
        with (ROOT / "targets/game/reverse/data_rows.csv").open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                if row["name"] in names and row["status"] == "matched":
                    rows[row["name"]].add(int(row["address"], 16) - (BASE if row["address_kind"] == "va" else 0))
        tables = {}
        for table, (_, begin, end) in startup_tables.TABLES.items():
            edges = []
            for name in (begin, end):
                if name in self.defined:
                    edges.append(self.placed_address(None, {"section": 0, "storage": EXTERNAL, "name": name}))
                else:
                    edges.append(next(iter(rows[name])) if len(rows[name]) == 1 else None)
            if None in edges or edges[0] + 4 > edges[1]:
                continue
            slots = self.read(edges[0] + 4, edges[1] - edges[0] - 4)
            if slots:
                tables[table] = edges[0] + 4, slots
        return tables

    def place_initializer_entries(self):
        """Place CRT initializer-table entries at the retail slots that hold them.

        Startup walks the pointers between two delimiters. Nothing refers to an
        entry, so no relocation in retail gives its address and run() cannot
        place it. The evidence is retail's table: every pointer's target
        already placed, and exactly one run of slots between the delimiters
        holding those addresses in that order, claimed by no other section. A
        slot must hold the address itself. An entry retail reaches through a
        jump, holds more than once or does not hold stays unplaced, and
        compare() then reports it as linked without evidence.
        """
        import startup_tables
        tables = self.initializer_tables()
        found = {}
        for obj, (sections, symbols) in self.objs.items():
            for section in sections:
                key = (obj, section["number"])
                table = startup_tables.table_of(section["name"])
                if table not in tables or key in self.base or section["flags"] & SKIP_FLAGS or not section["body"]:
                    continue
                pointers = {}
                for where, index, kind in section["relocs"]:
                    target = symbols.get(index)
                    address = self.placed_address(obj, target) if target and kind == DIR32 else None
                    if address is None or where % 4 or where in pointers or where + 4 > section["size"]:
                        pointers = None
                        break
                    addend = struct.unpack_from("<i", section["body"], where)[0]
                    pointers[where] = struct.pack("<I", (BASE + address + addend) & 0xFFFFFFFF)
                if not pointers or sorted(pointers) != list(range(0, section["size"], 4)):
                    continue  # not a plain run of pointers to placed targets
                start, slots = tables[table]
                want = b"".join(pointers[where] for where in sorted(pointers))
                hits = [at for at in range(0, len(slots) - len(want) + 1, 4) if slots[at:at + len(want)] == want]
                if len(hits) == 1:
                    found[key] = start + hits[0], len(want), table
        claims = collections.Counter(rva + at for rva, size, _ in found.values() for at in range(0, size, 4))
        for key, (rva, size, table) in found.items():
            if all(claims[rva + at] == 1 for at in range(0, size, 4)):
                sections, symbols = self.objs[key[0]]
                if self.place(key, rva, f"retail's {table} initializer table"):
                    print(f"  retail initializer table {table}: {section_label(sections, symbols, key[1])} "
                          f"at 0x{rva:08X} ({size // 4} slot(s), the only run holding its pointers)")

    def read(self, rva, size):
        try:
            offset = build.rva_to_file_offset(self.pe, rva)
        except ValueError:
            return None
        chunk = self.image[offset:offset + size]
        return chunk if len(chunk) == size else None

    def place(self, key, rva, evidence):
        if key in self.base:
            if self.base[key] != rva:
                self.conflicts.append(f"{key[0]} section {key[1]}: 0x{self.base[key]:08X} ({self.why[key]}) "
                                      f"vs 0x{rva:08X} ({evidence})")
            return False
        self.base[key] = rva
        self.why[key] = evidence
        return True

    def run(self):
        queue = []
        for name, (sections, symbols) in self.objs.items():
            for s in symbols.values():
                if s["section"] <= 0 or s["storage"] not in (EXTERNAL, STATIC):
                    continue
                known = self.anchor_obj[name].get(s["name"])
                if not known and s["storage"] == EXTERNAL:
                    known = self.anchor_ext.get(s["name"]) or self.anchors.get(s["name"])
                if known:
                    for rva in sorted(known):
                        key = (name, s["section"])
                        if self.place(key, rva - s["value"], f"ledger {s['name']}"):
                            queue.append(key)
        while queue:
            obj, number = queue.pop()
            sections, symbols = self.objs[obj]
            section = sections[number - 1]
            if section["body"] is None:
                continue
            start = self.base[(obj, number)]
            retail = self.read(start, section["size"])
            if retail is None or self.masked_diff(section, retail):
                continue  # a section that is not retail's says nothing about where its targets are
            for where, index, kind in section["relocs"]:
                target = symbols.get(index)
                if target is None or kind not in (DIR32, DIR32NB, REL32) or where + 4 > section["size"]:
                    continue
                addend = struct.unpack_from("<i", section["body"], where)[0]
                value = struct.unpack_from("<i", retail, where)[0]
                if kind == DIR32:
                    address = (value - addend - BASE) & 0xFFFFFFFF
                elif kind == DIR32NB:
                    address = (value - addend) & 0xFFFFFFFF
                else:
                    address = (start + where + 4 + value - addend) & 0xFFFFFFFF
                evidence = f"{section_label(sections, symbols, number)}+0x{where:X} in retail"
                if target["section"] > 0:
                    key, offset = (obj, target["section"]), target["value"]
                elif target["storage"] == EXTERNAL and target["name"] in self.defined:
                    owner, sec, offset = self.defined[target["name"]]
                    key = (owner, sec)
                else:
                    key = None
                if key is not None:
                    address = self.through_stub(key, address, target, offset)
                elif target["name"].startswith("__imp_"):
                    bare = target["name"][len("__imp_"):]
                    # the C name first: __imp__exit is exit's slot, not _exit's
                    expected = self.slots.get(link_census._undecorate(bare)) or self.slots.get(bare) or set()
                    self.imports.append((obj, target["name"], address, expected))
                    continue
                else:
                    self.outside[target["name"]].add(address)
                    known = self.anchors.get(target["name"])
                    if known and address not in known and self.ilt_destination(address) in known:
                        # Retail reaches a body in another TU through its ILT
                        # entry. The name's own ledger row proves the body, and
                        # the entry jumps exactly there.
                        continue
                    if known and address not in known:
                        self.conflicts.append(f"{evidence}: {target['name']} at 0x{address:08X}, "
                                              f"ledger says {sorted(hex(a) for a in known)}")
                    continue
                if self.place(key, address - offset, evidence):
                    queue.append(key)

    def ilt_destination(self, address):
        """Where the five-byte E9 jump at `address` goes, or None if it is not one."""
        head = self.read(address, 5)
        if not head or len(head) < 5 or head[0] != 0xE9:
            return None
        return (address + 5 + struct.unpack_from("<i", head, 1)[0]) & 0xFFFFFFFF

    def through_stub(self, key, address, target=None, offset=0):
        """Follow an ILT entry, without mistaking a real jump body for it.

        A jump-bodied target needs an independent, unique named ledger anchor;
        identical E9 opcodes alone cannot distinguish its body from an ILT.
        """
        section = self.objs[key[0]][0][key[1] - 1]
        head = self.read(address, 5)
        starts_jmp = bool(section["body"]) and 0 <= offset < len(section["body"]) and section["body"][offset] == 0xE9
        if section["name"].startswith(".text") and head and head[0] == 0xE9:
            destination = (address + 5 + struct.unpack_from("<i", head, 1)[0]) & 0xFFFFFFFF
            if not starts_jmp:
                return destination
            if target is not None:
                known = set(self.anchor_obj[key[0]].get(target["name"], set()))
                if target["storage"] == EXTERNAL:
                    known |= self.anchor_ext.get(target["name"], set())
                if len(known) == 1 and address not in known and destination in known:
                    # The anchor names the target symbol entry, not its section
                    # base; run() subtracts the symbol's offset when placing it.
                    return destination
        return address

    @staticmethod
    def masked_diff(section, retail):
        """Offsets where the section differs from retail outside relocation fields."""
        ours, theirs = bytearray(section["body"]), bytearray(retail)
        for where, _, kind in section["relocs"]:
            width = 2 if kind == 0x000A else 4
            ours[where:where + width] = theirs[where:where + width]
        return [i for i in range(len(ours)) if ours[i] != theirs[i]]

    def find_content(self, body):
        """Retail RVAs outside .text holding exactly these bytes."""
        found = []
        for sec in self.pe:
            if sec["name"] in (".rdata", ".data"):
                data = self.image[sec["raw_pointer"]:sec["raw_pointer"] + sec["size"]]
                at = data.find(body)
                while at >= 0 and len(found) < 3:
                    found.append(sec["rva"] + at)
                    at = data.find(body, at + 1)
        return found

    def compare(self):
        """[(obj, label, section name, size, rva or None, verdict)] for every section."""
        results = []
        for obj, (sections, symbols) in self.objs.items():
            for section in sections:
                if section["flags"] & SKIP_FLAGS or section["size"] == 0:
                    continue
                key = (obj, section["number"])
                label = section_label(sections, symbols, section["number"])
                rva = self.base.get(key)
                if rva is None:
                    verdict = "unplaced"
                    if table_entry(section):
                        verdict = "unplaced table entry"
                    if section["body"] is not None and not section["relocs"] and section["size"] >= 8                             and not section["name"].startswith(".text"):
                        hits = self.find_content(section["body"])
                        if len(hits) == 1:
                            rva, verdict = hits[0], "content only (no reference places it)"
                elif section["body"] is None:
                    verdict = "bss (placed, no bytes)"
                else:
                    retail = self.read(rva, section["size"])
                    if retail is None:
                        verdict = "outside retail's raw data"
                    else:
                        diff = self.masked_diff(section, retail)
                        verdict = "match" if not diff else f"MISMATCH ({len(diff)} bytes, first +0x{diff[0]:X})"
                results.append((obj, label, section["name"], section["size"], rva, verdict,
                                section_members(symbols, section["number"])))
        return results


# ------------------------------------------------------------------ link + run

def table_entry(section):
    """An initializer-table section the linker keeps for every object it links.

    The map lists no static data and nothing refers to an entry, so neither
    says whether one is in the image. Its section does: only a COMDAT is ever
    dropped.
    """
    import startup_tables
    return bool(startup_tables.table_of(section["name"])) and not section["flags"] & LNK_COMDAT


def linked_members(verdict, members, label, in_image):
    """Names that show an unplaced section is in the linked image; none if it was dropped."""
    if verdict == "unplaced table entry":
        return members or [label]
    return [m for m in members if m in in_image]


def toolchain():
    root = build.vc71_root()
    return root, build.compiler_environment(root)


def make_archive(objs, archive):
    """Require the archive to contain exactly the current COFF objects."""
    root, env = toolchain()
    command = [str(root / "Vc7" / "bin" / "lib.exe"), "/NOLOGO", f"/OUT:{rel(archive)}",
               *[rel(obj) for obj in objs]]
    if sys.platform != "win32":
        command.insert(0, "wine")
    result = subprocess.run(command, capture_output=True, text=True, errors="replace", env=env, cwd=ROOT)
    log = result.stdout + result.stderr
    archive.with_suffix(".log").write_text(log, encoding="utf-8")
    if result.returncode or re.search(r"(error|warning) LNK", log):
        raise SystemExit(f"archive creation failed: {log}")
    expected = collections.Counter((obj.name, obj.read_bytes()) for obj in objs)
    actual = collections.Counter((PureWindowsPath(name).name, body)
                                 for name, body in coffar.read_archive(archive))
    if not expected or actual != expected:
        raise SystemExit(f"{archive.name}: archive differs from input objects")
    print(f"{archive.name}: {len(objs)} members verified byte for byte")


def archive_owners(publics, archive, objs):
    """A clean link can silently omit an archive member the driver never used."""
    prefix = archive.stem + ":"
    expected = {prefix + obj.name for obj in objs}
    actual = {owner for owners in publics.values() for owner in owners if owner.startswith(prefix)}
    return ([f"missing archive member {name}" for name in sorted(expected - actual)] +
            [f"unexpected archive member {name}" for name in sorted(actual - expected)])


def compile_driver(component, spec, out, *, smoke=False, no_inline=False):
    root, env = toolchain()
    source = HERE / spec["driver"]
    obj = out / (source.stem + ".obj")
    command = [str(root / "Vc7" / "bin" / "cl.exe"), "-nologo", "-c", "-O2", "-MD", "-W3", *spec.get("flags", []),
               *(["-Ob0"] if no_inline else []),
               *([f"-D{component.upper()}_SMOKE"] if smoke else []),
               *[f"-I{inc}" for inc in spec["include"]], f"-Fo{rel(obj)}", rel(source)]
    if sys.platform != "win32":
        command.insert(0, "wine")
    result = subprocess.run(command, capture_output=True, text=True, errors="replace", env=env, cwd=ROOT)
    if result.returncode:
        raise SystemExit(f"driver compile failed:\n{result.stdout}{result.stderr}")
    return obj


def default_libraries():
    root, _ = toolchain()
    return [root / "Vc7" / "lib" / "msvcrt.lib", root / "Vc7" / "lib" / "kernel32.lib"]


def link(objs, driver, out, *, no_icf=False, keep_unreferenced=False, entry=None, libs=None):
    root, env = toolchain()
    libs = default_libraries() if libs is None else list(libs)
    # link.exe treats an absolute POSIX path beginning with / as an option.
    # Libraries may live outside ROOT, so keep native paths on Windows and
    # ask the established Wine mapping for Windows paths on other hosts.
    lib_args = [str(lib) if sys.platform == "win32" else build.wine_path(lib) for lib in libs]
    exe, mapfile = out / "component.exe", out / "component.map"
    command = [str(root / "Vc7" / "bin" / "link.exe"), "/NOLOGO", "/NODEFAULTLIB", "/INCREMENTAL:NO",
               "/MACHINE:X86", "/SUBSYSTEM:CONSOLE", "/VERBOSE", f"/MAP:{rel(mapfile)}", f"/OUT:{rel(exe)}",
               *(["/OPT:NOICF"] if no_icf else []), *(["/OPT:NOREF"] if keep_unreferenced else []),
               *([f"/ENTRY:{entry}"] if entry else []),
               rel(driver), *[rel(o) for o in objs], *lib_args]
    assert not any(a.upper().startswith(("/FORCE", "/ALTERNATENAME")) for a in command)
    if sys.platform != "win32":
        command.insert(0, "wine")
    result = subprocess.run(command, capture_output=True, text=True, errors="replace", env=env, cwd=ROOT)
    log = result.stdout + result.stderr
    (out / "link.log").write_text(log, encoding="utf-8")
    return result.returncode, log, exe, mapfile


def map_publics(mapfile, statics=False):
    """{symbol: [lib:object, ...]} from the map's publics, or with `statics`
    its static symbols too (a TU's static shares a name with another TU's
    external: lbaselib.c's luaB_print)."""
    found = collections.defaultdict(list)
    for line in mapfile.read_text(errors="replace").splitlines():
        if line.strip() == "Static symbols" and not statics:
            break
        parts = line.split()
        if len(parts) >= 4 and re.fullmatch(r"[0-9a-f]{4}:[0-9a-f]{8}", parts[0]) \
                and re.fullmatch(r"[0-9a-f]{8}", parts[2]):
            found[parts[1]].append(parts[-1])
    return found


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("component", choices=sorted(COMPONENTS))
    parser.add_argument("--smoke", action="store_true", help="test only the listed independent archive members")
    args = parser.parse_args(argv)
    spec = COMPONENTS[args.component]
    if args.smoke and "smoke" not in spec:
        parser.error(f"{args.component} has no archive smoke test")
    scope = args.component + (" smoke" if args.smoke else "")
    out = OUT / args.component
    if args.smoke:
        out /= "smoke"
    out.mkdir(parents=True, exist_ok=True)
    failures = []

    rows = rows_for(spec["sources"])
    objs, stale = ensure_objects(rows + data_only_sources(spec["sources"], rows))
    print(f"component {args.component}: {len(rows)} matched rows in {len(objs)} objects")
    for name in stale:
        failures.append(f"stale object {name}")

    archive = None
    if "archive" in spec:
        directory = ROOT / spec["sources"][0]
        sources = {rel(p) for p in directory.rglob("*") if p.suffix.lower() in (".c", ".cpp")}
        if stale or not sources or sources != {r["source"] for r in rows}:
            raise SystemExit(f"{args.component}: missing ledger sources or stale objects")
        archive = out / spec["archive"]
        make_archive(objs, archive)
        if args.smoke:
            selected = {rel(directory / name) for name in spec["smoke"]}
            if not selected or not selected <= sources:
                raise SystemExit("invalid archive smoke test selection")
            rows = [r for r in rows if r["source"] in selected]
            objs = list(dict.fromkeys(build.row_object(r) for r in rows))
            print(f"component {scope}: {len(objs)} of {len(sources)} members, excluding {sorted(sources - selected)}")

    # What the component needs from outside itself, from the objects.
    facts = {obj.name: link_census.object_facts(obj, truth=_NoTruth()) for obj in objs}
    defines = set()
    for copies, strong, _, _ in facts.values():
        defines |= set(strong) | {name for name, *_ in copies}
    needs = collections.defaultdict(set)
    for obj, (_, _, undefined, _) in facts.items():
        for name in undefined:
            if name not in defines:
                needs[name].add(obj)

    entry = spec.get("entry")
    if entry and "_" + entry not in defines:
        failures.append(f"entry point {entry} is not defined by the component")
    libs = owned = None
    if spec.get("source_owned_imports"):
        import import_binding
        refusals = (OSError, ValueError, KeyError, IndexError, struct.error, import_binding.Refused)
        try:
            libs, owned = import_binding.scoped_import_libraries(default_libraries(), objs,
                                                                 out / "source_owned_imports")
        except refusals as why:
            print(f"FAIL source-owned import preparation refused: {why}")
            return 1

    driver = compile_driver(args.component, spec, out, smoke=args.smoke)
    code, log, exe, mapfile = link([archive] if archive else objs, driver, out,
                                  no_icf=spec.get("no_icf", False), entry=entry, libs=libs)
    for line in log.splitlines():
        if re.search(r"error LNK|warning LNK", line):
            failures.append(f"link: {line.strip()}")
    if code or not exe.exists():
        failures.append(f"link.exe exited {code}")
        for line in failures:
            print("FAIL", line)
        return 1
    publics, in_image = map_publics(mapfile), map_publics(mapfile, statics=True)
    driver_facts = link_census.object_facts(driver, truth=_NoTruth())
    _, driver_defines, _, _ = driver_facts
    if archive:
        failures.extend(archive_owners(publics, archive, objs))
        for obj, (_, _, _, weak) in {**facts, driver.name: driver_facts}.items():
            failures.extend(f"{obj}: weak external {name}" for name, _ in weak)
        if failures:
            for line in failures:
                print("FAIL", line)
            return 1
        print(f"map confirmed all {len(objs)} requested members came from {archive.name}")
    if owned and owned["owners"]:
        try:
            proof = import_binding.source_owned_selected_proof(owned, mapfile, exe)
        except refusals as why:
            failures.append(f"source-owned import proof refused: {why}")
        else:
            print(f"source-owned imports ({len(proof['bindings'])}): the recovered stub is selected and reads "
                  f"the exact DLL export: {', '.join(sorted(owned['owners']))}")

    placement = Placement(objs, rows)
    placement.run()
    if spec.get("exported_leaves"):
        from targets import load_target
        placement.place_exported_leaves(load_target("game"))
    placement.place_initializer_entries()
    runtime = link_census.library_symbols(build.vc71_root() / "Vc7" / "lib" / "msvcrt.lib")
    stubs, imported = link_census.import_stubs(), link_census.retail_imports()
    print(f"\nexternals ({len(needs)}): name -> where the link resolved it; retail imports it?")
    for name in sorted(needs):
        where = publics.get(name) or publics.get(name.replace("__imp_", "", 1)) or ["not in image (unreferenced)"]
        from_driver = name in driver_defines
        ok = link_census.excused(name, runtime, imported, stubs)
        note = "yes" if ok else "NO"
        if from_driver:
            if name in spec["doubles"]:
                note = f"TEST DOUBLE in driver: {spec['doubles'][name]}"
            else:
                failures.append(f"{name} is defined by the driver, not the component or the CRT")
                note = "DRIVER-DEFINED"
        elif not ok:
            failures.append(f"{name}: retail does not import it")
        reached = placement.outside.get(name)
        if reached:
            shown = []
            for address in sorted(reached):
                head = placement.read(address, 5) or b""
                stub = head[:1] == b"\xe9"
                body = (address + 5 + struct.unpack_from("<i", head, 1)[0]) & 0xFFFFFFFF if stub else None
                shown.append(f"0x{address:08X}" + (f" (jmp 0x{body:08X})" if stub else ""))
            note += f"; retail calls {', '.join(shown)}"
        print(f"  {name:<40} {','.join(sorted(set(where))):<34} {note}   (from {', '.join(sorted(needs[name]))})")
    print("  import-library resolutions whose retail call target is a body, not an import thunk:")
    divergent = 0
    for name in sorted(needs):
        where = publics.get(name) or []
        reached = placement.outside.get(name)
        if name.startswith("__imp_") or not reached or not any(".dll" in w.lower() for w in where):
            continue
        bodies = [a for a in sorted(reached) if (placement.read(a, 2) or b"") != JMP_INDIRECT]
        if bodies:
            divergent += 1
            rows_at = placement.ledger_rows.get(name, [])
            owner = ", ".join(f"{r['source']}" for r in rows_at) or "no ledger row"
            line = (f"{name}: linked from {','.join(where)}, retail calls a body at "
                    f"{', '.join(f'0x{a:08X}' for a in bodies)} ({owner})")
            print("    DIVERGENT", line)
            failures.append(line)
    if not divergent:
        print("    none")

    print("\nselected definitions:")
    elsewhere, shared = [], collections.defaultdict(set)
    for obj, (copies, strong, _, _) in facts.items():
        for name in strong:
            where = publics.get(name)
            expected = f"{archive.stem}:{obj}" if archive else obj
            owners = where if archive else [Path(w).name for w in where or ()]
            if where and expected not in owners:
                elsewhere.append(f"{name}: defined in {obj}, map took {where}")
        for name, *_ in copies:
            shared[name].add(obj)
    driver_comdats = {name for name, *_ in link_census.comdat_bodies(driver)}
    strong_total = sum(len(s) for _, s, _, _ in facts.values())
    print(f"  {strong_total} exclusive definitions; {strong_total - len(elsewhere)} taken from their own object")
    for line in elsewhere:
        print("  ELSEWHERE", line)
        failures.append(line)
    multi = {n: o for n, o in shared.items() if len(o) > 1 or n in driver_comdats}
    print(f"  {len(shared)} COMDAT symbols; {len(multi)} with more than one copy in the link "
          f"(the map names the copy kept):")
    for name in sorted(multi):
        copies = sorted(multi[name]) + (["<driver>"] if name in driver_comdats else [])
        print(f"    {name[:60]:<60} kept {','.join(publics.get(name, ['?']))}  of {len(copies)}")
    conflicts = link_census.comdat_conflicts(objs + [driver])
    print(f"  COMDATs with differing copies across the linked objects: {len(conflicts)}")
    for name, copies in sorted(conflicts.items()):
        print(f"    {name}: {copies}")
        failures.append(f"differing COMDAT {name}")
    strong_by = collections.Counter(n for _, s, _, _ in facts.values() for n in s)
    dupes = [n for n, c in strong_by.items() if c > 1]
    print(f"  duplicate strong definitions: {len(dupes)}")
    failures += [f"duplicate {n}" for n in dupes]

    results = placement.compare()
    counts = collections.Counter(r[5].split(" ")[0] for r in results)
    print(f"\nretail placement: {len(results)} sections; {dict(counts)}")
    code = [r for r in results if r[2].startswith(".text")]
    print(f"  code: {len(code)} sections, {sum(r[5] == 'match' for r in code)} match retail "
          "(ledger, export or retail reference) with every relocation landing where retail's does")
    print(f"  data ({len(results) - len(code)} sections):")
    for obj, label, sname, size, rva, verdict, members in results:
        if verdict.startswith("unplaced"):
            # No retail evidence places it. Harmless only if the link dropped it
            # (an inline COMDAT retail never emitted out of line, a scaffold).
            # An initializer-table entry is never dropped.
            kept = linked_members(verdict, members, label, in_image)
            verdict = "unplaced, IN THE IMAGE" if kept else "unplaced, not in the image"
            if kept:
                failures.append(f"{obj} {label}: linked into the image but no retail evidence places it")
        if not sname.startswith(".text") or not verdict.startswith("match"):
            where = f"0x{rva:08X}" if rva is not None else "-"
            print(f"    {Path(obj).stem.split('_')[-1]:<22} {sname:<8} {size:>6} {where:>11} {verdict:<26} "
                  f"{', '.join(members)[:160] or label}")
        if verdict.startswith("MISMATCH") or verdict.startswith("outside"):
            failures.append(f"{obj} {label}: {verdict}")
    for obj, name, address, expected in placement.imports:
        if address not in expected:
            failures.append(f"{obj}: {name} read through 0x{address:08X}, retail's slots {sorted(map(hex, expected))}")
    print(f"  imports read through retail's own IAT slot: "
          f"{sum(a in e for *_, a, e in placement.imports)} of {len(placement.imports)} references")
    placed_at = {rva: set(section_members(placement.objs[o][1], n)) for (o, n), rva in placement.base.items()}
    orphans = [r for r in placement.aliases
               if build.ledger_object_symbol(r) not in placed_at.get(int(r["target_rva"], 16), ())]
    if orphans:  # reported, not failed: the ledger's claim, not the link's
        print(f"  gen-alias rows giving a component body a second retail address "
              f"(a real link emits one copy; those addresses get none): "
              + ", ".join(f"{r['target_rva']}={build.ledger_object_symbol(r)}" for r in orphans))
    for line in placement.conflicts:
        print("  CONFLICT", line)
        failures.append(f"placement conflict: {line}")

    print("\nrun:")
    failures += run(args.component, exe, out)
    print()
    for line in failures:
        print("FAIL", line)
    print(f"component {scope}: {'FAIL' if failures else 'PASS'} ({len(failures)} failure(s))")
    return 1 if failures else 0


class _NoTruth:
    """object_facts wants a retail judge for COMDAT copies; Placement does that here."""
    def verdict(self, *args):
        return None


def run(component, exe, out):
    import zlib
    failures = []
    env = dict(os.environ)
    root = build.vc71_root()
    env["PATH"] = os.pathsep.join([str(root.parents[1]), env.get("PATH", "")])  # msvcr71.dll
    if component == "zlib":
        raw = bytes((i * 31 + (i >> 7)) & 0xFF for i in range(200000)) + b"gondor calls for aid " * 3000
        (out / "py.raw").write_bytes(raw)
        (out / "py.z").write_bytes(zlib.compress(raw, 9))
    command = [str(exe), str(out)]
    if sys.platform != "win32":
        command.insert(0, "wine")
    result = subprocess.run(command, capture_output=True, text=True, errors="replace", env=env, timeout=300)
    print(result.stdout.rstrip())
    if result.returncode:
        failures.append(f"driver exited {result.returncode} {result.stderr.strip()}")
    # Wine can report 0 for a driver that died of an unhandled exception.
    if "PASS: 0 failure(s)" not in result.stdout.splitlines():
        failures.append("driver did not reach its closing line `PASS: 0 failure(s)`")
    if component == "zlib":
        for name in ("text", "random"):
            try:
                ok = zlib.decompress((out / f"{name}.z").read_bytes()) == (out / f"{name}.raw").read_bytes()
            except (OSError, zlib.error) as error:
                ok = False
                print(f"  {name}.z: {error}")
            print(f"{'PASS' if ok else 'FAIL'} Python's zlib inflates our {name}.z to the original")
            if not ok:
                failures.append(f"Python cross-check {name}.z")
    return failures


if __name__ == "__main__":
    sys.exit(main())
