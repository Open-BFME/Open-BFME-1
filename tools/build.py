#!/usr/bin/env python3
if __name__ == "__main__":
    from target_guard import require_game_cli
    require_game_cli("build.py")

import concurrent.futures
from contextlib import contextmanager
import csv
import functools
import hashlib
import json
import locale
import multiprocessing
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

from coffar import RELOC_WIDTH, read_archive
from gen_case_shims import ensure_case_shims
from portable_lock import lock, unlock


ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "inputs/baselines" / "bfme1" / "retail-1.03-unpacked" / "manifest.json"
EXE = ROOT / "inputs/baselines" / "bfme1" / "retail-1.03-unpacked" / "files" / "lotrbfme.exe"
FUNCTIONS = ROOT / "targets/game/reverse" / "functions.csv"
SYMBOLS = ROOT / "targets/game/reverse" / "symbols.csv"
DIR32_WHITELIST = ROOT / "targets/game/reverse" / "dir32_consistency_whitelist.txt"
DIR32_ADDRESSES = ROOT / "targets/game/reverse" / "dir32_addresses.csv"
DIR32_PROPOSAL = ROOT / "build" / "dir32_addresses.csv"
BUILD_DIR = ROOT / "build" / "match"
PATCH_DIR = ROOT / "build" / "patch"
# A run that DIES leaves its marker behind, and that is the whole point: an
# object half-written by a killed compile is exactly as fresh as a whole one, so
# no comparison of file contents can see it. Removed on the way out even when
# the gate fails red -- a failed run still ran to completion and its objects are
# consistent -- but not on SIGKILL, and not on SIGTERM either, since CPython's
# default handler terminates without unwinding `finally`. tools/object_cache.py
# reads these, so a marker whose pid is gone is proof rather than suspicion.
INFLIGHT_DIR = BUILD_DIR / ".inflight"


LIB_SUFFIX = ".lib"
# A row whose bytes are compared with every relocation site masked out is only
# as good as the bytes that remain. Below this many concrete bytes the
# comparison proves nothing, so the row is not evidence and the gate says so.
MIN_LIB_CONCRETE = 8


def resolved(path):
    # Path.resolve() can hand back a Windows extended-length \\?\ path once the
    # tree gets deep enough (game/gen_small/*.cpp under a long checkout dir on
    # Python 3.14). ROOT never carries that prefix, so relative_to() rejects the
    # result and the gate dies in its last phase. Strip it back off.
    out = Path(path).resolve()
    text = str(out)
    return Path(text[4:]) if text.startswith("\\\\?\\") else out


def obj_path(source, member=None):
    # Namespace objs by the source's repo-relative path, not its bare stem:
    # same-basename sources in different tree dirs must not collide.
    # Encode uppercase as ^x because wine resolves paths case-insensitively:
    # INI.cpp and ini.cpp would otherwise overwrite each other's obj.
    rel = resolved(source).relative_to(ROOT)
    stem = "_".join(rel.with_suffix("").parts)
    if member is not None:
        # One .lib holds hundreds of members and a row names exactly one, so the
        # obj is per (source, member) — keying on the source alone would give
        # 2,000 rows spanning 136 members a single shared output path.
        stem += "_" + member_stem(member)
    encoded = "".join(("^" + c.lower()) if c.isupper() else c for c in stem)
    return BUILD_DIR / (encoded + ".obj")


def member_stem(member):
    """Filename part of an archive member name (`obj\\i386\\d3dx9tex.obj`)."""
    return re.split(r"[\\/]", member)[-1].removesuffix(".obj")


def ledger_member(row):
    """The archive member a .lib-sourced row's bytes come from."""
    match = re.search(r"(?:^|;)member=([^;]+)", row.get("notes", ""))
    if match is None:
        raise SystemExit(
            f"{row['name']}: source {row['source']} is a static library but the row "
            "has no `member=` note naming the object its bytes come from")
    return match.group(1)


def row_object(row):
    """The object file holding this row's code: a compiled TU, or a lib member."""
    source = ROOT / row["source"]
    if source.suffix.lower() == LIB_SUFFIX:
        return obj_path(source, ledger_member(row))
    return obj_path(source)


def require_row_object(row):
    """row_object, but a missing object is fatal rather than skipped.

    The string-ref and DIR32 verifiers used to `continue` past an absent obj
    while still reporting "0 unverified/skipped", so a whole source's rows could
    drop out of both checks and leave the summary line saying everything passed.
    """
    obj = row_object(row)
    if not obj.exists():
        raise SystemExit(
            f"{row['name']} ({row['source']}): object {obj.relative_to(ROOT)} is missing, "
            "so this row cannot be verified. Run the full ./build.sh, which builds it.")
    return obj


def extract_lib_members(rows):
    """Unpack every archive member the given rows name into the build dir.

    A member is a verbatim COFF object, so extracting it verbatim is all a
    .lib-sourced row needs: from here it goes through the same symbol lookup,
    relocation read and byte comparison as a compiled translation unit.
    """
    wanted = {}
    for row in rows:
        source = ROOT / row["source"]
        if source.suffix.lower() == LIB_SUFFIX:
            wanted.setdefault(source, set()).add(ledger_member(row))
    for source, names in sorted(wanted.items()):
        if not source.exists():
            raise SystemExit(f"functions.csv references missing static library: "
                             f"{source.relative_to(ROOT)}")
        members = dict(read_archive(source))
        BUILD_DIR.mkdir(parents=True, exist_ok=True)
        for name in sorted(names):
            if name not in members:
                raise SystemExit(
                    f"{source.relative_to(ROOT)}: no member named {name!r} — a row's "
                    "`member=` note does not match any object in the archive")
            output = obj_path(source, name)
            body = members[name]
            if not output.exists() or output.read_bytes() != body:
                output.write_bytes(body)
    if wanted:
        print(f"Lib members: {sum(len(n) for n in wanted.values())} extracted from "
              f"{len(wanted)} archive(s)")
NOOP_EXE = PATCH_DIR / "lotrbfme.noop.exe"
DEFAULT_VC71_ROOT = (
    ROOT
    / "inputs"
    / "toolchains"
    / "vs2003"
    / "Program Files"
    / "Microsoft Visual Studio .NET 2003"
)
_WINE_PATH_CACHE = {}
_WINE_PATH_LOCK = threading.Lock()
WINE_PATH_TIMEOUT = float(os.environ.get("BFME_WINEPATH_TIMEOUT", "60"))


def wine_reset(reason, *, label="build"):
    """End this prefix's Wine server so a detached process cannot block the next step.

    WineHQ 11 can leave cl.exe behind after its launcher exits, and a stale
    wineserver then hangs the next Wine call for hours. The census is
    exclusive, so restarting the prefix between phases is safe.
    """
    if sys.platform == "win32":
        return
    print(f"{label}: resetting the Wine server ({reason})", flush=True)
    for command in (["wineserver", "-k"], ["wineserver", "-w"]):
        try:
            subprocess.run(command, env=os.environ.copy(), timeout=30,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"{label}: {' '.join(command)} failed: {exc}", file=sys.stderr, flush=True)


def u16(data, offset):
    return struct.unpack_from("<H", data, offset)[0]


