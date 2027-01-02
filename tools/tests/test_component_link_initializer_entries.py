"""A CRT initializer-table entry is placed by retail's table, or reported as linked."""
import collections
import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import component_link as c

DATA = 0xC0300040  # the flags cl.exe gives .CRT$X.. sections
XC_A, XC_Z, XI_A, XI_Z = 0x5000, 0x5020, 0x6000, 0x6010
INIT, OTHER, THUNK = 0x1000, 0x2000, 0x3000


def pointer(rva):
    return struct.pack("<I", c.BASE + rva)


def section(number, name, relocs=(), size=4, flags=DATA):
    return dict(number=number, name=name, size=size, body=bytes(size), flags=flags, relocs=list(relocs))


def symbol(index, name, number, storage=c.EXTERNAL):
    return dict(index=index, name=name, section=number, value=0, storage=storage)


def placement(tmp_path, monkeypatch, slots, entries=(("entry.obj", ".CRT$XCAA", ["_init"]),), rows=""):
    """Code at INIT and OTHER, both delimiters pairs placed, and `slots` as retail's data."""
    reverse = tmp_path / "targets" / "game" / "reverse"
    reverse.mkdir(parents=True)
    (reverse / "data_rows.csv").write_text(
        "name,address,address_kind,size,section,source,status,evidence,model\n" + rows, encoding="utf-8")
    monkeypatch.setattr(c, "ROOT", tmp_path)
    p = c.Placement.__new__(c.Placement)
    crt = ([section(1, ".text", flags=0x60000020), section(2, ".text", flags=0x60000020),
            section(3, ".CRT$XCA"), section(4, ".CRT$XCZ"), section(5, ".CRT$XIA"), section(6, ".CRT$XIZ")],
           {0: symbol(0, "_init", 1), 1: symbol(1, "_other", 2), 2: symbol(2, "___xc_a", 3),
            3: symbol(3, "___xc_z", 4), 4: symbol(4, "___xi_a", 5), 5: symbol(5, "___xi_z", 6)})
    p.objs = {"crt.obj": crt}
    p.defined = {s["name"]: ("crt.obj", s["section"], 0) for s in crt[1].values()}
    p.base = {("crt.obj", 1): INIT, ("crt.obj", 2): OTHER, ("crt.obj", 3): XC_A, ("crt.obj", 4): XC_Z,
              ("crt.obj", 5): XI_A, ("crt.obj", 6): XI_Z}
    p.why = {key: "fixture" for key in p.base}
    for obj, name, targets in entries:
        sections, symbols = p.objs.setdefault(obj, ([], {}))
        for target in targets:
            symbols.setdefault(len(symbols), symbol(len(symbols), target, 0))
        wanted = [next(i for i, s in symbols.items() if s["name"] == target) for target in targets]
        sections.append(section(len(sections) + 1, name, [(4 * at, index, c.DIR32) for at, index in enumerate(wanted)],
                                size=4 * len(targets)))
        symbols[len(symbols)] = symbol(len(symbols), "_entry", len(sections), c.STATIC)
    p.conflicts, p.imports = [], []
    p.anchors = collections.defaultdict(set)
    memory = {THUNK: b"\xe9" + struct.pack("<i", INIT - THUNK - 5)}
    memory.update(slots)
    def read(rva, size):
        out = bytearray(size)
        for start, data in memory.items():
            for at, value in enumerate(data):
                if rva <= start + at < rva + size:
                    out[start + at - rva] = value
        return bytes(out)
    p.read = read
    return p


def entry(p, obj="entry.obj", number=1):
    return p.base.get((obj, number))


def verdicts(p, obj="entry.obj"):
    return [(r[2], r[4], r[5]) for r in p.compare() if r[0] == obj]


