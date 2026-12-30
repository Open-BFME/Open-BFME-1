"""Data-row probes resolve headers the way the byte gate does (re_attempts 59857)."""
import subprocess
import sys
import types
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import data_rows  # noqa: E402


def _run_probe(tmp_path, outputs):
    sweep = tmp_path / "sweep"
    sweep.mkdir()
    calls = []

    def watch_compiler(command, env, *, merge_output, timeout, timeout_note):
        calls.append((command, env))
        code, text = outputs[len(calls) - 1]
        return subprocess.CompletedProcess(command, code, text.encode("ascii"), b"")

    build = types.SimpleNamespace(_SWEEP_INCLUDE_DIRS=[sweep, tmp_path / "absent"],
                                  wine_path=lambda d: f"W:{d.name}",
                                  watch_compiler=watch_compiler)
    proc = data_rows._run_probe(build, ["cl", "probe.cpp"], {"INCLUDE": "VC"})
    return proc, calls


def test_missing_include_retries_with_the_sweep_dirs(tmp_path):
    missing = "x.cpp(7) : fatal error C1083: Cannot open include file: 'windows.h'"
    proc, calls = _run_probe(tmp_path, [(2, missing), (0, "")])
    assert proc.returncode == 0
    assert calls == [
        (["cl", "probe.cpp"], {"INCLUDE": "VC"}),
        (["cl", "probe.cpp", "-IW:sweep"], {"INCLUDE": "VC;W:sweep"}),
    ]


def test_other_compile_errors_are_not_retried(tmp_path):
    proc, calls = _run_probe(tmp_path, [(2, "error C2065: undeclared identifier")])
    assert proc.returncode == 2 and len(calls) == 1