def u32(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def hash_file(path, algorithm):
    digest = hashlib.new(algorithm)
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def verify_baseline():
    with MANIFEST.open("r", encoding="utf-8") as handle:
        manifest = json.load(handle)

    baseline_dir = MANIFEST.parent
    verified = 0

    for entry in manifest["files"]:
        path = baseline_dir / entry["path"]
        if not path.exists():
            raise SystemExit(f"missing baseline file: {path}")

        size = path.stat().st_size
        if size != entry["size"]:
            raise SystemExit(f"{entry['path']}: size {size} != {entry['size']}")

        sha256 = hash_file(path, "sha256")
        if sha256 != entry["sha256"]:
            raise SystemExit(f"{entry['path']}: sha256 mismatch")

        md5 = hash_file(path, "md5")
        if md5 != entry["md5"]:
            raise SystemExit(f"{entry['path']}: md5 mismatch")

        verified += 1

    print(f"Baseline: OK {verified} file(s) ({manifest['id']})")


def pe_sections(data):
    pe_offset = u32(data, 0x3C)
    coff = pe_offset + 4
    section_count = u16(data, coff + 2)
    optional_size = u16(data, coff + 16)
    section_table = coff + 20 + optional_size

    sections = []
    for index in range(section_count):
        offset = section_table + index * 40
        name = data[offset : offset + 8].rstrip(b"\0").decode("ascii", errors="replace").strip()
        virtual_size = u32(data, offset + 8)
        virtual_address = u32(data, offset + 12)
        raw_size = u32(data, offset + 16)
        raw_pointer = u32(data, offset + 20)
        sections.append(
            {
                "name": name,
                "rva": virtual_address,
                "size": max(virtual_size, raw_size),
                "raw_pointer": raw_pointer,
            }
        )
    return sections


def rva_to_file_offset(sections, rva):
    for section in sections:
        start = section["rva"]
        end = start + section["size"]
        if start <= rva < end:
            return section["raw_pointer"] + (rva - start)
    raise ValueError(f"RVA 0x{rva:08X} is outside all PE sections")


@functools.lru_cache(maxsize=1)
def exe_image():
    """The retail image and its section table, read once per process.

    The baseline is md5-verified and never rewritten during a run, so this is the
    same bytes every call. It used to be re-read per call: next_work.py asks for
    4,008 candidate bodies and spent 13 of its 14 seconds re-reading the same
    13 MB file and re-parsing the same section table.
    """
    data = EXE.read_bytes()
    return data, pe_sections(data)


DIR32_IMPORT_EXPECTATIONS = {
    "__imp___strnicmp": "_strnicmp",
    "__imp__itoa": "_itoa",
    "__imp__ceil": "ceil",
    "__imp__floor": "floor",
    "__imp__memmove": "memmove",
    "__imp___memicmp": "_memicmp",
    "__imp__strstr": "strstr",
    "__imp__strtok": "strtok",
    "__imp__fopen": "fopen",
    "__imp___wfopen": "_wfopen",
}
DIR32_IMPORT_DLL = "msvcr71.dll"


@functools.lru_cache(maxsize=4)
def _cached_import_guard_image(path_text, mtime_ns, size):
    """Read the retail import table once per baseline file identity."""
    del mtime_ns, size  # part of the cache key; the file is read by the parser
    from import_pin_guard import PEImage

    return PEImage.from_path(Path(path_text))


def import_guard_image():
    """Return the parsed retail PE used by the scoped CRT DIR32 guard."""
    stat = EXE.stat()
    return _cached_import_guard_image(str(EXE), stat.st_mtime_ns, stat.st_size)


def verify_guarded_dir32_imports(row, target, compiled, relocs):
    """Prove selected COFF CRT references name their retail import slots.

    ``compile_function`` historically copied every retail DIR32 operand into
    the resolved bytes.  That is correct for rebasing, but it also hides a
    source that calls the wrong CRT twin: the COFF symbol says which import the
    source requested while the retail operand supplies only the linked value.
    For the audited known-confusable names, subtract the pre-link COFF addend and
    resolve the resulting VA through the baseline PE import directory before
    any masking or rebasing is allowed.
    """
    guarded = [
        (offset, symbol)
        for offset, rtype, symbol in relocs
        if rtype == 0x0006 and symbol in DIR32_IMPORT_EXPECTATIONS
        # A COMDAT section can carry a later function's relocations after the
        # row's extent.  compile_function's resolver skips those sites too;
        # they are not references made by this body and must not trip its
        # identity check.  Keep negative offsets so malformed in-body data is
        # rejected below rather than silently discarded.
        and offset < len(target)
    ]
    if not guarded:
        return

    image = import_guard_image()
    for offset, symbol in guarded:
        if offset < 0 or offset + 4 > len(target) or offset + 4 > len(compiled):
            raise SystemExit(
                f"{row['name']} ({row['source']}): guarded DIR32 import "
                f"{symbol} at offset +{offset} does not fit the compiled/retail body"
            )
        retail_operand = struct.unpack_from("<I", target, offset)[0]
        coff_addend = struct.unpack_from("<I", compiled, offset)[0]
        import_va = (retail_operand - coff_addend) & 0xFFFFFFFF
        if import_va < image.image_base:
            actual = "below image base"
            import_rva = None
            imported = None
        else:
            import_rva = import_va - image.image_base
            imported = image.imports.get(import_rva)
            actual = (
                f"{imported.dll}!{imported.name or '#' + str(imported.ordinal)}"
                if imported is not None else "not an import-table slot"
            )
        expected = f"{DIR32_IMPORT_DLL}!{DIR32_IMPORT_EXPECTATIONS[symbol]}"
        if (imported is None or imported.dll.lower() != DIR32_IMPORT_DLL
                or imported.name != DIR32_IMPORT_EXPECTATIONS[symbol]):
            rva_text = "<none>" if import_rva is None else f"0x{import_rva:08X}"
            raise SystemExit(
                f"{row['name']} ({row['source']}): guarded DIR32 import {symbol} "
                f"at offset +{offset} resolves to {actual} at IAT RVA {rva_text}; "
                f"expected {expected} (retail operand 0x{retail_operand:08X} minus "
                f"COFF addend 0x{coff_addend:08X})"
            )


def read_target_bytes(rva, size):
    data, sections = exe_image()
    offset = rva_to_file_offset(sections, rva)
    return data[offset : offset + size]


def coff_name(data, symbol_offset, string_table):
    short_name = data[symbol_offset : symbol_offset + 8]
    if short_name[:4] == b"\0\0\0\0":
        string_offset = u32(short_name, 4)
        end = string_table.index(b"\0", string_offset)
        return string_table[string_offset:end].decode("ascii", errors="replace")
    return short_name.rstrip(b"\0").decode("ascii", errors="replace")


# A COFF symbol's SectionNumber is int16, so a symbol living in section 0x8000
# or beyond reads back negative and every `section > 0` test below rejects it as
# undefined. A 250-instantiation generated TU needed 44,768 COMDATs and lost 56
# rows to exactly that, diagnosed only as "symbol not found in object".
COFF_SECTION_CEILING = 0x7FFF
COFF_STORAGE_STATIC = 3


def read_object_symbols(data):
    symbol_table = u32(data, 8)
    symbol_count = u32(data, 12)
    string_table = data[symbol_table + symbol_count * 18 :]
    symbols = []
    index = 0
    while index < symbol_count:
        offset = symbol_table + index * 18
        name = coff_name(data, offset, string_table)
        value = u32(data, offset + 8)
        section_number = struct.unpack_from("<h", data, offset + 12)[0]
        aux_count = data[offset + 17]
        storage_class = data[offset + 16]
        symbols.append({"name": name, "value": value, "section": section_number,
                        "aux": aux_count, "storage": storage_class,
                        "type": u16(data, offset + 14)})
        for _ in range(aux_count):
            index += 1
            offset = symbol_table + index * 18
            symbols.append({"name": "", "value": 0, "section": 0, "aux": 0,
                            "storage": 0, "type": 0})
        index += 1
    return symbols


@functools.lru_cache(maxsize=256)
def _object_layout(path_str, mtime_ns, size):
    """Parsed COFF layout, keyed by (path, mtime, size) so a recompile misses.

    The gate reads the SAME multi-MB object once per ledger row; with generated
    claims putting hundreds of rows on one TU, re-reading and re-parsing per row
    came to dominate full-gate wall time (91k rows over ~4k objects). One parse
    per object version is behavior-identical."""
    data = Path(path_str).read_bytes()
    section_count = u16(data, 2)
    section_table = 20

    sections = []
    for index in range(section_count):
        offset = section_table + index * 40
        sections.append(
            {
                "name": data[offset : offset + 8].rstrip(b"\0").decode("ascii", errors="replace"),
                "raw_size": u32(data, offset + 16),
                "raw_pointer": u32(data, offset + 20),
                "reloc_count": u16(data, offset + 32),
                "reloc_pointer": u32(data, offset + 24),
                "characteristics": u32(data, offset + 36),
            }
        )

    return data, sections, read_object_symbols(data)


def read_object_symbol_bytes(path, symbol_name, expected_size=None, *, require_code=False,
                             detail=False):
    stat = path.stat()
    data, sections, symbols = _object_layout(str(path), stat.st_mtime_ns, stat.st_size)
    resolved_name = symbol_name
    if not any(s["name"] == symbol_name and s["section"] > 0 for s in symbols):
        # MSVC hashes the absolute source path into anonymous-namespace names,
        # so the same function gets a different ?A0x........ token in each
        # clone/worktree. Accept only one otherwise-identical defined symbol.
        normalized = re.sub(r"\?A0x[0-9A-Fa-f]{8}", "?A0xHASH", symbol_name)
        candidates = [s["name"] for s in symbols if s["section"] > 0 and
                      re.sub(r"\?A0x[0-9A-Fa-f]{8}", "?A0xHASH", s["name"]) == normalized]
        if len(candidates) == 1:
            resolved_name = candidates[0]
        # Compiler-generated dynamic-initializer ordinals change when globals
        # differ between the BFME and ZH translation units.  Resolve a stale
        # retail ordinal only when size identifies one initializer uniquely.
        elif expected_size is not None and re.fullmatch(r"_\$E\d+", symbol_name):
            candidates = []
            for candidate in symbols:
                if candidate["section"] <= 0 or not re.fullmatch(r"_\$E\d+", candidate["name"]):
                    continue
                section = sections[candidate["section"] - 1]
                start = section["raw_pointer"] + candidate["value"]
                end = section["raw_pointer"] + section["raw_size"]
                if len(data[start:end].rstrip(b"\xcc")) == expected_size:
                    candidates.append(candidate["name"])
            if len(candidates) == 1:
                resolved_name = candidates[0]
    index = 0
    while index < len(symbols):
        symbol = symbols[index]
        # the same name can appear as a sectionless entry (e.g. weak external)
        # before its real definition; keep scanning for the defined one
        if symbol["name"] == resolved_name and symbol["section"] > 0:
            section = sections[symbol["section"] - 1]
            if require_code and not section["characteristics"] & 0x20:  # IMAGE_SCN_CNT_CODE
                raise ValueError(
                    f"function claim {symbol_name} resolves to non-code COFF section "
                    f"{section['name']} in {path.name}; data relocations cannot prove "
                    "executable bytes")
            value = symbol["value"]
            start = section["raw_pointer"] + value
            end = section["raw_pointer"] + section["raw_size"]
            bytes_data = data[start:end]

            relocs = []
            reloc_symbols = []
            for r in range(section["reloc_count"]):
                ro = section["reloc_pointer"] + r * 10
                rva = u32(data, ro)
                sym_idx = u32(data, ro + 4)
                rtype = u16(data, ro + 8)
                if value <= rva < value + len(bytes_data):
                    relocs.append((rva - value, rtype, symbols[sym_idx]["name"]))
                    reloc_symbols.append(symbols[sym_idx])

            if detail:
                # body_guard needs what the name list drops: the section the
                # body lives in, where it starts, and WHICH symbol each
                # relocation binds -- `.rdata` and `$L` names are not unique.
                return bytes_data, relocs, {
                    "section": symbol["section"], "value": value, "symbols": symbols,
                    "sections": sections, "data": data, "reloc_symbols": reloc_symbols}
            return bytes_data, relocs

        index += 1

    if len(sections) > COFF_SECTION_CEILING:
        raise ValueError(
            f"symbol not found in object: {symbol_name} — {path.name} carries "
            f"{len(sections)} sections and a COFF section number is int16, so every symbol "
            f"past section {COFF_SECTION_CEILING} reads negative and is invisible to any "
            "reader. Split the batch that produced this TU: its limit is a section budget, "
            "not a row count.")
    raise ValueError(f"symbol not found in object: {symbol_name}")


def ledger_object_symbol(row):
    """Return an explicit TU-local object symbol alias from the notes column."""
    match = re.search(r"(?:^|;)object-symbol=([^;]+)", row.get("notes", ""))
    return match.group(1) if match else row["name"]


def vc71_root():
    root = Path(os.environ.get("VC71_ROOT", DEFAULT_VC71_ROOT))
    compiler = root / "Vc7" / "bin" / "cl.exe"
    if not compiler.exists():
        raise SystemExit(
            "MSVC 7.1 cl.exe not found. Set VC71_ROOT to a Visual Studio .NET 2003 "
            f"install root, or place it at {DEFAULT_VC71_ROOT.relative_to(ROOT)}."
        )
    return root


def wine_path(path):
    key = str(path)
    if os.name == "nt":
        return key
    with _WINE_PATH_LOCK:
        cached = _WINE_PATH_CACHE.get(key)
        if cached is not None:
            return cached
        winepath = shutil.which("winepath")
        if winepath is None:
            raise SystemExit("winepath not found. Install Wine to run MSVC 7.1 on this host.")
        converted = None
        for attempt in range(2):
            try:
                converted = subprocess.check_output([winepath, "-w", key], text=True,
                                                    timeout=WINE_PATH_TIMEOUT).strip()
                break
            except subprocess.TimeoutExpired:
                if attempt:
                    raise SystemExit(f"winepath -w {key} timed out after {WINE_PATH_TIMEOUT:g}s twice; "
                                     "Wine is stuck")
                wine_reset(f"after winepath -w {key} timed out")
        # winepath has exited 0 with no output; cached, that empty path reached link.exe as a bare
        # "/OUT:" and failed a mod build with LNK1146, nowhere near the cause.
        if not re.match(r"^[A-Za-z]:\\", converted):
            raise SystemExit(f"winepath -w {key} returned {converted!r}, not a Windows path; "
                             "rerun, and check whether another process was restarting Wine")
        _WINE_PATH_CACHE[key] = converted
        return converted


def stlport_include_dir():
    """Directory of STLport 4.5.3 headers, or None. The game linked STLport, so
    files using std:: containers must compile against it to byte-match (MSVC's own
    STL emits different code). Prefer a vendored copy; fall back to an env var."""
    candidates = [ROOT / "inputs/vendor" / "stlport"]
    env_root = os.environ.get("STLPORT_ROOT")
    if env_root:
        candidates.append(Path(env_root))
    for path in candidates:
        if (path / "list").exists():
            return path
    return None


# BFME's own changes to STLport, searched ahead of the pristine vendored tree
# for every `// stlport` TU. It holds only headers retail proves BFME changed:
# stl/_range_errors.h (the __stl_throw_* hooks are inline no-ops; the header
# cites the evidence). A TU whose matched rows still depend on the vendored
# extern hooks opts out with a `// stlport-range-errors: vendored` line; each
# one is debt, listed by `rg "stlport-range-errors: vendored" game`.
STLPORT_OVERLAY = ROOT / "inputs/reference/shims/stlport_bfme"
STLPORT_OVERLAY_OPT_OUT = "// stlport-range-errors: vendored"


def stlport_overlay_dirs(source):
    """[STLPORT_OVERLAY], or [] for a TU that opts out of it."""
    try:
        with Path(source).open("r", encoding="utf-8", errors="replace") as handle:
            head = handle.read(8192)
    except (OSError, TypeError):
        return [STLPORT_OVERLAY]
    return [] if STLPORT_OVERLAY_OPT_OUT in head else [STLPORT_OVERLAY]


def nbench_include_dir():
    """Directory of the vendored nbench-byte tarball (2.2.3 text), or None.

    It supplies HEADERS only: game/Libraries/Source/Benchmark/{nbench0,nbench1,
    emfloat}.cpp include "nbench1.c" etc. by quoted name, which resolves to the
    EA-adapted sibling copies beside the wrappers first, and those are 2.1
    (pre-Dierks) code -- see inputs/vendor/nbench/PROVENANCE.md. Scoped to
    Benchmark TUs the same way inputs/vendor/stlport is scoped to // stlport
    files.
    """
    path = ROOT / "inputs/vendor" / "nbench"
    if (path / "nbench1.c").exists():
        return path
    return None


def source_needs_nbench(source):
    if source is None:
        return False
    try:
        relative = resolved(source).relative_to(ROOT).as_posix()
    except ValueError:
        return False
    return relative.startswith("game/Libraries/Source/Benchmark/")


# The vendored Zero Hour tree. Its whole value is being unmodified upstream, so
# its files carry neither the `// stlport` marker nor a `// cl:` line that a
# game/ source uses to declare its build settings; a row sourced from here gets
# its flags from the path instead. Both settings below are what the 420-TU sweep
# compiled and matched with.
ZH_REFERENCE_ROOT = ROOT / "inputs/reference" / "CnC_Generals_Zero_Hour" / "GeneralsMD" / "Code"
# The base game beside it. BFME forked the SAGE engine before Zero Hour did, so
# where the expansion's copy of a translation unit drifted, the base game's copy
# is the one whose bodies still compile byte-true.
GENERALS_REFERENCE_ROOT = ROOT / "inputs/reference" / "CnC_Generals_Zero_Hour" / "Generals" / "Code"
_ZH_INCLUDE_PARTS = (
    "GameEngine/Include", "GameEngine/Source", "Libraries/Include",
    "Libraries/Source", "Libraries/Source/Compression",
    "Libraries/Source/WWVegas", "Libraries/Source/WWVegas/WWLib",
    "GameEngineDevice/Include", "Libraries/Source/WWVegas/WW3D2",
    "Libraries/Source/WWVegas/WWMath", "Libraries/Source/WWVegas/WWDebug",
    "Libraries/Source/WWVegas/WWSaveLoad", "Main",
)


def _reference_include_dirs(*roots):
    return ["-I" + directory for directory in ["inputs/reference/shims/sweep"] + [
        f"{root.relative_to(ROOT).as_posix()}/{part}"
        for root in roots for part in _ZH_INCLUDE_PARTS
    ]]


_ZH_BASE_FLAGS = ["-DNDEBUG", "-DWIN32", "-D_WINDOWS", "-MD", "-EHsc"]
_ZH_FLAGS = _ZH_BASE_FLAGS + _reference_include_dirs(ZH_REFERENCE_ROOT)
# Base-game headers win; the Zero Hour tail is on the path only because
# inputs/reference/shims/sweep was written against the expansion and includes headers
# (Common/ObjectStatusTypes.h) the base game never shipped.
_GENERALS_FLAGS = _ZH_BASE_FLAGS + _reference_include_dirs(
    GENERALS_REFERENCE_ROOT, ZH_REFERENCE_ROOT)


def zh_reference_source(source):
    """`source` relative to whichever vendored SAGE tree holds it, or None."""
    if source is None:
        return None
    for root in (ZH_REFERENCE_ROOT, GENERALS_REFERENCE_ROOT):
        try:
            return resolved(source).relative_to(root).as_posix()
        except ValueError:
            continue
    return None


def source_needs_stlport(source):
    """A source declares it needs STLport with a `// stlport` line near the top.
    STLport shadows standard headers (<cmath>, <cstring>, ...), so it must be
    opt-in per file — never on the global include path for STL-free matched files."""
    if source is None:
        return False
    relative = zh_reference_source(source)
    if relative is not None:
        # The sweep's split over 420 vendored TUs, with no exceptions either way:
        # the WWVegas libraries match against MSVC's own STL, and every GameEngine
        # TU needs STLport (which took their compile rate from 29% to 94.6%).
        return not relative.startswith("Libraries/Source/WWVegas/")
    try:
        with Path(source).open("r", encoding="utf-8", errors="replace") as handle:
            # Long relocated // cl: paths can push the marker past 2 KiB.
            head = handle.read(8192)
    except OSError:
        return False
    return "// stlport" in head


def _resolve_toolchain_include_flag(flag):
    """Resolve a TU's VS2003 include flag against the tracked toolchain.

    A few recovered TUs carry paths copied from a Windows machine's short
    names, for example ``.../PROG~FBU/MICR~2RR.NET/Vc7/PLAT~MIB/Include``.
    Those aliases are not stable (and usually do not exist on the checkout's
    filesystem), while the portion below ``Vc7`` identifies the SDK root we
    need.  Keep ordinary project-relative ``/I`` flags untouched and only
    repair paths explicitly rooted under ``inputs/toolchains/vs2003``.
    """
    if not flag.startswith(("-I", "/I")):
        return flag

    raw = flag[2:].replace("\\", "/")
    lower = raw.lower()
    prefix = "inputs/toolchains/vs2003/"
    marker = "/vc7/"
    if not lower.startswith(prefix) or marker not in lower:
        return flag

    suffix = raw[lower.index(marker) + len(marker):]
    current = vc71_root() / "Vc7"
    for component in suffix.split("/"):
        if not component:
            continue
        direct = current / component
        if direct.exists():
            current = direct
            continue

        try:
            choices = [child for child in current.iterdir()
                       if child.name.lower() == component.lower()]
        except OSError:
            return flag

        # Windows short names copied from another install are not reliable
        # enough to compare literally.  A unique prefix is sufficient for the
        # two SDK directories used by the recovered sources.
        if not choices and "~" in component:
            short_prefix = component.split("~", 1)[0].lower()
            try:
                choices = [child for child in current.iterdir()
                           if child.name.lower().startswith(short_prefix)]
            except OSError:
                return flag
        if len(choices) != 1:
            return flag
        current = choices[0]

    if not current.exists():
        return flag
    return "-I" + str(current)


def compiler_environment(root, source=None):
    env = os.environ.copy()
    bin_dir = root / "Vc7" / "bin"
    ide_dir = root / "Common7" / "IDE"
    base_dir = root.parents[1]

    stlport = stlport_include_dir() if source_needs_stlport(source) else None
    nbench = nbench_include_dir() if source_needs_nbench(source) else None

    if os.name == "nt":
        include = str(root / "Vc7" / "include")
        extras = []
        if stlport:
            extras.extend([*map(str, stlport_overlay_dirs(source)), str(stlport), str(stlport / "src")])
        if nbench:
            extras.append(str(nbench))
        if extras:
            include = os.pathsep.join(extras + [include])
        env["INCLUDE"] = include
        env["LIB"] = str(root / "Vc7" / "lib")
        # MSVC 7.1 runtime DLLs (msvcp71.dll) live in the toolchain root, not
        # bin/ or Common7/IDE/. Add base_dir so the compiler back-ends load.
        env["PATH"] = os.pathsep.join([str(bin_dir), str(ide_dir), str(base_dir), env.get("PATH", "")])
        return env

    include = wine_path(root / "Vc7" / "include")
    extras = []
    if stlport:
        extras.extend([*map(wine_path, stlport_overlay_dirs(source)), wine_path(stlport), wine_path(stlport / "src")])
    if nbench:
        extras.append(wine_path(nbench))
    if extras:
        include = ";".join(extras + [include])
    env["INCLUDE"] = include
    env["LIB"] = wine_path(root / "Vc7" / "lib")
    env["WINEPATH"] = ";".join(
        path
        for path in [wine_path(bin_dir), wine_path(ide_dir), wine_path(base_dir), env.get("WINEPATH", "")]
        if path
    )
    return env


def source_extra_flags(source):
    # A source that needs different compiler flags (e.g. /EHsc for functions the
    # original built with exception handling) declares them in its first lines:
    #   // cl: /EHsc
    # A UTF-8 BOM lands in front of the very first line, so `// cl:` on line 1
    # stops matching and the file silently compiles with the base flags instead.
    # That is invisible in the output -- the build just quietly ignores the
    # directive -- and it costs whole sessions to spot, so strip it here rather
    # than relying on every editor to write BOM-free files. Windows PowerShell's
    # `Set-Content -Encoding UTF8` writes one by default.
    if zh_reference_source(source) is not None:
        try:
            resolved(source).relative_to(GENERALS_REFERENCE_ROOT)
        except ValueError:
            return _ZH_FLAGS
        return _GENERALS_FLAGS
    #
    # The whole file is read. This used to read the first 2048 characters, so a
    # directive below a long header comment was silently ignored and the file
    # compiled with the base flags. Two directives that disagree are refused
    # rather than resolved by position: which one "wins" is exactly the guess
    # that hid the first bug.
    with source.open("r", encoding="utf-8-sig", errors="replace") as handle:
        directives = {tuple(line[len("// cl:"):].split())
                      for line in handle.read().splitlines() if line.startswith("// cl:")}
    if not directives:
        return []
    if len(directives) > 1:
        raise SystemExit(
            f"{source}: conflicting `// cl:` directives: "
            + " | ".join(" ".join(d) for d in sorted(directives)) + ". Keep exactly one.")
    # Use '-' style options so MSYS/Cygwin shells don't rewrite
    # leading '/' arguments as Windows paths.
    flags = [f.replace("/", "-", 1) if f.startswith("/") else f
             for f in next(iter(directives))]
    return [_resolve_toolchain_include_flag(flag) for flag in flags]


def compiler_command(source, output):
    root = vc71_root()
    source_arg = source.relative_to(ROOT).as_posix()
    output_arg = output.relative_to(ROOT).as_posix()

    command = []
    if os.name != "nt":
        wine = shutil.which("wine")
        if wine is None:
            raise SystemExit("wine not found. Install Wine to run MSVC 7.1 on this host.")
        command.append(wine)

    if source.suffix.lower() == LIB_SUFFIX:
        raise SystemExit(f"{source.relative_to(ROOT)}: a static library is not compiled — "
                         "its rows read an archive member (see extract_lib_members)")

    if source.suffix.lower() == ".asm":
        # Pure MASM for bodies C++ cannot emit (e.g. SEH array-ctor prologues).
        assembler = root / "Vc7" / "bin" / "ml.exe"
        command += [
            str(assembler),
            "-nologo",
            "-c",
            "-Cx",
            f"-Fo{output_arg}",
            source_arg,
        ]
        return command, compiler_environment(root, source)

    compiler = root / "Vc7" / "bin" / "cl.exe"
    command += [
        str(compiler),
        "-nologo",
        "-c",
        "-O2",
        "-GR-",
        "-EHsc-",
    ]
    command += source_extra_flags(source)
    command += [
        f"-Fo{output_arg}",
        source_arg,
    ]
    return command, compiler_environment(root, source)


def _host_path(text):
    # /showIncludes uses Wine's configured drives, not necessarily Z:\. Resolve
    # the actual mapping: winepath may choose X: when it maps a nearer ancestor.
    path = text.strip().replace("\\", "/")
    if os.name != "nt" and re.match(r"^[A-Za-z]:", path):
        if not path[2:].startswith("/"):
            return None  # Drive-relative paths depend on an unknown Wine cwd.
        prefix = Path(os.environ.get("WINEPREFIX") or Path.home() / ".wine")
        drive = prefix / "dosdevices" / (path[0].lower() + ":")
        try:
            base = drive.resolve(strict=True)
        except (OSError, RuntimeError):
            return None
        if not base.is_dir():
            return None
        path = str(base / path[3:])
    if not os.path.isabs(path):
        path = str(ROOT / path)
    return os.path.normpath(path)


_CASEDIR_MEMO = {}


def _case_resolve(path):
    """Map a wine-reported path to the real on-disk path. Wine resolves
    case-insensitively and cl prints the REQUESTED casing (lowercased prefixes,
    'Basetype.h' for BaseType.h). Exact lookup can also succeed with the wrong
    casing on case-insensitive filesystems, so resolve each component from its
    parent directory. The repo bans case-colliding names, making lowercase
    matching unambiguous. Returns None when nothing matches."""
    current, parts = "/", path.split("/")
    if os.name == "nt":
        # A native path (C:\...) split on "/" was one unresolvable component:
        # every include note failed, no deps sidecar was ever written on
        # Windows, and the publish verification cache could never hit. Walk
        # from the drive root instead; cl reports lowercased prefixes here too.
        pure = Path(os.path.normpath(path))
        if not pure.anchor:
            return None
        current, parts = pure.anchor.upper(), pure.parts[1:]
    # ROOT and its ancestors already have their real spelling. Start at the
    # closest known ancestor, including for STLport's sibling ../include
    # search roots, without listing unrelated host/launcher directories.
    reported = path.replace("\\", "/") if os.name == "nt" else path
    for ancestor in (ROOT, *ROOT.parents):
        known = str(ancestor).replace("\\", "/") if os.name == "nt" else str(ancestor)
        prefix = known.rstrip("/") + "/"
        if reported.lower() == known.rstrip("/").lower():
            current, parts = str(ancestor), []
            break
        if reported.lower().startswith(prefix.lower()):
            current, parts = str(ancestor), reported[len(prefix):].split("/")
            break
    for part in parts:
        if not part:
            continue
        try:
            stat = os.stat(current)
            stamp = (stat.st_dev, stat.st_ino, stat.st_mtime_ns, stat.st_ctime_ns)
            cached = _CASEDIR_MEMO.get(current)
            # NTFS defers a directory's mtime (two creations in a row share
            # one stamp), so a miss re-lists and a hit is re-checked below.
            if cached is None or cached[0] != stamp or part.lower() not in cached[1]:
                listing = {name.lower(): name for name in os.listdir(current)}
                _CASEDIR_MEMO[current] = (stamp, listing)
            else:
                listing = cached[1]
        except OSError:
            return None
        real = listing.get(part.lower())
        if real is None:
            return None
        current = os.path.join(current, real)
    return current if os.path.lexists(current) else None


def _include_search_roots(source, command, env):
    if env.get("CL") or env.get("_CL_"):
        return None  # These implicit compiler options may add include roots.
    roots = {source.parent}
    compiler_roots = set()
    reported = {p for p in env.get("INCLUDE", "").split(";") if p}
    args = iter(command)
    for arg in args:
        if arg in ("-I", "/I"):
            path = next(args, None)
            if not path:
                return None
            reported.add(path)
        elif arg.startswith(("-I", "/I")) and len(arg) > 2:
            reported.add(arg[2:])
    for raw in reported:
        host = _host_path(raw)
        resolved = _case_resolve(host) if host is not None else None
        if resolved is None and host is not None and os.name == "nt":
            # A missing /I directory inventories as "absent", and NTFS lookups
            # are case-insensitive, so creating it later changes the digest.
            resolved = host
        if resolved is None:
            return None
        resolved = Path(resolved)
        roots.add(resolved)
        compiler_roots.add(resolved)
    if source_needs_stlport(source):
        # STLport's native-header macros expand to <../include/HEADER>
        # (_STLP_NATIVE_INCLUDE_PATH in stl/_config.h) and
        # _include_escapes_search_roots admits no ".." inside HEADER, so each
        # compiler include root R adds exactly one searched directory:
        # R/../include. The source directory is searched implicitly only for
        # quoted includes; it is not a compiler root for STLport's angle
        # includes and must not grow a phantom sibling /include root here.
        roots.update(root.parent / "include" for root in compiler_roots)
    # Expanded ../include roots can spell an existing Include directory with
    # different casing. WindowsPath cache keys fold case, but the inventory
    # serializes paths verbatim; use the actual spelling for both so a shared
    # cache cannot substitute another spelling's digest.
    roots = {Path(_case_resolve(str(root)) or root) for root in roots}
    return sorted(roots, key=str)


# /I. makes the checkout a search root. build/ and .git/ change on every
# compile, verify and commit, while session metadata directories may be
# mounted after a compile. Inventorying those trees made /I. receipts stale;
# no ordinary TU includes from them (_write_deps_sidecar refuses one that
# does), so they are skipped.
_UNWATCHED_ROOT_DIRS = ("build", ".git")

# Session metadata may be mounted into a private worktree after an object was
# compiled. They are not compiler inputs for an ordinary include operand, and
# walking them as part of a source's explicit /I. root makes that receipt stale
# as the agent session changes. `_include_escapes_search_roots` below refuses
# reusable caching when an include explicitly names one of these directories.
_UNWATCHED_ROOT_METADATA_DIRS = (".agents", ".codex", ".aws")
_ALL_UNWATCHED_ROOT_DIRS = _UNWATCHED_ROOT_DIRS + _UNWATCHED_ROOT_METADATA_DIRS
_UNWATCHED_GENERATED_DIRS = ("__pycache__",)


def _is_unwatched_include_path(path):
    try:
        parts = Path(path).resolve().relative_to(ROOT.resolve()).parts
    except (OSError, RuntimeError, ValueError):
        return False
    names = {part.lower() for part in parts}
    return bool(parts and parts[0].lower() in _ALL_UNWATCHED_ROOT_DIRS
                or names.intersection(_UNWATCHED_GENERATED_DIRS))


def _directory_inventory(root):
    def fail(error):
        raise error

    try:
        relative = Path(root).resolve().relative_to(ROOT.resolve())
    except (OSError, RuntimeError, ValueError):
        relative = None
    if relative is not None:
        parts = [part.lower() for part in relative.parts]
        if ((parts and parts[0] in _ALL_UNWATCHED_ROOT_DIRS)
                or any(part in _UNWATCHED_GENERATED_DIRS for part in parts)):
            return None  # An explicit root here needs a fresh input proof.

    directories = []
    top = Path(root).resolve() == ROOT.resolve()
    if not os.path.lexists(root):
        # The compiler finds nothing here, and a directory created here later
        # changes this digest, so absence is a reusable inventory entry.
        return "absent"
    if not root.is_dir():
        return None
    try:
        for directory, subdirs, files in os.walk(root, onerror=fail):
            if any(os.path.islink(os.path.join(directory, name)) for name in subdirs):
                return None  # os.walk would miss additions below a symlink.
            if top and Path(directory).resolve() == ROOT.resolve():
                unwatched = {name.lower() for name in _ALL_UNWATCHED_ROOT_DIRS}
                subdirs[:] = [name for name in subdirs if name.lower() not in unwatched]
            generated = {name.lower() for name in _UNWATCHED_GENERATED_DIRS}
            subdirs[:] = [name for name in subdirs if name.lower() not in generated]
            subdirs.sort()
            # Accepted TUs cannot include .cpp, so sibling source additions do not affect them.
            directories.append((_root_key(Path(directory)), subdirs[:],
                                sorted(name for name in files if not name.lower().endswith(".cpp"))))
    except OSError:
        return None
    return hashlib.sha256(json.dumps(directories).encode()).hexdigest()


def _inventory_for_roots(roots, cache=None):
    parts = []
    for root in roots:
        digest = cache.get(root) if cache is not None else None
        if digest is None:
            digest = _directory_inventory(root)
            if cache is not None and digest is not None:
                cache[root] = digest
        if digest is None:
            return None
        parts.append((_root_key(root), digest))
    return hashlib.sha256(json.dumps(parts).encode()).hexdigest()


def _inventory_cache_still_current(cache):
    return all(_directory_inventory(root) == digest for root, digest in cache.items())


def search_inventory(source, command, env, *, inventory_cache=None):
    """Fingerprint every directory where an include could take precedence.

    Hashing only /showIncludes dependencies misses a new header in an earlier
    search directory. A missing or unreadable directory cannot prove reuse.
    """
    roots = _include_search_roots(source, command, env)
    return _inventory_for_roots(roots, inventory_cache) if roots is not None else None


def _root_key(root):
    try:
        return root.relative_to(ROOT).as_posix()
    except ValueError:
        try:
            return "@ROOT_PARENT@/" + root.relative_to(ROOT.parent).as_posix()
        except ValueError:
            return str(root)


def _root_from_key(key):
    """Resolve a sidecar search-root key in this checkout.

    STLport's `<../include/...>` fallback can search one level above the
    checkout when `/I.` is present. Store that root relative to ROOT's parent
    so a warm sidecar remains meaningful in another worktree. Legacy absolute
    roots are accepted only when they still lie under this checkout or its
    parent; farther-away paths cannot safely be reused without the original
    compiler command.
    """
    marker = "@ROOT_PARENT@"
    if key == marker:
        return ROOT.parent
    if key.startswith(marker + "/"):
        suffix = key[len(marker) + 1:]
        if ".." in suffix.split("/") or "\\" in suffix:
            return None
        return ROOT.parent / Path(suffix)
    path = Path(key)
    if path.is_absolute():
        try:
            path.relative_to(ROOT)
            return path
        except ValueError:
            try:
                path.relative_to(ROOT.parent)
                return path
            except ValueError:
                return None
    if ".." in path.parts:
        return None
    return ROOT / path


def _recorded_inventory(meta, inventory_cache=None):
    keys = meta.get("search_roots")
    if not isinstance(keys, list) or not keys or not all(cache_path_is_valid(key) for key in keys):
        return None
    roots = [_root_from_key(key) for key in keys]
    if any(root is None for root in roots):
        return None
    return _inventory_for_roots(roots, inventory_cache)


_STLPORT_NATIVE_INCLUDE = re.compile(
    r"^_STLP_NATIVE_(?:C_HEADER|CPP_C_HEADER|CPP_RUNTIME_HEADER|HEADER|OLD_STREAMS_HEADER)\(([^)]*)\)$")
# A literal ends at its line (splices are joined first): an apostrophe in #error or
# #pragma text must not pair with a later quote and turn a string's "/*" into a comment.
_COMMENT_OR_LITERAL = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*[\s\S]*?\*/|//[^\n]*')
_INCLUDE_DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*include\b[ \t]*(.+)$", re.MULTILINE)


def _directive_text(path):
    try:
        text = Path(path).read_text(encoding="utf-8-sig", errors="replace")
    except OSError:
        return None
    if "??/" in text:
        return None  # A trigraph can splice a directive across lines.
    text = re.sub(r"\\\r?\n", "", text)
    return _COMMENT_OR_LITERAL.sub(
        lambda match: ("".join("\n" if char == "\n" else " " for char in match.group())
                       if match.group().startswith("/") else match.group()), text)


def _include_escapes_search_roots(path, stlport, roots=None, anchored=None):
    """True when an include in PATH may resolve outside the inventoried roots.
    A quoted include is searched first in its includer's own directory, so one
    that resolves there cannot be shadowed by a header added anywhere else;
    such targets are added to ANCHORED (they need no enclosing search root)."""
    text = _directive_text(path)
    if text is None:
        return True
    for match in _INCLUDE_DIRECTIVE.finditer(text):
        operand = match.group(1).strip()
        native = _STLPORT_NATIVE_INCLUDE.fullmatch(operand)
        if (stlport and Path(path).is_relative_to(ROOT / "inputs" / "vendor" / "stlport")
                and native and re.fullmatch(r"[\w./\\-]+", native.group(1))
                and not native.group(1).lower().endswith(".cpp")
                and ".." not in native.group(1).replace("\\", "/").split("/")):
            continue
        if not operand or operand[0] not in ('"', '<'):
            return True  # Macro-expanded includes have unknown search paths.
        end = operand.find('"' if operand[0] == '"' else '>', 1)
        if end < 0 or operand[1:end].lower().endswith(".cpp"):
            return True
        include = operand[1:end].replace("\\", "/")
        if operand[0] == '"' and anchored is not None:
            try:
                local = (Path(path).parent / include).resolve(strict=True)
            except (OSError, RuntimeError):
                local = None
            if local is not None and local.is_file():
                anchored.add(local)
                continue
        # These top-level trees are omitted from the /I. inventory. An
        # explicit include beneath one cannot use that reusable cache; the
        # census can still prove it with a fresh preprocessor receipt.
        components = [component.lower() for component in include.split("/")]
        if (components[0] in _ALL_UNWATCHED_ROOT_DIRS
                or any(component in _UNWATCHED_GENERATED_DIRS for component in components)):
            return True
        if ".." in include.split("/"):
            if roots is None:
                return True
            candidates = [Path(root) / include for root in roots]
            if operand[0] == '"':
                candidates.insert(0, Path(path).parent / include)
            root_paths = [Path(root).resolve() for root in roots]
            found = False
            for candidate in candidates:
                try:
                    resolved = candidate.resolve(strict=True)
                except (OSError, RuntimeError):
                    continue
                if not resolved.is_file():
                    continue
                found = True
                if not any(resolved.is_relative_to(root) for root in root_paths):
                    return True
            if not found:
                return True
    return False


_ESCAPES_MEMO = {}


def _include_escapes_memo(path, stlport, roots, anchored, inventory):
    """_include_escapes_search_roots, remembered per header.

    Every TU of a family re-reads the same few hundred STLport and Zero Hour
    headers; parsing and resolving them again for each TU was most of a
    compile's Python time (#208). The key holds everything the answer reads:
    the file's own stat, the STLport mode, the search roots and the inventory
    digest of those roots taken before this compile. A header edited, or a
    file added or removed anywhere under a root, gives a new key. Without an
    inventory there is no proof that nothing moved, so nothing is cached.
    """
    if inventory is None or roots is None:
        return _include_escapes_search_roots(path, stlport, roots, anchored)
    try:
        stat = os.stat(path)
    except OSError:
        return _include_escapes_search_roots(path, stlport, roots, anchored)
    key = (str(path), stat.st_mtime_ns, stat.st_size, stlport,
           tuple(str(root) for root in roots), inventory)
    hit = _ESCAPES_MEMO.get(key)
    if hit is None:
        found = set()
        hit = (_include_escapes_search_roots(path, stlport, roots, found), frozenset(found))
        _ESCAPES_MEMO[key] = hit
    anchored.update(hit[1])
    return hit[0]


def _under_any_root(path, roots):
    """any(path.is_relative_to(root) for root in roots), without pathlib's
    walk over every parent: the same case-folded string test it makes."""
    fold = str.lower if os.name == "nt" else str
    text = fold(str(path))
    for root in roots:
        if not Path(root).is_absolute():
            if Path(path).is_relative_to(root):
                return True
            continue
        prefix = fold(str(root))
        if text == prefix or text.startswith(prefix if prefix.endswith(os.sep) else prefix + os.sep):
            return True
    return False


def _legacy_header_free(source, command, env):
    if env.get("CL") or env.get("_CL_"):
        return False
    if any(arg.lower().startswith(("-fi", "/fi", "-yu", "/yu", "-yc", "/yc", "@"))
           for arg in command):
        return False
    text = _directive_text(source)
    if text is None:
        return False
    return re.search(r"^[ \t]*#[ \t]*(?:include|import|using)\b", text, re.MULTILINE) is None


_HASH_MEMO = {}


def cache_path_is_valid(path):
    if not isinstance(path, str) or not path or "\0" in path:
        return False
    try:
        os.fsencode(path)
    except UnicodeError:
        return False
    return True


def _hash_file(path):
    try:
        stat = os.stat(path)
        stamp = (stat.st_dev, stat.st_ino, stat.st_size, stat.st_mtime_ns, stat.st_ctime_ns)
        cached = _HASH_MEMO.get(path)
        if cached and cached[0] == stamp:
            return cached[1]
        # Two same-size writes can share a filesystem tick. Only memoize
        # stamps already older than a coarse (two-second) tick before reading.
        cutoff = time.time_ns() - 2_000_000_000
        digest = hashlib.md5(Path(path).read_bytes()).hexdigest()
        after = os.stat(path)
        if stamp != (after.st_dev, after.st_ino, after.st_size, after.st_mtime_ns, after.st_ctime_ns):
            return None  # A concurrent writer cannot produce a reusable receipt.
    except (OSError, ValueError):
        return None
    if max(stat.st_mtime_ns, stat.st_ctime_ns) < cutoff:
        _HASH_MEMO[path] = (stamp, digest)
    return digest


def _deps_sidecar(output):
    return output.with_suffix(".deps.json")


def _portable(text):
    # Normalize ROOT-dependent path spellings (host and wine forms) so
    # fingerprints and sidecars stay valid across checkouts of the same tree —
    # a worktree seeded with the main clone's warm cache starts warm.
    if os.name != "nt":
        text = text.replace(wine_path(ROOT), "@ROOT@")
    return text.replace(str(ROOT), "@ROOT@")


def wine_drives(env):
    """The same drive-letter entries as [a-z]:, without listing device nodes.

    Wine changes non-drive entries in dosdevices during startup. Their names
    and the directory's generation do not contribute to a compile command.
    Probe every possible drive explicitly, including dangling mappings.
    """
    prefix = Path(env.get("WINEPREFIX") or os.environ.get("WINEPREFIX") or Path.home() / ".wine")
    drives = []
    for letter in "abcdefghijklmnopqrstuvwxyz":
        drive = prefix / "dosdevices" / (letter + ":")
        if drive.exists() or drive.is_symlink():
            drives.append(drive)
    return drives


def _cmd_fingerprint(command, env):
    payload = [[_portable(part) for part in command], _portable(env.get("INCLUDE", ""))]
    if os.name != "nt":
        # A drive can be remapped while the command's X:\... spelling stays
        # unchanged. The old host headers then cannot prove the new compile.
        mappings = []
        for drive in wine_drives(env):
            try:
                target = str(drive.resolve(strict=True))
            except (OSError, RuntimeError):
                target = None
            mappings.append((drive.name, target))
        payload.append(mappings)
    return hashlib.md5(json.dumps(payload).encode()).hexdigest()


def _write_deps_sidecar(source, output, fingerprint, stdout_text, is_cl,
                        command, env, inventory_before, retry_dirs):
    """Record the compile's exact inputs so compile_is_current can prove reuse.
    Uncacheable situations (unparseable include note, .asm with an include
    directive) fail LOUD and write no sidecar — that TU then always recompiles,
    visibly, instead of silently reusing a possibly-stale obj."""
    deps = {}
    dep_paths = []
    problems = []
    if is_cl:
        for line in stdout_text.splitlines():
            if not line.startswith("Note: including file:"):
                continue
            reported = _host_path(line[len("Note: including file:"):])
            host = _case_resolve(reported) if reported is not None else None
            if host is None:
                problems.append(line.strip()[:120])
                continue
            rel = os.path.relpath(host, ROOT)
            key = host if rel.startswith("..") else rel
            if key in deps:
                continue
            digest = _hash_file(host)
            if digest is None:
                problems.append(host)
            else:
                deps[key] = digest
                dep_paths.append(Path(host))
        if not deps:
            # A TU with no #include genuinely has no notes — empty deps is
            # correct there. Notes missing DESPITE includes is the broken case.
            text = _directive_text(source)
            if text is None or _INCLUDE_DIRECTIVE.search(text):
                problems.append("(cl produced no include notes despite #include lines)")
    else:
        head = source.read_text(encoding="utf-8", errors="replace")
        if re.search(r"^\s*include\s", head, re.IGNORECASE | re.MULTILINE):
            problems.append("(.asm uses an include directive; deps unknown)")
    roots = _include_search_roots(source, command, env) if is_cl else []
    if is_cl and any(_is_unwatched_include_path(path) for path in dep_paths):
        problems.append("(a header is included from an unwatched checkout directory)")
    anchored = set()
    stlport = source_needs_stlport(source) if is_cl else False
    if is_cl and any(_include_escapes_memo(
            path, stlport, roots, anchored, inventory_before) for path in [source, *dep_paths]):
        problems.append("(macro or parent-traversing include has unknown search roots)")
    if is_cl and (roots is None or any(
            not _under_any_root(path, roots)
            and path.resolve() not in anchored for path in dep_paths)):
        problems.append("(included header lies outside the snapshotted search roots)")
    if is_cl and any(path.suffix.lower() == ".cpp" for path in dep_paths):
        problems.append("(.cpp includes are outside the directory inventory)")
    inventory = _inventory_for_roots(roots) if roots is not None and is_cl else None
    if is_cl and (inventory_before is None or inventory != inventory_before):
        problems.append("(include search directories changed during compile or are unreadable)")
    if problems:
        print(f"deps-cache: not caching {source.relative_to(ROOT)} — {problems[:3]}",
              file=sys.stderr)
        _deps_sidecar(output).unlink(missing_ok=True)
        return
    payload = {"version": 2, "cmd": fingerprint, "source": _hash_file(str(source)),
               "deps": deps, "inventory": inventory, "retry_dirs": retry_dirs,
               "search_roots": [_root_key(root) for root in roots]}
    tmp = _deps_sidecar(output).with_suffix(".tmp")
    tmp.write_text(json.dumps(payload))
    tmp.replace(_deps_sidecar(output))


def _compile_receipt_preflight(source, output):
    """Shared receipt checks that precede any compiler/tool discovery."""
    sidecar = _deps_sidecar(output)
    if not output.exists() or not sidecar.exists():
        return None
    try:
        meta = json.loads(sidecar.read_text())
    except (OSError, ValueError):
        return None
    if (not isinstance(meta, dict) or not isinstance(meta.get("deps"), dict)
            or not isinstance(meta.get("source"), str) or not meta["source"]):
        return None
    if not all(cache_path_is_valid(path) and isinstance(digest, str) and digest
               for path, digest in meta["deps"].items()):
        return None
    if not isinstance(meta.get("retry_dirs", []), list) or not all(
            isinstance(path, str) for path in meta.get("retry_dirs", [])):
        return None
    is_cl = source.suffix.lower() != ".asm"
    if meta.get("version") not in (None, 2):
        return None
    if not is_cl and meta.get("version") is None:
        try:
            text = source.read_text(encoding="utf-8", errors="replace")
        except OSError:
            return None
        if re.search(r"^\s*include\s", text, re.IGNORECASE | re.MULTILINE):
            return None  # Old assembler receipts did not prove include bytes.
    legacy_header_free = is_cl and meta.get("version") is None
    if legacy_header_free and meta.get("deps") != {}:
        return None
    retry_dirs = meta.get("retry_dirs", [])
    if retry_dirs:
        current = [d.relative_to(ROOT).as_posix() for d in _SWEEP_INCLUDE_DIRS if d.exists()]
        if retry_dirs != current:
            return None
    return meta, is_cl, legacy_header_free, retry_dirs


def validate_coff(data):
    """Reject incomplete i386 objects before trusting a compile receipt."""
    if len(data) < 20:
        raise ValueError("truncated COFF header")
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data)
    if machine != 0x14c or opt != 0:
        raise ValueError("not an i386 COFF object")
    section_end = 20 + nsec * 40
    if section_end > len(data):
        raise ValueError("truncated COFF section table")
    strings = b""
    if symptr or nsym:
        end = symptr + nsym * 18
        if symptr < section_end or end + 4 > len(data):
            raise ValueError("truncated COFF symbol table")
        length = u32(data, end)
        if length < 4 or end + length > len(data):
            raise ValueError("truncated COFF string table")
        strings = data[end:end + length]

    def long_name(offset):
        if offset < 4 or offset >= len(strings) or strings.find(b"\0", offset) < 0:
            raise ValueError("invalid COFF string offset")

    for k in range(nsec):
        offset = 20 + k * 40
        name = data[offset:offset + 8].rstrip(b"\0")
        if name.startswith(b"/"):
            long_name(int(name[1:]))
        size, raw, rel = struct.unpack_from("<III", data, offset + 16)
        nrel, nline = struct.unpack_from("<HH", data, offset + 32)
        line = u32(data, offset + 28)
        if ((raw and (raw < section_end or raw + size > len(data)))
                or (nrel and (rel < section_end or rel + nrel * 10 > len(data)))
                or (nline and (line < section_end or line + nline * 6 > len(data)))):
            raise ValueError("truncated COFF section contents")
        if size and not raw and not (u32(data, offset + 36) & 0x80):
            raise ValueError("missing COFF section contents")
    index = 0
    while index < nsym:
        offset = symptr + index * 18
        if data[offset:offset + 4] == b"\0" * 4:
            long_name(u32(data, offset + 4))
        index += 1 + data[offset + 17]
        if index > nsym:
            raise ValueError("truncated COFF auxiliary symbols")


