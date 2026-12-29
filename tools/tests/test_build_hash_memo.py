"""A same-size edit within one filesystem tick must invalidate a build input."""
import sys
from pathlib import Path
from unittest.mock import Mock

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build  # noqa: E402


@pytest.mark.parametrize("field", ["st_mtime_ns", "st_ctime_ns"])
def test_recent_stamp_is_not_memoized(tmp_path, monkeypatch, field):
    path = tmp_path / "a.h"
    path.write_bytes(b"first")
    stamp = Mock(st_dev=1, st_ino=2, st_size=5, st_mtime_ns=0, st_ctime_ns=0)
    setattr(stamp, field, 10_000_000_000)
    monkeypatch.setattr(build, "_HASH_MEMO", {})
    monkeypatch.setattr(build, "os", Mock(stat=Mock(return_value=stamp)))
    clock = Mock(return_value=10_001_000_000)
    monkeypatch.setattr(build, "time", Mock(time_ns=clock))

    first = build._hash_file(path)
    path.write_bytes(b"other")
    assert first and build._hash_file(path) not in (None, first)
    clock.return_value += 3_000_000_000
    stable = build._hash_file(path)
    assert stable and stable != first
    monkeypatch.setattr(Path, "read_bytes", lambda p: pytest.fail("stable input reread"))
    assert build._hash_file(path) == stable
