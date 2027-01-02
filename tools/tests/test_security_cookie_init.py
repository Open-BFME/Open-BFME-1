"""Link-only controls for the original ATL cookie source and its CRT consumer."""
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import link_cycle

SOURCE = build.ROOT / "game/Libraries/Source/CRT/VS2003/security_cookie_init.cpp"
DEFAULT_COOKIE = bytes.fromhex("4ee640bb")


@pytest.fixture
def cookie_dir():
    if sys.platform != "win32" and not shutil.which("wine"):
        pytest.skip("requires committed MSVC/Wine toolchain")
    # compiler_command requires both input and output paths under the checkout.
    work = build.ROOT / "build"
    work.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work, prefix="cookie-") as path:
        yield Path(path)


@pytest.fixture
def cookie_objects(cookie_dir):
    tmp_path = cookie_dir
    root = build.vc71_root()
    env = build.compiler_environment(root)

    def compile_source(source, obj):
        command, compiler_env = build.compiler_command(source, obj)
        obj.with_suffix(".compile-command.json").write_text(json.dumps(command, indent=2) + "\n")
        result = subprocess.run(command, env=compiler_env, capture_output=True, text=True,
                                errors="replace", timeout=30)
        obj.with_suffix(".compile.log").write_text(result.stdout + result.stderr)
        assert result.returncode == 0, result.stdout + result.stderr
        return obj

    provider = compile_source(SOURCE, tmp_path / "provider.obj")
    driver_source = tmp_path / "driver.cpp"
    driver_source.write_text(
        '// cl: /DNDEBUG /MD\n'
        'extern "C" unsigned long __security_cookie;\n'
        'extern "C" void __cdecl __security_init_cookie();\n'
        'extern "C" void __fastcall __security_check_cookie(unsigned long);\n'
        'extern "C" __declspec(dllexport) unsigned long *cookie_address() {\n'
        ' return &__security_cookie; }\n'
        'extern "C" __declspec(dllexport) void cookie_initialize() {\n'
        ' __security_init_cookie(); }\n'
        'extern "C" __declspec(dllexport) void cookie_check(unsigned long value) {\n'
        ' __security_check_cookie(value); }\n')
    driver = compile_source(driver_source, tmp_path / "driver.obj")
    duplicate_source = tmp_path / "duplicate.cpp"
    duplicate_source.write_text(
        '// cl: /DNDEBUG /MD\n'
        'extern "C" { unsigned long __security_cookie = 0xBB40E64E; }\n')
    duplicate = compile_source(duplicate_source, tmp_path / "duplicate.obj")
    libraries = link_cycle.runtime_libraries() + [root / "Vc7/PlatformSDK/Lib/Kernel32.Lib"]
    original = {str(p): hashlib.sha256(p.read_bytes()).hexdigest() for p in libraries}

    def link(label, objects, base=0x400000, runtime=True, sources=()):
        extra = [compile_source(src, tmp_path / (src.stem + ".obj")) for src in sources]
        output = tmp_path / (label + ".dll")
        command = [str(root / "Vc7/bin/link.exe"), "/NOLOGO", "/DLL", "/NOENTRY",
                   "/NODEFAULTLIB", "/MACHINE:X86", "/OPT:NOREF", "/OPT:NOICF",
                   f"/BASE:{base}", "/OUT:" + build.wine_path(output),
                   "/MAP:" + build.wine_path(output.with_suffix(".map"))]
        command += [build.wine_path(p) for p in [*objects, *extra]]
        command += [build.wine_path(p) for p in libraries] if runtime else []
        if sys.platform != "win32":
            command.insert(0, "wine")
        output.with_suffix(".link-command.json").write_text(json.dumps(command, indent=2) + "\n")
        result = subprocess.run(command, env=env, capture_output=True, text=True,
                                errors="replace", timeout=30)
        output.with_suffix(".link.log").write_text(result.stdout + result.stderr)
        assert not any(arg.upper().startswith(("/FORCE", "/ALTERNATENAME")) for arg in command)
        return result, output

    yield provider, driver, duplicate, link
    assert original == {str(p): hashlib.sha256(p.read_bytes()).hexdigest() for p in libraries}


@pytest.mark.parametrize("base", [0x400000, 0x10000000])
def test_security_cookie_source_owns_data_and_native_crt_consumer(cookie_objects, base):
    import pefile
    provider, driver, _, link = cookie_objects
    result, output = link(f"positive-{base:x}", [provider, driver], base)
    assert result.returncode == 0, result.stdout + result.stderr
    mapped = output.with_suffix(".map").read_text(errors="replace")
    cookie = next(line for line in mapped.splitlines() if re.search(r"\s___security_cookie\s", line))
    initializer = next(line for line in mapped.splitlines() if re.search(r"\s___security_init_cookie\s", line))
    check = next(line for line in mapped.splitlines() if "@__security_check_cookie@4" in line)
    assert "provider.obj" in cookie and "provider.obj" in initializer
    assert "secchk.obj" in check
    address = int(cookie.split()[2], 16)
    with pefile.PE(str(output)) as pe:
        assert pe.get_data(address - base, 4) == DEFAULT_COOKIE
        assert pe.OPTIONAL_HEADER.ImageBase == base
        assert pe.OPTIONAL_HEADER.AddressOfEntryPoint == 0


