import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build  # noqa: E402

ROW = {"name": "?PopulateLobbyPlayerListbox@@YAXXZ"}


def _check(monkeypatch, refs, recorded, whitelist=()):
    monkeypatch.setattr(build, "dir32_references", lambda rows: iter(refs))
    monkeypatch.setattr(build, "read_dir32_addresses", lambda: dict(recorded))
    monkeypatch.setattr(build, "read_dir32_whitelist", lambda: set(whitelist))
    monkeypatch.setattr(build, "retail_va_span", lambda: (0x400000, 0x1416000))
    # an unrecorded name must also be owned by the ledger (test_gate_exploits.py);
    # these tests are about agreement, so the data ledger owns the one they use
    monkeypatch.setattr(build, "dir32_identities", lambda recorded: ({}, {"?g_new@@3HA": 0x01300000}))
    monkeypatch.setattr(build, "load_symbol_map", lambda: {})
    build.verify_dir32_addresses([ROW])


def test_the_recorded_address_passes(monkeypatch, capsys):
    _check(monkeypatch, [(ROW, 0x1F3, "?GameSpyColor@@3PAHA", 0x012B9200)],
           {"?GameSpyColor@@3PAHA": 0x012B9200})
    assert "DIR32 addresses: OK (1 reference(s)" in capsys.readouterr().out


def test_a_wrong_array_slot_fails_with_both_addresses(monkeypatch, capsys):
    """The lobby colour bug: slot 9 where retail reads slot 11 puts the table 8 bytes late."""
    with pytest.raises(SystemExit):
        _check(monkeypatch, [(ROW, 0x1F3, "?GameSpyColor@@3PAHA", 0x012B9208)],
               {"?GameSpyColor@@3PAHA": 0x012B9200})
    out = capsys.readouterr().out
    assert "+0x1f3: ?GameSpyColor@@3PAHA -> 0x012B9208" in out
    assert "records 0x012B9200" in out


def test_unrecorded_symbols_must_agree_within_the_build(monkeypatch, capsys):
    refs = [(ROW, 0x10, "?g_new@@3HA", 0x01300000), (ROW, 0x20, "?g_new@@3HA", 0x01300004)]
    with pytest.raises(SystemExit):
        _check(monkeypatch, refs, {})
    assert "another reference in this build gives 0x01300000" in capsys.readouterr().out
    _check(monkeypatch, refs[:1] * 2, {})


def test_whitelisted_and_out_of_image_bases_are_not_this_checks_business(monkeypatch):
    refs = [(ROW, 0x10, "__imp__memmove", 0x0135945C),   # two IAT slots in retail
            (ROW, 0x20, "??_7PolyRemover@@6B@", 0x0)]    # null_reloc.py's finding
    _check(monkeypatch, refs, {"__imp__memmove": 0x01359000, "??_7PolyRemover@@6B@": 0x0113D01C},
           whitelist={"__imp__memmove"})


def test_the_full_gate_proposes_new_names_and_never_rewrites_the_record(monkeypatch, tmp_path, capsys):
    """The full gate runs in other agents' commit hooks; a tracked file it rewrote would sit
    uncommitted in their trees."""
    recorded, proposal = tmp_path / "dir32_addresses.csv", tmp_path / "build" / "dir32_addresses.csv"
    recorded.write_text("name,va\n?one@@3HA,0x012B9200\n")
    monkeypatch.setattr(build, "DIR32_ADDRESSES", recorded)
    monkeypatch.setattr(build, "DIR32_PROPOSAL", proposal)
    monkeypatch.setattr(build, "ROOT", tmp_path)
    monkeypatch.setattr(build, "retail_va_span", lambda: (0x400000, 0x1416000))
    build.propose_dir32_addresses({"?one@@3HA": {0x012B9200}, "?wl@@3HA": {0x012B9300}}, {"?wl@@3HA"})
    assert not proposal.exists()
    build.propose_dir32_addresses({"?one@@3HA": {0x012B9200}, "?two@@3HA": {0x1000, 0x402000},
                                   "?null@@3HA": {0}, "?new@@3HA": {0x012B9400}}, set())
    assert proposal.read_text() == "name,va\n?new@@3HA,0x012B9400\n?one@@3HA,0x012B9200\n"
    assert recorded.read_text() == "name,va\n?one@@3HA,0x012B9200\n"
    assert "1 symbol(s) not yet recorded, 0 no longer referenced" in capsys.readouterr().out


