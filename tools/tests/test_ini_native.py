"""Native VC7.1 tests of INI and its library providers without GameEngine objects."""
import os
from pathlib import Path
import shutil
import sys

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import component_link


@pytest.fixture(scope="module", autouse=True)
def require_compiler():
    vc = Path(os.environ.get("VC71_ROOT", build.DEFAULT_VC71_ROOT))
    if not (vc / "Vc7/bin/cl.exe").is_file():
        pytest.skip("requires MSVC 7.1")
    if sys.platform != "win32" and not shutil.which("wine"):
        pytest.skip("requires Wine on non-Windows hosts")


def make_library(out, name, *units):
    sources = ["game/Libraries/Source/" + unit for unit in units]
    rows = component_link.rows_for(sources)
    inputs = rows + component_link.data_only_sources(sources, rows)
    for source in sources:
        assert any(row["source"].startswith(source) for row in inputs), source
    objects, stale = component_link.ensure_objects(inputs)
    assert not stale
    archive = out / (name + ".lib")
    component_link.make_archive(objects, archive)
    return archive


def run_driver(out, source, archives):
    spec = {"driver": source, "flags": ["-EHsc"],
            "include": ["inputs/reference/shims/iniexception", "game/Libraries/Source"]}
    driver = component_link.compile_driver("ini", spec, out)
    result, diagnostics, exe, link_map = component_link.link(archives, driver, out, no_icf=True)
    assert not result, diagnostics
    assert not component_link.run("ini", exe, out)
    return link_map.read_text(encoding="utf-8", errors="replace").splitlines()


def test_ini_exception_archive():
    out = component_link.OUT / "ini" / "exception"
    out.mkdir(exist_ok=True, parents=True)
    archive = make_library(out, "ini", "ini/")
    run_driver(out, "ini_exception_harness.cpp", [archive])


def test_ini_scanners_and_fp_mode():
    out = component_link.OUT / "ini" / "scanners"
    out.mkdir(exist_ok=True, parents=True)
    archives = [
        make_library(out, "ini", "ini/"),
        make_library(out, "string", "string/"),
        make_library(out, "file", "file/"),
        make_library(out, "debug", "debug/Debug_recordCallsite.cpp", "debug/Rva00F36E5C.cpp"),
        make_library(out, "stlport", "STLport/src/dll_main.cpp"),
        make_library(out, "wwlib", "WWVegas/WWLib/STL_new_alloc_allocateThunk.cpp",
                     "WWVegas/WWLib/node_alloc_M_deallocateThunk.cpp"),
        make_library(out, "sys_util", "sys_util/"),
    ]
    lines = run_driver(out, "ini_sys_util_harness.cpp", archives)
    for symbol, owner in (("?setFPMode@@YAXXZ", "sys_util"), ("?scanInt@INI@@SAHPBD@Z", "ini")):
        providers = [line.split()[-1].partition(":")[0] for line in lines if symbol in line.split()]
        assert providers == [owner], (symbol, providers)