def object_is_valid(output):
    try:
        validate_coff(Path(output).read_bytes())
        return True
    except (OSError, ValueError, struct.error):
        return False


def compile_is_current(source, output, *, check_command=True, inventory_cache=None):
    """Reuse only when command, source, included headers and search paths agree.
    This is what makes skipping a TU in the full gate safe — the old behavior
    (recompile everything / trust BUILD_RECOMPILE_ONLY blindly) either burned
    ~17 min per gate or could re-verify a stale obj after a header edit."""
    if not object_is_valid(output):
        return False
    receipt = _compile_receipt_preflight(source, output)
    if receipt is None:
        return False
    meta, is_cl, legacy_header_free, retry_dirs = receipt
    if check_command:
        command, env = compiler_command(source, output)
        if meta.get("cmd") != _cmd_fingerprint(command, env):
            return False
        if legacy_header_free and not _legacy_header_free(source, command, env):
            return False
        if retry_dirs:
            command += ["-I" + str(ROOT / d) for d in retry_dirs]
    elif legacy_header_free:
        return False  # The command-free hook cannot prove absence of forced includes.
    if meta.get("source") != _hash_file(str(source)):
        return False
    for dep, digest in meta.get("deps", {}).items():
        path = dep if os.path.isabs(dep) else str(ROOT / dep)
        if _hash_file(path) != digest:
            return False
    if is_cl and not legacy_header_free:
        inventory = (search_inventory(source, command, env, inventory_cache=inventory_cache)
                     if check_command else _recorded_inventory(meta, inventory_cache))
        if inventory is None or meta.get("inventory") != inventory:
            return False
    return True


def format_bytes(data):
    return " ".join(f"{byte:02x}" for byte in data)


_FUNCTION_ROWS_CACHE = {}


def load_all_function_rows():
    # One verification parsed the 30 MB ledger four times (11.6 s of a 27 s
    # add_match hold on the ledger lock, measured 2026-09-04 with 40 fleet
    # seats queued behind it). Memoize per process, keyed on the file's identity
    # so a ledger rewritten mid-run is re-read rather than served stale.
    st = FUNCTIONS.stat()
    key = (st.st_mtime_ns, st.st_size)
    rows = _FUNCTION_ROWS_CACHE.get(key)
    if rows is None:
        with FUNCTIONS.open("r", encoding="utf-8", newline="") as handle:
            rows = list(csv.DictReader(handle))
        _FUNCTION_ROWS_CACHE.clear()
        _FUNCTION_ROWS_CACHE[key] = rows
    return [dict(row) for row in rows]


def load_function_rows():
    return [row for row in load_all_function_rows() if row["status"] == "matched"]


SCAFFOLD_NOTE = re.compile(r"\s*gen-dump\s*(?:$|[;,])")


def is_scaffold_row(row):
    """True for a machine byte-dump row: it pins bytes and a boundary only.

    A gen-dump row claims no identity and no source, so every "is this address
    still open work?" question must answer yes over it. Tools that treat the
    ledger's address set as "done" go blind across the whole dump pass
    otherwise -- targets/game/reverse/reloc_names.csv is REGENERATED by the full gate, so a
    dump row swallowing an address silently deletes a recovered name.
    """
    # The marker is the whole first token. Free text that merely begins with it,
    # such as "gen-dump conversion; ..." on a row of real C++, is not the marker.
    return bool(SCAFFOLD_NOTE.match(row.get("notes") or ""))


def load_claim_rows(*, counting_dumps, matched_only):
    """Ledger rows for a claim question; `counting_dumps` says WHICH question.

    Two questions get conflated, and the conflation is a bug that has landed
    four separate times. "Is this ground spoken for?" is an over-claim guard and
    a dump does count: counting_dumps=True. "Do we have source for this?" is a
    work finder and a dump does not: counting_dumps=False, which is
    is_scaffold_row's rule and the only correct one. Answering by source path
    instead hides the 349 gen-dump rows that live outside game/gen_asm/.

    matched_only mirrors check_csv's overlap rule: an unmatched row is a
    hypothesis about an address, not proof the ground is spoken for.

    Neither argument is defaulted, and both are keyword-only, because a default
    is exactly how the wrong answer reached tool number four in silence.
    """
    rows = load_all_function_rows()
    if matched_only:
        rows = [row for row in rows if row["status"] == "matched"]
    if not counting_dumps:
        rows = [row for row in rows if not is_scaffold_row(row)]
    return rows


def follow_thunk(data, sections, rva, low, high):
    """The body an incremental-link thunk stands for, or rva when it is not one.

    The .text bound is what tells a thunk from a coincidence. Any byte can be
    0xE9 -- 0xA5E88E is the tail of a `mov` immediate inside a d3dx9 body -- and
    reading the four bytes after one as a displacement then yields an arbitrary
    address. Unbounded, that address is not merely wrong but unmappable: it
    reached new_starts.py's boundary scan as RVA -0x2AD9506D and crashed it.
    """
    offset = rva_to_file_offset(sections, rva)
    if data[offset] != 0xE9:
        return rva
    body = rva + 5 + struct.unpack_from("<i", data, offset + 1)[0]
    return body if low <= body < high else rva


def build_call_thunks():
    # Intra-module calls don't target a function's body directly -- they go through
    # the incremental-link thunk table, a block of 5-byte `jmp body` entries near the
    # start of .text. Map each body to its (lowest-addressed = ILT) thunk so that a
    # call to a matched function resolves to the address the original code called.
    data = EXE.read_bytes()
    text = next(section for section in pe_sections(data) if section["name"] == ".text")
    lo, size, raw = text["rva"], text["size"], text["raw_pointer"]
    body_to_thunks = {}
    pos, end = raw, raw + size - 5
    while True:
        pos = data.find(b"\xe9", pos, end)
        if pos == -1:
            break
        thunk_rva = (pos - raw) + lo
        target = thunk_rva + 5 + struct.unpack_from("<i", data, pos + 1)[0]
        if lo <= target < lo + size:
            # incremental linking creates one thunk block per re-link; a body can
            # have several thunks and different call sites use different ones
            body_to_thunks.setdefault(target, []).append(thunk_rva)
        pos += 1
    return body_to_thunks


def load_symbol_map():
    # Candidate addresses for resolving relative calls (REL32), most-likely first.
    # Incremental linking makes the callee encoding site-specific: objs linked
    # earlier call a matched function through its incremental-link thunk, objs
    # re-linked in place call the body directly. Both are legitimate, so a matched
    # function maps to [thunk, body] and the comparison picks whichever the target
    # actually used; anything else still fails the byte comparison loudly.
    # targets/game/reverse/symbols.csv holds callees we do not own source for yet (CRT helpers
    # like __ftol2) at their exact call-target address, plus specific incremental-
    # link thunks build_call_thunks does not auto-discover. It is ADDITIVE: each
    # pinned address becomes one more candidate, so a matched name and a hand-pinned
    # thunk for the same name coexist and each call site picks whichever it encodes.
    # Notes are not read here, deliberately: a `route=` row (an address calls
    # ENCODE rather than one the function lives at — see pin_consistency.py,
    # "ROUTING IS NOT IDENTITY") is one more candidate and nothing else. The note
    # changes only what pin_consistency may conclude from two addresses sharing a
    # name; it never changes what this resolver does or what the bytes must be.
    thunks = build_call_thunks()
    symbol_map = {}
    aliases = []
    for row in load_all_function_rows():
        body = int(row["target_rva"], 16)
        symbol_map[row["name"]] = thunks.get(body, []) + [body]
        # A row whose source emits its body under an object-symbol= name is
        # the same body: a caller compiled against that emitted name calls the
        # ledger row (re_attempts 59002/59046/59065/59164/59324). A funclet's
        # $L label is TU-local and names nothing outside its TU.
        alias = ledger_object_symbol(row)
        if alias != row["name"] and not alias.startswith("$"):
            aliases.append((alias, thunks.get(body, []) + [body]))
    # Only a name no ledger row carries, emitted by exactly one row: a real
    # row's name keeps only its own address, and two rows emitting one name
    # give it no single identity.
    emitted = {}
    for alias, candidates in aliases:
        emitted.setdefault(alias, []).append(candidates)
    for alias, found in emitted.items():
        if alias not in symbol_map and len(found) == 1:
            symbol_map[alias] = found[0]
    if SYMBOLS.exists():
        # Membership sets mirroring the candidate lists, built only for the names
        # symbols.csv actually pins: `candidate not in candidates` is a linear
        # scan of a list that reaches 9,155 entries, and cost 2.72s of this
        # function's 3.09s. Building all 160k up front would just move the cost.
        # The lists stay lists, in append order — the resolver seeds from
        # candidates[0], stops at the first displacement that reproduces retail,
        # and reports the last one on failure.
        members = {}
        with SYMBOLS.open("r", encoding="utf-8", newline="") as handle:
            for row in csv.DictReader(handle):
                address = int(row["address"], 16)
                name = row["name"]
                candidates = symbol_map.setdefault(name, [])
                seen = members.get(name)
                if seen is None:
                    seen = members[name] = set(candidates)
                # a pinned body gets its incremental-link thunks too, same as a
                # ledger row: call sites encode the thunk, not the body
                for candidate in thunks.get(address, []) + [address]:
                    if candidate not in seen:
                        seen.add(candidate)
                        candidates.append(candidate)
    return symbol_map


# Sweep environment include dirs (header-only). Added on a *retry* when a source
# fails to open an include that only exists under the GeneralsMD/reference tree
# (e.g. the sweep-shim windows.h, or NetworkDefs.h pulled in by it). Off the
# default path so they never change codegen for the 10k+ already-matched sources.
_SWEEP_INCLUDE_DIRS = [
    ROOT / "inputs/reference" / "shims" / "sweep",
    ROOT / "inputs/reference" / "CnC_Generals_Zero_Hour" / "GeneralsMD" / "Code",
    ROOT / "inputs/reference" / "CnC_Generals_Zero_Hour" / "GeneralsMD" / "Code" / "Include",
]


_CL_ERROR = re.compile(r"(?:fatal\s+)?error\s+(C\d+):\s*(.*)", re.I)


def first_cl_error(text):
    """Grouping key for one cl.exe transcript.

    The file(line) prefix is stripped so TUs that share a root cause (the same
    missing header, the same undeclared identifier) collapse into one bucket.
    layout_witness --compile prints these buckets; swallowing SystemExit used
    to leave the 289 failing reference TUs unattributed.
    """
    if not text or not str(text).strip():
        return "(empty compiler output)"
    leftover = []
    for raw in str(text).splitlines():
        line = raw.strip()
        if not line or line.startswith("Note: including file:"):
            continue
        if line.lower().startswith("compile failed:"):
            continue
        match = _CL_ERROR.search(line)
        if match:
            return f"{match.group(1)}: {match.group(2).strip()}"
        leftover.append(line)
    for line in leftover:
        if line.lower().startswith("warning"):
            continue
        return line[:200]
    return "(unrecognized compiler output)"


# After a fatal error (C1xxx) MSVC has nothing left to do but exit. Under
# WineHQ 11 on the hosted census runner, cl.exe -c and -E on a TU whose base
# include path lacks a header (BaseHeightMap_loadRoadsAndBridges.cpp: C1083
# for d3d8.h, before the sweep-include retry) print C1083 and then spin at
# 100% CPU forever; four of them stalled the census's whole BUILD_POOL=4 for
# hours. A compiler still running this long after printing a fatal error is
# killed and reported as that failure.
COMPILER_FATAL_GRACE = 10  # seconds
_COMPILER_FATAL = re.compile(rb"\bfatal error C1\d{3}\b")
_COMPILER_POLL = 0.5  # seconds between checks of a running compiler