def test_the_full_gate_fails_a_symbol_every_reference_moved_together(monkeypatch, tmp_path, capsys):
    """A header edit can move all of a symbol's references at once; they agree with each other."""
    whitelist = tmp_path / "whitelist.txt"
    whitelist.write_text("")
    monkeypatch.setattr(build, "DIR32_WHITELIST", whitelist)
    monkeypatch.setattr(build, "ROOT", tmp_path)
    monkeypatch.setattr(build, "dir32_references", lambda rows: iter(
        [(ROW, 0x1F3, "?GameSpyColor@@3PAHA", 0x012B9208), (ROW, 0x2A0, "?GameSpyColor@@3PAHA", 0x012B9208)]))
    monkeypatch.setattr(build, "read_dir32_addresses", lambda: {"?GameSpyColor@@3PAHA": 0x012B9200})
    with pytest.raises(SystemExit):
        build.verify_dir32_consistency([ROW])
    assert "(0x012B9200 is the one dir32_addresses.csv records)" in capsys.readouterr().out


class _Image:
    """resolve() as pin_consistency.Image does: follow a jump stub to its body."""
    def __init__(self, stubs):
        self.stubs = stubs

    def resolve(self, rva):
        return self.stubs.get(rva, rva), [rva]


class _Scanner:
    def __init__(self, stubs):
        self.image = _Image(stubs)


def _pins(monkeypatch, pins, recorded, stubs=None):
    import pin_consistency
    # Patch the build module pin_consistency holds: another suite may have re-imported build.
    monkeypatch.setattr(pin_consistency.build, "read_dir32_addresses", lambda: dict(recorded))
    monkeypatch.setattr(pin_consistency.build, "read_dir32_whitelist", lambda: set())
    monkeypatch.setattr(pin_consistency, "load_pins", lambda: pins)
    pin_consistency.verify_dir32_pins(_Scanner(stubs or {}))


def test_pins_agree_in_rva_or_va_form_or_through_a_stub(monkeypatch, capsys):
    _pins(monkeypatch,
          {"?GameSpyColor@@3PAHA": [0x00EB9200, 0x012B9200],     # RVA and VA forms
           "??1Thing@@QAE@XZ": [0x00887940]},                     # the body its ILT reaches
          {"?GameSpyColor@@3PAHA": 0x012B9200, "??1Thing@@QAE@XZ": 0x0040D828},
          stubs={0x0000D828: 0x00887940})
    assert "DIR32 pins: OK (3 pin(s)" in capsys.readouterr().out


def test_a_pin_on_another_import_slot_fails(monkeypatch, capsys):
    """The GetClientRect pin sat on GetWindowRect's IAT slot to force a wrong call."""
    with pytest.raises(SystemExit):
        _pins(monkeypatch, {"__imp__GetClientRect@8": [0x0135901C]},
              {"__imp__GetClientRect@8": 0x01358FEC})
    assert "pinned 0x0135901C, matched references use 0x01358FEC" in capsys.readouterr().out


def _unrecorded(monkeypatch, sym, base, symbol_map, data=None, follow=None):
    import body_guard
    follow = follow or {}
    monkeypatch.setattr(body_guard, "_text_follow", lambda rva: follow.get(rva, rva))
    monkeypatch.setattr(body_guard, "_row_sizes", lambda: {})
    return build.unrecorded_dir32_problem(sym, base, ({}, dict(data or {})), symbol_map)


