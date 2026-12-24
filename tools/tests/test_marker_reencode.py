"""tools/marker_reencode.py rewrites the listed marker functions and nothing else."""
import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import marker_reencode as M


def make_object(path, name, code):
    """A minimal COFF object holding one function in a section of its own."""
    strings = name.encode() + b"\0"
    header = struct.pack("<HHIIIHH", 0x14C, 1, 0, 60 + len(code), 3, 0, 0)
    section = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, len(code), 60, 0, 0, 0, 0, 0x60501020)
    symbols = struct.pack("<8sIhHBB", b".text", 0, 1, 0, 3, 1)
    symbols += struct.pack("<IHHIHBxxx", len(code), 0, 0, M.jamcrc(code), 0, 1)
    symbols += struct.pack("<IIIhHBB", 0, 4, 0, 1, 0x20, 2, 0)
    path.write_bytes(header + section + code + symbols
                     + struct.pack("<I", 4 + len(strings)) + strings)


def test_list_is_exactly_retails_marker_functions():
    assert len(M.FUNCTIONS) == 34
    assert M.audit() == []


def test_rules():
    # mov ebp,esp / xor eax,eax / and edx,esi / mov ax,cx: load form to store form
    assert M.store_form(b"\x8b\xec") == b"\x89\xe5"
    assert M.store_form(b"\x33\xc0") == b"\x31\xc0"
    assert M.store_form(b"\x23\xd6") == b"\x21\xf2"
    assert M.store_form(b"\x66\x8b\xc1") == b"\x66\x89\xc8"
    # memory operands, immediates and one-form instructions stay
    for raw in (b"\x8b\x45\x08", b"\x23\x45\xe0", b"\x83\xec\x20", b"\x85\xc0", b"\x0f\xaf\xc1"):
        assert M.store_form(raw) == raw
    assert M.reencode(b"\x55\x8b\xec\xc9\xc3") == (b"\x55\x89\xe5\x89\xec\x5d\xc3", 4)


def test_refuses_a_jump_or_relocation_past_leave():
    with pytest.raises(SystemExit):
        M.reencode(b"\x74\x01\xc9\xc3")
    with pytest.raises(SystemExit):
        M.reencode(b"\xc9\xe8\0\0\0\0\xc3", (2,))


def test_only_one_source_file():
    assert M.applies(build.ROOT / M.SOURCE)
    assert not M.applies(build.ROOT / "game/GameEngine/Source/Common/BigObfHookWrappers.cpp")
    assert not M.applies(build.ROOT.parent / "BigObfFallbacks.cpp")


def test_ordinary_function_is_refused_even_when_listed(tmp_path):
    obj = tmp_path / "a.obj"
    make_object(obj, "?f@@YAXXZ", b"\x55\x8b\xec\x33\xc0\xc9\xc3")
    before = obj.read_bytes()
    with pytest.raises(SystemExit, match="not a marker function"):
        M.reencode_object(obj, {"?f@@YAXXZ": 0x0005CC20})
    assert obj.read_bytes() == before


def test_missing_function_is_refused(tmp_path):
    obj = tmp_path / "a.obj"
    make_object(obj, "?f@@YAXXZ", b"\x55\x8b\xec\x33\xc0\xc9\xc3")
    with pytest.raises(SystemExit, match="missing"):
        M.reencode_object(obj)


def test_object_is_rewritten_consistently(tmp_path):
    obj = tmp_path / "a.obj"
    make_object(obj, "?f@@YAXXZ", b"\x55\x8b\xec\x33\xc0\xc9\xc3")
    M.reencode_object(obj, {"?f@@YAXXZ": 0x00385AE0})
    code, _relocs = build.read_object_symbol_bytes(obj, "?f@@YAXXZ")
    assert code == b"\x55\x89\xe5\x31\xc0\x89\xec\x5d\xc3"
    with pytest.raises(SystemExit, match="nothing to re-encode"):
        M.reencode_object(obj, {"?f@@YAXXZ": 0x00385AE0})


@pytest.mark.parametrize("reject", [False, True])
def test_publish_only_finished_object(tmp_path, monkeypatch, reject):
    from types import SimpleNamespace

    monkeypatch.setattr(build, "ROOT", tmp_path)
    source = tmp_path / M.SOURCE
    output = tmp_path / "final.obj"
    output.write_bytes(b"old")
    command = ["cl", "-Fofinal.obj", M.SOURCE]
    monkeypatch.setattr(build, "compiler_command", lambda *_: (command, {}))
    monkeypatch.setattr(build, "search_inventory", lambda *_: {})
    monkeypatch.setattr(build, "_cmd_fingerprint", lambda cmd, env: tuple(cmd))
    private = []

    def compile_raw(args, env):
        obj = tmp_path / args[1][3:]
        private.append(obj)
        obj.write_bytes(b"raw")
        assert output.read_bytes() == b"old"
        return SimpleNamespace(returncode=0, stdout="")

    def encode(obj):
        assert obj == private[0] and obj.read_bytes() == b"raw"
        obj.write_bytes(b"encoded")
        assert output.read_bytes() == b"old"
        if reject:
            raise M.ReencodeError("refused")

    def receipt(src, obj, key, *args):
        assert obj == output and obj.read_bytes() == b"encoded"
        assert key == ("cl", "-Fofinal.obj", M.SOURCE)
        build._deps_sidecar(obj).write_text("current")

    monkeypatch.setattr(build, "run_compiler", compile_raw)
    monkeypatch.setattr(M, "reencode_object", encode)
    monkeypatch.setattr(build, "_write_deps_sidecar", receipt)
    if reject:
        with pytest.raises(M.ReencodeError):
            build.try_compile_source(source, output)
        assert not build._deps_sidecar(output).exists()
        assert output.read_bytes() == b"old"
    else:
        assert build.try_compile_source(source, output)[0]
        assert build._deps_sidecar(output).exists()
        assert output.read_bytes() == b"encoded"
    assert not private[0].exists()
