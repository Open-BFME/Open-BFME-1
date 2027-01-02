"""Exercise component APIs from the census's own objects without /FORCE."""
import json
import os
import shutil
import sys
from pathlib import Path

import pefile
import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build  # noqa: E402
import component_link  # noqa: E402
import link_census  # noqa: E402

VC71 = Path(os.environ.get("VC71_ROOT", build.DEFAULT_VC71_ROOT)) / "Vc7" / "bin" / "link.exe"

pytestmark = [
    pytest.mark.skipif(not build.EXE.exists(), reason="retail baseline not present"),
    pytest.mark.skipif(not VC71.exists(), reason="MSVC 7.1 toolchain not present"),
    pytest.mark.skipif(sys.platform != "win32" and shutil.which("wine") is None, reason="wine not installed"),
]


def test_zlib_links_runs_and_matches_retail(capsys):
    assert component_link.main(["zlib"]) == 0
    out = capsys.readouterr().out
    assert "COMDATs with differing copies across the linked objects: 0" in out
    assert "imports read through retail's own IAT slot: 2 of 2 references" in out
    assert "component zlib: PASS" in out


def test_lzhl_takes_retails_operator_new_not_the_crts(capsys):
    assert component_link.main(["lzhl"]) == 0
    out = capsys.readouterr().out
    assert "TEST DOUBLE in driver" in out
    assert "component lzhl: PASS" in out


def test_string_links_runs_and_matches_retail(capsys):
    assert component_link.main(["string"]) == 0
    out = capsys.readouterr().out
    assert "COMDATs with differing copies across the linked objects: 0" in out
    assert "TEST DOUBLE" not in out
    assert "PASS: 0 failure(s)" in out
    assert "component string: PASS" in out


def test_a_driver_that_dies_with_exit_status_0_fails(tmp_path, monkeypatch):
    """Wine has reported 0 for a driver that ended in an unhandled exception."""
    def died(command, **kwargs):
        return component_link.subprocess.CompletedProcess(command, 0, "PASS one check\n", "")
    monkeypatch.setattr(component_link.subprocess, "run", died)
    assert component_link.run("string", tmp_path / "component.exe", tmp_path) == [
        "driver did not reach its closing line `PASS: 0 failure(s)`"]


def test_math_smoke_links_the_independent_archive_members(capsys):
    assert component_link.main(["math", "--smoke"]) == 0
    out = capsys.readouterr().out
    assert "members verified byte for byte" in out
    assert "map confirmed all 4 requested members came from math.lib" in out
    assert "PASS planar normalization preserves height" in out
    assert "PASS integer vector length" in out
    assert "PASS region expands on opposite axes" in out
    assert "PASS matrix times diagonal inverse" in out
    assert "TEST DOUBLE" not in out
    assert "component math smoke: PASS" in out
    assert "component math: PASS" not in out


