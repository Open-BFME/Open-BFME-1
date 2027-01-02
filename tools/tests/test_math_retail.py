"""Run every public Math export in retail and in an independently linked client.

Use the project's verified PE/ILT reader and diffexec image loader. These are
two separate x86 machines. No game code runs on the host. Calls internal to
either image run normally, including the x87 conversion helper. The only
external services are Debug stream capture and the two imported CRT functions.
"""
import faulthandler
import math
import os
import random
import re
import shutil
import struct
import sys
import tempfile
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import component_link as component
import diffexec
import link_census
import targets

X = diffexec.X
uc = diffexec.unicorn
DATA = diffexec.HEAP
STACK = diffexec.ESP0
RETURN = diffexec.MAGIC
STREAM = DATA + 0x400
VTABLE = DATA + 0x500
SLOTS = diffexec.PHANTOM
TYPES = frozenset("""
    Coord2D Coord2DBase Coord3D Coord3DBase ICoord2D ICoord2DBase ICoord3D
    Region2D Region3D IRegion2D IRegion3D Matrix4D RealRange
""".split())
TRIG = {f"?{name}@@YAMM@Z" for name in "Sin Cos Tan ASin ACos deg2rad rad2deg".split()}
CASES = 8


def math_exports(target):
    """Select by direct class ownership or exact free operator signature."""
    names = set(TRIG)
    streams = {"??6@YAAAVDebug@@AAV0@AB" + key + typ + "@@@Z"
               for key, group in (("V", "Coord2D Coord3D"),
                                  ("U", "ICoord2DBase ICoord3D Region2D Region3D IRegion2D "
                                        "IRegion3D RealRange"))
               for typ in group.split()}
    names.update(streams)
    result = {}
    for entry in target.exports:
        name = entry.name or ""
        prefix, _, signature = name.partition("@@")
        owner = re.sub(r"^\?\?(?:_0|[A-Z0-9])", "", prefix.rsplit("@", 1)[-1])
        if name not in names and not (owner in TYPES and signature.startswith(("Q", "S"))):
            continue
        assert entry.forwarder is None and name not in result, name
        result[name] = target.image_base + target.follow_ilt(entry.rva)
    assert names <= result.keys()
    assert len(result.keys() - names) == 187
    assert len(set(result.values())) == len(result) == 203
    return result


def linked_entries(mapfile, expected):
    result = {}
    for line in mapfile.read_text(errors="replace").splitlines():
        fields = line.split()
        if len(fields) >= 4 and fields[1] in expected:
            assert fields[1] not in result, line
            result[fields[1]] = int(fields[2], 16)
    assert result.keys() == expected.keys()
    assert len(set(result.values())) == len(expected)
    return result


def signature(name):
    """Small subset of MSVC 7.1 x86 signatures present in Math. Reject new shapes."""
    if name.startswith("??6@"):
        return "ref", ["stream", "ptr"], False
    if name in TRIG:
        return "float", ["M"], False
    if name.startswith("?crossProduct@"):
        return "void", ["ptr", "ptr", "ptr"], False
    sig = name.split("@@", 1)[1]
    match = re.fullmatch(r"Q[AB]E(@|X|M|H|_N|AA[UV]\w+@+)(.*)Z", sig)
    assert match, name
    ret, args = match.groups()
    kind = {"@": "void" if name.startswith("??1") else "ref", "X": "void",
            "M": "float", "H": "int", "_N": "bool"}.get(ret, "ref")
    params = []
    while args not in ("X", "", "@"):
        token = re.match(r"[AP][AB][UV]\w+@+|[0-9]|[HM]|_N", args)
        assert token, (name, args)
        arg = token.group()
        params.append(arg if arg in ("H", "M", "_N") else "ptr")
        args = args[token.end():]
    return kind, params, True


def word(value):
    return struct.pack("<I", value & 0xffffffff)