def _kill_compiler_tree(process):
    # The compiler runs in its own session, so its process group is the whole
    # tree it launched (Wine's loader, cl.exe and anything they spawned) and
    # nothing else: a wineserver started beforehand (`wineserver -p`) or one
    # that daemonized itself has left the group and keeps serving.
    if os.name == "posix":
        try:
            os.killpg(process.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
    else:
        process.kill()
    process.wait()


def _reported_fatal(handle, scanned):
    """(fatal error printed?, bytes scanned) for a compiler's output file.

    os.pread leaves the shared file offset alone: the compiler is still
    writing through the same open file description.
    """
    size = os.fstat(handle.fileno()).st_size
    start = max(0, scanned - 32)  # a message split across two reads
    chunk = os.pread(handle.fileno(), size - start, start) if size > start else b""
    return bool(_COMPILER_FATAL.search(chunk)), size


@contextmanager
def _compiler_output_files():
    if sys.platform == "win32":
        # Preserve Windows delete-on-close behavior for inherited handles.
        with tempfile.TemporaryFile() as stdout, tempfile.TemporaryFile() as stderr:
            yield stdout, stderr
        return
    # Anonymous TemporaryFile descriptors have no pathname on Linux. Keep
    # diagnostic outputs named until their handles close so the cycle audit
    # can identify them; build/ already owns mutable compiler outputs.
    output_root = ROOT / "build"
    output_root.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="compiler-output-", dir=output_root) as temporary, \
            open(Path(temporary) / "stdout", "w+b") as stdout, \
            open(Path(temporary) / "stderr", "w+b") as stderr:
        yield stdout, stderr


_CREATE_SUSPENDED = 0x00000004
_TOKEN_VIRTUALIZATION_ENABLED = 24  # TOKEN_INFORMATION_CLASS


def _start_unvirtualized(process):
    """Turn UAC file virtualization off in a suspended compiler, then resume it.

    MSVC 7.1's cl.exe is a 32-bit executable with no manifest, so native
    Windows runs it with UAC file virtualization (the luafv filter) on. On
    Windows 11 build 26300, luafv then keeps kernel File handles in the System
    process that are never released: about 420 per real TU, so a full gate of
    ~20,000 TUs took 8 GB of paged pool and pushed the host into paging (#208).
    The same compile with virtualization off leaks none and writes the same
    object; the build never writes where virtualization would redirect it.
    Whatever fails here, the process is resumed and compiles as before.
    """
    import ctypes
    handle = ctypes.c_void_p(int(process._handle))
    try:
        advapi32 = ctypes.WinDLL("advapi32", use_last_error=True)
        token = ctypes.c_void_p()
        # TOKEN_QUERY | TOKEN_ADJUST_DEFAULT
        if advapi32.OpenProcessToken(handle, 0x0008 | 0x0080, ctypes.byref(token)):
            try:
                off = ctypes.c_ulong(0)
                advapi32.SetTokenInformation(token, _TOKEN_VIRTUALIZATION_ENABLED,
                                             ctypes.byref(off), ctypes.sizeof(off))
            finally:
                ctypes.windll.kernel32.CloseHandle(token)
    finally:
        ctypes.WinDLL("ntdll").NtResumeProcess(handle)


def watch_compiler(command, env, *, merge_output, timeout=None, timeout_note=b""):
    """Run one compiler process; return a CompletedProcess with bytes output.

    Output goes through regular files: Wine services can inherit the
    compiler's standard handles and outlive its launcher, so a pipe's EOF may
    never come. merge_output sends stderr into stdout (stderr is then empty).
    A compiler still running COMPILER_FATAL_GRACE seconds after printing a
    fatal error returns 125, and one still running after `timeout` seconds
    returns 124 with `timeout_note` as its stderr; either way its whole process
    tree is killed first.
    """
    watch_fatal = hasattr(os, "pread")  # POSIX hosts, where Wine runs cl.exe
    with _compiler_output_files() as (stdout, stderr):
        native = os.name == "nt"
        process = subprocess.Popen(command, cwd=ROOT, env=env, stdout=stdout,
                                   stderr=subprocess.STDOUT if merge_output else stderr,
                                   start_new_session=True,
                                   creationflags=_CREATE_SUSPENDED if native else 0)
        if native:
            _start_unvirtualized(process)
        diagnostics = stdout if merge_output else stderr
        started = time.monotonic()
        fatal_at = None
        scanned = 0
        try:
            while True:
                elapsed = time.monotonic() - started
                if timeout is not None and elapsed >= timeout:
                    _kill_compiler_tree(process)
                    return subprocess.CompletedProcess(command, 124, b"", timeout_note)
                wait = _COMPILER_POLL if timeout is None else min(_COMPILER_POLL, timeout - elapsed)
                try:
                    returncode = process.wait(timeout=wait)
                    break
                except subprocess.TimeoutExpired:
                    pass
                if not watch_fatal:
                    continue
                if fatal_at is None:
                    fatal, scanned = _reported_fatal(diagnostics, scanned)
                    if fatal:
                        fatal_at = time.monotonic()
                elif time.monotonic() - fatal_at >= COMPILER_FATAL_GRACE:
                    _kill_compiler_tree(process)
                    returncode = 125
                    note = (b"\ncompiler still running %g s after a fatal error; killed\n"
                            % COMPILER_FATAL_GRACE)
                    diagnostics.seek(0, os.SEEK_END)
                    diagnostics.write(note)
                    break
        except BaseException:
            _kill_compiler_tree(process)
            raise
        stdout.seek(0)
        stderr.seek(0)
        return subprocess.CompletedProcess(command, returncode, stdout.read(), stderr.read())


def run_compiler(command, env):
    """watch_compiler with merged output decoded as subprocess's text=True would."""
    result = watch_compiler(command, env, merge_output=True)
    text = result.stdout.decode(locale.getpreferredencoding(False))
    return subprocess.CompletedProcess(command, result.returncode,
                                       text.replace("\r\n", "\n").replace("\r", "\n"))


def try_compile_source(source, output, *, input_proof=None):
    """Compile `source` to `output`. Return (ok, filtered_output, returncode).

    Same retries as compile_source (sweep-include path, transient Wine launch)
    but never raises SystemExit on a compiler error: layout_witness groups the
    message, and a raised SystemExit is how wine-not-found still fails loud.
    """
    output.parent.mkdir(parents=True, exist_ok=True)
    _deps_sidecar(output).unlink(missing_ok=True)
    command, env = compiler_command(source, output)
    is_cl = source.suffix.lower() != ".asm"
    # Fingerprint the BASE command: the sweep-include retry below is a
    # deterministic function of these same inputs, so cache validity holds.
    fingerprint = _cmd_fingerprint(command, env)
    inventory_before = search_inventory(source, command, env) if is_cl else None
    retry_dirs = []
    filtered = ""
    code = 1
    for attempt in range(3):
        before = input_proof.before(source, output, command, env) if input_proof else None
        result = run_compiler(command + (["-showIncludes"] if is_cl else []), env)
        stdout = result.stdout or ""
        filtered = "\n".join(l for l in stdout.splitlines()
                             if not l.startswith("Note: including file:"))
        code = result.returncode
        if code == 0:
            _write_deps_sidecar(source, output, fingerprint, stdout, is_cl,
                                command, env, inventory_before, retry_dirs)
            if input_proof:
                input_proof.after(source, output, command, env, before, stdout)
            return True, filtered, 0
        # Retry once with the sweep include dirs on the path (header resolution
        # only — never affects codegen of already-matched sources).
        if attempt == 0 and any(d.exists() for d in _SWEEP_INCLUDE_DIRS):
            missing = any("Cannot open include file" in l for l in stdout.splitlines())
            if missing:
                env = dict(env)
                extra = ";".join(wine_path(d) for d in _SWEEP_INCLUDE_DIRS if d.exists())
                env["INCLUDE"] = env["INCLUDE"] + ";" + extra
                command = list(command) + [f"-I{wine_path(d)}" for d in _SWEEP_INCLUDE_DIRS if d.exists()]
                retry_dirs = [d.relative_to(ROOT).as_posix() for d in _SWEEP_INCLUDE_DIRS if d.exists()]
                inventory_before = search_inventory(source, command, env) if is_cl else None
                continue
        transient = (not stdout.strip()
                     or "Application could not be started" in stdout
                     or "ShellExecuteEx failed" in stdout)
        if not transient or attempt == 2:
            return False, filtered, code
        print(f"retrying transient Wine launch failure for "
              f"{source.relative_to(ROOT)} ({attempt + 2}/3)", file=sys.stderr)
    return False, filtered, code


def compile_source(source, output, *, input_proof=None):
    if input_proof is None:
        ok, text, code = try_compile_source(source, output)
    else:
        ok, text, code = try_compile_source(source, output, input_proof=input_proof)
    if ok:
        return
    print(f"compile failed: {source.relative_to(ROOT)}", file=sys.stderr)
    if text:
        print(text)
    raise SystemExit(code)


def is_funclet_row(row, object_symbol):
    """True for a gen-funclet row pinned to a compiler-local $L label."""
    return bool("gen-funclet" in (row.get("notes") or "")
                and re.fullmatch(r"\$L\d+", object_symbol))


def holds_funclet(body, relocs, target):
    """True if `body` starts with this row's funclet.

    Pre-link, every relocation site holds an addend rather than the address the
    linker wrote, so those bytes are masked out of both sides -- the same
    comparison compile_function makes, one step earlier and without the pins.
    """
    size = len(target)
    if len(body) < size:
        return False
    left, right = bytearray(body[:size]), bytearray(target)
    masked = set()
    for offset, _rtype, _sym in relocs:
        if offset + 4 <= size:
            left[offset:offset + 4] = right[offset:offset + 4] = b"\0\0\0\0"
            masked.update(range(offset, offset + 4))
    # A body whose every byte is a relocation site compares equal to ANY target
    # of its length, because nothing of it is left to compare. That is not a
    # match, it is an absence of evidence, and counting it is how a DATA table
    # ends up tying with a real funclet: AIPlayer.cpp's $L86009 is four label
    # pointers ($L78697..$L78700) covering all eight bytes, and it tied with
    # $L85915, which decodes to retail's own `lea ecx,[ebp-0x1c]; jmp <dtor>`.
    # Requiring one surviving byte separates them without choosing between them.
    if len(masked) >= size:
        return False
    return left == right


def funclet_scan(path, row, target):
    """Every $L in the parent's group, with what the comparison actually saw.

    Returns [(label, bodylen, surviving, held)], where `surviving` counts the
    bytes NOT covered by a relocation -- the evidence the comparison had to work
    with -- and `held` is holds_funclet's verdict. funclet_candidates is this
    filtered to the ones that held; the rest exists so a refusal can SHOW its
    reasoning instead of dying with a bare label. `surviving=0` beside
    `held=True` is the whole diagnosis of a body that matches on nothing.
    """
    parent = re.search(r"(?:^|;)parent=([^;]+)", row.get("notes", ""))
    if not parent:
        return []
    stat = path.stat()
    _data, _sections, symbols = _object_layout(str(path), stat.st_mtime_ns, stat.st_size)
    handler = f"__ehhandler${parent.group(1)}"
    group = {s["section"] for s in symbols
             if s["name"] in (handler, parent.group(1)) and s["section"] > 0}
    if not group:
        return []
    size = len(target)
    seen = []
    for symbol in symbols:
        if symbol["section"] not in group or not re.fullmatch(r"\$L\d+", symbol["name"]):
            continue
        try:
            body, relocs = read_object_symbol_bytes(path, symbol["name"], size, require_code=True)
        except ValueError:
            continue
        masked = {i for offset, _rtype, _sym in relocs if offset + 4 <= size
                  for i in range(offset, offset + 4)}
        seen.append((symbol["name"], len(body), size - len(masked),
                     holds_funclet(body, relocs, target)))
    return seen


def funclet_refusal(row, object_symbol, scan, size, reason):
    """A refusal that shows its work: every candidate and what was compared."""
    lines = [f"{row['name']} ({row['source']}): {object_symbol} {reason}."]
    if scan:
        for name, bodylen, surviving, held in scan:
            lines.append(f"    {name:<12} bodylen={bodylen:>4}  "
                         f"surviving={surviving:>3}/{size}  masked-equal={held}")
    else:
        lines.append("    no $L bodies in the parent's group at all")
    return "\n".join(lines)


def funclet_candidates(path, row, target):
    """Every $L body in the claimed parent's group that IS this row's funclet.

    An SEH funclet has no name of its own, so those rows pin it to the
    compiler-local label its parent's COMDAT happened to receive. Those numbers
    are per-compilation ordinals: they shift whenever ANY unrelated edit to the
    TU changes how many labels precede them, and the pin then names a DIFFERENT
    body -- which is why nothing may trust one it has not just checked. When
    this was written 184 of the ledger's 20,045 funclet pins had already been
    renumbered off their body.

    Identity comes from evidence instead: inside the section that also holds
    __ehhandler$<parent> -- the parent's own funclet group -- the $L symbols
    whose bytes equal retail at this row's address. The caller decides, and only
    a unique answer may be used; a group of look-alikes has to fail loudly.
    """
    return [name for name, _bodylen, _surviving, held
            in funclet_scan(path, row, target) if held]


def funclet_tail_jump_candidates(path, row, target, labels):
    """Resolve a masked-prefix tie when retail's final jump names the callee.

    Several EH cleanup labels start with the same LEA and have a relocated JMP
    where retail has a concrete displacement. The symbol on that relocation is
    independent evidence: it must resolve to the retail jump target. A tie that
    survives this check remains ambiguous.
    """
    if len(target) < 5 or target[-5] != 0xE9:
        return []
    destination = (int(row["target_rva"], 16) + len(target)
                   + struct.unpack_from("<i", target, len(target) - 4)[0])
    symbol_map = load_symbol_map()
    matches = []
    for label in labels:
        _body, relocs = read_object_symbol_bytes(path, label, len(target), require_code=True)
        tail_symbols = [symbol for offset, rtype, symbol in relocs
                        if offset == len(target) - 4 and rtype == REL32]
        if len(tail_symbols) == 1 and destination in symbol_map.get(tail_symbols[0], ()):
            matches.append(label)
    return matches


def read_funclet(row, object_symbol, output, target):
    """The bytes of a gen-funclet row's body, and a note when the pin was stale.

    Returns (bytes, relocs, note). The $L pin is a hint that has to earn its
    keep: the moment it does not hold this funclet, the body is re-identified
    from the parent's group (see funclet_candidates) or the row goes red with
    what it actually compiled. Nothing is ever picked from a field of two.
    """
    try:
        compiled, relocs = read_object_symbol_bytes(output, object_symbol, len(target), require_code=True)
    except ValueError as missing:
        compiled, relocs, gone = None, None, missing
    else:
        if holds_funclet(compiled, relocs, target):
            return compiled, relocs, None
        gone = None

    scan = funclet_scan(output, row, target)
    hits = [name for name, _bodylen, _surviving, held in scan if held]
    if len(hits) > 1:
        routed = funclet_tail_jump_candidates(output, row, target, hits)
        if len(routed) == 1:
            compiled, relocs = read_object_symbol_bytes(output, routed[0], len(target), require_code=True)
            return compiled, relocs, (
                f"{object_symbol} was renumbered; retail's tail jump target "
                f"identifies {routed[0]} in the object built now")
        raise SystemExit(funclet_refusal(
            row, object_symbol, scan, len(target),
            f"does not hold this funclet and {len(hits)} bodies in the parent's group "
            f"match it equally ({', '.join(hits)}). Byte evidence cannot tell them apart, "
            "so the gate will not pick one — the row needs a body it can name on its own"))
    if hits:
        compiled, relocs = read_object_symbol_bytes(output, hits[0], len(target), require_code=True)
        return compiled, relocs, (
            f"{object_symbol} was renumbered by an edit to this TU; the body is {hits[0]} "
            "in the object built now (stale ledger pin, not a byte mismatch)")
    if gone is not None:
        # Was a bare "symbol not found in object: $L<n>", which killed the gate
        # before it printed a single result line and named nothing but a
        # compiler-local label. The pin renumbered and nothing replaced it, so
        # the row has no anchor at all -- and uw_0045bea0 is the reason the
        # message asks the question it does: that row could not find a body
        # because it was two 4-byte accessors and twelve int3 of padding, not a
        # funclet. A row that cannot find its body may not deserve one.
        raise SystemExit(funclet_refusal(
            row, object_symbol, scan, len(target),
            "is not in the object, and nothing in the parent's group holds this funclet "
            "either. The pin renumbered and no body replaces it, so the row has no anchor "
            "-- check whether it deserves one before giving it a new pin"))
    return compiled, relocs, (
        f"{object_symbol} no longer holds this funclet and nothing in the parent's group "
        "does either, so this is the body that label names now")


def _boundary_request():
    """Read add_match's one-shot new-claim request, if present.

    This is deliberately not a normal build option.  Without all three fields
    there is no request, while a partially inherited request is an error rather
    than a reason to silently skip a safety check.
    """
    names = {
        key: os.environ.get(variable)
        for key, variable in (
            ("name", "ADDMATCH_BOUNDARY_NAME"),
            ("rva", "ADDMATCH_BOUNDARY_RVA"),
            ("source", "ADDMATCH_BOUNDARY_SOURCE"),
        )
    }
    present = [key for key, value in names.items() if value is not None]
    if not present:
        return None
    missing = sorted(key for key, value in names.items() if value is None)
    if missing:
        raise SystemExit(
            "add_match boundary request is incomplete; missing " + ", ".join(missing))
    try:
        rva = int(names["rva"], 16)
    except ValueError:
        raise SystemExit(
            f"add_match boundary request has invalid RVA {names['rva']!r}")
    return names["name"], rva, names["source"]


def _boundary_requests():
    """Return all one-shot claims requested by add_match or add_match_batch."""
    single = _boundary_request()
    batch_file = os.environ.get("ADDMATCH_BOUNDARY_BATCH_FILE")
    if batch_file is None:
        return frozenset([single] if single is not None else [])
    if single is not None:
        raise SystemExit("single and batch add_match boundary requests cannot be combined")
    try:
        raw = Path(batch_file).read_bytes()
    except OSError as error:
        raise SystemExit(f"cannot read add_match batch boundary request {batch_file}: {error}")
    if len(raw) > 16 * 1024 * 1024:
        raise SystemExit("add_match batch boundary request is over 16 MiB")
    try:
        entries = json.loads(raw)
    except (TypeError, ValueError) as error:
        raise SystemExit(
            f"add_match batch boundary request {batch_file} is invalid JSON: {error}")
    if not isinstance(entries, list) or not entries:
        raise SystemExit("add_match batch boundary request must be a non-empty JSON list")
    requests = []
    for index, entry in enumerate(entries, 1):
        if not isinstance(entry, dict):
            raise SystemExit(f"add_match batch boundary request {index} is not an object")
        name, rva, source = (entry.get("name"), entry.get("rva"), entry.get("source"))
        if not isinstance(name, str) or not name or not isinstance(source, str) or not source:
            raise SystemExit(
                f"add_match batch boundary request {index} needs non-empty name and source")
        try:
            parsed_rva = int(rva, 0) if isinstance(rva, str) else int(rva)
        except (TypeError, ValueError):
            raise SystemExit(
                f"add_match batch boundary request {index} has invalid RVA {rva!r}")
        requests.append((name, parsed_rva, source))
    if len(set(requests)) != len(requests):
        raise SystemExit("add_match batch boundary request contains a duplicate claim")
    return frozenset(requests)


def _branch_target(instruction):
    """Return a direct branch target, or ``None`` for indirect/non-branches."""
    from capstone import CS_GRP_JUMP, CS_OP_IMM

    if not instruction.group(CS_GRP_JUMP) or not instruction.operands:
        return None
    operand = instruction.operands[0]
    return operand.imm if operand.type == CS_OP_IMM else None


def _has_rel32_relocation(instruction, relocs):
    """Whether a direct ``jmp`` is an unresolved external tail call."""
    return instruction.mnemonic == "jmp" and any(
        offset == instruction.address + 1 and rtype == REL32
        for offset, rtype, _symbol in relocs
    )


def _is_return(instruction):
    return instruction.mnemonic in {"ret", "retf", "iret", "iretd"}


def _is_epilogue_step(instruction):
    """Recognize only stack restoration before a return.

    This is intentionally narrower than "the last instruction looks like
    code".  A direct branch into this sequence is useful evidence that the
    bytes belong to the claimed function; arbitrary bytes after a COFF symbol
    are not.
    """
    from capstone import CS_OP_REG

    if instruction.mnemonic in {"pop", "leave"}:
        return True
    if len(instruction.operands) < 2:
        return False
    first = instruction.operands[0]
    if first.type != CS_OP_REG:
        return False
    return instruction.reg_name(first.reg) == "esp" and instruction.mnemonic in {
        "add", "lea", "mov"
    }


def _decode_epilogue(compiled, start):
    """Return a short pop/stack-restore/ret suffix starting at ``start``.

    A suffix that merely disassembles is not enough: the first instruction
    must be an epilogue step (or a return), and every instruction before the
    return must restore the stack.  This avoids treating a following symbol or
    arbitrary section data as a missing function tail.
    """
    if start < 0 or start >= len(compiled):
        return None
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    except ImportError as exc:
        raise SystemExit(
            "new C++ claim boundary check needs the capstone package") from exc

    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    cursor = start
    steps = []
    # A normal x86 epilogue is short.  Limiting this proof keeps a long
    # following function from being classified by an accidental prefix.
    window = compiled[start : min(len(compiled), start + 32)]
    for instruction in decoder.disasm(window, start):
        if instruction.address != cursor:
            return None
        cursor = instruction.address + instruction.size
        if _is_return(instruction):
            return steps + [instruction]
        if not _is_epilogue_step(instruction):
            return None
        steps.append(instruction)
        if len(steps) >= 8:
            return None
    return None


def _conditional_branch(instruction):
    """Return whether an instruction has a conditional direct branch edge."""
    target = _branch_target(instruction)
    return target is not None and instruction.mnemonic not in {"jmp"}


def _branch_into_omitted_epilogue(instructions, compiled, claimed_size, relocs):
    """Find an in-body direct edge into a proven omitted epilogue."""
    for instruction in instructions:
        target = _branch_target(instruction)
        if target is None or not (claimed_size <= target < len(compiled)):
            continue
        if _has_rel32_relocation(instruction, relocs):
            # The zero pre-link displacement of an external tail call is not a
            # local edge into this object's suffix.
            continue
        epilogue = _decode_epilogue(compiled, target)
        if epilogue is not None:
            return instruction, target, epilogue
    return None


def _fallthrough_into_omitted_epilogue(instructions, compiled, claimed_size):
    """Prove a conditional branch's not-taken edge falls into the suffix."""
    if not instructions:
        return None
    last = instructions[-1]
    if last.address + last.size != claimed_size or not _conditional_branch(last):
        return None
    target = _branch_target(last)
    if target is None or not (0 <= target < claimed_size):
        return None
    epilogue = _decode_epilogue(compiled, claimed_size)
    if epilogue is not None:
        return last, claimed_size, epilogue
    return None