def test_entry_is_placed_at_the_one_retail_slot_that_holds_its_pointer(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)})
    p.place_initializer_entries()
    assert entry(p) == 0x500C and p.why[("entry.obj", 1)] == "retail's XC initializer table"
    assert verdicts(p) == [(".CRT$XCAA", 0x500C, "match")]
    assert p.conflicts == []


@pytest.mark.parametrize("slots", [
    {},                                                  # retail does not hold it
    {0x500C: pointer(INIT), 0x5014: pointer(INIT)},      # retail holds it twice
    {0x5000: pointer(INIT)},                             # only in the begin delimiter's own slot
    {0x5020: pointer(INIT)},                             # only at the end delimiter
    {0x5024: pointer(INIT)},                             # only past the end delimiter
    {0x500E: pointer(INIT)},                             # not on a slot boundary
    {0x500C: pointer(OTHER)},                            # the slot holds another function
    {0x500C: pointer(THUNK)},                            # the slot holds a jump to it, not its address
    {0x6004: pointer(INIT)},                             # only in the other table
], ids=["absent", "twice", "begin-slot", "end-slot", "past-end", "unaligned", "other", "jump", "other-table"])
def test_entry_without_one_exact_slot_stays_unplaced_and_counts_as_linked(tmp_path, monkeypatch, slots):
    p = placement(tmp_path, monkeypatch, slots)
    p.place_initializer_entries()
    assert entry(p) is None
    assert verdicts(p) == [(".CRT$XCAA", None, "unplaced table entry")]
    # The map lists no static data, so only the section says the entry is linked.
    assert c.linked_members("unplaced table entry", ["_entry"], "_entry", in_image={}) == ["_entry"]
    assert c.linked_members("unplaced table entry", [], ".CRT$XCAA", in_image={}) == [".CRT$XCAA"]


def test_entry_in_the_wrong_table_is_not_placed_by_the_right_tables_slot(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)}, entries=[("entry.obj", ".CRT$XIAA", ["_init"])])
    p.place_initializer_entries()
    assert entry(p) is None and verdicts(p) == [(".CRT$XIAA", None, "unplaced table entry")]


def test_entry_to_an_unplaced_target_stays_unplaced(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)})
    del p.base[("crt.obj", 1)]
    p.place_initializer_entries()
    assert entry(p) is None


@pytest.mark.parametrize("missing", [("crt.obj", 3), ("crt.obj", 4)])
def test_entry_needs_both_of_its_tables_delimiters_placed(tmp_path, monkeypatch, missing):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)})
    del p.base[missing]
    p.place_initializer_entries()
    assert entry(p) is None


def test_two_sections_cannot_share_one_retail_slot(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)},
                  entries=[("entry.obj", ".CRT$XCAA", ["_init"]), ("copy.obj", ".CRT$XCU", ["_init"])])
    p.place_initializer_entries()
    assert entry(p) is None and entry(p, "copy.obj") is None


def test_pointers_of_one_section_must_be_adjacent_and_in_order(tmp_path, monkeypatch):
    both = [("entry.obj", ".CRT$XCU", ["_init", "_other"])]
    p = placement(tmp_path, monkeypatch, {0x5008: pointer(INIT) + pointer(OTHER)}, entries=both)
    p.place_initializer_entries()
    assert entry(p) == 0x5008 and verdicts(p) == [(".CRT$XCU", 0x5008, "match")]
    for slots in ({0x5008: pointer(OTHER) + pointer(INIT)}, {0x5008: pointer(INIT), 0x5010: pointer(OTHER)}):
        p = placement(tmp_path / str(len(slots)), monkeypatch, slots, entries=both)
        p.place_initializer_entries()
        assert entry(p) is None


def test_a_section_that_is_not_all_pointers_is_not_an_entry(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)})
    p.objs["entry.obj"][0][0].update(size=8, body=bytes(8))  # a second slot with no relocation
    p.place_initializer_entries()
    assert entry(p) is None