def inputs(name, params, case):
    # Four separate 64-byte objects cover even Matrix4D. Initialize all
    # bytes so both unchanged and accidentally overwritten fields are visible.
    rng = random.Random(0x4D415448 + case)
    integers = any(t in name for t in ("ICoord", "IRegion"))
    values = [rng.randint(-12, 12) for _ in range(64)]
    if not case:
        values[:16] = [2, 1, 0, 3, 0, 4, 2, -5, 0, 0, -1, 7, 0, 0, 0, 1]
    if "Region" in name:
        values[:6] = [-10, -8, -6, 7, 8, 9] if "3D" in name else [-10, -8, 7, 8, 0, 0]
        if case in (1, 2, 3):
            values[16:19] = {1: [0, 0, 0], 2: [7, 0, 0], 3: [0, 0, 10]}[case]
    if case == 1 and name.startswith(("??8", "??9", "?equals@", "?IsExactlyEqualTo@")):
        values[16:48] = values[:16] * 2
    if case == 4:
        values[:16] = [0] * 16
    if case == 5 and name.startswith(("?Normalize", "?normalize", "?length@Coord")):
        values[:3] = [-0.0, 0.0, 7.0 if "Normalize2D" in name else -0.0]
    if case == 6 and name.startswith(("?Normalize", "?normalize", "?length@Coord")):
        values[:3] = [1.0e-15, 0.0, 0.0]
    if case == 7 and name.startswith(("?Normalize", "?normalize", "?length@Coord")):
        values[:3] = [float("inf"), 1.0, -2.0]
    data = struct.pack("<64i" if integers else "<64f", *values)
    args = bytearray()
    for i, param in enumerate(params):
        if param == "ptr":
            self_assignment = case == 7 and name.startswith("??4") and params == ["ptr"]
            args += word(DATA if self_assignment else DATA + 64 * (i + 1))
        elif param == "stream":
            args += word(STREAM)
        elif param == "M":
            samples = (-0.75, 0.125, 0.5, 1.0, -1.0, 0.25, -0.5, 0.875)
            args += struct.pack("<f", samples[(case + i) % len(samples)])
        elif param == "_N":
            args += word(case % 2)
        else:
            args += word(rng.randint(-512, 512))
    return data, bytes(args)


