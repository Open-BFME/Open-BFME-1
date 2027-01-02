"""Run library calls in separate retail and component_link x86 images."""
import faulthandler
import os
from pathlib import Path
import shutil
import struct
import sys
import tempfile

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import component_link as component
import diffexec
import targets

uc = diffexec.unicorn
X = diffexec.X
DATA = diffexec.HEAP


def word(value):
    return struct.pack("<I", value & 0xffffffff)


class Machine:
    def __init__(self, path, entries):
        self.entries = entries
        image = diffexec.Image.from_pe(path)
        self.mu = mu = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
        # Unicorn probes its first mapping with a handled exception on Windows.
        probe = sys.platform == "win32" and faulthandler.is_enabled()
        if probe:
            faulthandler.disable()
        try:
            mu.mem_map(image.base, image.size)
        finally:
            if probe:
                faulthandler.enable()
        mu.mem_write(image.base, image.emulation_bytes())
        mu.mem_map(DATA, diffexec.HEAP_SIZE)
        mu.mem_map(diffexec.STACK_LO, diffexec.STACK_HI - diffexec.STACK_LO)
        mu.mem_map(diffexec.MAGIC, diffexec.REGION_END - diffexec.MAGIC)
        mu.reg_write(X.UC_X86_REG_FPCW, 0x027f)
        self.initial = mu.context_save()
        self.services = image.stub_of.copy()
        self.live = {}
        self.cursor = DATA + 0x10000
        mu.hook_add(uc.UC_HOOK_CODE, self.service, None, diffexec.IMPORTS, diffexec.REGION_END - 1)

    def write(self, address, data):
        self.mu.mem_write(address, data)

    def uint(self, address):
        return int.from_bytes(self.read(address, 4), "little")

    def service(self, mu, address, size, user_data):
        # Only supply the imported runtime services used by these calls.
        sp = mu.reg_read(X.UC_X86_REG_ESP)
        ret, a, b, n = struct.unpack("<4I", self.read(sp, 16))
        name = self.services[address]
        if name in ("msvcr71.dll!calloc", "msvcr71.dll!malloc", "msvcr71.dll!realloc"):
            result = self.cursor
            size = a * b if name.endswith("!calloc") else a
            if name.endswith("!realloc"):
                size = b
            self.cursor += (size + 15) & ~15
            assert self.cursor <= DATA + diffexec.HEAP_SIZE
            self.live[result] = size
            self.write(result, bytes(size) if name.endswith("!calloc") else b"\xcd" * size)
            if name.endswith("!realloc") and a:
                self.write(result, self.read(a, min(self.live.pop(a), size)))
        elif name == "msvcr71.dll!_setjmp3":
            # Successful protected Lua calls take only setjmp's first return.
            # A longjmp or other exception service is deliberately unsupported.
            result = 0
        elif name == "msvcr71.dll!iscntrl":
            result = int(a < 32 or a == 127)
        elif name in ("msvcr71.dll!isalpha", "msvcr71.dll!isalnum", "msvcr71.dll!isdigit"):
            # C locale for the Lua lexer. EOF never belongs to a class.
            char = bytes([a]) if a <= 255 else b""
            result = int(getattr(char, name.split("!")[1])())
        elif name == "msvcr71.dll!free":
            if a:
                self.live.pop(a)
            if not self.live:
                self.cursor = DATA + 0x10000
            result = 0
        elif name == "msvcr71.dll!memcpy":
            self.write(a, self.read(b, n))
            result = a
        elif name == "msvcr71.dll!memset":
            self.write(a, bytes([b & 255]) * n)
            result = a
        else:
            raise AssertionError(f"unexpected service {name}")
        mu.reg_write(X.UC_X86_REG_EAX, result)
        mu.reg_write(X.UC_X86_REG_ESP, sp + 4)
        mu.reg_write(X.UC_X86_REG_EIP, ret)

    def read(self, address, size):
        return bytes(self.mu.mem_read(address, size))

    def string(self, address):
        for size in range(1024):
            if self.read(address + size, 1) == b"\0":
                return self.read(address, size)
        raise AssertionError(f"unterminated string at {address:#x}")

    def call(self, name, *args):
        mu = self.mu
        mu.context_restore(self.initial)
        mu.mem_write(diffexec.ESP0, word(diffexec.MAGIC) + b"".join(map(word, args)))
        mu.reg_write(X.UC_X86_REG_ESP, diffexec.ESP0)
        mu.emu_start(self.entries[name], diffexec.MAGIC, count=1_000_000)
        assert mu.reg_read(X.UC_X86_REG_EIP) == diffexec.MAGIC, name
        assert mu.reg_read(X.UC_X86_REG_ESP) == diffexec.ESP0 + 4, name
        return mu.reg_read(X.UC_X86_REG_EAX)


def machines(library, names, *, driver_data=None):
    """Require one matched retail row and its corresponding linked object per API."""
    vc = Path(os.environ.get("VC71_ROOT", build.DEFAULT_VC71_ROOT))
    if not build.EXE.is_file() or not (vc / "Vc7/bin/link.exe").is_file():
        pytest.skip("requires the retail game and MSVC 7.1")
    if sys.platform != "win32" and not shutil.which("wine"):
        pytest.skip("requires Wine on non-Windows hosts")
    diffexec.require_unicorn()
    target = targets.load_target("game")
    target.verify_hash()
    spec = component.COMPONENTS[library]
    rows = component.rows_for(spec["sources"])
    selected = [r for r in rows if r["name"] in names]
    assert sorted(r["name"] for r in selected) == sorted(names)
    original = {r["name"]: target.image_base + int(r["target_rva"], 16) for r in selected}
    owners = {r["name"]: build.row_object(r).name for r in selected}
    objects, stale = component.ensure_objects(rows + component.data_only_sources(spec["sources"], rows))
    assert not stale
    if driver_data:
        original.update(driver_data)
    component.OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=component.OUT) as tmp:
        out = Path(tmp)
        libs = None
        if spec.get("source_owned_imports"):
            import import_binding
            libs, _ = import_binding.scoped_import_libraries(
                component.default_libraries(), objects, out / "source_owned_imports")
        driver = component.compile_driver(library, spec, out)
        if driver_data:
            owners.update(dict.fromkeys(driver_data, driver.name))
        code, log, exe, mapfile = component.link(
            objects, driver, out, no_icf=True, keep_unreferenced=True,
            entry=spec.get("entry"), libs=libs)
        assert not code and "warning LNK" not in log, log
        linked = {}
        for line in mapfile.read_text(errors="replace").splitlines():
            fields = line.split()
            if len(fields) >= 4 and fields[1] in owners:
                name = fields[1]
                assert name not in linked and fields[-1] == owners[name], line
                linked[name] = int(fields[2], 16)
        assert linked.keys() == original.keys()
        return Machine(target.image_path, original), Machine(exe, linked)