def test_security_cookie_requires_an_explicit_provider(cookie_objects):
    _, driver, _, link = cookie_objects
    result, _ = link("missing", [driver], runtime=False)
    assert result.returncode != 0
    assert "__security_cookie" in result.stdout + result.stderr
    assert "__security_init_cookie" in result.stdout + result.stderr


@pytest.mark.parametrize("base", [0x400000, 0x10000000])
def test_source_cookie_check_uses_source_reporter(cookie_objects, base):
    import pefile
    provider, driver, _, link = cookie_objects
    sources = [SOURCE.with_name("security_cookie_check.cpp"),
               SOURCE.with_name("security_cookie_report.cpp")]
    result, output = link("source-check", [provider, driver], base, sources=sources)
    assert result.returncode == 0, result.stdout + result.stderr
    rows = output.with_suffix(".map").read_text(errors="replace").splitlines()

    def address(name, owner):
        row, = [line.split() for line in rows if name in line.split()]
        assert owner in row
        return int(row[2], 16)

    cookie = address("___security_cookie", "provider.obj")
    check = address("@__security_check_cookie@4", "security_cookie_check.obj")
    report = address("_report_failure", "security_cookie_report.obj")
    with pefile.PE(str(output)) as image:
        assert image.OPTIONAL_HEADER.ImageBase == base
        code = image.get_data(check - base, 14)
    # Check both actual link targets, including the relative tail jump.
    assert code[:2] == b"\x3b\x0d"
    assert int.from_bytes(code[2:6], "little") == cookie
    assert code[6:10] == b"\x75\x01\xc3\xe9"
    assert check + len(code) + int.from_bytes(code[10:], "little", signed=True) == report


def test_published_native_crt_already_provides_the_symbols(cookie_objects):
    _, driver, _, link = cookie_objects
    result, output = link("archive-control", [driver])
    assert result.returncode == 0, result.stdout + result.stderr
    mapped = output.with_suffix(".map").read_text(errors="replace")
    cookie = next(line for line in mapped.splitlines() if re.search(r"\s___security_cookie\s", line))
    initializer = next(line for line in mapped.splitlines() if re.search(r"\s___security_init_cookie\s", line))
    assert "seccook.obj" in cookie and "seccinit.obj" in initializer
    assert "provider.obj" not in cookie + initializer


def test_security_cookie_duplicate_strong_owner_is_rejected(cookie_objects):
    provider, driver, duplicate, link = cookie_objects
    result, _ = link("duplicate", [provider, driver, duplicate])
    assert result.returncode != 0
    assert "LNK2005" in result.stdout + result.stderr
    assert "__security_cookie" in result.stdout + result.stderr


def test_source_cookie_check_carries_the_native_initializer_entry(cookie_objects):
    """secchk.obj also holds the one pointer that makes startup set the cookie."""
    import struct

    import pefile
    from coffar import read_archive
    from reloc_ledger import parse_coff

    provider, driver, _, link = cookie_objects
    sources = [SOURCE.with_name("security_cookie_check.cpp"),
               SOURCE.with_name("security_cookie_report.cpp")]
    result, output = link("source-entry", [provider, driver], sources=sources)
    assert result.returncode == 0, result.stdout + result.stderr

    def entry(data):
        sections, symbols = parse_coff(data)
        section, = [s for s in sections if s["name"] == ".CRT$XCAA"]
        named = [(s["name"], s["storage"], s["value"]) for s in symbols.values()
                 if s["section"] == section["number"] and not s["name"].startswith(".")]
        targets = [(where, symbols[index]["name"], kind) for where, index, kind in section["relocs"]]
        return section["size"], section["flags"], section["body"], targets, named

    archive = build.vc71_root() / "Vc7" / "lib" / "msvcrt.lib"
    native, = [body for name, body in read_archive(archive) if name.lower().endswith("dll_obj\\secchk.obj")]
    ours = entry((output.parent / "security_cookie_check.obj").read_bytes())
    assert ours == entry(native)
    assert ours == (4, 0xC0300040, bytes(4), [(0, "___security_init_cookie", 6)], [("_init_cookie", 3, 0)])

    # Nothing calls the initializer in this link but the driver's export, which
    # reaches it with a relative call. The entry is its only absolute pointer.
    mapped = output.with_suffix(".map").read_text(errors="replace")
    initializer = next(line for line in mapped.splitlines() if re.search(r"\s___security_init_cookie\s", line))
    pointer = struct.pack("<I", int(initializer.split()[2], 16))
    with pefile.PE(str(output)) as image:
        found = [section.Name.rstrip(b"\0").decode() for section in image.sections
                 if pointer in section.get_data()]
        assert sum(section.get_data().count(pointer) for section in image.sections) == 1
    assert found and not found[0].startswith(".text")