def test_a_function_reached_through_its_ilt_thunk_passes(monkeypatch):
    # C4: ??1BfmeOwnerCC +0x40 reads ILT VA 0x004145BF, a jmp to the matched
    # body at RVA 0x00739F00; the name spells its class placeholder 0x00739C70.
    sym = "??1Rva00739C70@@QAE@XZ"
    assert _unrecorded(monkeypatch, sym, 0x004145BF, {sym: [0x000145BF, 0x00739F00]},
                       follow={0x000145BF: 0x00739F00}) is None


def test_an_stl_function_name_with_a_nested_class_marker_passes(monkeypatch):
    # The ScriptEngine ctor's cleanup reads the ??1?$list<pair<AsciiString,ObjectID>>
    # dtor at its ILT VA 0x004183BD; `@@2` there is the allocator template's
    # nesting marker, not a data storage class. The thunk reaches the matched
    # body at RVA 0x00343CA0, so the placement decides the name.
    sym = ("??1?$list@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@"
           "V?$allocator@U?$pair@VAsciiString@@W4ObjectID@@@_STL@@@2@@_STL@@QAE@XZ")
    assert _unrecorded(monkeypatch, sym, 0x004183BD, {sym: [0x000183BD, 0x00343CA0]},
                       follow={0x000183BD: 0x00343CA0}) is None


def test_a_function_whose_thunk_reaches_another_body_fails(monkeypatch):
    sym = "??1Rva00739C70@@QAE@XZ"
    problem = _unrecorded(monkeypatch, sym, 0x004145BF, {sym: [0x00739F00]},
                          follow={0x000145BF: 0x00800000})
    assert "places elsewhere" in problem


def test_a_data_name_encoding_another_address_still_fails(monkeypatch):
    sym = "?g_Va012BA084@@3GA"
    problem = _unrecorded(monkeypatch, sym, 0x012BA088, {sym: [0x00EBA088]})
    assert "encodes 0x012BA084" in problem


def test_owned_data_is_not_rejected_by_historical_dir32_names():
    sym = "?g_rva01075350@@3MB"
    identities = ({0x01075350: {"?BfmeBoundaryZero3D@@3MB", "__real@00000000"}},
                  {sym: 0x01075350})
    assert build.unrecorded_dir32_problem(sym, 0x01075350, identities) is None


def test_unowned_data_cannot_override_recorded_names():
    identities = ({0x01075350: {"__real@00000000"}}, {})
    assert "already recorded" in build.unrecorded_dir32_problem(
        "?g_rva01075350@@3MB", 0x01075350, identities)


@pytest.mark.parametrize("recorded", [{}, {0x01075350: {"__real@00000000"}}])
def test_data_ledger_placement_takes_precedence_over_address_spelling(recorded):
    sym = "?g_rva01075350@@3MB"
    identities = (recorded, {sym: 0x01075354})
    assert "data ledger places" in build.unrecorded_dir32_problem(
        sym, 0x01075350, identities)


def test_owned_data_still_must_agree_with_its_encoded_address():
    sym = "?g_rva01075350@@3MB"
    identities = ({0x01075354: {"?Existing@@3MB"}}, {sym: 0x01075354})
    assert "encodes 0x01075350" in build.unrecorded_dir32_problem(
        sym, 0x01075354, identities)


@pytest.mark.parametrize("sym,base", [
    ("?g_01336CE0@@3PAVRva008838F0Owner@@A", 0x01336CE0),
    ("?g_01337820@@3PAVRva008B38F0Global@@A", 0x01337820),
    ("?g_01338524@@3URva008A9A70Str@@A", 0x01338524),
])
def test_owned_data_address_is_not_its_type_address(sym, base):
    assert build.unrecorded_dir32_problem(sym, base, ({}, {sym: base})) is None
    assert "data ledger places" in build.unrecorded_dir32_problem(
        sym, base + 4, ({}, {sym: base}))


def test_a_type_address_does_not_establish_data_ownership():
    sym = "?g_head@@3PAVRva008838F0Owner@@A"
    assert "nothing in the ledger owns" in build.unrecorded_dir32_problem(
        sym, 0x008838F0, ({}, {}))