def _linear_boundary_decode(compiled, claimed_size):
    """Decode enough of the prefix to prove a split instruction when possible.

    The result is ``(instructions, issue, uncertain)``.  An indirect dispatch,
    trap, padding, or decode gap makes the byte stream ambiguous: inline switch
    tables and neighboring symbols are legitimate reasons not to make a claim.
    Only a concrete instruction crossing the requested boundary is rejected.
    """
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    except ImportError as exc:
        raise SystemExit(
            "new C++ claim boundary check needs the capstone package") from exc

    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    window = compiled[: min(len(compiled), claimed_size + 15)]
    instructions = []
    cursor = 0
    uncertain = False
    for instruction in decoder.disasm(window, 0):
        if instruction.address != cursor:
            uncertain = True
            break
        end = instruction.address + instruction.size
        if instruction.address < claimed_size and end > claimed_size:
            issue = (f"claim of {claimed_size} bytes cuts instruction "
                     f"at +0x{instruction.address:X}..+0x{end:X} "
                     f"({instruction.mnemonic} {instruction.op_str})")
            return instructions, issue, uncertain
        if end > claimed_size:
            break
        instructions.append(instruction)
        cursor = end
        if cursor == claimed_size:
            break

        # After these instructions the following bytes may be data or another
        # block/function.  Keep the instructions already proved (including a
        # direct edge into the omitted suffix), but do not decode arbitrary
        # table bytes as if they were a straight-line function body.
        if instruction.mnemonic in {
                "ret", "retf", "iret", "iretd", "ud2", "int3", "jmp"}:
            uncertain = True
            break
    return instructions, None, uncertain


def _flow_boundary_issue(compiled, claimed_size, relocs=()):
    """Judge the claimed end by the instructions control flow provably reaches.

    The linear decode above stops at the first ``ret`` or ``jmp``, so in a body
    with an early return it never arrives at the claimed end: of 290 retail
    extents that stop short of their function, it reported 61. Following the
    direct branches from the entry reaches the rest without guessing. Only code
    is ever decoded here: a relocated branch (its displacement is not final)
    and an indirect one (an inline table may follow) end their path unfollowed.

    Two facts are reported. A reached instruction that straddles the claimed
    end is cut by it. A reached instruction that ends exactly on the claimed
    end and is no transfer of control runs on into bytes the claim omits; a
    ``call`` there may be noreturn, so it counts only when a stack-restoring
    epilogue follows, and padding after the end is never evidence.
    """
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    except ImportError as exc:
        raise SystemExit(
            "new C++ claim boundary check needs the capstone package") from exc

    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    relocated = {offset for offset, _rtype, _symbol in relocs}
    seen = set()
    work = [0]
    while work:
        cursor = work.pop()
        while 0 <= cursor < claimed_size and cursor not in seen:
            instruction = next(decoder.disasm(compiled[cursor : cursor + 15], cursor, 1), None)
            if instruction is None:
                break
            seen.add(cursor)
            end = cursor + instruction.size
            text = f"{instruction.mnemonic} {instruction.op_str}".strip()
            if end > claimed_size:
                return (f"claim of {claimed_size} bytes cuts instruction "
                        f"at +0x{cursor:X}..+0x{end:X} ({text}), which control flow "
                        "reaches from the entry")
            if _is_return(instruction) or instruction.mnemonic in {"ud2", "int3", "hlt"}:
                break
            target = _branch_target(instruction)
            fixed = not any(cursor <= offset < end for offset in relocated)
            if target is not None and fixed and 0 <= target < claimed_size:
                work.append(target)
            if instruction.mnemonic == "jmp":
                break
            if end == claimed_size and claimed_size < len(compiled):
                if instruction.mnemonic == "call":
                    if _decode_epilogue(compiled, claimed_size) is None:
                        break
                elif compiled[claimed_size] in (0xCC, 0x90):
                    break
                return (f"claim of {claimed_size} bytes ends after +0x{cursor:X} ({text}), "
                        "which is no transfer of control, so execution runs on into "
                        "bytes the claim omits")
            cursor = end
    return None


def claimed_boundary_issue(compiled, claimed_size, relocs=()):
    """Return only conservative, locally demonstrable boundary evidence.

    COFF sections can contain a following function, inline dispatch data, or
    filler, so neither raw-size equality nor a universal "last instruction is
    ret" convention is valid.  Calls may be noreturn and ``ud2`` is a valid
    trap.  This check rejects a split instruction when linear code is
    unambiguous, or an in-body direct/conditional edge into a recognized
    omitted stack-restore/return epilogue.  If the bytes could instead be an
    inline table or another symbol, it deliberately reports no issue. Other
    extents still require manual boundary evidence alongside byte matching.
    """
    if claimed_size <= 0:
        return f"claimed size {claimed_size} is not positive"
    if claimed_size > len(compiled):
        return (f"claim needs {claimed_size} bytes but the compiled object has only "
                f"{len(compiled)}; its boundary cannot be verified")

    instructions, issue, _uncertain = _linear_boundary_decode(compiled, claimed_size)
    if issue is not None:
        return issue

    evidence = _branch_into_omitted_epilogue(
        instructions, compiled, claimed_size, relocs)
    if evidence is None:
        evidence = _fallthrough_into_omitted_epilogue(
            instructions, compiled, claimed_size)
    if evidence is None:
        return _flow_boundary_issue(compiled, claimed_size, relocs)

    branch, target, epilogue = evidence
    suffix = ", ".join(
        f"{instruction.mnemonic} {instruction.op_str}".strip()
        for instruction in epilogue
    )
    if (target == claimed_size and branch.address + branch.size == claimed_size
            and branch.mnemonic != "jmp"):
        edge = "falls through"
    else:
        edge = (f"branches from +0x{branch.address:X} "
                f"({branch.mnemonic} {branch.op_str})")
    return (f"claim of {claimed_size} bytes {edge} into omitted executable "
            f"epilogue at +0x{target:X} ({suffix})")


def verify_claimed_boundary(row, patch):
    """Fail only one newly-added C++ row with concrete truncation evidence."""
    issue = claimed_boundary_issue(
        patch["compiled"], len(patch["target"]), patch.get("relocs", ()))
    if issue:
        raise SystemExit(f"{row['name']} ({row['source']}): {issue}")


def proven_weak_dtor_default(row, name, output, symbol_map, compiled, relocs):
    """Return the scalar RVA for a proven x86 adjustment thunk, else None.

    Adapted from Open-BFME-2 e2e99959 tools/build.py. Only accept the
    same-object case here. Never publish the weak name to the symbol map.
    """
    match = re.fullmatch(r"\?\?_E(\w+)@@W([0-9])AEPAXI@Z", row["name"])
    if (not match or name != f"??_E{match[1]}@@UAEPAXI@Z" or name in symbol_map
            or ledger_object_symbol(row) != row["name"] or int(row["target_size"]) != 8
            or compiled != bytes((0x83, 0xE9, int(match[2]) + 1, 0xE9)) + bytes(4)
            or relocs != [(4, REL32, name)]):
        return None
    default = "??_G" + name[4:]
    try:
        stat = output.stat()
        data, sections, symbols = _object_layout(str(output), stat.st_mtime_ns, stat.st_size)
        named = [(i, s) for i, s in enumerate(symbols) if s["name"] == name]
        if len(named) != 1:
            return None
        index, weak = named[0]
        if (weak["storage"] != 105 or weak["section"] or weak["value"] or weak["aux"] != 1
                or weak["type"] != 0x20 or index + 1 >= u32(data, 12)):
            return None
        tag, search = struct.unpack_from("<II", data, u32(data, 8) + (index + 1) * 18)
        if search != 2 or tag >= len(symbols) or symbols[tag]["name"] != default:
            return None
        # cl may tag an undefined declaration and define the same scalar later.
        for key in (row["name"], default):
            entries = [s for s in symbols if s["name"] == key]
            if any(s["storage"] != 2 or s["type"] != 0x20 or s["value"] or s["section"] < 0
                   for s in entries):
                return None
            definitions = [s for s in entries if s["section"] > 0]
            if len(definitions) != 1:
                return None
            section = sections[definitions[0]["section"] - 1]
            if not section["characteristics"] & 0x20:
                return None
        owners = [r for r in load_all_function_rows()
                  if r["name"] == default or ledger_object_symbol(r) == default]
        if len(owners) != 1:
            return None
        owner = owners[0]
        address = int(owner["target_rva"], 16)
        size = int(owner["target_size"])
        if (owner["status"] != "matched" or owner["source"] != row["source"]
                or owner["name"] != default or ledger_object_symbol(owner) != default
                or is_scaffold_row(owner) or gen_alias_marked(owner.get("notes", ""))
                or address not in symbol_map.get(default, ()) or size <= 0):
            return None
        body, sites = read_object_symbol_bytes(output, default, require_code=True)
        if len(body) != size:
            return None
        # No masked data, overlap, addends or chains may prove the scalar.
        end = 0
        for offset, kind, _ in sorted(sites):
            if (kind != REL32 or offset < end or offset + 4 > size
                    or body[offset:offset + 4] != bytes(4)):
                return None
            end = offset + 4
        patch = compile_function(owner, symbol_map, output, allow_weak=False)
        if not patch["unresolved"] and not patch["masked"] and patch["bytes"] == patch["target"]:
            return address
    except (OSError, ValueError, IndexError, KeyError, struct.error, SystemExit):
        return None
    return None


_ANON_TOKEN = re.compile(r"(?<=@)\?A0x[0-9a-fA-F]{8}(?=@)")


@functools.lru_cache(maxsize=1)
def _anonymous_rows(path, mtime_ns, size):
    # Same invalidation as load_all_function_rows. Keep only the small subset
    # needed for unresolved local calls, including any competing aliases.
    with path.open(encoding="utf-8", newline="") as handle:
        return [r for r in csv.DictReader(handle)
                if "@?A0x" in r["name"] or "@?A0x" in r["notes"]]


def proven_local_call(row, name, output, symbol_map, depth):
    """Prove an MSVC path-hash change without exporting a global alias."""
    tokens = set(_ANON_TOKEN.findall(name))
    if len(tokens) != 1 or depth >= 2:
        return None
    key = _ANON_TOKEN.sub("?", name)
    try:
        # A reference to an undefined name, a weak record or a different
        # definition with the same normalized name is not a local call.
        body, sites, detail = read_object_symbol_bytes(output, name, require_code=True, detail=True)
        matches = [s for s in detail["symbols"] if _ANON_TOKEN.sub("?", s["name"]) == key]
        if len(matches) != 1:
            return None
        sym = matches[0]
        if (sym["name"] != name or sym["section"] <= 0 or sym["value"]
                or sym["type"] != 0x20 or sym["storage"] != 2):
            return None
        st = FUNCTIONS.stat()
        owners = [r for r in _anonymous_rows(FUNCTIONS, st.st_mtime_ns, st.st_size)
                  if r["source"] == row["source"] and
                  (key == _ANON_TOKEN.sub("?", r["name"])
                   or key == _ANON_TOKEN.sub("?", ledger_object_symbol(r)))]
        if len(owners) != 1:
            return None
        owner = owners[0]
        address = int(owner["target_rva"], 16)
        if (owner["status"] != "matched" or is_scaffold_row(owner)
                or gen_alias_marked(owner["notes"]) or ledger_object_symbol(owner) != owner["name"]
                or len(set(_ANON_TOKEN.findall(owner["name"]))) != 1
                or symbol_map.get(owner["name"]) != [address]
                or not body or len(body) != int(owner["target_size"])):
            return None
        # FillCircle calls HLine. Allow that second level only with the
        # same proof. No masked data, overlapping relocations or addends.
        end = 0
        for offset, kind, _ in sorted(sites):
            if (kind != REL32 or offset <= end or body[offset - 1] != 0xe8
                    or body[offset:offset + 4] != bytes(4)):
                return None
            end = offset + 4
        patch = compile_function(owner, symbol_map, output, allow_weak=False, _local_depth=depth + 1)
        if not patch["unresolved"] and not patch["masked"] and patch["bytes"] == patch["target"]:
            return address
    except (OSError, ValueError, IndexError, KeyError, struct.error, SystemExit):
        return None
    return None


def compile_function(row, symbol_map, output, *, retain_compiled=False, allow_weak=True,
                     _local_depth=0):
    target_rva = int(row["target_rva"], 16)
    target_size = int(row["target_size"])
    target = read_target_bytes(target_rva, target_size)
    object_symbol = ledger_object_symbol(row)
    note = None
    if is_funclet_row(row, object_symbol):
        compiled, relocs, note = read_funclet(row, object_symbol, output, target)
    else:
        # DIR32 rebasing can make a pointer table equal arbitrary instructions.
        # Require code before relocation resolution; data/string readers keep
        # using the same extractor without this function-only restriction.
        compiled, relocs = read_object_symbol_bytes(
            output, object_symbol, target_size, require_code=True)
    verify_guarded_dir32_imports(row, target, compiled, relocs)

    # A lib member is pre-link code: every relocation site still holds an addend
    # rather than the address the linker wrote, and its callees are
    # library-internal symbols no ledger row gives an address for, so none of
    # them can be resolved the way a compiled TU's are. Mask them all instead
    # and compare only the bytes in between; `concrete` reports how many that
    # leaves, because a comparison over too few bytes is not evidence.
    #
    # A gen-alias row (the ICF-twin dup_ convention: same body claimed at a
    # second address under an alias name) needs the same masking, but only as a
    # FALLBACK, never as a mode. Its object code is the original claim's
    # compiled TU, so every relocation site's symbol is known -- but the
    # candidate list load_symbol_map builds for that symbol covers only the
    # original claim's address and ITS thunks, not a sibling ICF fold of the
    # callee that this second address's own thunk chain routes through. Which
    # fold the twin encodes is exactly the position-dependent fact a twin's
    # rel32 legitimately differs on, so strict resolution cannot see it.
    #
    # Masking gen-alias rows UNCONDITIONALLY is wrong, and measurably so: it
    # drags them under the MIN_LIB_CONCRETE floor, and the 4-to-7-byte alias
    # rows that make up most of the 9600 already in the ledger have fewer than
    # eight non-relocation bytes by construction. Doing that failed 528 of
    # GameAudio.cpp's 3279 rows, a file that gates 3278/3278 without it. So try
    # strict first and keep it when it proves the row; fall back to masking only
    # for a row strict cannot prove. An ordinary conversion never takes the
    # fallback, and keeps full strictness.
    lib_member = (ROOT / row["source"]).suffix.lower() == LIB_SUFFIX
    # The marker is a whole token. A substring test let any note that merely
    # mentions gen-alias ("replaces borrowed gen-alias pattern") switch on the
    # masked fallback, and with it every call site in the row.
    gen_alias = gen_alias_marked(row.get("notes") or "")

    def resolve(masked):
        resolved = bytearray(compiled[:target_size])
        unresolved = []
        covered = bytearray(target_size)
        # What the REL32 arm decided, per site, for the failure printer only:
        # (offset, symbol, candidate list, emitted address). Nothing reads it
        # on the green path, and nothing here may consult it.
        sites = []
        for offset, rtype, sym_name in relocs:
            if offset >= target_size:
                continue  # reloc belongs to a later function sharing the COMDAT section
            if masked:
                width = min(RELOC_WIDTH.get(rtype, 4), target_size - offset)
                resolved[offset : offset + width] = target[offset : offset + width]
                covered[offset : offset + width] = b"\1" * width
            elif rtype == 0x0006:  # IMAGE_REL_I386_DIR32
                resolved[offset : offset + 4] = target[offset : offset + 4]
            elif rtype == 0x0014:  # IMAGE_REL_I386_REL32
                # `resolved` is a bytearray, so assigning four bytes at
                # target_size-1..-3 EXTENDS it instead of failing: the row compiles
                # longer than it claims, clobbers its own last bytes on the way, and
                # surfaces as two hex dumps of different lengths naming neither the
                # extent nor this site. A call displacement cannot end after the
                # function does, so what is wrong here is the boundary, not the
                # write -- clipping would only make a wrong boundary compare equal.
                if offset + 4 > target_size:
                    raise SystemExit(
                        f"{row['name']} ({row['source']}): REL32 site at offset {offset} "
                        f"(0x{offset:x}) for {sym_name} needs {offset + 4} bytes but the row "
                        f"claims target_size {target_size}. The row's extent is wrong: raise "
                        "it to the real end of the function. This displacement is part of "
                        "this body, not of whatever follows it.")
                candidates = symbol_map.get(sym_name)
                if (candidates is None and "@?A0x" in sym_name and offset > 0
                        and compiled[offset - 1:offset + 4] == b"\xe8\0\0\0\0"
                        and sum(pos < offset + 4 and pos + 4 > offset - 1
                                for pos, _, _ in relocs) == 1):
                    local = proven_local_call(row, sym_name, output, symbol_map, _local_depth)
                    if local is not None:
                        candidates = [local]
                if candidates is None and allow_weak and sym_name.startswith("??_E"):
                    default = proven_weak_dtor_default(row, sym_name, output, symbol_map, compiled, relocs)
                    if default is not None:
                        candidates = [default]
                if candidates:
                    next_address = target_rva + offset + 4
                    emitted = candidates[0]
                    displacement = struct.pack("<i", emitted - next_address)
                    for target_address in candidates[1:]:
                        if target[offset : offset + 4] == displacement:
                            break
                        emitted = target_address
                        displacement = struct.pack("<i", target_address - next_address)
                    resolved[offset : offset + 4] = displacement
                    sites.append((offset, sym_name, candidates, emitted))
                else:
                    unresolved.append(sym_name)

        return resolved, unresolved, covered, sites

    archive_route = lib_member and any(
        part.startswith("archive-import-evidence=") for part in row.get("notes", "").split(";"))
    if archive_route:
        import archive_import
        route = archive_import.verify_row(ROOT, row)
        if compiled[:target_size] != route["raw"] or relocs != route["relocs"]:
            raise ValueError("extracted archive thunk bytes/relocations differ from its native member")
        resolved = bytearray(route["bytes"])
        # Keep raw-object metrics: two opcode bytes and four relocation bytes.
        # The latter have independent table/initializer proof, not a mask-only pass.
        unresolved, covered, sites, masked = [], bytearray(b"\0\0\1\1\1\1"), [], True
    else:
        resolved, unresolved, covered, sites = resolve(lib_member)
        masked = lib_member
    if gen_alias and not lib_member and bytes(resolved) != target:
        alt_resolved, alt_unresolved, alt_covered, alt_sites = resolve(True)
        # Masking admits ANY call target. Admit it only where the call strict
        # resolution could not place lands on a body that is the named callee's
        # twin in retail itself: same bytes, same resolved call targets
        # (body_guard.callee_twin). Otherwise a gen-alias note is a licence to
        # call anything.
        # Rows that relied on the old unconditional mask when this check landed
        # are keyed in body_guard_baseline.csv as `genalias`; fix and delete.
        import body_guard
        if bytes(alt_resolved) == target and (gen_alias_twins_only(
                row, relocs, resolved, target, symbol_map)
                or ("genalias", "0x%08X" % target_rva, row["name"])
                in body_guard.read_baseline()):
            resolved, unresolved, covered = alt_resolved, alt_unresolved, alt_covered
            sites = alt_sites
            masked = True

    result = {
        "name": row["name"],
        "target_rva": target_rva,
        "target": target,
        "bytes": bytes(resolved),
        "source": row["source"],
        "unresolved": unresolved,
        "relocs": relocs,
        "masked": masked,
        "concrete": target_size - sum(covered),
        "structural_route": route if archive_route else None,
        "independently_bound": 4 if archive_route else 0,
        "note": note,
        "rel32": sites,
    }
    if retain_compiled:
        # Most rows use a section tail that can be much larger than the row.
        # Keep it only for add_match's one requested new claim, not every patch
        # in a full gate.
        result["compiled"] = compiled
    return result


REL32 = 0x0014
GHIDRA_FUNCTIONS = ROOT / "targets/game/reverse" / "ghidra_functions.csv"
RELOC_NAMES = ROOT / "targets/game/reverse" / "reloc_names.csv"
# The full gate writes its regenerated table HERE, never over the tracked copy
# above: a gate that rewrites a tracked file cannot verify the tree it runs on,
# and the push hook's post-gate snapshot check refused every header-wide push
# (2026-09-30 landing window). `python3 tools/reloc_names.py promote` copies it
# over the tracked copy as a separate, reviewed commit.
RELOC_NAMES_GENERATED = ROOT / "build" / "reloc_names.generated.csv"
# MSVC hashes the absolute source path into anonymous-namespace symbols, so the
# same function carries a different token in every clone. Naming a retail
# address after one would churn this file on each contributor's gate.
CLONE_LOCAL_RE = re.compile(r"\?A0x[0-9A-Fa-f]{8}")
# The retired generators minted these: gen_dump.py the Gen_t_/Gen_dtor_ classes
# in the machine-generated funclet TUs, gen_uw.py the whole Gen_uw* family
# (Gen_uw_, Gen_uwm_, Gen_uwh<pad>_, Gen_uws<size>_, Gen_uwt_, Gen_uwp_,
# Gen_uw_new). The tools are gone but their names are still all over the ledger,
# so this pattern stays: those names are this project's own bookkeeping, not
# identity recovered from retail, and they outnumber the recovered names roughly
# two to one. Published marked so the queue can tell a real class and signature
# from a placeholder that only looks like one. The Gen_uw* family was invisible
# to this pattern for one phase and 15 of its pins were published as recovered
# identity.
GEN_PLACEHOLDER_RE = re.compile(
    r"Gen_(?:t|dtorv?)_[0-9a-f]{8}|Gen_uw[a-z]*\d*_"
    # The conversion lanes also mint ADDRESS-DERIVED names whose whole point
    # is to DISCLAIM identity: Gen<RVA>, gen<RVA>, Gen_<rva>, Rva<RVA>Thing.
    # Without this arm 2061 such names were being written into
    # targets/game/reverse/reloc_names.csv as identity=real -- the precise opposite of
    # what the naming convention asserts. Eight hex digits with no ninth
    # keeps it from matching an ordinary identifier that merely starts "Gen".
    # A capital A-F that opens a lower-case word is the suffix, not a ninth
    # digit: a bare "no hex after" read Rva00526660Body, Rva001999C0Element,
    # Rva0005FA90Factory and Gen003BB8F0Free as nine-digit runs and published
    # them as identity=real, while the same shape ending Value or Pair was
    # generated.
    r"|(?:Gen|gen|Rva|rva)_?[0-9A-Fa-f]{8}(?![0-9a-f]|[A-F](?![a-z]))")
# tools/zh_sweep.py names a row ?dup_<rva>@@YAXXZ when the bytes are proven by a
# Zero Hour twin but the identity is not: the twin is one member of an ICF fold
# and the reference TU's COMDAT it compiled is recorded in object-symbol= only
# as the build directive it is. Such a row claims an address without naming it.
DUP_ALIAS_RE = re.compile(r"^\?dup_[0-9a-f]{8}@@YAXXZ$")


