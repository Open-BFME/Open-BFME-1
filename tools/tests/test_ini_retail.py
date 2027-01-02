"""Retail-verified INI parser tests, independent of the GameEngine runtime.

Run rebuilt x86 methods and the VC7.1 float conversion helper in Unicorn.
Supply TextFile lines, an empty filename, table fixtures and CRT imports.
Stop at C++ throws and check their type and payload without running the
exception constructor or the unwinder. The native exception test exercises
both separately. File loading is out of scope.
"""
import csv
import ctypes
import faulthandler
import math
import os
from pathlib import Path
import random
import shutil
import struct
import sys

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import component_link
import diffexec
import eh_info
import targets

uc = pytest.importorskip("unicorn")
from unicorn import x86_const as X

METHODS = """
    Rva00850720First Rva00850730Next Rva00850740Token Rva00850750Parse
    Rva00850790Hash Rva00850900MakeColor findBlockParse findFieldParse
    readLine getNumLines getLineNum size initFromINI initFromINIMulti initFromINIMultiProc
    add getCount getNthExtraOffset getNthFieldParse
    isEOF isEndOfBlock isValidINIFilename getSepsPercent preprocessMacro
    getNextToken getNextTokenOrNull getNextTokenPreprocess getNextSubToken
    scanBool scanIndexList scanInt scanLookupList scanPercentToReal
    scanReal scanUnsignedInt parseAngleReal parseBitInInt32 parseBitString16
    parseBitString32 parseBitString8 parseBool parseByte parseByteSizedIndexList
    parseColorInt parseCoord2D parseCoord3D parseICoord2D parseIndexList
    parseInt parseLookupList parseNonNegativeReal parseNonPositiveReal
    parsePercentToReal parsePositiveNonZeroReal parseRGBAColorInt parseRGBColor
    parseReal parseSecondsToMillis parseShort parseUnsignedByte parseUnsignedInt
    parseUnsignedShort
""".split()

# VA of static data and exceptional exits in the 1.03 image.
BLOCK_HEAD = 0x0130CE50
MACROS = 0x0130CE58
END_STRING = 0x012C83BC
SEPS = (0x011304C8, 0x011304C0, 0x011304B8, 0x011304B4)
EXCEPTION = 0x00C50600
THROW = 0x00DF6D00
INI_ERROR = 0x011DFC30
INT_ERROR = 0x012454C0
FILENAME_ILT = 0x0042F04F
TEXT = 0x00DCBC60
LINE_NUMBER = 0x00DCBC90
IMPORTS = ("__imp__strncpy", "__imp__strtok", "__imp___strcmpi", "__imp__isspace", "__imp__sscanf")