def test_owned_variable_address_is_checked_before_its_type():
    sym = "?g_rva01336CE0@@3PAVRva008838F0Owner@@A"
    assert "encodes 0x01336CE0" in build.unrecorded_dir32_problem(
        sym, 0x01336CE4, ({}, {sym: 0x01336CE4}))


VBTABLE = bytes.fromhex("FCFFFFFF58030000")  # -4, 0x358
VBTABLE_VA = 0x0109EEE0


def _vbtable(monkeypatch, tmp_path, base, table=VBTABLE, relocs=0, image=None,
             sym="??_8Object@@7B@", source="game/Object.cpp", recorded=None, stored=None,
             section=".rdata"):
    """Judge SYM at BASE. The built constructor object defines TABLE and stores it from BASE,
    unless STORED lists other (name, address) operands; retail holds VBTABLE at VBTABLE_VA
    in SECTION and zeros around it, unless IMAGE says otherwise."""
    obj = tmp_path / "Object.obj"
    obj.write_bytes(b"")
    if image is None:
        image = bytearray(0x100)
        image[0xE0:0xE8] = VBTABLE
    row = {"name": "??0Object@@QAE@PAVTeam@@@Z", "target_rva": "0x001D29A0", "source": source,
           "status": "matched", "notes": ""}
    monkeypatch.setattr(build, "load_all_function_rows", lambda: [row])
    monkeypatch.setattr(build, "row_object", lambda _row: obj)
    monkeypatch.setattr(build, "_object_layout", lambda *_key: (
        table, [{"raw_pointer": 0, "raw_size": len(table), "reloc_count": relocs}],
        [{"name": "??_8Object@@7B@", "section": 1, "value": 0}]))
    monkeypatch.setattr(build, "dir32_references", lambda rows: [
        (rows[0], 0x33, name, va) for name, va in ([(sym, base)] if stored is None else stored)])
    monkeypatch.setattr(build, "exe_image", lambda: (bytes(image), [
        {"name": section, "rva": 0x00C9EE00, "size": len(image), "raw_pointer": 0}]))
    return build.unrecorded_dir32_problem(sym, base, (recorded or {}, {}))


def test_a_vbtable_retail_holds_once_at_that_address_passes(monkeypatch, tmp_path):
    assert _vbtable(monkeypatch, tmp_path, VBTABLE_VA) is None


@pytest.mark.parametrize("base", [VBTABLE_VA - 4, VBTABLE_VA + 4, VBTABLE_VA - 0x60])
def test_a_vbtable_at_a_wrong_address_fails(monkeypatch, tmp_path, base):
    assert "are not the compiled" in _vbtable(monkeypatch, tmp_path, base)


def test_a_wrong_vbtable_at_the_right_address_fails(monkeypatch, tmp_path):
    wrong = bytes.fromhex("FCFFFFFF5C030000")  # the class is 4 B too large
    assert "are not the compiled" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA, table=wrong)


def test_a_vbtable_layout_retail_holds_twice_proves_no_address(monkeypatch, tmp_path):
    image = bytearray(0x100)
    image[0x40:0x48] = image[0xE0:0xE8] = VBTABLE
    for base in (0x0109EE40, VBTABLE_VA):
        assert "more than one place" in _vbtable(monkeypatch, tmp_path, base, image=image)


def test_a_vbtable_needs_an_authored_constructor_of_its_own_class(monkeypatch, tmp_path):
    assert "no matched, non-generated constructor" in _vbtable(
        monkeypatch, tmp_path, VBTABLE_VA, sym="??_8Thing@@7B@")
    assert "no matched, non-generated constructor" in _vbtable(
        monkeypatch, tmp_path, VBTABLE_VA, source="game/gen_asm/Object.cpp")