def harvest_reloc_names(patches):
    """Name retail functions from the call sites of rows proven byte-true.

    A byte-true row's compiled bytes ARE the retail bytes, so each REL32
    relocation sits exactly where retail encodes that call's displacement and
    the relocation carries the callee's mangled name. The callee is therefore
    decoded from the RETAIL bytes, gated on the byte in front of the
    displacement being the call opcode: asking compile_function's resolver
    instead would only ever return callees already listed in symbols.csv, which
    is no new identity at all.

    The decoded address is usually not the body. Intra-module calls go through
    an incremental-link thunk, so a lone `jmp` at the target is followed to the
    body it stands for.

    A ?dup_<rva> row does not contribute. Its bytes are retail's, but the
    relocation SYMBOLS are the Zero Hour TU's names for the Zero Hour functions
    an arbitrary fold member calls -- and where BFME folded a different set,
    that name is simply wrong here. Two landed twins of ZH's
    GadgetSliderSetDisabled*ThumbColor named 0x00479040 winSetDisabledColor,
    colliding with the ?winSetEnabledBorderColor@GameWindow@@QAEHHH@Z that six
    BFME call sites had recovered, and select_reloc_names dropped the address
    rather than guess. A row that admits it is not an identity cannot lend its
    callee names to an identity harvest.

    Returns {body rva: {"names": set, "sources": set, "sites": int}}.
    """
    data, sections = exe_image()
    text = next(section for section in sections if section["name"] == ".text")
    low, high = text["rva"], text["rva"] + text["size"]

    thunks = {}

    def follow(rva):
        if rva not in thunks:
            thunks[rva] = follow_thunk(data, sections, rva, low, high)
        return thunks[rva]

    named = {}
    for patch in patches:
        if DUP_ALIAS_RE.match(patch["name"]):
            continue
        target = patch["target"]
        for offset, rtype, symbol in patch["relocs"]:
            if rtype != REL32 or offset < 1 or offset + 4 > len(target):
                continue
            if target[offset - 1] != 0xE8:
                continue
            callee = (patch["target_rva"] + offset + 4
                      + struct.unpack_from("<i", target, offset)[0])
            if not low <= callee < high:
                continue
            entry = named.setdefault(follow(callee),
                                     {"names": set(), "sources": set(), "sites": 0})
            entry["names"].add(symbol)
            entry["sources"].add(patch["source"])
            entry["sites"] += 1
    return named


def select_reloc_names(named):
    """Keep only harvested names that identify one unclaimed anonymous function.

    Both filters are load-bearing. Identical-code folding gives one address
    several legitimate names, and a shared address that acquires two of them is
    a contradiction the arity gate cannot see, so an address named more than one
    way is dropped rather than guessed at. Addresses the ledger already claims,
    or that Ghidra already names, are not new identity.

    "Claims" means NAMES, not covers. A gen-dump row pins bytes under a
    synthetic name and a ?dup_<rva> row pins them under a Zero Hour twin whose
    identity it explicitly disclaims; both leave the address anonymous, and
    both would otherwise swallow the one piece of evidence that could name it
    -- the recovered ?findCommandSet@ControlBar@@... at 0x4A0340 survived only
    because a human went looking after the line vanished.
    """
    inventory = {}
    with GHIDRA_FUNCTIONS.open("r", encoding="utf-8", newline="") as handle:
        for row in csv.DictReader(handle):
            inventory[int(row["rva"], 16)] = (int(row["size"]), row["name"])
    claimed = {int(row["target_rva"], 16) for row in load_all_function_rows()
               if not is_scaffold_row(row) and not DUP_ALIAS_RE.match(row["name"])}

    selected = []
    for rva, entry in sorted(named.items()):
        if len(entry["names"]) != 1:
            continue
        name = next(iter(entry["names"]))
        if CLONE_LOCAL_RE.search(name):
            continue
        known = inventory.get(rva)
        if known is None or not known[1].startswith("FUN_") or rva in claimed:
            continue
        selected.append({
            "name": name,
            "target_rva": f"0x{rva:08X}",
            "target_size": str(known[0]),
            "source": min(entry["sources"]),
            "notes": (f"reloc-derived;call-sites={entry['sites']};identity="
                      + ("generated" if GEN_PLACEHOLDER_RE.search(name)
                         else "real")),
        })
    return selected


def write_reloc_names(patches, output=None):
    """Regenerate the reloc-names table from this gate's byte-true rows into
    build/reloc_names.generated.csv (RELOC_NAMES_GENERATED). The tracked
    targets/game/reverse/reloc_names.csv, which every reader uses, changes
    only through `tools/reloc_names.py promote` and a reviewed commit.

    Regenerated, never appended: it is derived output, and a row that stops
    being re-derivable must stop being published. There is deliberately no
    status column — what is byte-verified here is the naming evidence, not the
    named function's body, and no derived file gets to imply otherwise.
    """
    output = Path(output or RELOC_NAMES_GENERATED)
    output.parent.mkdir(parents=True, exist_ok=True)
    selected = select_reloc_names(harvest_reloc_names(patches))
    with output.open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(
            handle, ["name", "target_rva", "target_size", "source", "notes"],
            lineterminator="\n")
        writer.writeheader()
        writer.writerows(selected)
    real = sum(1 for row in selected if row["notes"].endswith("identity=real"))
    print(f"Reloc names: {len(selected)} anonymous function(s) named from "
          f"byte-true call sites ({real} recovered identity, "
          f"{len(selected) - real} generated placeholder) -> "
          f"{output.relative_to(ROOT) if output.is_relative_to(ROOT) else output}")
    try:
        same = RELOC_NAMES.read_bytes() == output.read_bytes()
    except OSError:
        same = False
    if not same:
        print(f"Reloc names: differs from the tracked {RELOC_NAMES.relative_to(ROOT)}; "
              f"`python3 tools/reloc_names.py promote` updates it (commit it separately)")
    return selected


_LEDGER_BY_ADDRESS = None
# Per row: enough sites to see the pattern, not a wall of them. A 3,000-byte
# body that lost its callee pins differs at every call it makes.
REL32_REPORT_LIMIT = 12


def ledger_names_by_address():
    """Every address the ledger names -> [(name, notes)].

    Built on the first ask and only ever asked by the failure printer below, so
    a green gate never pays for this scan of functions.csv plus symbols.csv.
    """
    global _LEDGER_BY_ADDRESS
    if _LEDGER_BY_ADDRESS is None:
        index = {}
        for row in load_all_function_rows():
            index.setdefault(int(row["target_rva"], 16), []).append(
                (row["name"], (row.get("notes") or "").strip()))
        if SYMBOLS.exists():
            with SYMBOLS.open("r", encoding="utf-8", newline="") as handle:
                for row in csv.DictReader(handle):
                    index.setdefault(int(row["address"], 16), []).append(
                        (row["name"], (row.get("notes") or "").strip()))
        _LEDGER_BY_ADDRESS = index
    return _LEDGER_BY_ADDRESS


def ledger_description(address):
    entries = ledger_names_by_address().get(address)
    if not entries:
        return "unnamed"
    shown = []
    for name, notes in entries[:2]:
        if notes:
            notes = notes[:60] + "..." if len(notes) > 60 else notes
            shown.append(f"{name}, {notes}")
        else:
            shown.append(name)
    if len(entries) > 2:
        shown.append(f"+{len(entries) - 2} more")
    return "; ".join(shown)


def explain_rel32(patch):
    """Say what each differing REL32 site called and what we emitted instead.

    Two hex dumps prove a displacement differs; they name neither the call, its
    callee, nor why that candidate won, so every red rel32 row cost a manual
    decode. All of it is already in the patch or one ledger lookup away.
    """
    target, compiled, target_rva = patch["target"], patch["bytes"], patch["target_rva"]
    data, sections = exe_image()
    text = next(section for section in sections if section["name"] == ".text")
    low, high = text["rva"], text["rva"] + text["size"]
    differing = 0
    for offset, sym_name, candidates, emitted in patch["rel32"]:
        if offset + 4 > len(target) or offset + 4 > len(compiled):
            continue
        if compiled[offset : offset + 4] == target[offset : offset + 4]:
            continue
        differing += 1
        if differing > REL32_REPORT_LIMIT:
            continue
        called = target_rva + offset + 4 + struct.unpack_from("<i", target, offset)[0]
        body = follow_thunk(data, sections, called, low, high) if low <= called < high else called
        where = f"0x{called:08X}"
        if body != called:
            where += f" -> body 0x{body:08X}"
        listed = ", ".join(f"0x{candidate:08X}" for candidate in candidates[:8])
        if len(candidates) > 8:
            listed += f", +{len(candidates) - 8} more"
        print(f"    +0x{offset:x} {sym_name}: retail calls {where} "
              f"(ledger: {ledger_description(body)}); "
              f"candidates [{listed}]; emitted 0x{emitted:08X}")
    if differing > REL32_REPORT_LIMIT:
        print(f"    ... and {differing - REL32_REPORT_LIMIT} more differing REL32 site(s)")


@functools.lru_cache(maxsize=256)
def complete_source_selector(selector):
    """Recognize existing full source paths; basenames remain family searches."""
    normalized = selector.replace("\\", "/")
    if "/" not in normalized:
        return None
    path = ROOT / normalized
    if not path.is_file():
        return None
    try:
        return path.resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        return None


def parse_row_selector(selector):
    """Return (RVA, size, name) for a strict exact-row selector, else None."""
    if not selector.startswith("row:"):
        return None
    match = re.fullmatch(r"row:(0x[0-9A-Fa-f]{8}):([1-9][0-9]*):(.+)", selector)
    if match is None:
        raise SystemExit(f"malformed exact row selector: {selector!r}")
    return int(match.group(1), 16), int(match.group(2)), match.group(3)


def selector_matches_row(selector, row):
    exact = parse_row_selector(selector)
    if exact is not None:
        return (row.get("status") == "matched"
                and exact == (int(row["target_rva"], 16),
                              int(row["target_size"]), row["name"]))
    source = complete_source_selector(selector)
    if source is not None:
        return source == row["source"]
    return selector in row["source"] or selector in row["name"]


def select_function_rows(selectors, rows):
    """Resolve exact row selectors in one ledger pass; keep legacy fuzzy selectors."""
    exact_rows = {}
    broad = []
    for selector in selectors:
        exact = parse_row_selector(selector)
        if exact is not None:
            exact_rows.setdefault(exact, selector)
        elif not selector.startswith("source:"):
            broad.append(selector)

    if exact_rows:
        counts = {identity: 0 for identity in exact_rows}
        for row in rows:
            if row.get("status") != "matched":
                continue
            identity = (int(row["target_rva"], 16), int(row["target_size"]), row["name"])
            if identity in counts:
                counts[identity] += 1
        for identity, count in counts.items():
            if count != 1:
                selector = exact_rows[identity]
                raise SystemExit(
                    f"exact row selector {selector!r} matched {count} matched ledger rows; "
                    "expected exactly one")

    # Classify broad selectors once. Evaluating selector_matches_row for every
    # (selector, row) pair re-parsed and re-resolved each selector per ledger
    # row: a push verifying a few hundred sources did ~10^8 checks. The result
    # is identical: complete source paths match by equality, everything else
    # keeps the legacy substring match on source or name.
    exact_set = set(exact_rows)
    broad_sources = set()
    fuzzy = []
    for selector in broad:
        source = complete_source_selector(selector)
        if source is not None:
            broad_sources.add(source)
        else:
            fuzzy.append(selector)
    return [row for row in rows if
            (row.get("status") == "matched"
             and (int(row["target_rva"], 16), int(row["target_size"]), row["name"]) in exact_set)
            or row["source"] in broad_sources
            or any(selector in row["source"] or selector in row["name"] for selector in fuzzy)]


def _pool_size():
    return max(1, min(int(os.environ.get("BUILD_POOL", "1")), os.cpu_count() or 1))


def _stale_chunk(pairs):
    cache = {}
    stale = [source for source, output in pairs if not compile_is_current(source, output, inventory_cache=cache)]
    if not _inventory_cache_still_current(cache):
        raise SystemExit("include search directories changed during cache selection; rerun build")
    return stale


def _warm_stale_paths(pairs):
    """Convert only paths reached by valid receipts, in the parent process."""
    reachable = False
    for source, output in pairs:
        if _compile_receipt_preflight(source, output) is not None:
            compiler_command(source, output)
            reachable = True
    if reachable and os.name != "nt":
        wine_path(ROOT)  # _portable uses this while fingerprinting the command.
    with _WINE_PATH_LOCK:
        return dict(_WINE_PATH_CACHE)


def _stale_paths_init(paths):
    """Seed only canonical path conversions; all currentness checks stay local."""
    if not isinstance(paths, dict) or not all(
            isinstance(key, str) and isinstance(value, str)
            and re.match(r"^[A-Za-z]:\\", value) for key, value in paths.items()):
        raise SystemExit("invalid parent Wine path snapshot")
    with _WINE_PATH_LOCK:
        _WINE_PATH_CACHE.update(paths)


def stale_sources(sources, source_outputs, workers=1):
    """Sources whose object is not provably current (compile_is_current).

    Hashing every source and recorded header is CPU-bound Python: one core
    took ~5.5 minutes for 21,000 TUs on 2026-09-29. With BUILD_POOL > 1 the
    check is split across that many processes; the answer is the same set.
    """
    pairs = [(source, source_outputs[source]) for source in sources]
    if workers <= 1 or len(pairs) < 200:
        return _stale_chunk(pairs)
    # A fresh snapshot has no objects to hash. Avoid a process pool (and its
    # temporary runtime semaphores) when every source must be compiled anyway.
    if not any(output.exists() for _, output in pairs):
        return [source for i in range(workers) for source, _ in pairs[i::workers]]
    paths = _warm_stale_paths(pairs)
    with concurrent.futures.ProcessPoolExecutor(
            workers, mp_context=multiprocessing.get_context("spawn"),
            initializer=_stale_paths_init, initargs=(paths,)) as pool:
        return [source for part in pool.map(_stale_chunk, [pairs[i::workers] for i in range(workers)])
                for source in part]


PROGRESS_MIN_TUS = 100     # smaller compiles finish before a line would help
PROGRESS_SECONDS = 300     # at most one progress line per five minutes


def _compile_progress(total):
    """A tick() that prints `Compile progress: done/total` now and then.

    A cold link census compiles ~22,000 TUs for hours; without these lines its
    log is silent from `Lib members:` to the link, and a stalled pool looks
    the same as a working one.
    """
    started = time.monotonic()
    state = {"done": 0, "printed": started}

    def report(now):
        print(f"Compile progress: {state['done']:,}/{total:,} TU(s) in {now - started:.0f}s",
              flush=True)

    def tick():
        state["done"] += 1
        now = time.monotonic()
        if total >= PROGRESS_MIN_TUS and (now - state["printed"] >= PROGRESS_SECONDS
                                          or state["done"] == total):
            state["printed"] = now
            report(now)
    if total >= PROGRESS_MIN_TUS:
        report(started)
    return tick


def compile_rows(rows, sources, *, input_proof=None):
    """Compile every source whose object is not current; return {source: object}.
    The compile phase of verify_functions, callable on its own (link_census)."""
    extract_lib_members(rows)
    sources = [s for s in sources if s.suffix.lower() != LIB_SUFFIX]
    source_outputs = {s: obj_path(s) for s in sources}
    if len(set(source_outputs.values())) != len(source_outputs):
        raise SystemExit("obj stem collision between sources; refusing parallel compile")
    # wine cl.exe instances are independent processes; compile is the wall-clock
    # hog (byte comparison below is pure reads), so parallelize only this phase
    # Incremental mode (BUILD_RECOMPILE_ONLY="a.cpp;b.cpp"): reuse existing .obj
    # files for every source NOT listed - valid only when the caller proves the
    # unlisted sources and all headers are identical to the previous verified
    # build in this same tree (the fleet verifier does, via git diff). A missing
    # .obj is compiled regardless; never silently reused when absent.
    recompile_only = os.environ.get("BUILD_RECOMPILE_ONLY")
    if recompile_only is not None:
        wanted = {w for w in recompile_only.split(";") if w}
        to_compile = [s for s in sources
                      if str(s.relative_to(ROOT)) in wanted or not object_is_valid(source_outputs[s])]
        print(f"Incremental compile: {len(to_compile)} of {len(sources)} source(s)")
    else:
        # Sound dep-cache: skip every TU whose obj provably matches its current
        # source + flags + recorded headers (see compile_is_current). A TU with
        # no sidecar (first gate after this change, or flagged uncacheable)
        # recompiles. This is what turns a header-edit gate from ~17 min of
        # recompile-the-world into seconds-per-actual-includer.
        to_compile = stale_sources(sources, source_outputs, _pool_size())
        cached = len(sources) - len(to_compile)
        if cached:
            print(f"Compile: {len(to_compile)} of {len(sources)} TU(s) "
                  f"(deps-cache: {cached} current)")
    # BUILD_POOL controls compile parallelism. Default 1: a single build.py call
    # (a worker verifying its own 1-2 files, or the fleet's per-task fast verify)
    # must NOT fork an 8-way wine pool - dozens of concurrent callers would then
    # oversubscribe the cores into a stall. Only the full-suite periodic audit,
    # which runs alone, sets BUILD_POOL=8 to compile all 260+ TUs in parallel.
    pool_size = _pool_size()
    # Host-wide wine/cl mutex: concurrent FULL builds thrash each other (and wine
    # cl fails at high concurrency), so a full build (>8 TUs) takes the lock
    # EXCLUSIVELY and they serialize against each other. Small per-file verifies
    # take NO lock: they must never wait behind a sibling clone's full gate — that
    # stall serialized every worker to a crawl. A full build compiles one cl.exe
    # at a time here (BUILD_POOL=1), so unlocked per-file verifies running
    # alongside it stay within the core count.
    lock_dir = Path.home() / ".cache"
    lock_dir.mkdir(parents=True, exist_ok=True)
    exclusive = len(to_compile) > 8
    lock_file = None
    if exclusive:
        lock_file = (lock_dir / "open-bfme-build.lock").open("a")
        lock(lock_file, exclusive=True,
             wait_notice="waiting for build lock (another clone is running a full build)...")
    try:
        tick = _compile_progress(len(to_compile))
        if pool_size == 1 or len(to_compile) <= 1:
            for s in to_compile:
                if input_proof is None:
                    compile_source(s, source_outputs[s])
                else:
                    compile_source(s, source_outputs[s], input_proof=input_proof)
                tick()
        else:
            with concurrent.futures.ThreadPoolExecutor(pool_size) as pool:
                kwargs = {} if input_proof is None else {"input_proof": input_proof}
                futures = {pool.submit(compile_source, s, source_outputs[s], **kwargs): s for s in to_compile}
                for future in concurrent.futures.as_completed(futures):
                    future.result()
                    tick()
    finally:
        if lock_file is not None:
            unlock(lock_file)
            lock_file.close()
    return source_outputs


def gen_alias_marked(notes):
    return "gen-alias" in [part.strip() for part in re.split(r"[;,]", notes)]


def gen_alias_twins_only(row, relocs, strict, target, symbol_map):
    """True when every REL32 site strict resolution got wrong calls a retail
    twin of the callee the object names (or the same body via another thunk)."""
    import body_guard
    target_rva = int(row["target_rva"], 16)
    for offset, rtype, sym_name in relocs:
        if rtype != 0x0014 or offset + 4 > len(target):
            continue
        if strict[offset:offset + 4] == target[offset:offset + 4]:
            continue
        dest = target_rva + offset + 4 + struct.unpack_from("<i", target, offset)[0]
        if not body_guard.callee_twin(dest, symbol_map.get(sym_name, ())):
            return False
    return True


def verified_patch_eligible(patch, target):
    """One verdict policy for fresh build patches and publication receipts.

    compile_function alone supplies structural_route after fresh native archive
    verification. A metadata token or incomplete dictionary grants no exception.
    """
    if patch["bytes"] != target:
        return False
    if not patch["masked"] or patch["concrete"] >= MIN_LIB_CONCRETE:
        return True
    route = patch.get("structural_route")
    return (isinstance(route, dict) and len(target) == 6
            and patch["concrete"] == 2 and patch.get("independently_bound") == 4
            and not patch.get("unresolved")
            and isinstance(route.get("raw"), bytes) and len(route["raw"]) == 6
            and route["raw"][:2] == b"\xff\x25"
            and route.get("bytes") == target and target[:2] == route["raw"][:2]
            and isinstance(route.get("relocs"), list) and len(route["relocs"]) == 1
            and isinstance(route["relocs"][0], tuple) and len(route["relocs"][0]) == 3
            and route["relocs"][0][:2] == (2, 0x0006)
            and isinstance(route["relocs"][0][2], str) and bool(route["relocs"][0][2])
            and route["relocs"] == patch.get("relocs")
            and all(isinstance(route.get(key), str)
                    and re.fullmatch(r"[0-9a-f]{64}", route[key]) is not None
                    for key in ("archive_sha256", "member_sha256")))


def verify_functions(only=None, selected_rows=None):
    rows = load_function_rows() if selected_rows is None else selected_rows
    if only and selected_rows is None:
        function_selectors = [sel for sel in only if not sel.startswith("source:")]
        rows = select_function_rows(function_selectors, rows)
    if only:
        if not rows:
            raise SystemExit("no functions match: " + ", ".join(only))
    total = len(rows)
    symbol_map = load_symbol_map()
    boundary_requests = _boundary_requests()

    sources = []
    seen = set()
    for row in rows:
        source = ROOT / row["source"]
        if source not in seen:
            seen.add(source)
            sources.append(source)
    missing = [s for s in sources if not s.exists()]
    if missing:
        raise SystemExit("functions.csv references missing source file(s): "
                         + ", ".join(str(m) for m in missing)
                         + " - a commit added rows without adding the file")
    # Split by kind BEFORE anything reaches the compiler: a .lib is a build
    # input to read, not a translation unit, and cl.exe would choke on it.
    source_outputs = compile_rows(rows, sources)

    failures = 0
    patches = []
    renumbered = []
    boundary_seen = set()
    for row in rows:
        boundary_key = (row["name"], int(row["target_rva"], 16), row["source"])
        boundary_row = boundary_key in boundary_requests
        if boundary_row:
            boundary_seen.add(boundary_key)
        try:
            patch = compile_function(
                row, symbol_map, row_object(row), retain_compiled=boundary_row)
            target = patch["target"]
            compiled = patch["bytes"]
            thin = patch["masked"] and patch["concrete"] < MIN_LIB_CONCRETE
            if boundary_row and verified_patch_eligible(patch, target):
                verify_claimed_boundary(row, patch)
        except (ValueError, SystemExit) as unreadable:
            # A row whose body cannot even be READ is red -- it never passed and
            # still does not -- but until now the first one aborted the whole run
            # before a single result line was printed, so a full gate reported
            # nothing about the other 161,000 rows. Reporting, not comparison:
            # the pass/fail decision for every row is untouched.
            failures += 1
            print(f"  FAIL {row['name']} ({row['source']})")
            print(f"    {unreadable}")
            continue
        if verified_patch_eligible(patch, target):
            patches.append(patch)
            if patch["note"]:
                renumbered.append(f"{row['name']} ({row['source']}): {patch['note']}")
            continue

        failures += 1
        print(f"  FAIL {row['name']} ({row['source']})")
        if patch["note"]:
            print(f"    {patch['note']}")
        if thin and compiled == target:
            print(f"    only {patch['concrete']} of {len(target)} byte(s) lie outside a "
                  "relocation site; a masked comparison this thin proves nothing")
            continue
        if patch["unresolved"]:
            calls = ", ".join(sorted(set(patch["unresolved"])))
            print(f"    unresolved call(s): {calls} (add to targets/game/reverse/symbols.csv)")
        print(f"    target:   {format_bytes(target)}")
        print(f"    compiled: {format_bytes(compiled)}")
        if patch["rel32"]:
            explain_rel32(patch)

    missing_boundaries = sorted(boundary_requests - boundary_seen)
    if missing_boundaries:
        name, rva, source = missing_boundaries[0]
        raise SystemExit(
            f"add_match boundary request for {name} at 0x{rva:08X} in {source} "
            f"did not select a matched row ({len(missing_boundaries)} missing request(s))")

    structural = [p for p in patches if p.get("structural_route")]
    if structural:
        print(f"Archive dispatch routes: {len(structural)} verified "
              "(each 2 opcode bytes + 4 independently bound address bytes)")

    if renumbered:
        # Green, but on a pin the ledger got wrong: say so every time, or the
        # only record of a rotting pin is the day it lands on a look-alike.
        print(f"Funclet pins: {len(renumbered)} row(s) verified past a renumbered $L label")
        for line in renumbered[:5]:
            print(f"    {line}")

    if failures:
        print(f"Functions: FAIL {failures}/{total}")
        print(f"{failures} function(s) failed byte comparison")
        raise SystemExit(1)

    source_count = len({row["source"] for row in rows})
    if total == 1:
        row = rows[0]
        print(f"Functions: OK 1/1 matched")
        print(f"  {row['name']} ({row['source']})")
    else:
        print(f"Functions: OK {total}/{total} matched across {source_count} source file(s)")

    # Only a full gate may rewrite the derived file: a scoped run proves a
    # handful of rows and would silently publish that handful as the whole set.
    if not only:
        write_reloc_names(patches)

    return patches


