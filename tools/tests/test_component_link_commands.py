"""Component linker arguments without requiring the compiler or Wine."""
import subprocess
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import component_link as component  # noqa: E402


@pytest.mark.parametrize("windows", [False, True])
@pytest.mark.parametrize("no_icf", [False, True])
@pytest.mark.parametrize("keep_unreferenced", [False, True])
def test_crt_paths_are_native_or_wine_mapped_without_losing_spaces(
        tmp_path, monkeypatch, windows, no_icf, keep_unreferenced):
    root = tmp_path / "repository"
    out = root / "build output"
    out.mkdir(parents=True)
    # Also cover a supported toolchain outside the checkout; rel(lib) cannot
    # express this case and an unconverted /tmp/... path is a linker option.
    vc = tmp_path / "toolchain with spaces"
    monkeypatch.setattr(component, "ROOT", root)
    monkeypatch.setattr(component.sys, "platform", "win32" if windows else "linux")
    env = {"fixture": "environment"}
    monkeypatch.setattr(component, "toolchain", lambda: (vc, env))
    mapped = []
    def wine_path(path):
        mapped.append(path)
        return "Z:" + str(path).replace("/", "\\")
    monkeypatch.setattr(component.build, "wine_path", wine_path)
    observed = []
    def run(command, **kwargs):
        observed.append((command, kwargs))
        return subprocess.CompletedProcess(command, 0, "fixture stdout", "fixture stderr")
    monkeypatch.setattr(component.subprocess, "run", run)
    driver, obj = out / "driver with spaces.obj", out / "object with spaces.obj"
    result = component.link([obj], driver, out, no_icf=no_icf, keep_unreferenced=keep_unreferenced)
    command, kwargs = observed[0]
    assert command.count("/OPT:NOICF") == int(no_icf)
    assert command.count("/OPT:NOREF") == int(keep_unreferenced)
    libs = [vc / "Vc7" / "lib" / name for name in ("msvcrt.lib", "kernel32.lib")]
    assert mapped == ([] if windows else libs)
    expected = [str(lib) if windows else "Z:" + str(lib).replace("/", "\\") for lib in libs]
    assert command[-2:] == expected
    assert command[:2] == ([str(vc / "Vc7" / "bin" / "link.exe"), "/NOLOGO"] if windows
                           else ["wine", str(vc / "Vc7" / "bin" / "link.exe")])
    assert command[-4:-2] == ["build output/driver with spaces.obj", "build output/object with spaces.obj"]
    assert not any(arg.upper().startswith(("/FORCE", "/ALTERNATENAME")) for arg in command)
    assert kwargs["cwd"] == root and kwargs["env"] is env
    assert result[:2] == (0, "fixture stdoutfixture stderr")
    assert (out / "link.log").read_text() == result[1]


def test_archive_map_requires_every_requested_member_and_no_others():
    archive = Path("math.lib")
    objs = [Path("coord.obj"), Path("matrix.obj")]
    owners = {"length": ["math:coord.obj"], "inverse": ["math:matrix.obj"], "_main": ["driver.obj"]}
    assert not component.archive_owners(owners, archive, objs)
    owners["inverse"] = ["driver.obj"]
    assert component.archive_owners(owners, archive, objs) == ["missing archive member math:matrix.obj"]
    owners["inverse"] = ["math:matrix.obj"]
    owners["extra"] = ["math:extra.obj"]
    assert component.archive_owners(owners, archive, objs) == ["unexpected archive member math:extra.obj"]


def test_archive_checks_names_bytes_and_multiplicity(tmp_path, monkeypatch):
    monkeypatch.setattr(component, "ROOT", tmp_path)
    monkeypatch.setattr(component, "toolchain", lambda: (tmp_path, {}))
    monkeypatch.setattr(component.subprocess, "run",
                        lambda cmd, **kwargs: subprocess.CompletedProcess(cmd, 0, "", ""))
    obj = tmp_path / "coord.obj"
    obj.write_bytes(b"current")
    archive = tmp_path / "math.lib"
    members = [(r"build\coord.obj", b"current")]
    monkeypatch.setattr(component.coffar, "read_archive", lambda _: members)
    component.make_archive([obj], archive)
    for bad in ([], [("coord.obj", b"stale")], [("extra.obj", b"current")], members * 2):
        members = bad
        with pytest.raises(SystemExit, match="archive differs"):
            component.make_archive([obj], archive)


def linked(tmp_path, monkeypatch, **options):
    root = tmp_path / "repository"
    out = root / "build"
    out.mkdir(parents=True)
    monkeypatch.setattr(component, "ROOT", root)
    monkeypatch.setattr(component.sys, "platform", "win32")
    monkeypatch.setattr(component, "toolchain", lambda: (tmp_path / "vc", {}))
    observed = []
    def run(command, **kwargs):
        observed.append(command)
        return subprocess.CompletedProcess(command, 0, "", "")
    monkeypatch.setattr(component.subprocess, "run", run)
    component.link([out / "object.obj"], out / "driver.obj", out, **options)
    return observed[0]


def test_entry_point_is_an_option_before_the_objects_and_absent_by_default(tmp_path, monkeypatch):
    command = linked(tmp_path, monkeypatch, entry="WinMainCRTStartup")
    assert command.index("/ENTRY:WinMainCRTStartup") < command.index("build/driver.obj")
    assert not any(arg.upper().startswith(("/FORCE", "/ALTERNATENAME")) for arg in command)


def test_no_entry_option_without_an_entry(tmp_path, monkeypatch):
    assert not any(arg.startswith("/ENTRY") for arg in linked(tmp_path, monkeypatch))


def test_given_libraries_replace_the_default_pair(tmp_path, monkeypatch):
    private = tmp_path / "repository" / "build" / "iat000.lib"
    kernel = tmp_path / "vc" / "Vc7" / "lib" / "kernel32.lib"
    command = linked(tmp_path, monkeypatch, libs=[private, kernel])
    assert command[-2:] == [str(private), str(kernel)]
    assert not any(arg.lower().endswith("msvcrt.lib") for arg in command)


def test_data_only_sources_are_the_components_files_without_a_function_row(tmp_path, monkeypatch):
    reverse = tmp_path / "targets" / "game" / "reverse"
    reverse.mkdir(parents=True)
    (reverse / "data_rows.csv").write_text(
        "name,address,address_kind,size,section,source,status,evidence,model\n"
        "_table,0x1,va,4,.data,game/Lib/table.cpp,matched,e,m\n"
        "_other,0x2,va,4,.data,game/Lib/table.cpp,matched,e,m\n"
        "_code,0x3,va,4,.data,game/Lib/code.c,matched,e,m\n"
        "_open,0x4,va,4,.data,game/Lib/open.c,unmatched,e,m\n"
        "_away,0x5,va,4,.data,game/Elsewhere/away.c,matched,e,m\n", encoding="utf-8")
    monkeypatch.setattr(component, "ROOT", tmp_path)
    rows = [{"source": "game/Lib/code.c"}]
    assert component.data_only_sources(["game/Lib/"], rows) == [{"source": "game/Lib/table.cpp"}]


def test_every_component_names_an_existing_driver_a_plain_entry_and_labelled_doubles():
    for name, spec in component.COMPONENTS.items():
        assert (component.HERE / spec["driver"]).is_file(), name
        assert all(reason for reason in spec["doubles"].values()), name
        assert spec.get("entry", "main").isidentifier(), name
        # The entry point belongs to the component: the driver may not define it.
        assert "_" + spec.get("entry", "") not in spec["doubles"], name