@pytest.mark.parametrize("stored", [
    [],  # an unrelated class: its constructor never stores the table
    [("??_8Object@@7B@", VBTABLE_VA + 8)],
    [("??_8Object@@7B@", VBTABLE_VA), ("??_8Object@@7B@", VBTABLE_VA + 8)],
    [("??_8Object@@7B@", VBTABLE_VA), ("??_8Thing@@7B@", VBTABLE_VA)],
])
def test_a_vbtable_the_constructor_does_not_store_from_there_fails(monkeypatch, tmp_path, stored):
    assert "do not store" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA, stored=stored)


def test_a_vbtable_outside_file_backed_rdata_fails(monkeypatch, tmp_path):
    assert "file-backed .rdata" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA, section=".data")
    short = bytearray(0xE4)  # .rdata ends inside the table
    short[0xE0:0xE4] = VBTABLE[:4]
    assert "file-backed .rdata" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA, image=short)


def test_a_vbtable_with_relocations_or_a_recorded_owner_fails(monkeypatch, tmp_path):
    assert "not a plain table" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA, relocs=1)
    assert "already recorded" in _vbtable(monkeypatch, tmp_path, VBTABLE_VA,
                                          recorded={VBTABLE_VA: {"??_8GhostObject@@7B@"}})


GUARDED = "?getModuleNameKey@ObjectSMCHelper@@UBE?AW4NameKeyType@@XZ"
GUARD = f"??_B?1?{GUARDED}@51"
GUARD_VA, KEY_VA = 0x012EF570, 0x012EF56C


def _guard(monkeypatch, tmp_path, base=GUARD_VA, sym=GUARD, recorded=("?g_Va012EF570@@3IA",),
           helper=True, extra=b"", rows=1, source="game/Object.cpp", data=None, emitted=None, built=True):
    """Judge SYM at BASE. Retail's F (0x40 B at 0x10) tests and sets the guard, then writes
    and reads the key beside it; the unwind helper is at 0x60, EXTRA at 0x80. EMITTED lists
    the (name, address) references of F's object, GUARD at GUARD_VA by default; DATA is
    what data_rows.csv places where."""
    word, key = GUARD_VA.to_bytes(4, "little"), KEY_VA.to_bytes(4, "little")
    image = bytearray(0x100)
    image[0x10:0x10 + 22] = b"\x8a\x0d" + word + b"\x09\x05" + word + b"\xa3" + key + b"\xa1" + key
    if helper:
        image[0x60:0x6E] = b"\xa1" + word + b"\x83\xe0\xfe\xa3" + word + b"\xc3"
    image[0x80:0x80 + len(extra)] = extra
    row = {"name": GUARDED, "target_rva": "0x10", "target_size": "64", "source": source,
           "status": "matched", "notes": ""}
    obj = tmp_path / "Object.obj"
    if built:
        obj.write_bytes(b"")
    emitted = [(GUARD, GUARD_VA), ("?g_Va012EF56C@@3IA", KEY_VA)] if emitted is None else emitted
    monkeypatch.setattr(build, "row_object", lambda _row: obj)
    monkeypatch.setattr(build, "dir32_references", lambda found: [
        (found[0], 4 * at, name, va) for at, (name, va) in enumerate(emitted)])
    monkeypatch.setattr(build, "load_all_function_rows", lambda: [row] * rows)
    monkeypatch.setattr(build, "exe_image", lambda: (bytes(image), None))
    monkeypatch.setattr(build, "rva_to_file_offset", lambda _sections, rva: rva)
    return build.unrecorded_dir32_problem(sym, base, ({base: set(recorded)}, data or {}))


def test_a_guard_only_its_function_and_unwind_helper_touch_passes(monkeypatch, tmp_path):
    assert _guard(monkeypatch, tmp_path) is None
    assert _guard(monkeypatch, tmp_path, recorded=()) is None


@pytest.mark.parametrize("base", [KEY_VA, GUARD_VA + 4, 0x012EF538])
def test_a_guard_at_a_wrong_address_fails(monkeypatch, tmp_path, base):
    # KEY_VA is the static the guard protects: only F touches it, but no helper clears it.
    assert "no single unwind helper" in _guard(
        monkeypatch, tmp_path, base=base, recorded=(), emitted=[(GUARD, base)])
    assert "does not reference" in _guard(monkeypatch, tmp_path, base=base, recorded=())