def patch_exe(patches, output):
    output.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(EXE, output)

    data = bytearray(output.read_bytes())
    sections = pe_sections(data)
    ranges = []
    for patch in sorted(patches, key=lambda entry: entry["target_rva"]):
        offset = rva_to_file_offset(sections, patch["target_rva"])
        end = offset + len(patch["bytes"])
        if data[offset:end] != patch["target"]:
            raise SystemExit(f"{patch['name']}: target bytes changed before patching")
        if ranges and offset < ranges[-1][1]:
            # ICF alias group: a previous patch wrote byte-identical code to this
            # exact range (folded COMDATs share one address). Re-applying is a no-op.
            if offset == ranges[-1][0] and end == ranges[-1][1] and patch["bytes"] == data[offset:end]:
                continue
            raise SystemExit(f"{patch['name']}: patch overlaps previous patch")
        ranges.append((offset, end))
        data[offset:end] = patch["bytes"]

    output.write_bytes(data)
    return output


def verify_noop_patch(patches):
    patch_exe(patches, NOOP_EXE)

    original_sha256 = hash_file(EXE, "sha256")
    patched_sha256 = hash_file(NOOP_EXE, "sha256")

    if patched_sha256 != original_sha256:
        raise SystemExit(
            f"No-op patch: FAIL {NOOP_EXE.relative_to(ROOT)} sha256 {patched_sha256} != {original_sha256}"
        )
    print(f"No-op patch: OK {NOOP_EXE.relative_to(ROOT)}")


def string_literal_bytes(symbol, section_bytes):
    """MSVC's literal length includes its terminator, but excludes COFF padding.

    A digit encodes lengths 1..10; A..P digits encode a hexadecimal length
    terminated by @. The length is in bytes for both narrow and UTF-16 strings.
    Preserve embedded/trailing NULs instead of rstrip-ing away evidence.
    """
    match = re.match(r"\?\?_C@_([01])([0-9]|[A-P]+@)", symbol)
    if not match:
        raise ValueError("unrecognized MSVC string-literal length")
    width = 2 if match[1] == "1" else 1
    encoded = match[2]
    length = int(encoded) + 1 if encoded.isdigit() else 0
    if not encoded.isdigit():
        for digit in encoded[:-1]:
            length = length * 16 + ord(digit) - ord("A")
    if length < width or length % width or length > len(section_bytes):
        raise ValueError("invalid or truncated MSVC string literal")
    value = section_bytes[:length]
    if value[-width:] != b"\0" * width:
        raise ValueError("MSVC string literal has no complete terminator")
    return value


def verify_string_refs(rows):
    """Independently VERIFY (not mask) every DIR32 relocation that points at a string literal:
    read the address the compiled code references, and confirm the string AT that address in the
    binary byte-equals the compiled literal. Self-verifying (no pins) — catches source/binary string
    discrepancies that compile_function's DIR32 masking otherwise hides (e.g. "%S" vs "%ls",
    "ParticleSystemInfo" vs "FXParticleSystemInfo"). Reuses the objs already built by verify_functions."""
    exe = EXE.read_bytes()
    pe = pe_sections(exe)
    mismatches = []
    checked = 0
    empty_ok = 0
    for row in rows:
        obj = require_row_object(row)
        target_rva = int(row["target_rva"], 16)
        target_size = int(row["target_size"])
        target = read_target_bytes(target_rva, target_size)
        try:
            fn_bytes, relocs = read_object_symbol_bytes(
                obj, ledger_object_symbol(row), target_size)
        except ValueError:
            continue
        for offset, rtype, sym in relocs:
            if rtype != 0x0006 or offset + 4 > target_size or not sym.startswith("??_C@"):
                continue
            # No silent skip: a string reference we cannot verify is a hole in the guarantee, so a
            # genuine extraction/RVA failure is surfaced as a mismatch (fail loudly), not swallowed.
            try:
                cs, _ = read_object_symbol_bytes(obj, sym)
                cs = string_literal_bytes(sym, cs)
                str_rva = struct.unpack_from("<I", target, offset)[0] - 0x400000
                file_off = rva_to_file_offset(pe, str_rva)
            except (ValueError, struct.error) as exc:
                mismatches.append((row["name"], f"<unverifiable {sym[:24]}: {exc}>".encode(), b""))
                continue
            # DIR32 relocs carry an addend (pre-link value at the site): pooled string reuse
            # references symbol+addend (e.g. "DBGHELP.DLL"+4 == "ELP.DLL"), so the referenced
            # literal is content[addend:], and the binary holds it at str_rva == sym_rva+addend.
            addend = struct.unpack_from("<i", fn_bytes, offset)[0] if offset + 4 <= len(fn_bytes) else 0
            if not 0 <= addend < len(cs):
                mismatches.append((row["name"], f"<invalid literal addend {addend}>".encode(), b""))
                continue
            content = cs[addend:]
            if exe[file_off : file_off + len(content)] != content:
                mismatches.append((row["name"], content, exe[file_off : file_off + len(content)]))
            elif not content.rstrip(b"\0"):
                empty_ok += 1
            else:
                checked += 1
    if mismatches:
        print(f"String-ref verify: FAIL {len(mismatches)} mismatch(es) (source string != binary string)")
        for name, src_s, bin_s in mismatches[:12]:
            print(f"    {name}: source={src_s!r} binary={bin_s!r}")
        raise SystemExit(1)
    print(f"String-ref verify: OK ({checked} literals + {empty_ok} empty-string refs verified, 0 unverified/skipped)")


def local_float_refs(obj, body, relocs):
    """Readonly TU-local x87 operands, with the exact bytes each load consumes.

    A local array does not use __real@ and has no global DIR32 identity. Decode
    the load width instead of comparing its packed section or assuming a float
    is four bytes. Indexed loads and writable data are not constant windows.
    """
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_OP_MEM

    stat = obj.stat()
    data, sections, symbols = _object_layout(str(obj), stat.st_mtime_ns, stat.st_size)
    local = {}
    ambiguous = set()
    for symbol in symbols:
        if symbol["section"] <= 0 or symbol["storage"] != COFF_STORAGE_STATIC:
            continue
        name = symbol["name"]
        if name in local:
            ambiguous.add(name)
        local[name] = symbol
    # read_object_symbol_bytes exposes relocation names, not COFF indices.
    # Repeated section symbols such as .rdata cannot be disambiguated here.
    for name in ambiguous:
        del local[name]
    candidates = [(off, name, local[name]) for off, kind, name in relocs
                  if kind == 6 and name in local and 0 <= off <= len(body) - 4]
    if not candidates:
        return
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    reads = {"fld", "fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr",
             "fcom", "fcomp", "fild", "fiadd", "fisub", "fisubr",
             "fimul", "fidiv", "fidivr", "ficom", "ficomp"}
    windows = {}
    for ins in md.disasm(body, 0):
        if ins.mnemonic not in reads or ins.disp_size != 4:
            continue
        for operand in ins.operands:
            if (operand.type == CS_OP_MEM and not operand.mem.base
                    and not operand.mem.index and not operand.mem.segment):
                windows[ins.address + ins.disp_offset] = operand.size
    for off, name, symbol in candidates:
        width = windows.get(off)
        section = sections[symbol["section"] - 1]
        flags = u32(data, 20 + (symbol["section"] - 1) * 40 + 36)
        if not width or section["name"] != ".rdata" or flags & 0x80000000:
            continue
        start = symbol["value"] + struct.unpack_from("<i", body, off)[0]
        if start < 0 or start + width > section["raw_size"]:
            raise ValueError(f"{name}+addend: {width}-byte constant load exceeds its data section")
        # A relocation inside the datum is an address initializer, not literal
        # numeric bytes. data_check owns that separate proof.
        if any(start < u32(data, section["reloc_pointer"] + n * 10) + 4
               and u32(data, section["reloc_pointer"] + n * 10) < start + width
               for n in range(section["reloc_count"])):
            continue
        raw = section["raw_pointer"] + start
        value = data[raw:raw + width]
        if len(value) != width:
            raise ValueError(f"{name}+addend: truncated constant data")
        yield off, name, value


def verify_constant_refs(rows):
    """VERIFY every DIR32 relocation to a compiler float constant (__real@<hex>): the bytes retail
    loads must be the value the source compiled. Also check direct x87 reads of
    readonly local numeric data, which have no external DIR32 identity.
    compile_function masks the address, so a wrong
    literal -- Zero Hour's 30 logic frames where BFME runs 5, 99.9 where retail has 49.9 -- matched
    byte for byte until this read 41 of them back out of the image."""
    mismatches = []
    checked = 0
    local_checked = 0
    for row in rows:
        obj = require_row_object(row)
        target_rva = int(row["target_rva"], 16)
        target_size = int(row["target_size"])
        try:
            fn_bytes, relocs = read_object_symbol_bytes(obj, ledger_object_symbol(row), target_size)
        except ValueError:
            continue
        target = None
        for offset, rtype, sym in relocs:
            if rtype != 0x0006 or not sym.startswith("__real@") or offset + 4 > min(target_size, len(fn_bytes)):
                continue
            if target is None:
                target = read_target_bytes(target_rva, target_size)
            value = bytes.fromhex(sym[len("__real@"):])[::-1]
            base = (struct.unpack_from("<I", target, offset)[0]
                    - struct.unpack_from("<I", fn_bytes, offset)[0]) & 0xFFFFFFFF
            try:
                held = read_target_bytes(base - 0x400000, len(value))
            except ValueError:
                held = b""
            if held == value:
                checked += 1
            else:
                mismatches.append((row["name"], sym, base, held))
        try:
            for offset, sym, value in local_float_refs(obj, fn_bytes, relocs):
                if offset + 4 > target_size:
                    continue
                if target is None:
                    target = read_target_bytes(target_rva, target_size)
                # value already includes the COFF addend; compare the actual
                # operand's window, not the beginning of its containing symbol.
                address = struct.unpack_from("<I", target, offset)[0]
                try:
                    held = read_target_bytes(address - 0x400000, len(value))
                except ValueError:
                    held = b""
                if held == value:
                    local_checked += 1
                else:
                    mismatches.append((row["name"], sym, address, held))
        except ValueError as exc:
            print(f"Constant-ref verify: FAIL {row['name']}: {exc}")
            raise SystemExit(1) from exc
    if mismatches:
        print(f"Constant-ref verify: FAIL {len(mismatches)} mismatch(es) (source constant != the value retail loads)")
        for name, sym, base, held in mismatches[:12]:
            print(f"    {name}: {sym}, but retail 0x{base:08X} holds {held.hex() or '<outside the image>'}")
        raise SystemExit(1)
    print(f"Constant-ref verify: OK ({checked} float constants verified; "
          f"{local_checked} local readonly loads verified)")


def dir32_references(rows):
    """(row, offset, symbol, base) for every masked DIR32 in the rows' bodies, where
    base = retail dword - compiled addend is the address retail gives the symbol."""
    for row in rows:
        obj = require_row_object(row)
        trva, tsz = int(row["target_rva"], 16), int(row["target_size"])
        target = read_target_bytes(trva, tsz)
        stat = obj.stat()
        _, _, symbols = _object_layout(str(obj), stat.st_mtime_ns, stat.st_size)
        local_static = {symbol["name"] for symbol in symbols
                        if symbol["section"] > 0 and
                        symbol["storage"] == COFF_STORAGE_STATIC}
        object_symbol = ledger_object_symbol(row)
        try:
            if is_funclet_row(row, object_symbol):
                # $L pins renumber on any edit to the TU; read the body the byte
                # verifier compared, not the neighbouring funclet the stale label names.
                body, relocs, _ = read_funclet(row, object_symbol, obj, target)
            else:
                body, relocs = read_object_symbol_bytes(obj, object_symbol, tsz)
        except ValueError:
            continue
        for off, rtype, sym in relocs:
            if rtype != 0x0006 or off + 4 > tsz or off + 4 > len(body) or sym.startswith("??_C@"):
                continue
            # Compiler-local labels ($L1234 funclets, $T294 funcinfo, $SG strings)
            # are TU-scoped: object-symbol= rows alias ONE anchor TU's label onto
            # thousands of retail instances by design, so "one symbol, one
            # address" only holds for external symbols. Locals add no detection
            # power for double-linked TUs (those always expose externals too).
            # $LFail$59509 is the same kind of label with a second $, and _$E4 (a
            # function-local static's helper) is numbered from the start of each
            # TU, so two TUs reuse it (family_scan.py tells the story).
            if sym.startswith("$") or re.fullmatch(r"_\$E\d+", sym):
                continue
            # __ehhandler$<mangled> is the same case one step out: the compiler
            # emits one per TU alongside the COMDAT it guards, and retail does
            # not fold COMDATs, so a template instantiation claimed at N retail
            # addresses legitimately resolves its handler to N stub addresses.
            if sym.startswith("__ehhandler$"):
                continue
            if sym in local_static:
                continue
            final = struct.unpack_from("<I", target, off)[0]
            addend = struct.unpack_from("<I", body, off)[0]
            yield row, off, sym, (final - addend) & 0xFFFFFFFF


def read_dir32_whitelist():
    return {l.strip() for l in DIR32_WHITELIST.read_text().splitlines() if l.strip() and not l.startswith("#")}


@functools.lru_cache(maxsize=1)
def retail_va_span():
    sections = pe_sections(EXE.read_bytes())
    return 0x400000, 0x400000 + max(section["rva"] + section["size"] for section in sections)


def in_retail_image(va):
    low, high = retail_va_span()
    return low <= va < high


def read_dir32_addresses(path=None):
    path = Path(path) if path is not None else DIR32_ADDRESSES
    if not path.exists():
        raise SystemExit(f"DIR32 addresses: {path} is missing; it is "
                         "tracked, so restore it from git")
    with path.open(newline="") as handle:
        return {row["name"]: int(row["va"], 16) for row in csv.DictReader(handle)}


ENCODED_ADDRESS_RE = re.compile(r"(?i)(?:rva|va|obj|data?|addr)_?([0-9a-f]{6,8})(?![0-9a-f])")


def dir32_identities(recorded):
    """What the ledger already says lives at an address: {va: names} from the
    record, data_rows.csv's matched rows, and the function ledger."""
    import data_rows
    at = {}
    for name, va in recorded.items():
        at.setdefault(va, set()).add(name)
    data = {}
    for row in data_rows.load():
        try:
            va = int(row["address"], 16)
        except (KeyError, ValueError):
            continue
        if row.get("address_kind") == "rva":
            va += 0x400000
        data[row["name"]] = va
    return at, data


DIR32_UNOWNED_KNOWN = ROOT / "targets/game/reverse" / "dir32_unowned_known.txt"


def read_dir32_unowned_known(path=None):
    """{("0x%08X" base, name)} from dir32_unowned_known.txt: unowned references
    already on origin/master, written only by gate_baseline.py --record-unowned
    from a full gate's build/dir32_unowned.txt and shrink-only (--validate)."""
    path = Path(path) if path is not None else DIR32_UNOWNED_KNOWN
    if not path.exists():
        return set()
    known = set()
    for line in path.read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.startswith("#"):
            base, name = line.rstrip("\n").split("\t", 1)
            known.add((base, name))
    return known


def unowned_dir32_baseline():
    """Unrecorded names already in the tree when the rule landed: keyed
    ("dir32", base, name) lines in body_guard_baseline.csv, shrink-only, plus the
    (base, name) pairs already unowned on origin/master (dir32_unowned_known.txt,
    owner_queue row 119). A pair that is not listed -- a new name, or a known
    name read at a different address -- still fails."""
    import body_guard
    return ({(base, name) for check, base, name in body_guard.read_baseline() if check == "dir32"}
            | read_dir32_unowned_known())


VBTABLE_RE = re.compile(r"^\?\?_8(.+)@@7B@$")


def vbtable_problem(sym, base):
    """None when retail's bytes prove the virtual base table ??_8C@@7B@ at BASE, else
    why not. The table is offsets only: no code slot reaches it, and its compiler-made
    name can have neither a data row nor an address in it. So a matched, non-generated
    constructor of C decides, which stores the table: its built object defines the table
    without relocations, retail's operand where it names the table is BASE, and nothing
    else in it is. Retail also holds exactly those bytes at BASE, in file-backed .rdata,
    and nowhere else in the image. A layout that several classes share stays refused.
    Not proven: that retail's table ends where the compiled one does. A compiled table
    that is only the beginning of retail's passes."""
    import dir32_record_guard
    cls = VBTABLE_RE.match(sym).group(1)
    ctors = [row for row in load_all_function_rows()
             if row["name"].startswith(f"??0{cls}@@") and dir32_record_guard.authored_row(
                 row.get("source") or "", row.get("status") or "", row["name"], row.get("notes") or "")]
    if not ctors:
        return f"no matched, non-generated constructor row of {cls} proves its virtual base table"
    tables, stored = set(), set()
    for row in ctors:
        obj = row_object(row)
        if not obj.exists():
            continue
        stored |= {(name, va) for _, _, name, va in dir32_references([row])
                   if name == sym or va == base}
        stat = obj.stat()
        data, sections, symbols = _object_layout(str(obj), stat.st_mtime_ns, stat.st_size)
        for symbol in symbols:
            if symbol["name"] != sym or symbol["section"] <= 0:
                continue
            section = sections[symbol["section"] - 1]
            if symbol["value"] or section["reloc_count"]:
                return f"{sym} is not a plain table of offsets in {obj.name}"
            start = section["raw_pointer"]
            tables.add(data[start : start + section["raw_size"]])
    if len(tables) != 1:
        return (f"the built constructor objects of {cls} define {len(tables)} different "
                f"tables {sym}, not one")
    table = tables.pop()
    if len(table) < 8 or len(table) % 4:
        return f"{sym} is {len(table)} B, not a virtual base table"
    if stored != {(sym, base)}:
        return f"the constructors of {cls} do not store {sym}, and only it, from 0x{base:08X}"
    image, image_sections = exe_image()
    rdata = [section for section in image_sections if section["name"] == ".rdata"]
    try:
        at = rva_to_file_offset(rdata, base - 0x400000)
        rva_to_file_offset(rdata, base - 0x400000 + len(table) - 1)
    except ValueError:
        return f"0x{base:08X} is not in retail's file-backed .rdata, so it holds no {sym}"
    if image[at : at + len(table)] != table:
        return f"retail's bytes at 0x{base:08X} are not the compiled {sym}"
    if image.find(table) != at or image.find(table, at + 1) >= 0:
        return f"retail holds the bytes of {sym} in more than one place, so they prove no address"
    return None


GUARD_RE = re.compile(r"^\?\?_B\?\d\?(\?.+Z)@51$")


def guard_problem(sym, base, others):
    """None when the retail image proves the initialization guard ??_B?1?<F>@51 of a
    function-local static at BASE, else why not. The compiler makes the word and its
    name, so it can have neither a data row nor an address in the name, but only two
    pieces of code can touch it: F itself, and the 14-byte unwind helper that clears
    bit 0 when the initializer throws. So F must be one matched, non-generated row,
    its built object must reference exactly one guard of F, SYM, where retail holds
    BASE, and every occurrence of BASE in the image must lie inside F's extent or be
    an operand of the one such helper. OTHERS, the names dir32_addresses.csv and
    data_rows.csv already hold at BASE, may only be stand-ins that spell BASE itself
    (`g_Va012EF538`); a real name there wins. The scope number in ??_B?1? cannot be
    read from retail, so only the one the object emits passes, and an F with two
    guards proves neither."""
    import dir32_record_guard
    function = GUARD_RE.match(sym).group(1)
    rows = [row for row in load_all_function_rows() if row["name"] == function]
    if len(rows) != 1 or not dir32_record_guard.authored_row(
            rows[0].get("source") or "", rows[0].get("status") or "", function, rows[0].get("notes") or ""):
        return f"{function} is not one matched, non-generated row, so it proves no guard"
    for other in others:
        encoded = ENCODED_ADDRESS_RE.search(other.split("@", 1)[0])
        if not encoded or int(encoded.group(1), 16) != base:
            return f"retail 0x{base:08X} is already recorded as {other}, a name that is no address stand-in"
    if not row_object(rows[0]).exists():
        return f"{function} is not built, so it proves no guard"
    touched = {(name, va) for _, _, name, va in dir32_references(rows)
               if va == base or (GUARD_RE.match(name) and GUARD_RE.match(name).group(1) == function)}
    if touched != {(sym, base)}:
        return f"{function} does not reference {sym} alone at 0x{base:08X} in its built object"
    image, image_sections = exe_image()
    word = struct.pack("<I", base)
    helper = b"\xa1" + word + b"\x83\xe0\xfe\xa3" + word + b"\xc3"
    start = rva_to_file_offset(image_sections, int(rows[0]["target_rva"], 16))
    end = start + int(rows[0]["target_size"])
    cleanup = image.find(helper)
    if cleanup < 0 or image.find(helper, cleanup + 1) >= 0:
        return f"retail has no single unwind helper that clears bit 0 of 0x{base:08X}, so it is no guard"
    at = image.find(word)
    while at >= 0:
        if not (start <= at and at + 4 <= end) and at not in (cleanup + 1, cleanup + 9):
            return f"retail also holds 0x{base:08X} outside {function} and its unwind helper"
        at = image.find(word, at + 1)
    return None