def test_math_links_every_member_without_gameengine(capsys):
    assert component_link.main(["math"]) == 0
    out = capsys.readouterr().out
    spec = component_link.COMPONENTS["math"]
    assert spec["sources"] == ["game/Libraries/Source/math/"]
    rows = component_link.rows_for(spec["sources"])
    objects = {build.row_object(row): Path(row["source"]).name for row in rows}
    assert set(objects.values()) == {
        "MathCoord2D.cpp", "MathCoord3D.cpp", "MathMatrix4D.cpp", "Trig.cpp", "icoord.cpp", "region.cpp",
    }
    # Resolve against the whole archive before the linker can drop an
    # unused routine and hide one of its dependencies.
    defined, referenced = set(), set()
    for obj, source in objects.items():
        receipt = json.loads(obj.with_suffix(".deps.json").read_text(encoding="utf-8"))
        for path in [*receipt["deps"], *receipt["search_roots"]]:
            normalized = path.replace("\\", "/").lower()
            if normalized.startswith("game/"):
                assert normalized.startswith("game/libraries/"), path
                assert "/wwvegas/wwmath" not in normalized, path
                assert not normalized.endswith("/color.h"), path
        _, symbols = component_link.coff(obj)
        imports = set()
        for symbol in symbols.values():
            if symbol["storage"] != component_link.EXTERNAL:
                continue
            if symbol["section"] > 0:
                defined.add(symbol["name"])
            elif symbol["section"] == 0:
                imports.add(symbol["name"])
        referenced.update(imports)
        if source == "Trig.cpp":
            assert imports <= {"__CIacos", "__CIasin", "__fltused"}
    assert referenced - defined == {"__CIacos", "__CIasin", "__fltused", "__ftol2"}
    assert f"map confirmed all {len(objects)} requested members came from math.lib" in out
    assert "TEST DOUBLE" not in out
    assert "PASS zero 2D vector" in out
    assert "PASS 2D base assignment through a member pointer" in out
    assert "PASS 2D assignment through a member pointer" in out
    # Confirm the client actually emitted both copies. Ordinary assignments
    # can become field stores and leave a duplicate-definition bug untested.
    client = component_link.OUT / "math" / "math_harness.obj"
    with pefile.PE(str(client.parent / "component.exe")) as image:
        assert {entry.dll.lower() for entry in image.DIRECTORY_ENTRY_IMPORT} == {
            b"kernel32.dll", b"msvcr71.dll",
        }
    provider = next(obj for obj, source in objects.items() if source == "MathCoord2D.cpp")
    client_bodies = {name: digest for name, digest, _ in link_census.comdat_bodies(client)}
    provider_bodies = {name: digest for name, digest, _ in link_census.comdat_bodies(provider)}
    assignments = ("??4Coord2D@@QAEAAV0@ABV0@@Z", "??4Coord2DBase@@QAEAAU0@ABU0@@Z")
    for symbol in assignments:
        assert client_bodies[symbol] == provider_bodies[symbol]
    addresses = []
    for line in (client.parent / "component.map").read_text(errors="replace").splitlines():
        fields = line.split()
        if len(fields) >= 3 and fields[1] in assignments:
            addresses.append((fields[1], int(fields[2], 16)))
    assert sorted(name for name, _ in addresses) == sorted(assignments)
    assert len({address for _, address in addresses}) == 2
    assert "PASS 3D normalization and original length" in out
    assert "PASS 3D difference of two vectors" in out
    assert "PASS integer region dimensions" in out
    assert "PASS floating region dimensions" in out
    assert "PASS zero 3D vector stays zero" in out
    assert "PASS 3D normalization with a negative component" in out
    assert "PASS independent integer region copy" in out
    assert "PASS 3D region copy" in out
    assert "PASS 3D region reset" in out
    assert "PASS 3D planar containment ignores height and excludes sides" in out
    assert "PASS lowercase normalization preserves signed zero" in out
    assert "PASS 3D zero Normalize returns zero and NaNs" in out
    assert "PASS infinite component normalization" in out
    assert "PASS coordinate self-assignment" in out
    assert "PASS near-singular inverse" in out
    assert "PASS retail inverse of a translated shear" in out
    assert "PASS 4096 seeded vector, matrix and region cases" in out
    expected_streams = {"Coord2D", "Coord3D", "ICoord2DBase", "ICoord3D", "Region2D", "Region3D",
                        "IRegion2D", "IRegion3D", "RealRange"}
    assert {line.split()[-1] for line in out.splitlines() if line.startswith("PASS Debug ")} == expected_streams
    assert "retail export ?isInRegionNoZ@Region3D@@QBE_NPBVCoord3D@@@Z at 0x000FBA20 (66 exact bytes)" in out
    assert "PASS signed 2D angle" in out
    assert "PASS lower left quadrant" in out
    assert "PASS trig functions in radians" in out
    assert "PASS inverse trig functions" in out
    assert "component math: PASS" in out
