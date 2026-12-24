#!/usr/bin/env python3
"""Re-encode the 34 copy-protection marker functions the way retail has them.

WHY. Retail holds 34 functions framed by SecuROM marker blocks (`mov eax,
0CFCECDCCh`). Plain C++ compiled by VC7.1 gives the same instructions in the same
order for all of them, but retail spells some differently: every two-register
instruction uses the store form (89 E5, 31 C0) where VC7.1 emits the load form
(8B EC, 33 C0), and `leave` is written `mov esp, ebp; pop ebp`. No VC7.1 option
tried produces that. That a protection tool rewrote these bodies after linking is
INFERRED from those facts, not proven: the tool itself has not been identified.

WHAT. Two rules, the same for every function, applied to the compiled object:
  1. a two-register instruction in the load form gets the equivalent store form;
  2. `leave` becomes `mov esp, ebp; pop ebp`.
Neither changes what the code does. The byte gate then compares as always.

WHERE. Only the symbols in FUNCTIONS, only in SOURCE. build.py calls this for no other
file. Each address must also hold retail's marker function (marked()), so listing an
ordinary function stops the build instead of rewriting it.

    marker_reencode.py --audit    compare FUNCTIONS with a scan of retail's .text
"""
import hashlib
import struct
import sys
import zlib
from pathlib import Path

SOURCE = "game/GameEngine/Source/Common/BigObfFallbacks.cpp"
# Every retail function that starts 55 89 E5 and holds the marker; --audit checks
# that the list is complete and holds nothing else.
FUNCTIONS = {
    "?Gen00061720@@YAIHI@Z": 0x00061720, "?Gen00061900@@YAIHI@Z": 0x00061900,
    **{"?Gen%08X@@YAHHH@Z" % rva: rva for rva in (
        0x00061F00, 0x0006EF90, 0x0006F0D0, 0x0006F200, 0x0006F330, 0x00098C80,
        0x003859B0, 0x00385AE0, 0x003C7780, 0x003C78B0, 0x00525450, 0x00525590,
        0x005256D0, 0x00525800, 0x0054BCA0, 0x0054BDD0, 0x0054BF00, 0x0054C030,
        0x0054C170, 0x0054C2B0, 0x0054C3E0, 0x0054C510, 0x0054C640, 0x0054C780,
        0x0056C3F0, 0x0056C530, 0x0056C670, 0x0056C7A0, 0x0058C6C0, 0x0058C7F0,
        0x0058C920, 0x00619540)},
}
PROLOGUE = b"\x55\x89\xe5"
MARKER = b"\xb8\xcc\xcd\xce\xcf"  # mov eax, 0CFCECDCCh
LEAVE, LEAVE_LONG = b"\xc9", b"\x89\xec\x5d"


class ReencodeError(SystemExit):
    pass


def fail(text):
    raise ReencodeError(f"marker_reencode: {text}")


def applies(source):
    if Path(source).name.lower() != "bigobffallbacks.cpp":
        return False
    from build import ROOT
    try:
        return Path(source).resolve().relative_to(ROOT.resolve()).as_posix() == SOURCE
    except ValueError:
        return False


def fingerprint():
    """Part of the compile fingerprint, so a change here recompiles SOURCE."""
    return hashlib.md5(Path(__file__).read_bytes()).hexdigest()


def marked(head):
    """True when HEAD (the first 64 retail bytes) opens a marker function."""
    return head.startswith(PROLOGUE) and MARKER in head


def store_form(raw):
    """The store form of a two-register load-form instruction, else RAW."""
    prefix, body = (raw[:1], raw[1:]) if raw[:1] == b"\x66" else (b"", raw)
    if len(body) != 2 or body[1] < 0xC0:
        return raw
    if not (body[0] in (0x8A, 0x8B) or body[0] < 0x40 and body[0] & 7 in (2, 3)):
        return raw
    modrm = 0xC0 | (body[1] & 7) << 3 | body[1] >> 3 & 7
    return prefix + bytes((body[0] ^ 2, modrm))