def unrecorded_dir32_problem(sym, base, identities, symbol_map=None):
    """None when an address-resolved identity backs a DIR32 to a name the record
    does not hold yet, else why not. A fresh decorated name is otherwise a free
    pass: retail's dword is copied before comparison, so `extern T *g_anyName`
    reading the wrong global byte-matches, and the next full gate would even
    record it."""
    at, data = identities
    if sym in data and data[sym] != base:
        return (f"the data ledger places {sym} at 0x{data[sym]:08X}, "
                f"not at 0x{base:08X}")
    others = sorted(at.get(base, set()) - {sym})
    if GUARD_RE.match(sym):
        owners = {name for name, va in data.items() if va == base and name != sym}
        return guard_problem(sym, base, sorted(owners.union(others)))
    # A matched data row is already an owned identity, not a proposed alias.
    # Historical DIR32 names at the same address must not hide that ownership.
    # Keep the encoded-address check below, even for ledger-owned data.
    if others and data.get(sym) != base:
        return (f"retail 0x{base:08X} is already recorded as {others[0]}"
                + (f" (+{len(others) - 1} more)" if len(others) > 1 else "")
                + "; reference that name, not a new one")
    # A function the ledger places is decided by that placement, not by an
    # address its name spells: `??1Rva00739C70@@QAE@XZ` encodes its CLASS
    # placeholder. callee_twin follows retail's ILT `jmp rel32` thunks, so a
    # DIR32 to the thunk VA compares against the body the thunk reaches.
    # C++ function manglings end with the argument-list terminator Z; data
    # manglings end with a cv-qualifier letter. `@@[23]` anywhere in the name
    # is NOT that marker: STL nested-class names carry `@@2` inside their
    # template args (`V?$allocator@...@@@2@`), and skipping on it refused the
    # matched ??1?$list@...@_STL dtor reached through its ILT.
    if symbol_map is not None and sym in symbol_map and sym not in data:
        import body_guard
        cpp_function = sym.startswith("?") and sym.endswith("Z")
        candidates = symbol_map[sym] if cpp_function else []
        if not cpp_function and not sym.startswith("?"):
            import dir32_record_guard
            candidates = [rva for name, rva, source, status, notes in _dir32_guard_rows()
                          if name == sym and dir32_record_guard.authored_row(source, status, name, notes)]
            if len(set(candidates)) > 1:
                return f"{sym} has multiple matched function placements"
            occupied = {base} | {0x400000 + rva for rva in candidates}
            conflict = next((name for name, va in data.items() if va in occupied), None)
            if candidates and conflict is not None:
                return f"{sym} conflicts with the data ledger owner {conflict}"
        # Native C spelling carries no function type; pins alone cannot turn data into code.
        if candidates:
            if cpp_function:
                matches = body_guard.callee_twin(base - 0x400000, candidates)
            else:
                matches = base - 0x400000 in candidates
                if not matches:
                    import ilt_oracle
                    first, targets = ilt_oracle.retail_ilt(EXE)
                    slot, remainder = divmod(base - first, 5)
                    matches = remainder == 0 and 0 <= slot < len(targets) and targets[slot] in candidates
            if matches:
                return None
            return f"{sym} is a function the ledger places elsewhere, not at 0x{base:08X}"
    # Ordinary decorated data names carry the variable first, then its scope
    # and type. An address-derived pointee/class name describes that type, not
    # the variable's placement (g_head may point to Rva008838F0Owner anywhere).
    # Check the variable's own address spelling; ownership still comes from
    # the data ledger below. Special names such as vtables keep their handling.
    address_name = (sym.split("@", 1)[0] if sym.startswith("?")
                    and not sym.startswith("??") and not sym.endswith("Z") else sym)
    encoded = ENCODED_ADDRESS_RE.search(address_name)
    if encoded:
        value = int(encoded.group(1), 16)
        if value in (base, base - 0x400000):
            return None
        return f"the name encodes 0x{value:08X} but retail reads 0x{base:08X}"
    if data.get(sym) == base:
        return None
    # A primary vtable is owned the way dir32_record.py retire proves it: retail's
    # table at BASE reaches a matched, non-generated deleting destructor of the
    # same class and no other class's (dir32_record_guard.function_owner_problem).
    if sym.startswith("??_7"):
        import dir32_record_guard
        starts = set(at) | set(data.values())
        if dir32_record_guard.function_owner_problem(
                sym, base, rows=_dir32_guard_rows(), starts=starts) is None:
            return None
    if VBTABLE_RE.match(sym):
        return vbtable_problem(sym, base)
    return (f"nothing in the ledger owns 0x{base:08X}. Give the datum a data row first "
            "(tools/add_data_match.py), or use an address name (g_Va<VA>)")


@functools.lru_cache(maxsize=1)
def _dir32_guard_rows():
    """functions.csv as dir32_record_guard.function_rows yields it."""
    return [(row["name"], int(row["target_rva"], 16), row.get("source") or "",
             row.get("status") or "", row.get("notes") or "")
            for row in load_all_function_rows()]


def propose_dir32_addresses(sym2base, whitelist):
    """Offer the one address every matched reference gives each DIR32 symbol as the next
    dir32_addresses.csv. The full gate runs inside other agents' commit hooks, where a
    rewritten tracked file is left uncommitted in their tree and autostashed on every
    rebase, so the refresh goes under build/ for someone to commit. Only the full gate
    calls this: a scoped run sees a handful of rows and would offer that handful as the
    whole set."""
    proposed = {sym: base for sym, bases in sym2base.items()
                if sym not in whitelist and len(bases) == 1 and in_retail_image(base := next(iter(bases)))}
    recorded = read_dir32_addresses()
    if proposed == recorded:
        return
    DIR32_PROPOSAL.parent.mkdir(parents=True, exist_ok=True)
    DIR32_PROPOSAL.write_text("name,va\n" + "".join(
        f"{sym},0x{base:08X}\n" for sym, base in sorted(proposed.items())))
    print(f"DIR32 addresses: {len(proposed.keys() - recorded.keys())} symbol(s) not yet recorded, "
          f"{len(recorded.keys() - proposed.keys())} no longer referenced. With the gate green, record "
          f"the new ones: python3 tools/dir32_record.py record --msg <message file>")


def verify_dir32_addresses(rows):
    """Per-commit half of verify_dir32_consistency. The byte check masks every DIR32
    operand, so a function that reads the wrong global, array slot or vtable still
    matches, and only a full gate -- which nobody runs per commit -- would notice.
    Each reference in the rows being verified must give its symbol the address the
    full gate recorded; references to a symbol it has not recorded yet must at least
    agree with each other."""
    recorded = read_dir32_addresses()
    whitelist = read_dir32_whitelist()
    first, wrong, checked = {}, [], 0
    unowned, identities, symbol_map = [], None, None
    for row, offset, sym, base in dir32_references(rows):
        # A base outside the image is a literal where we emit a relocation:
        # null_reloc.py's finding, with its own baseline, not an address.
        if sym in whitelist or not in_retail_image(base):
            continue
        checked += 1
        expected = recorded[sym] if sym in recorded else first.setdefault(sym, base)
        if base != expected:
            wrong.append((row, offset, sym, base, expected, sym in recorded))
        elif sym not in recorded and not sym.startswith(("__imp_", "__real@")):
            if identities is None:
                identities, symbol_map = dir32_identities(recorded), load_symbol_map()
                known = unowned_dir32_baseline()
            problem = unrecorded_dir32_problem(sym, base, identities, symbol_map)
            if problem and ("0x%08X" % base, sym) not in known:
                unowned.append((row, offset, sym, problem))
    if unowned:
        print(f"DIR32 addresses: FAIL {len(unowned)} reference(s) to a name "
              f"{DIR32_ADDRESSES.name} does not record and no ledger identity backs")
        for row, offset, sym, problem in unowned[:12]:
            print(f"    {row['name']} +0x{offset:x}: {sym}: {problem}")
        raise SystemExit(1)
    if wrong:
        print(f"DIR32 addresses: FAIL {len(wrong)} reference(s) give a symbol a different "
              "address than the rest of the tree does")
        for row, offset, sym, base, expected, was_recorded in wrong[:12]:
            source = (f"{DIR32_ADDRESSES.name} records" if was_recorded
                      else "another reference in this build gives")
            print(f"    {row['name']} +0x{offset:x}: {sym} -> 0x{base:08X}, "
                  f"but {source} 0x{expected:08X}")
        print("    The byte check masks addresses, so it cannot see this. Usually the reference "
              "names the wrong global, array slot or vtable. If the recorded address is the "
              f"wrong one instead, fix every reference and correct {DIR32_ADDRESSES.relative_to(ROOT)} "
              "in the same commit.")
        raise SystemExit(1)
    print(f"DIR32 addresses: OK ({checked} reference(s) checked against "
          f"{len(recorded)} recorded symbols)")


def verify_dir32_consistency(rows, *, propose=True):
    """Regression gate for the non-string DIR32s (globals/vtables/func-addrs) build.py masks. A symbol
    has one address, so every reference must resolve to the same base once the addend is subtracted
    (base = binary_addr - compiled_addend). A symbol with >1 base is a candidate hidden discrepancy.
    Whitelist (targets/game/reverse/dir32_consistency_whitelist.txt) holds the CURRENT known-legitimate cases
    (double-linked TUs CRC32_Table/_COLLISION_EPSILON; the investigated FX ctor/dtor vtable artifacts).
    Hand-written only: an absent whitelist is a hard failure listing the candidates, never an
    auto-written free pass, and any NEW inconsistency FAILS."""
    from collections import defaultdict
    whitelist_path = DIR32_WHITELIST
    sym2base = defaultdict(set)
    for _row, _offset, sym, base in dir32_references(rows):
        sym2base[sym].add(base)
    # The record counts as one more reference: a header edit can move every reference
    # to a symbol at once, which agrees with itself and would otherwise pass.
    recorded = read_dir32_addresses()
    for sym in sym2base.keys() & recorded.keys():
        sym2base[sym].add(recorded[sym])
    inconsistent = sorted(s for s, b in sym2base.items() if len(b) > 1)
    if not whitelist_path.exists():
        # NOT self-seeding. Auto-writing this file is how 18 entries got in
        # without a human ever reading them, 8 of them hiding placements this
        # very check had proved wrong (dropped in 25801f359). A missing
        # whitelist is a missing review, and a missing review is a failure.
        raise SystemExit(
            f"DIR32 consistency: {whitelist_path.relative_to(ROOT)} is missing. This check does NOT "
            f"seed itself — an auto-written whitelist is an unreviewed free pass. The {len(inconsistent)} "
            "currently inconsistent symbol(s) are listed below; READ them, confirm each is a legitimate "
            "doubly-linked TU or investigated vtable artifact, and commit the file by hand:\n"
            + "".join("    " + s + "\n" for s in inconsistent))
    whitelist = read_dir32_whitelist()
    new = [s for s in inconsistent if s not in whitelist]
    if new:
        # This check refuses to self-seed because each entry needs a human to
        # read it -- and then it printed 12 of 97, so the review it demands was
        # impossible to do without editing this function. The full list goes to
        # a file; stdout keeps the sample so the gate log stays readable.
        report = ROOT / "build" / "dir32_inconsistent.txt"
        report.parent.mkdir(parents=True, exist_ok=True)
        report.write_text("".join(
            f"{s}\t{','.join(hex(b) for b in sorted(sym2base[s]))}\n" for s in new))
        print(f"DIR32 consistency: FAIL {len(new)} NEW inconsistent symbol(s) (candidate hidden bug — same symbol, multiple addresses)")
        for s in new[:12]:
            print(f"    {s}: bases {[hex(b) for b in sorted(sym2base[s])]}"
                  + (f" (0x{recorded[s]:08X} is the one {DIR32_ADDRESSES.name} records)" if s in recorded else ""))
        print(f"    ... all {len(new)} with their bases: {report.relative_to(ROOT)}")
        raise SystemExit(1)
    # A name nothing records yet, read at one address, is what the delta path
    # refuses unless the ledger already owns that address (see
    # unrecorded_dir32_problem). The full gate judges the same rule so a header
    # commit, which skips the delta path, cannot land one either.
    identities, symbol_map, unowned = dir32_identities(recorded), load_symbol_map(), []
    known = unowned_dir32_baseline()
    unowned_report = ROOT / "build" / "dir32_unowned.txt"
    unowned_report.unlink(missing_ok=True)  # a stale report must not feed --record-unowned
    for sym in sorted(sym2base.keys() - recorded.keys() - whitelist):
        bases = sym2base[sym]
        if (len(bases) != 1 or sym.startswith(("__imp_", "__real@"))
                or not in_retail_image(base := next(iter(bases)))):
            continue
        problem = unrecorded_dir32_problem(sym, base, identities, symbol_map)
        if problem and ("0x%08X" % base, sym) not in known:
            unowned.append(f"0x{base:08X}\t{sym}: {problem}")
    if unowned:
        report = ROOT / "build" / "dir32_unowned.txt"
        report.parent.mkdir(parents=True, exist_ok=True)
        report.write_text("".join(line + "\n" for line in unowned))
        print(f"DIR32 consistency: FAIL {len(unowned)} unrecorded name(s) no ledger identity backs")
        for line in unowned[:12]:
            print("    " + line)
        print(f"    ... all {len(unowned)}: {report.relative_to(ROOT)}")
        raise SystemExit(1)
    print(f"DIR32 consistency: OK ({len(sym2base)} symbols; {len(inconsistent)} whitelisted, 0 new)")
    if propose:
        propose_dir32_addresses(sym2base, whitelist)


UNMATCHED_MARKER_RE = re.compile(
    r"^\s*//\s*(\S+)\s+(?:present-unmatched|absent-from-retail)\b", re.MULTILINE
)



def verify_source_claims(only=None):
    """Progress is matched rows, nothing else: every .cpp under game/ must own at
    least one byte-verified matched row (a function row, or a data_rows.csv row
    for a data-only TU), and no marker may contradict the ledger
    (a symbol both matched and marked unmatched is a stale annotation lying about
    state). There is deliberately NO exception list: a source file nothing has
    ever byte-verified is a reconstruction, not a port, and must not live here.
    Removing that hatch is why game_engine_init.cpp and five others were deleted.

    With `only`, checks just the sources those selectors name. The delta path runs
    it that way so a zero-row source or a stale marker fails for whoever adds it.
    Left to the full gate alone, it lands on delta verification and then blocks
    every header or shim commit tree-wide until someone else cleans it up."""
    matched_by_source = {}
    matched_sources = {}
    for row in load_function_rows():
        matched_by_source[row["source"]] = matched_by_source.get(row["source"], 0) + 1
        matched_sources.setdefault(row["name"], set()).add(row["source"])
    # A data-only TU owns its globals in data_rows.csv; those rows are byte-verified
    # by data_rows.verify (below in main, and in the full gate), not taken on trust.
    import data_rows
    for row in data_rows.load():
        matched_by_source[row["source"]] = matched_by_source.get(row["source"], 0) + 1
        matched_sources.setdefault(row["name"], set()).add(row["source"])

    problems = []
    scoped = only is not None
    source_only = [sel.removeprefix("source:") for sel in (only or ())
                   if not sel.startswith("row:")]
    direct = [ROOT / sel for sel in source_only]
    if scoped and not source_only:
        # Exact row selectors verify their own ledger tuple. They do not request
        # a whole-TU source-claim scan, which could drag unrelated siblings back
        # into the verification set.
        sources = []
    elif scoped and all(p.suffix.lower() == ".cpp" and p.is_file() for p in direct):
        # the delta path names whole source files; walking all of game/ and
        # relative_to() on 12k paths cost 3.7 s per add_match under the lock
        sources = sorted(set(direct))
    else:
        # Relativize each path once. Filtering inside the any() re-ran
        # relative_to() per (file, selector) pair: a push naming a few hundred
        # sources over ~20k files spent ~25 minutes in pathlib alone.
        rels = [(p, p.relative_to(ROOT).as_posix()) for p in sorted((ROOT / "game").rglob("*.cpp"))]
        if scoped:
            rels = [(p, rel) for p, rel in rels if any(sel in rel for sel in source_only)]
        sources = [p for p, _ in rels]
    rel_of = {p: p.relative_to(ROOT).as_posix() for p in sources}
    if any(rel_of[path] not in matched_by_source for path in sources):
        from target_hooks import validated_worldbuilder_sources
        target_sources = validated_worldbuilder_sources(ROOT)
        sources = [path for path in sources if rel_of[path] in matched_by_source
                   or rel_of[path] not in target_sources]
    for path in sources:
        rel = rel_of[path]
        text = path.read_text(encoding="utf-8", errors="replace")
        for label in UNMATCHED_MARKER_RE.findall(text):
            # a marker on a symbol matched from ANOTHER file is correct bookkeeping
            # (e.g. the ZH copy of a function landed via an asm-whale scaffold);
            # matched from THIS file, the marker is a stale lie about its state
            if rel in matched_sources.get(label, ()):
                # Say what this actually knows. `matched_sources` is the LEDGER's
                # status column, not a byte comparison -- and merge_cluster
                # --apply sets that status without building. Wording this as
                # "byte-verified" once had an agent believe a repointed row was
                # proven and nearly write an overturned verdict into a source
                # comment; the build is what verifies, and it disagreed.
                problems.append(
                    f"{rel}: the LEDGER records {label} as matched from this file "
                    f"(status only -- not a byte comparison) while the file still "
                    f"carries an unmatched marker. Either the marker is a stale "
                    f"annotation, or the row was repointed here and has not been "
                    f"byte-verified yet; ./build.sh on this file settles which."
                )
        if matched_by_source.get(rel, 0) == 0:
            problems.append(
                f"{rel}: ZERO matched rows — source presence is not progress. There is "
                f"no exception list; byte-match at least one function or delete the file."
            )

    if problems:
        print(f"Source claims: FAIL ({len(problems)} problem(s))")
        for problem in problems[:20]:
            print(f"    {problem}")
        raise SystemExit(1)
    scope = "scoped" if only else "all"
    print(f"Source claims: OK ({len(sources)} sources, {scope} byte-verified)")


def main(only=None):
    # Sources include some sweep headers under two case spellings; only the
    # canonical one is committed (case-only-colliding paths break Windows/macOS
    # checkout). Regenerate the alternate spelling here before any compile.
    ensure_case_shims()
    if only:
        # Fast path: compile and byte-compare only the matching sources/functions
        # (a few seconds), skipping the baseline hash and no-op patch. Use this to
        # iterate; run with no arguments for the full check before committing.
        #
        # Claims first: verify_functions exits with "no functions match" when the
        # selector names a source that owns no rows, which is exactly the case the
        # zero-row check exists to catch, so it has to run before that exit.
        verify_source_claims(only)
        # data rows of the named sources: byte-verified whether or not the
        # source also owns functions (a data-only TU owns nothing else)
        import data_rows
        data_sources = {row["source"] for row in data_rows.load()
                        if any(sel.removeprefix("source:") in row["source"] for sel in only
                               if not sel.startswith("row:"))}
        if data_sources:
            data_rows.verify(sources=sorted(data_sources))
        function_selectors = [sel for sel in only if not sel.startswith("source:")]
        if not function_selectors:
            return
        function_rows = select_function_rows(function_selectors, load_function_rows())
        if not function_rows and data_sources:
            return  # the selectors named data-only sources, verified above
        if not function_rows:
            raise SystemExit("no functions match: " + ", ".join(function_selectors))
        verify_functions(function_selectors, selected_rows=function_rows)
        # String-ref verify scoped to the same rows: function bytes alone cannot
        # tell identical-twin stubs apart (their string pointer is a masked
        # DIR32) — three wrong-twin claims survived per-file verification and
        # reached master before the full gate caught them.
        verify_string_refs(function_rows)
        verify_constant_refs(function_rows)
        verify_dir32_addresses(function_rows)
        import body_guard
        body_guard.verify(function_rows)
        return
    print("Full verification")
    # Identity, not bytes: verify_functions proves each row's bytes, and a
    # symbols.csv pin that names the WRONG body still reproduces them (that is
    # how the ControlBar and GameWindow misidentifications passed a green gate).
    # 3.4s on a >10min gate, reading only the retail image and the ledgers, so
    # it needs no cached artifact and no compile output -- imported here rather
    # than at module scope because pin_consistency imports this module.
    import pin_consistency
    import null_reloc

    # EVERY check reports, then the gate exits ONCE. Exiting at the first
    # failure makes each late check hostage to every earlier one: a live DIR32
    # red sat four statements ahead of the pin guard, so the guard built to
    # catch what a green gate cannot had itself never run on master -- and a
    # report of "only the pre-existing DIR32 red" reads identically whether the
    # later checks passed or never executed. Ordering is not a safety property;
    # running is.
    failed = []

    def run(label, check):
        """Run one check, recording rather than propagating its SystemExit.

        Only SystemExit is caught, and only a failing code: a check that dies
        any other way is a bug in the gate itself and must still crash loudly.
        """
        try:
            return check()
        except SystemExit as exc:
            if not exc.code:
                raise
            # A check that raises SystemExit("<explanation>") carries its whole
            # diagnosis in exc.code. Dropping it reduced a named, actionable
            # error -- an ambiguous funclet heal naming its TU and both
            # candidate bodies -- to "verify_functions did not produce a patch
            # set", which reads as a crash. That cost three full-gate runs and
            # two wrong diagnoses before anyone called the check directly to
            # recover the text. An int is a bare exit status and says nothing.
            if not isinstance(exc.code, int):
                print(f"{label}: {exc.code}")
            failed.append(label)
            return None

    run("baseline", verify_baseline)
    patches = run("functions", verify_functions)
    rows = load_function_rows()
    run("string-refs", lambda: verify_string_refs(rows))
    run("constant-refs", lambda: verify_constant_refs(rows))
    run("dir32 consistency", lambda: verify_dir32_consistency(rows))
    import body_guard
    run("body guard", lambda: body_guard.verify(rows, full=True))
    run("pin consistency", pin_consistency.verify)
    run("source claims", verify_source_claims)
    import data_rows
    run("data rows", data_rows.verify)
    run("null relocs", null_reloc.verify)
    if patches is None:
        # The no-op patch needs the compiled patch set, so a failed
        # verify_functions leaves it unrunnable. Say that out loud and stay red
        # rather than skipping it into a green summary.
        print("No-op patch: FAIL not run — verify_functions did not produce a patch set")
        failed.append("no-op patch (unrunnable)")
    else:
        run("no-op patch", lambda: verify_noop_patch(patches))

    if failed:
        print(f"\nFULL GATE: FAIL — {len(failed)} red: " + ", ".join(failed))
        raise SystemExit(1)
    print("\nFULL GATE: OK — every check green")


def pid_alive(pid):
    """True if the pid exists, None when the question cannot be answered."""
    if sys.platform.startswith("win"):
        return _pid_alive_windows(pid)
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return False
    except PermissionError:
        return True          # somebody else's process, but it exists
    except OSError:
        return None
    return True


def _pid_alive_windows(pid):
    """os.kill(pid, 0) is no existence test on Windows: signal 0 is
    CTRL_C_EVENT there, and a dead pid raises a plain OSError, so every marker
    a killed build left behind read as "cannot tell" and was never cleared.
    Ask the kernel instead."""
    import ctypes
    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    handle = kernel32.OpenProcess(0x1000, False, int(pid))   # PROCESS_QUERY_LIMITED_INFORMATION
    if not handle:
        error = ctypes.get_last_error()
        if error == 87:          # ERROR_INVALID_PARAMETER: no such process
            return False
        if error == 5:           # ERROR_ACCESS_DENIED: it exists, it is not ours
            return True
        return None
    try:
        code = ctypes.c_ulong()
        if not kernel32.GetExitCodeProcess(handle, ctypes.byref(code)):
            return None
        return code.value == 259   # STILL_ACTIVE
    finally:
        kernel32.CloseHandle(handle)


def run_marked(argv):
    """main(), bracketed by the in-flight marker tools/object_cache.py reads."""
    marker = INFLIGHT_DIR / str(os.getpid())
    try:
        INFLIGHT_DIR.mkdir(parents=True, exist_ok=True)
        marker.write_text(f"{os.getpid()} {' '.join(argv)}\n")
    except OSError as exc:
        # Never fail a build over bookkeeping. A tree object_cache cannot
        # evaluate is reported UNKNOWN, which is the safe direction.
        print(f"build: could not write in-flight marker ({exc})", file=sys.stderr)
        marker = None
    try:
        main(argv)
        if not argv:
            # A full run that reached here recompiled whatever was not current
            # and verified every row, so the tree is consistent again and the
            # markers left by earlier DEATHS no longer describe it. Only those:
            # a marker whose process is alive belongs to a build running beside
            # this one, and clearing it would hide a genuine unknown.
            for stale in INFLIGHT_DIR.glob("*"):
                if stale == marker or not stale.name.isdigit():
                    continue
                if pid_alive(int(stale.name)) is False:
                    stale.unlink(missing_ok=True)
    finally:
        if marker is not None:
            marker.unlink(missing_ok=True)


if __name__ == "__main__":
    run_marked(sys.argv[1:])