class Machine:
    def __init__(self, path):
        image = diffexec.Image.from_pe(path)
        self.mu = mu = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
        # As in test_diffexec, Unicorn handles a first-chance exception
        # probing its first mapping on Windows. Restore before execution.
        probe = sys.platform == "win32" and faulthandler.is_enabled()
        if probe:
            faulthandler.disable()
        try:
            mu.mem_map(image.base, image.size, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        finally:
            if probe:
                faulthandler.enable()
        mu.mem_write(image.base, image.emulation_bytes())
        self.imports = image.stub_of
        mu.mem_map(DATA, 0x1000)
        mu.mem_map(STACK - 0x8000, 0x10000)
        mu.mem_map(RETURN, diffexec.REGION_END - RETURN)
        mu.mem_write(STREAM, word(VTABLE))
        mu.mem_write(VTABLE, b"".join(word(SLOTS + 16 * i) for i in range(20)))
        mu.hook_add(uc.UC_HOOK_CODE, self.service, None, diffexec.IMPORTS, diffexec.REGION_END - 1)
        mu.reg_write(X.UC_X86_REG_FPCW, 0x027f)
        self.initial = mu.context_save()

    def st0(self):
        top = (self.mu.reg_read(X.UC_X86_REG_FPSW) >> 11) & 7
        return X.UC_X86_REG_FP0 + top

    def service(self, mu, address, size, user_data):
        sp = mu.reg_read(X.UC_X86_REG_ESP)
        ret, arg = struct.unpack("<II", mu.mem_read(sp, 8))
        if address in self.imports:
            # Both versions import the same CRT operations on the x87 stack.
            fn = self.imports[address]
            operation = {"msvcr71.dll!_CIacos": math.acos, "msvcr71.dll!_CIasin": math.asin}[fn]
            mantissa, exponent = mu.reg_read(self.st0())
            self.events.append((fn, mantissa, exponent))
            x = math.ldexp(mantissa, (exponent & 0x7fff) - 16383 - 63)
            y = operation(-x if exponent & 0x8000 else x)
            fraction, power = math.frexp(abs(y))
            bits = (power + 16382 if y else 0) | (0x8000 if y < 0 else 0)
            mu.reg_write(self.st0(), (int(fraction * (1 << 64)), bits))
            sp += 4
        else:
            slot, remainder = divmod(address - SLOTS, 16)
            # MSVC groups overloaded virtuals in reverse declaration order.
            # Retail calls +20h (float), +30h (unsigned), +34h (int), +38h (string).
            assert not remainder and slot in (8, 12, 13, 14)
            assert mu.reg_read(X.UC_X86_REG_ECX) == STREAM
            if slot == 14:
                arg = bytes(mu.mem_read(arg, 16)).split(b"\0", 1)[0]
            self.events.append((slot, arg))
            mu.reg_write(X.UC_X86_REG_EAX, STREAM)
            sp += 8
        mu.reg_write(X.UC_X86_REG_ESP, sp)
        mu.reg_write(X.UC_X86_REG_EIP, ret)

    def run(self, address, kind, member, data, args):
        mu = self.mu
        mu.context_restore(self.initial)
        self.events = []
        mu.mem_write(DATA, data)
        mu.mem_write(STACK - 0x1000, bytes(0x1100))
        mu.mem_write(STACK, word(RETURN) + args)
        mu.reg_write(X.UC_X86_REG_ESP, STACK)
        mu.reg_write(X.UC_X86_REG_ECX, DATA if member else 0)
        mu.emu_start(address, RETURN, count=10000)
        assert mu.reg_read(X.UC_X86_REG_EIP) == RETURN
        assert mu.reg_read(X.UC_X86_REG_ESP) == STACK + 4 + (len(args) if member else 0)
        result = None
        if kind == "float":
            result = mu.reg_read(self.st0())
        elif kind != "void":
            result = mu.reg_read(X.UC_X86_REG_EAX)
            if kind == "bool":
                result &= 0xff
        return result, bytes(mu.mem_read(DATA, len(data))), tuple(self.events)


def observe(machine, address, name, case):
    kind, params, member = signature(name)
    data, args = inputs(name, params, case)
    try:
        return machine.run(address, kind, member, data, args)
    except Exception as exc:
        raise AssertionError(f"{name} case {case} failed to execute") from exc


def compare_math(target, exe, mapfile):
    original = math_exports(target)
    rebuilt = linked_entries(mapfile, original)
    retail = Machine(target.image_path)
    client = Machine(exe)
    assert {name.partition("!")[0] for name in client.imports.values()} == {"kernel32.dll", "msvcr71.dll"}
    # Controls with the same ABI and different behavior for each channel.
    for channel, left, right in (
        (0, "?GetLength@Coord2D@@QBEMXZ", "?GetLengthSqrd@Coord2D@@QBEMXZ"),
        (1, "?SetXAxis@Coord3D@@QAEAAV1@XZ", "?SetYAxis@Coord3D@@QAEAAV1@XZ"),
        (2, "??6@YAAAVDebug@@AAV0@ABVCoord2D@@@Z", "??6@YAAAVDebug@@AAV0@ABVCoord3D@@@Z"),
    ):
        baseline = observe(retail, original[left], left, 0)
        other = observe(client, rebuilt[right], left, 0)
        assert baseline[channel] != other[channel], (left, right)

    for name in sorted(original):
        for case in range(CASES):
            expected = observe(retail, original[name], name, case)
            actual = observe(client, rebuilt[name], name, case)
            assert actual == expected, (name, case)
            if name.startswith("??6@"):
                assert expected[0] == STREAM and expected[2]
            if name == "?Inverse@Matrix4D@@QAEMXZ" and case == 0:
                assert struct.unpack_from("<16f", expected[1]) == (
                    0.5, -0.125, -0.25, 0.375, 0, 0.25, -0.5, -2.25, 0, 0, -1, -7, 0, 0, 0, 1)
    print(f"Math retail comparison passed for {len(original)} symbols, {CASES} cases each")


def test_math_retail():
    vc = Path(os.environ.get("VC71_ROOT", build.DEFAULT_VC71_ROOT))
    if not build.EXE.is_file() or not (vc / "Vc7/bin/link.exe").is_file():
        pytest.skip("requires the retail game and MSVC 7.1")
    if sys.platform != "win32" and not shutil.which("wine"):
        pytest.skip("requires Wine on non-Windows hosts")
    spec = component.COMPONENTS["math"]
    objects, stale = component.ensure_objects(component.rows_for(spec["sources"]))
    assert not stale
    component.OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=component.OUT) as tmp:
        out = Path(tmp)
        # Keep even the empty special members for individual calls. Only
        # the test client disables inlining. Library objects are unchanged.
        archive = out / "math.lib"
        component.make_archive(objects, archive)
        driver = component.compile_driver("math", spec, out, no_inline=True)
        assert not link_census.comdat_conflicts(objects + [driver])
        code, log, exe, mapfile = component.link([archive], driver, out, no_icf=True, keep_unreferenced=True)
        assert not code and "warning LNK" not in log, log
        assert not component.archive_owners(component.map_publics(mapfile), archive, objects)
        compare_math(targets.load_target("game"), exe, mapfile)
