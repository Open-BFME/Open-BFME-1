"""Both runtime readers must distinguish a stable file from a change during hashing."""
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import time
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import cycle_source as cs


def test_stable_path_and_handle(tmp_path):
    path = tmp_path / "input.bin"
    path.write_bytes(b"stable")
    # Separate the metadata update from file creation even on a coarse clock.
    time.sleep(0.04)
    os.utime(path, (1000000000, 1000000000))
    assert cs.file_hash(path) == hashlib.sha256(b"stable").hexdigest()


@pytest.mark.skipif(os.name != "nt", reason="Windows path ctime records creation")
def test_same_tick_rewrite_does_not_reuse_digest(tmp_path, monkeypatch):
    path = tmp_path / "input.bin"
    path.write_bytes(b"before")
    st = path.stat()
    monkeypatch.setattr(cs.time, "time_ns", lambda: st.st_mtime_ns)
    before = cs.file_hash(path)
    path.write_bytes(b"after!")
    os.utime(path, ns=(st.st_atime_ns, st.st_mtime_ns))
    assert cs._generation(path.stat()) == cs._generation(st)
    assert cs.file_hash(path) != before


@pytest.mark.parametrize("changed", [False, True])
def test_bootstrap_read(tmp_path, changed):
    path = tmp_path / "input.bin"
    path.write_bytes(b"stable")
    time.sleep(0.04)
    os.utime(path, (1000000000, 1000000000))
    # Run the real early-startup recorder without installing it in pytest.
    program = cs.IO_BOOTSTRAP + """
import pathlib
import hashlib
path = _io_os.path.realpath(sys.argv[1])
original = hashlib.file_digest
def digest(stream, algorithm):
    result = original(stream, algorithm)
    if sys.argv[2] == 'True' and stream.name == path:
        _io_os.utime(path, (1100000000, 1100000000))
    return result
hashlib.file_digest = digest
with open(path, 'rb') as f:
    assert f.read() == b'stable'
assert path in _cycle_io['reads']
assert (path in _cycle_io['read_errors']) == (sys.argv[2] == 'True')
"""
    subprocess.run([sys.executable, "-I", "-S", "-B", "-c", program, str(path), str(changed)],
                   check=True)


@pytest.mark.parametrize("field", ["st_ino", "st_dev", "st_size", "st_mtime_ns", "st_ctime_ns"])
def test_handle_change_during_hash_is_rejected(tmp_path, monkeypatch, field):
    path = tmp_path / "input.bin"
    path.write_bytes(b"stable")
    fstat = os.fstat
    digest = hashlib.file_digest
    changed = False

    def read(stream, algorithm):
        nonlocal changed
        result = digest(stream, algorithm)
        changed = True
        return result

    def stat(fd):
        st = fstat(fd)
        if not changed:
            return st
        fields = {k: getattr(st, k) for k in dir(st) if k.startswith("st_")}
        fields[field] += 1
        return SimpleNamespace(**fields)

    monkeypatch.setattr(hashlib, "file_digest", read)
    monkeypatch.setattr(os, "fstat", stat)
    with pytest.raises(ValueError, match="changed while hashing"):
        cs.file_hash(path)