def reencode(code, relocated=()):
    """(new bytes, offset of the inserted bytes or None) for one function body.

    RELOCATED holds the offsets of relocation fields; those bytes never change.
    """
    from capstone import CS_GRP_JUMP, CS_OP_IMM, Cs, CS_ARCH_X86, CS_MODE_32
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    out, grown, at, targets = bytearray(), None, 0, []
    for ins in decoder.disasm(bytes(code), 0):
        raw = bytes(ins.bytes)
        if raw == LEAVE:
            if grown is not None:
                fail("more than one `leave` in a body")
            grown, new = len(out) + 1, LEAVE_LONG
        else:
            new = store_form(raw)
        if ins.group(CS_GRP_JUMP) and ins.operands[0].type == CS_OP_IMM:
            targets.append(ins.operands[0].imm)
        out += new
        at += len(raw)
    if at != len(code):
        fail(f"cannot decode the body past +0x{at:x}")
    if grown is not None and any(offset >= grown for offset in [*targets, *relocated]):
        fail("a jump or relocation reaches past `leave`, whose size changes")
    return bytes(out), grown


def jamcrc(data):
    return ~zlib.crc32(data, 0xFFFFFFFF) & 0xFFFFFFFF


def reencode_object(path, functions=None):
    """Rewrite the listed functions of the object at PATH. Returns their names."""
    from build import coff_name, read_target_bytes
    functions = FUNCTIONS if functions is None else functions
    data = bytearray(Path(path).read_bytes())
    table, count = struct.unpack_from("<II", data, 8)
    strings = bytes(data[table + count * 18:])
    symbols, index = [], 0
    while index < count:
        offset = table + index * 18
        value, section = struct.unpack_from("<Ih", data, offset + 8)
        symbols.append((coff_name(data, offset, strings), value, section, offset,
                        data[offset + 16], data[offset + 17]))
        index += 1 + data[offset + 17]
    found = {name: (value, section) for name, value, section, *_ in symbols
             if name in functions and section > 0}
    if set(found) != set(functions):
        fail(f"{path}: missing {', '.join(sorted(set(functions) - set(found)))}")
    appended = bytearray()
    for name, (value, section) in found.items():
        if not marked(read_target_bytes(functions[name], 64)):
            fail(f"{name}: retail 0x{functions[name]:08X} is not a marker function")
        header = 20 + (section - 1) * 40
        size, pointer, relocs = struct.unpack_from("<III", data, header + 16)
        relocations = struct.unpack_from("<H", data, header + 32)[0]
        lines = struct.unpack_from("<H", data, header + 34)[0]
        others = [s for s in symbols if s[2] == section and s[4] == 2 and s[0] != name]
        if value or others or lines:
            fail(f"{name}: expected a COMDAT section of its own without line numbers")
        code = bytes(data[pointer:pointer + size])
        fields = [struct.unpack_from("<I", data, relocs + i * 10)[0] for i in range(relocations)]
        new, grown = reencode(code, fields)
        if new == code:
            fail(f"{name}: nothing to re-encode; is the object already rewritten?")
        if grown is not None and any(s[1] >= grown for s in symbols if s[2] == section):
            fail(f"{name}: a label follows `leave`")
        struct.pack_into("<II", data, header + 16, len(new), len(data) + len(appended))
        for _name, _value, number, offset, storage, aux in symbols:
            if number == section and storage == 3 and aux and _value == 0:  # section definition
                struct.pack_into("<I", data, offset + 18, len(new))
                struct.pack_into("<I", data, offset + 26, jamcrc(new))
        appended += new
    Path(path).write_bytes(bytes(data) + bytes(appended))
    return sorted(found)


def audit():
    """Problems with FUNCTIONS as the exact set of retail's marker functions."""
    from build import exe_image
    data, sections = exe_image()
    text = next(section for section in sections if section["name"] == ".text")
    raw = data[text["raw_pointer"]:text["raw_pointer"] + text["size"]]
    hits, at = set(), raw.find(PROLOGUE)
    while at >= 0:
        if marked(raw[at:at + 64]):
            hits.add(text["rva"] + at)
        at = raw.find(PROLOGUE, at + 1)
    listed = set(FUNCTIONS.values())
    return ["0x%08X is a marker function but not listed" % rva for rva in sorted(hits - listed)] + \
        ["0x%08X is listed but not a marker function" % rva for rva in sorted(listed - hits)]


if __name__ == "__main__":
    if sys.argv[1:] != ["--audit"]:
        raise SystemExit(__doc__)
    problems = audit()
    print("\n".join(problems) or f"marker_reencode: OK ({len(FUNCTIONS)} functions, exactly retail's set)")
    raise SystemExit(bool(problems))