def test_an_entry_already_placed_keeps_its_evidence(tmp_path, monkeypatch):
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)})
    p.place(("entry.obj", 1), 0x7000, "a retail reference")
    p.place_initializer_entries()
    assert entry(p) == 0x7000 and p.conflicts == []


ROW = "{},0x{:08X},va,4,.data,game/Libraries/Source/CRT/VS2003/CInitExe.c,{},e,m\n"


def without_own_delimiters(tmp_path, monkeypatch, rows):
    """A component that is not the CRT: the delimiters are another file's data rows."""
    p = placement(tmp_path, monkeypatch, {0x500C: pointer(INIT)}, rows=rows)
    for name, number in (("___xc_a", 3), ("___xc_z", 4)):
        del p.defined[name], p.base[("crt.obj", number)]
    return p


def test_delimiters_the_component_does_not_define_come_from_their_matched_data_rows(tmp_path, monkeypatch):
    rows = ROW.format("___xc_a", c.BASE + XC_A, "matched") + ROW.format("___xc_z", c.BASE + XC_Z, "matched")
    p = without_own_delimiters(tmp_path, monkeypatch, rows)
    p.place_initializer_entries()
    assert entry(p) == 0x500C


@pytest.mark.parametrize("rows", [
    "",
    ROW.format("___xc_a", c.BASE + XC_A, "matched"),
    ROW.format("___xc_a", c.BASE + XC_A, "matched") + ROW.format("___xc_z", c.BASE + XC_Z, "unmatched"),
    ROW.format("___xc_a", c.BASE + XC_A, "matched") + ROW.format("___xc_z", c.BASE + XC_Z, "matched")
    + ROW.format("___xc_z", c.BASE + XC_Z + 0x10, "matched"),
    ROW.format("___xc_a", c.BASE + XC_Z, "matched") + ROW.format("___xc_z", c.BASE + XC_A, "matched"),
], ids=["none", "one", "unmatched", "two-addresses", "reversed"])
def test_delimiter_rows_that_do_not_bound_one_table_place_nothing(tmp_path, monkeypatch, rows):
    p = without_own_delimiters(tmp_path, monkeypatch, rows)
    p.place_initializer_entries()
    assert entry(p) is None


def test_only_a_non_comdat_table_section_counts_as_always_linked():
    assert c.table_entry(section(1, ".CRT$XCAA"))
    assert c.table_entry(section(1, ".rtc$IMZ", flags=0x40300040))
    assert not c.table_entry(section(1, ".CRT$XCU", flags=DATA | c.LNK_COMDAT))
    assert not c.table_entry(section(1, ".data"))
    assert not c.table_entry(section(1, ".rdata$r"))
    # Any other unplaced section still needs a name in the map to count as linked.
    assert c.linked_members("unplaced", ["_table"], "_table", in_image={}) == []
    assert c.linked_members("unplaced", ["_table", "_kept"], "_table", in_image={"_kept": ["a.obj"]}) == ["_kept"]


def test_section_names_longer_than_eight_bytes_are_read_from_the_string_table(tmp_path):
    strings = b".CRT$XCAA\0"
    header = struct.pack("<HHIIIHH", 0x14C, 2, 0, 20 + 80 + 4, 0, 0, 0)
    long_name = b"/4".ljust(8, b"\0") + struct.pack("<IIIIIIHHI", 0, 0, 4, 20 + 80, 0, 0, 0, 0, DATA)
    short_name = b".CRT$XCU" + struct.pack("<IIIIIIHHI", 0, 0, 0, 0, 0, 0, 0, 0, DATA)
    obj = tmp_path / "entry.obj"
    obj.write_bytes(header + long_name + short_name + bytes(4) + struct.pack("<I", 4 + len(strings)) + strings)
    sections, symbols = c.coff(obj)
    assert [s["name"] for s in sections] == [".CRT$XCAA", ".CRT$XCU"] and symbols == {}
    assert sections[0]["size"] == 4 and sections[0]["body"] == bytes(4)