@pytest.fixture(scope="module")
def program():
    vc = Path(os.environ.get("VC71_ROOT", build.DEFAULT_VC71_ROOT))
    if not build.EXE.is_file() or not (vc / "Vc7/bin/cl.exe").is_file():
        pytest.skip("requires the retail game and MSVC 7.1")
    if sys.platform != "win32" and not shutil.which("wine"):
        pytest.skip("requires Wine on non-Windows hosts")
    target = targets.load_target("game")
    target.verify_hash()
    selected = {}
    for row in component_link.rows_for(["game/Libraries/Source/ini/"]):
        method = build.ledger_object_symbol(row)[1:].partition("@")[0]
        if method in METHODS:
            assert method not in selected
            selected[method] = row
    assert set(selected) == set(METHODS)
    _, stale = component_link.ensure_objects(list(selected.values()))
    assert not stale

    with build.FUNCTIONS.open(encoding="utf-8", newline="") as handle:
        refs = {r["name"]: r for r in csv.DictReader(handle) if r["status"] == "matched"
                and r["name"] in ("__ftol2", "??0INIException@@QAA@HPBDZZ",
                                  "?getText@TextFile@@QAEPBDH@Z", "?rva009CBC90@TextFile@@QBEHH@Z")}
    selected["__ftol2"] = refs.pop("__ftol2")
    build.extract_lib_members([selected["__ftol2"]])
    addresses = dict(build.read_dir32_addresses())
    # initFromINIMulti saves EBP before its exception registration.
    multi = selected["initFromINIMulti"]
    handler, _, _ = eh_info.unwind_info(target.read_rva, int(multi["target_rva"], 16) + 3)
    addresses.update({
        "__ehhandler$" + multi["name"]: target.image_base + handler,
        "_s_xfer": 0x0130CE54,
        "?endString@?4??isEndOfBlock@INI@@SA_NPAD@Z@4PBDB": END_STRING,
        "?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB": 0x0107388B,
        "__real@3c8efa35": 0x01075954,
    })
    image = diffexec.Image.from_pe(target.image_path)
    # Bind the filename accessor through its retail ILT without running its provider.
    filename = target.follow_ilt(FILENAME_ILT - target.image_base)
    ctx = diffexec.Context(image, [*selected.values(), *refs.values()],
                           pins=[("__CxxThrowException@8", THROW - target.image_base),
                                 ("?getFilename@INI@@QBE?AVAsciiString@@XZ", filename)],
                           data_ledger={k: v - target.image_base for k, v in addresses.items()})
    code = {}
    constants = set(SEPS)
    for key, row in selected.items():
        rva = int(row["target_rva"], 16)
        body, sites, phantoms, problems = diffexec.rebuild(ctx, row, *diffexec.object_body(row))
        assert not problems and not phantoms, (key, problems, phantoms)
        assert all(site["retail"] == site["target"] for site in sites), (key, sites)
        assert len(body) == int(row["target_size"])
        assert body == target.read_rva(rva, len(body)), key
        code[key] = (target.image_base + rva, body)
        constants.update(site["target"] for site in sites if 0x01000000 <= site["target"] < END_STRING)
    end, = struct.unpack("<I", target.read_rva(END_STRING - target.image_base, 4))
    assert target.read_rva(end - target.image_base, 4) == b"End\0"
    constants.update((end, END_STRING))
    pages = {a & ~4095 for a in constants}
    data = {a: target.read_rva(a - target.image_base, 4096) for a in pages}
    return code, data, {k: addresses[k] for k in IMPORTS}


INI = 0x30000000
BUCKETS = INI + 0x1000
OUT = INI + 0x1100
STACK = 0x40008000
RETURN = 0x50000000
BUILD_TABLE = RETURN + 0x100
SSCANF = ctypes.CDLL("msvcrt" if sys.platform == "win32" else None).sscanf
SSCANF.argtypes = [ctypes.c_char_p, ctypes.c_char_p]


class ParseError(Exception):
    """The INI error code, or the integer passed to throw."""