def test_the_guard_of_another_function_fails(monkeypatch, tmp_path):
    other = GUARD.replace("ObjectSMCHelper", "ObjectDefectionHelper")
    assert "not one matched" in _guard(monkeypatch, tmp_path, sym=other)


def test_a_word_other_code_reads_is_no_guard(monkeypatch, tmp_path):
    assert "outside" in _guard(monkeypatch, tmp_path, extra=b"\xa1" + GUARD_VA.to_bytes(4, "little"))


def test_a_guard_needs_one_authored_row_and_an_unwind_helper(monkeypatch, tmp_path):
    assert "not one matched" in _guard(monkeypatch, tmp_path, rows=2)
    assert "not one matched" in _guard(monkeypatch, tmp_path, source="game/gen_asm/Object.asm")
    assert "no single unwind helper" in _guard(monkeypatch, tmp_path, helper=False)


def test_a_guard_cannot_displace_a_real_name(monkeypatch, tmp_path):
    assert "already recorded" in _guard(monkeypatch, tmp_path, recorded=("?TheKey@@3IA",))
    assert "already recorded" in _guard(monkeypatch, tmp_path, recorded=("?g_Va012EF538@@3IA",))


def test_a_guard_cannot_displace_the_owner_in_the_data_ledger(monkeypatch, tmp_path):
    assert "already recorded" in _guard(monkeypatch, tmp_path, data={"?TheKey@@3IA": GUARD_VA})
    assert _guard(monkeypatch, tmp_path, data={"?g_Va012EF570@@3IA": GUARD_VA, "?TheKey@@3IA": KEY_VA}) is None


def test_only_the_guard_the_functions_object_emits_passes(monkeypatch, tmp_path):
    assert "not built" in _guard(monkeypatch, tmp_path, built=False)
    # The scope number is invisible in retail: ?1?, ?2? and ?9? name the same word.
    for scope in ("?2?", "?9?"):
        assert "does not reference" in _guard(monkeypatch, tmp_path, sym=GUARD.replace("?1?", scope, 1))
    assert "does not reference" in _guard(monkeypatch, tmp_path, emitted=[])


@pytest.mark.parametrize("second_va", [GUARD_VA, GUARD_VA + 8])
def test_two_guards_in_one_function_prove_neither(monkeypatch, tmp_path, capsys, second_va):
    # At two addresses they could be swapped and still match byte for byte; at one
    # address, two names would claim the same word.
    second = GUARD.replace("?1?", "?2?", 1)
    emitted = [(GUARD, GUARD_VA), (second, second_va)]
    for sym, base in emitted:
        assert _guard(monkeypatch, tmp_path, base=base, sym=sym, recorded=(), emitted=emitted)
    # Both gates that accept new names refuse the pair.
    monkeypatch.setattr(build, "in_retail_image", lambda _va: True)
    monkeypatch.setattr(build, "read_dir32_addresses", lambda *_: {})
    monkeypatch.setattr(build, "read_dir32_whitelist", lambda *_: set())
    monkeypatch.setattr(build, "dir32_identities", lambda _recorded: ({}, {}))
    monkeypatch.setattr(build, "load_symbol_map", lambda: {})
    monkeypatch.setattr(build, "unowned_dir32_baseline", lambda: set())
    monkeypatch.setattr(build, "ROOT", tmp_path)
    whitelist = tmp_path / "whitelist.txt"
    whitelist.write_text("")
    monkeypatch.setattr(build, "DIR32_WHITELIST", whitelist)
    for gate in (build.verify_dir32_addresses, build.verify_dir32_consistency):
        with pytest.raises(SystemExit):
            gate(build.load_all_function_rows())
        out = capsys.readouterr().out
        assert "FAIL 2" in out and f"{second} alone" in out