class Parser:
    def __init__(self, program):
        self.code, data, slots = program
        self.cpu = cpu = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
        self.free = INI + 0x2000
        self.cursor = 0
        self.imports = {}
        executable = {page for addr, body in self.code.values()
                      for page in range(addr & ~4095, addr + len(body), 4096)}
        for i, (name, slot) in enumerate(slots.items(), 1):
            self.imports[RETURN + 16 * i] = name
        traps = {BUILD_TABLE, EXCEPTION, THROW, FILENAME_ILT, TEXT, LINE_NUMBER, *self.imports}
        for page in executable | {a & ~4095 for a in traps}:
            cpu.mem_map(page, 4096, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
            cpu.mem_write(page, b"\xcc" * 4096)
        for addr, body in self.code.values():
            cpu.mem_write(addr, body)
        for addr in traps:
            cpu.hook_add(uc.UC_HOOK_CODE, lambda machine, *_: machine.emu_stop(), begin=addr, end=addr)
        for page, contents in data.items():
            cpu.mem_map(page, 4096, uc.UC_PROT_READ)
            cpu.mem_write(page, contents)
        for page in {slot & ~4095 for slot in slots.values()}:
            cpu.mem_map(page, 4096, uc.UC_PROT_READ)
        for addr, name in self.imports.items():
            self.put(slots[name], addr)
        for addr, size in ((BLOCK_HEAD & ~4095, 4096), (INI, 65536), (STACK - 32768, 65536)):
            cpu.mem_map(addr, size, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        self.put(INI + 0x414, *SEPS, self.text("END"))
        self.put(MACROS + 4, BUCKETS, BUCKETS + 7 * 4)
        cpu.reg_write(X.UC_X86_REG_FPCW, 0x037F)

    def put(self, addr, *values):
        self.cpu.mem_write(addr, struct.pack("<" + "I" * len(values), *values))

    def word(self, addr):
        return struct.unpack("<I", self.cpu.mem_read(addr, 4))[0]

    def alloc(self, contents):
        addr = self.free
        self.free += (len(contents) + 3) & ~3
        assert self.free <= INI + 65536
        self.cpu.mem_write(addr, contents)
        return addr

    def text(self, value):
        return self.alloc(value.encode("ascii") + b"\0")

    def read(self, addr):
        assert addr
        result = bytearray()
        while len(result) < 4096:
            chunk = self.cpu.mem_read(addr, min(256, 4096 - (addr & 4095)))
            if 0 in chunk:
                return bytes(result + chunk[:chunk.index(0)])
            result.extend(chunk)
            addr += len(chunk)
        pytest.fail(f"unterminated string at {addr:#x}")

    def crt(self, name, a, b, c):
        if name == "__imp__strncpy":
            assert a == INI + 0x10 and c == 0x403
            self.cpu.mem_write(a, self.read(b)[:c].ljust(c, b"\0"))
            return a
        if name == "__imp___strcmpi":
            left, right = self.read(a).lower(), self.read(b).lower()
            return (left > right) - (left < right)
        if name == "__imp__isspace":
            return int(a in b" \t\r\n\v\f")
        if name == "__imp__sscanf":
            fmt = self.read(b)
            value = {b"%d": ctypes.c_int32, b"%u": ctypes.c_uint32, b"%f": ctypes.c_float}[fmt]()
            count = SSCANF(self.read(a), fmt, ctypes.byref(value))
            if count == 1:
                self.cpu.mem_write(c, bytes(value))
            return count
        assert name == "__imp__strtok"
        start = a or self.cursor
        if not start:
            return 0
        buf, seps = self.read(start), self.read(b)
        token = buf.lstrip(seps)
        start += len(buf) - len(token)
        self.cursor = 0
        for i, char in enumerate(token):
            if char in seps:
                self.cpu.mem_write(start + i, b"\0")
                self.cursor = start + i + 1
                break
        return start if token else 0

    def call(self, method, *args, this=0, eax=0, edx=0):
        cpu = self.cpu
        self.put(STACK, RETURN, *args)
        cpu.reg_write(X.UC_X86_REG_ESP, STACK)
        cpu.reg_write(X.UC_X86_REG_ECX, this)
        cpu.reg_write(X.UC_X86_REG_EAX, eax)
        cpu.reg_write(X.UC_X86_REG_EDX, edx)
        start = self.code[method][0]
        error = None
        for _ in range(1024):
            cpu.emu_start(start, RETURN, count=50000)
            pc = cpu.reg_read(X.UC_X86_REG_EIP)
            sp = cpu.reg_read(X.UC_X86_REG_ESP)
            if pc == RETURN:
                assert error is None
                assert sp == STACK + 4 + (4 * len(args) if this else 0)
                return cpu.reg_read(X.UC_X86_REG_EAX)
            a, b, c = struct.unpack("<III", cpu.mem_read(sp + 4, 12))
            if pc == THROW:
                if b == INT_ERROR:
                    assert error is None
                    raise ParseError(self.word(a))
                assert b == INI_ERROR and error and a == error[0]
                raise ParseError(error[1], error[2])
            pop = 4
            if pc == BUILD_TABLE:
                self.build_table(a)
                result = 0
            elif pc == FILENAME_ILT:
                assert cpu.reg_read(X.UC_X86_REG_ECX) == INI
                self.put(a, 0)
                result = a
                pop += 4
            elif pc in (TEXT, LINE_NUMBER):
                assert cpu.reg_read(X.UC_X86_REG_ECX) == INI + 0x834
                first, end = self.word(INI + 0x83C), self.word(INI + 0x840)
                offset = 4 if pc == LINE_NUMBER else 0
                result = self.word(first + a * 8 + offset) if first + a * 8 < end else 0
                pop += 4
            elif pc == EXCEPTION:
                error = (a, b, self.read(c))
                result = a
            else:
                assert pc in self.imports, (method, hex(pc))
                result = self.crt(self.imports[pc], a, b, c)
            cpu.reg_write(X.UC_X86_REG_EAX, result & 0xFFFFFFFF)
            start = self.word(sp)
            cpu.reg_write(X.UC_X86_REG_ESP, sp + pop)
        pytest.fail(f"{method} exceeded its call budget")

    def feed(self, *lines):
        # The two external TextFile accessors read these fixture records.
        records = [(self.text(line), i + 1) for i, line in enumerate(lines)]
        start = self.alloc(b"".join(struct.pack("<II", *record) for record in records))
        self.put(INI + 0x83C, start, start + 8 * len(lines))
        # FS:[0] is the SEH chain head on x86.
        self.cpu.mem_map(0, 4096, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        self.put(0, 0xFFFFFFFF)

    def parse(self, method, value, fmt, user=0, initial=0):
        self.cursor = self.text(value)
        size = struct.calcsize("<" + fmt)
        self.cpu.mem_write(OUT - 4, b"\xa5" * (size + 8))
        if initial:
            self.cpu.mem_write(OUT, struct.pack("<" + fmt, initial))
        try:
            self.call("parse" + method, INI, 0, OUT, user)
        finally:
            assert self.cpu.mem_read(OUT - 4, 4) == self.cpu.mem_read(OUT + size, 4) == b"\xa5" * 4
        values = struct.unpack("<" + fmt, self.cpu.mem_read(OUT, size))
        return values[0] if len(values) == 1 else values


@pytest.fixture
def ini(program):
    # Unicorn probes memory with a handled exception during Windows setup.
    quiet = sys.platform == "win32" and faulthandler.is_enabled()
    if quiet:
        faulthandler.disable()
    try:
        return Parser(program)
    finally:
        if quiet:
            faulthandler.enable()


@pytest.mark.parametrize("kind,fmt,low,high", [
    ("Byte", "b", -128, 127), ("UnsignedByte", "B", 0, 255),
    ("Short", "h", -32768, 32767), ("UnsignedShort", "H", 0, 65535),
    ("Int", "i", -2147483648, 2147483647), ("UnsignedInt", "I", 0, 4294967295),
])
def test_integer_widths(ini, kind, fmt, low, high):
    rng = random.Random(103)
    for value in [low, high, 0, 1] + [rng.randint(low, high) for _ in range(24)]:
        assert ini.parse(kind, str(value), fmt) == value
    size = struct.calcsize("<" + fmt)
    if size < 4:
        for value in (low - 1, high + 1):
            with pytest.raises(ParseError) as error:
                ini.parse(kind, str(value), fmt)
            assert error.value.args == (1,)
            assert ini.cpu.mem_read(OUT, size) == b"\xa5" * size


def test_percent_scanner(ini):
    # parsePercentToReal inlines the conversion. Exercise the scanner
    # independently and inspect its positive x87 return value in ST(0).
    ini.call("scanPercentToReal", ini.text("25"))
    top = (ini.cpu.reg_read(X.UC_X86_REG_FPSW) >> 11) & 7
    significand, exponent = ini.cpu.reg_read(X.UC_X86_REG_FP0 + top)
    assert math.ldexp(significand, exponent - 16383 - 63) == pytest.approx(0.25)


def test_scanner_conversions(ini):
    assert ini.parse("Int", "+42suffix", "i") == 42
    assert ini.parse("Real", "-1.25e2", "f") == -125
    assert ini.parse("AngleReal", "180", "f") == pytest.approx(math.pi)
    assert ini.parse("PercentToReal", "12.5%", "f") == pytest.approx(0.125)
    assert ini.parse("SecondsToMillis", "1.0625", "I") == 1062
    assert ini.parse("SecondsToMillis", "0", "I") == 0


@pytest.mark.parametrize("kind,valid,invalid", [
    ("PositiveNonZeroReal", "0.001", "0"),
    ("NonNegativeReal", "0", "-1.5"),
    ("NonPositiveReal", "0", "0.5"),
])
def test_real_sign_checks_store_before_throwing(ini, kind, valid, invalid):
    assert ini.parse(kind, valid, "f") == pytest.approx(float(valid))
    with pytest.raises(ParseError) as error:
        ini.parse(kind, invalid, "f")
    assert error.value.args[0] == 3
    assert struct.unpack("<f", ini.cpu.mem_read(OUT, 4))[0] == float(invalid)


def test_booleans_and_mask_preservation(ini):
    assert ini.parse("Bool", "YeS", "B") == 1
    assert ini.parse("Bool", "nO", "B") == 0
    assert ini.parse("BitInInt32", "yes", "I", 0x80000002, 5) == 0x80000007
    assert ini.parse("BitInInt32", "no", "I", 0x80000002, 0xFFFFFFFF) == 0x7FFFFFFD


@pytest.mark.parametrize("kind,text,fmt,reason", [
    ("Int", "bad", "i", b"signed integer"),
    ("UnsignedInt", "bad", "I", b"unsigned integer"),
    ("Real", "bad", "f", b"floating point"),
    ("Bool", "true", "B", b"boolean"),
    ("Bool", "1", "B", b"boolean"),
    ("Int", " \t=", "i", b"additional data"),
    ("Coord2D", "Y:1 X:2", "ff", b"Expected"),
    ("Coord3D", "X:1 Y:2", "fff", b"additional data"),
    ("ColorInt", "R:1 G:2", "I", b"omit"),
    ("RGBAColorInt", "B:1 G:2 R:3", "iiii", b"expected"),
    ("RGBColor", "R:256 G:2 B:3", "fff", b"out of range"),
    ("ColorInt", "R:1 G:2 B:3 A:-1", "I", b"out of range"),
    ("RGBAColorInt", "R:1 G:-1 B:3", "iiii", b"out of range"),
])
def test_invalid_fields(ini, kind, text, fmt, reason):
    with pytest.raises(ParseError) as error:
        ini.parse(kind, text, fmt)
    code, message = error.value.args
    assert code == 3 and reason in message


def test_ordered_coordinates_and_channels(ini):
    assert ini.parse("ICoord2D", "x:-4 Y:8", "ii") == (-4, 8)
    assert ini.parse("Coord2D", "X:1.5 y:-2", "ff") == (1.5, -2)
    assert ini.parse("Coord3D", "X = 0 Y:2.5 Z:-8", "fff") == (0, 2.5, -8)
    rgb = "r:255 G:127 b:0"
    assert ini.parse("RGBColor", rgb, "fff") == pytest.approx((1, 127 / 255, 0))
    assert ini.parse("RGBAColorInt", rgb, "iiii") == (255, 127, 0, 255)
    assert ini.parse("RGBAColorInt", rgb + " A:0", "iiii") == (255, 127, 0, 0)
    assert ini.parse("ColorInt", rgb, "I") == 0xFFFF7F00
    assert ini.parse("ColorInt", rgb + " A:65", "I") == 0x41FF7F00
    assert ini.call("Rva00850900MakeColor", 0x12, 0x34, 0x56, 0x78) == 0x78123456


def names(ini, count):
    table = ini.alloc(bytes((count + 1) * 4))
    ini.put(table, *(ini.text(f"Item{i}") for i in range(count)))
    return table


def test_index_and_lookup_tables(ini):
    table = names(ini, 257)
    assert ini.parse("IndexList", "ITEM256", "i", table) == 256
    assert ini.parse("ByteSizedIndexList", "item255", "B", table) == 255
    with pytest.raises(ParseError) as error:
        ini.parse("ByteSizedIndexList", "Item256", "B", table)
    assert error.value.args == (1,)
    lookup = ini.alloc(bytes(24))
    ini.put(lookup, ini.text("One"), 91, ini.text("Two"), 0xFFFFFFFE)
    assert ini.parse("LookupList", "tWo", "i", lookup) == -2
    for kind, valid in (("IndexList", table), ("LookupList", lookup)):
        for user, code in ((0, 2), (ini.alloc(bytes(8)), 2), (valid, 3)):
            with pytest.raises(ParseError) as error:
                ini.parse(kind, "missing", "i", user)
            assert error.value.args[0] == code


def test_bit_lists(ini):
    table = names(ini, 32)
    assert ini.parse("BitString32", "item0 item31", "I", table, 6) == 0x80000001
    assert ini.parse("BitString32", "+item1 -item0", "I", table, 5) == 6
    assert ini.parse("BitString32", "None item1", "I", table, 7) == 0
    assert ini.parse("BitString32", "", "I", table, 7) == 7
    for value in ("item1 +item2", "item1 -item0", "+item0 item1", "item1 NONE"):
        with pytest.raises(ParseError) as error:
            ini.parse("BitString32", value, "I", table)
        assert error.value.args[0] == 2
    for width, fmt in ((8, "B"), (16, "H")):
        kind = f"BitString{width}"
        assert ini.parse(kind, f"Item{width - 1}", fmt, table) == 1 << (width - 1)
        with pytest.raises(ParseError) as error:
            ini.parse(kind, f"Item{width}", fmt, table)
        assert error.value.args == (1,)


def test_token_cursor_and_eof(ini):
    assert ini.call("isEOF", this=INI) & 255 == 0
    ini.cpu.mem_write(INI + 0x42C, b"\x01")
    assert ini.call("isEOF", this=INI) & 255 == 1
    assert ini.call("getSepsPercent", this=INI) == SEPS[1]
    ini.cursor = ini.text("= \tFirst  25%rest\n")
    assert ini.read(ini.call("getNextToken", 0, this=INI)) == b"First"
    assert ini.read(ini.call("getNextToken", SEPS[1], this=INI)) == b"25"
    assert ini.read(ini.call("getNextTokenOrNull", 0, this=INI)) == b"rest"
    assert ini.call("getNextTokenOrNull", 0, this=INI) == 0
    with pytest.raises(ParseError) as error:
        ini.call("getNextTokenPreprocess", 0, this=INI)
    assert error.value.args[0] == 3


def test_macro_lookup_and_numeric_bypass(ini):
    # The macro table holds hashes and StringBase buffers. Force a bucket
    # collision before a hit so a lookup must follow the node chain.
    key = ini.text("ABC")
    h = (1 << 1) ^ (1 << 3) ^ (1 << 6)
    assert ini.call("Rva00850790Hash", key) == h
    buf = ini.alloc(bytes(8) + b"47\0")
    node = ini.alloc(struct.pack("<III", 0, h, buf))
    head = ini.alloc(struct.pack("<III", node, h + 7, 0))
    ini.put(BUCKETS + h % 7 * 4, head)
    ini.cursor = key
    assert ini.call("getNextTokenPreprocess", 0, this=INI) == buf + 8
    assert ini.parse("Int", "ABC", "i") == 47
    other = ini.text("Unknown")
    assert ini.call("preprocessMacro", other) == other
    digit = ini.text("1ABC")
    numeric = ini.call("Rva00850790Hash", digit)
    ini.put(BUCKETS + numeric % 7 * 4, node)
    ini.put(node + 4, numeric)
    assert ini.call("preprocessMacro", digit) == digit


def test_filename_and_end_marker(ini):
    assert not ini.call("isValidINIFilename", 0) & 255
    for name in ("ini", "map.INI", "mini", "dir/file.InI"):
        assert ini.call("isValidINIFilename", ini.text(name)) & 255
    for name in ("", "in", "x.ini.bak", "file.ini "):
        assert not ini.call("isValidINIFilename", ini.text(name)) & 255
    assert not ini.call("isEndOfBlock", 0) & 255
    # Retail requires at least one whitespace byte after End.
    for value in ("End\n", "\tEND  \r\n", "End", "", "endless", " End x", "Other "):
        ptr = ini.text(value)
        assert bool(ini.call("isEndOfBlock", ptr) & 255) == (value in ("End\n", "\tEND  \r\n"))
        assert ini.read(ptr) == value.encode("ascii")


def test_multi_field_capacity(ini):
    multi = ini.alloc(bytes(0x84))
    for i in range(16):
        assert ini.call("getCount", this=multi) == i
        ini.call("add", OUT + 16 * i, i * 7, this=multi)
        assert ini.call("getNthFieldParse", i, this=multi) == OUT + 16 * i
        assert ini.call("getNthExtraOffset", i, this=multi) == i * 7
    with pytest.raises(ParseError) as error:
        ini.call("add", OUT, 0, this=multi)
    assert error.value.args == (1,)
    assert ini.call("getCount", this=multi) == 16


def test_block_and_field_selection(ini):
    key = ini.text("Entry")
    other = ini.text("entry")
    assert ini.call("findBlockParse", key) == 0
    last = ini.alloc(struct.pack("<III", 0, key, 123))
    first = ini.alloc(struct.pack("<III", last, ini.text("First"), 234))
    ini.put(BLOCK_HEAD, first)
    assert ini.call("Rva00850720First") == first
    assert ini.call("Rva00850730Next", this=first) == last
    assert ini.call("Rva00850740Token", this=last) == key
    assert ini.call("Rva00850750Parse", this=last) == 123
    assert ini.call("findBlockParse", key) == 123
    assert ini.call("findBlockParse", other) == 0

    # MSVC passes this static helper's table in EAX and userData in EDX.
    table = ini.alloc(struct.pack("<8I", key, 123, 42, 4, 0, 234, 0, 8))

    def find(token):
        return ini.call("findFieldParse", token, OUT, eax=table, edx=OUT + 4)

    assert find(ini.text("Entry")) == 123
    assert (ini.word(OUT), ini.word(OUT + 4)) == (4, 42)
    assert find(other) == 234
    assert (ini.word(OUT), ini.word(OUT + 4)) == (8, other)
    ini.put(table + 20, 0)
    assert find(other) == 0


def field(ini, name, kind, offset=0, user=0):
    return ini.alloc(struct.pack("<4I", ini.text(name), ini.code["parse" + kind][0],
                                 user, offset) + bytes(16))


def test_line_length_and_eof(ini):
    ini.feed("A" * 1100, "last")
    assert ini.call("getNumLines", this=INI + 0x834) == 2
    assert ini.call("size", this=INI + 0x83C) == 2
    assert ini.call("getLineNum", this=INI) == 1
    ini.call("readLine", this=INI)
    assert ini.read(INI + 0x10) == b"A" * 0x403
    assert ini.call("getLineNum", this=INI) == 2
    ini.call("readLine", this=INI)
    assert ini.read(INI + 0x10) == b"last"
    assert ini.call("isEOF", this=INI) & 255 == 0
    ini.call("readLine", this=INI)
    assert ini.read(INI + 0x10) == b""
    assert ini.call("isEOF", this=INI) & 255 == 1


def test_single_table_block(ini):
    ini.feed(" ", "Value = -32", "Value=42", "eNd", "Value = 99")
    ini.call("initFromINI", OUT, field(ini, "Value", "Int"), this=INI)
    assert ini.word(OUT) == 42
    assert ini.word(INI + 0xC) == 4
    assert ini.word(0) == 0xFFFFFFFF


def test_table_builder_callback(ini):
    ini.feed("Count = 57", "End")
    table = field(ini, "Count", "Int")

    def populate(multi):
        assert ini.cpu.mem_read(multi, 0x84) == bytes(0x84)
        ini.put(multi, table)
        ini.put(multi + 0x80, 1)

    ini.build_table = populate
    ini.call("initFromINIMultiProc", OUT, BUILD_TABLE, this=INI)
    assert ini.word(OUT) == 57


def test_multi_table_block(ini):
    ini.feed("Enabled = yes", "Value = 75%", "End")
    multi = ini.alloc(bytes(0x84))
    ini.call("add", field(ini, "Enabled", "BitInInt32", user=8), 0, this=multi)
    ini.call("add", field(ini, "Value", "PercentToReal", offset=4), 4, this=multi)
    ini.put(OUT, 1, 0xA5A5A5A5, 0)
    ini.call("initFromINIMulti", OUT, multi, this=INI)
    assert struct.unpack("<IIf", ini.cpu.mem_read(OUT, 12)) == (9, 0xA5A5A5A5, 0.75)


@pytest.mark.parametrize("line,instance,code,reason", [
    ("End", 0, 1, b"Invalid parameters"),
    ("value = 1", OUT, 5, b"Unknown field"),
    ("Value = 1", OUT, 4, b"Missing"),
])
def test_block_errors(ini, line, instance, code, reason):
    ini.feed(line)
    with pytest.raises(ParseError) as error:
        ini.call("initFromINI", instance, field(ini, "Value", "Int"), this=INI)
    assert error.value.args[0] == code and reason in error.value.args[1]
