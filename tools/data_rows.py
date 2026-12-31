#!/usr/bin/env python3
"""The data ledger: targets/game/reverse/data_rows.csv, globals a game/ source owns.

functions.csv owns code. A translation unit that defines only data (ZH's
Common/Language.cpp is one line: `LanguageID OurLanguage = LANGUAGE_ID_US;`)
had no way to own anything, so its honest owner could not exist in game/.
A data row claims one retail address range for one compiled symbol:

  name          the COFF symbol the source's object defines (mangled)
  address       hex, with address_kind `va` or `rva` -- never implied
  size          bytes, PROVEN from the object (below) or refused
  section       the retail section holding the range (.data, .rdata, ...)
  source        the game/ .c/.cpp that defines it
  status        matched
  evidence      why this source is the owner (a verdict, a reference)
  model         who landed it

Integrity (check_csv, no compiler): the header, an explicit address kind, a
size, the section containing the whole range, one owner per address, no two
ranges overlapping, one row per name, a tracked source.

Verification (build.py, per source and in the full gate), per row:
  size      sizeof(the symbol) as the compiler evaluates it in a probe TU
            that #includes the source under its own build command (so
            namespaces, typedefs, packing and array bounds resolve exactly as
            in the build), agreeing with the mangled scalar type when there is
            one, and no larger than the symbol's allocation extent (to the next
            symbol or the section end, padding included), which alone proves
            nothing; a compiler vftable's complete dedicated read-only COMDAT
            with one DIR32 word per slot; a COMMON symbol's own size; otherwise
            refused.
  bytes     initialised: equal to retail over the extent outside relocation
            fields, and every relocation's target (symbol + in-place addend)
            equal to retail's pointer there, the target's address coming from
            the ledgers (functions.csv object symbols, data_rows, dir32 names,
            symbols.csv pins read as RVA or VA; an ILT stub counts for its body).
            A relocation to a TU-local symbol cannot be placed and fails.
            A `??_C@` string literal has no ledger address to hold -- MSVC
            names it by its content and retail holds only the bytes -- so it is
            checked the way the function verifier checks the same names: by
            content, the object's own bytes for the literal against retail's
            bytes at the address retail's pointer holds. That is the only
            exemption; every other name still needs a ledger address.
            uninitialised (.bss / COMMON): retail holds zeros over the extent.
            Each symbol is checked alone at its own address: MSVC 7.1 lays a
            TU's zero-filled globals out by name, so no TU-internal order is
            assumed.

  python3 tools/data_rows.py --check            # integrity only
  python3 tools/data_rows.py --verify [SOURCE]  # compile + verify (all rows, or one source's)
"""
import argparse
import csv
import io
import locale
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA_ROWS = ROOT / "targets" / "game" / "reverse" / "data_rows.csv"
HEADER = "name,address,address_kind,size,section,source,status,evidence,model"
FIELDS = HEADER.split(",")
IMAGE_BASE = 0x400000
DIR32, DIR32NB = 0x0006, 0x0007
EXTERNAL, STATIC, WEAK_EXTERNAL = 2, 3, 105
UNINIT = 0x80
LITERAL_PREFIX = "??_C@"  # MSVC string-literal COMDAT: named by its content, not by an address
SOURCE_SUFFIXES = (".c", ".cpp")


def parse(raw):
    """[(line, dict)] of the ledger's records; raises ValueError on a bad header."""
    text = raw.decode("utf-8", errors="replace")
    records = list(csv.reader(io.StringIO(text)))
    if not records or ",".join(records[0]) != HEADER:
        raise ValueError(f"data_rows.csv: bad header (expected '{HEADER}')")
    out = []
    for line, record in enumerate(records[1:], start=2):
        if not record or record == [""]:
            continue
        out.append((line, dict(zip(FIELDS, record)) if len(record) == len(FIELDS) else {"_fields": len(record)}))
    return out


def va_of(row):
    """The row's VA: its address read the way address_kind says."""
    address = int(row["address"], 16)
    return address if row["address_kind"] == "va" else IMAGE_BASE + address


def retail_sections(exe=None):
    """[(name, va, end)] from retail's PE header (no image load)."""
    if exe is None:
        sys.path.insert(0, str(ROOT / "tools"))
        import build
        exe = build.EXE
    with open(exe, "rb") as handle:
        head = handle.read(4096)
    pe = struct.unpack_from("<I", head, 0x3C)[0]
    count, optional = struct.unpack_from("<H", head, pe + 6)[0], struct.unpack_from("<H", head, pe + 20)[0]
    base = struct.unpack_from("<I", head, pe + 52)[0]
    out = []
    for k in range(count):
        o = pe + 24 + optional + 40 * k
        name = head[o:o + 8].rstrip(b"\0").decode("latin-1").strip()
        vsize, rva, rsize = struct.unpack_from("<III", head, o + 8)
        out.append((name, base + rva, base + rva + max(vsize, rsize)))
    return out


def check(raw, problems, sources_ok=None, sections=None):
    """Integrity problems appended to `problems`; returns the row count."""
    try:
        records = parse(raw)
    except ValueError as exc:
        problems.append(str(exc))
        return 0
    if raw and not raw.endswith(b"\n"):
        problems.append("data_rows.csv: the last row has no line ending")
    sections = retail_sections() if sections is None else sections
    spans, names, starts = [], {}, {}
    for line, row in records:
        where = f"data_rows.csv line {line}"
        if "_fields" in row:
            problems.append(f"{where}: {row['_fields']} fields, expected {len(FIELDS)}")
            continue
        name = row["name"]
        if not name:
            problems.append(f"{where}: empty name")
            continue
        where += f" ({name})"
        if row["address_kind"] not in ("va", "rva"):
            problems.append(f"{where}: address_kind must be `va` or `rva`, not '{row['address_kind']}'")
            continue
        if not re.fullmatch(r"0x[0-9A-Fa-f]{1,8}", row["address"]):
            problems.append(f"{where}: bad address '{row['address']}' (0x + at most 8 hex digits)")
            continue
        if not row["size"].isdigit() or int(row["size"]) <= 0:
            problems.append(f"{where}: size must be a positive integer, not '{row['size']}'")
            continue
        if row["status"] != "matched":
            problems.append(f"{where}: status must be `matched`, not '{row['status']}'")
        if not row["source"].startswith("game/") or not row["source"].endswith(SOURCE_SUFFIXES):
            problems.append(f"{where}: source must be a game/ .c/.cpp file, not '{row['source']}'")
        elif sources_ok is not None and row["source"] not in sources_ok:
            problems.append(f"{where}: source {row['source']} is not tracked")
        if not row["evidence"].strip():
            problems.append(f"{where}: empty evidence")
        if not row["model"].strip():
            problems.append(f"{where}: empty model (who landed it)")
        va, size = va_of(row), int(row["size"])
        home = [s for s in sections if s[1] <= va and va + size <= s[2]]
        if not home:
            problems.append(f"{where}: 0x{va:08X}+{size} lies in no single retail section")
        elif home[0][0] != row["section"]:
            problems.append(f"{where}: 0x{va:08X} is in {home[0][0]}, the row says '{row['section']}'")
        if name in names:
            problems.append(f"{where}: {name} already owned at line {names[name]}; one row per name")
        names.setdefault(name, line)
        if va in starts:
            problems.append(f"{where}: 0x{va:08X} already owned by line {starts[va]}; one owner per address")
        starts.setdefault(va, line)
        spans.append((va, va + size, line, name))
    spans.sort()
    for (a0, a1, l0, n0), (b0, b1, l1, n1) in zip(spans, spans[1:]):
        if b0 < a1 and a0 != b0:
            problems.append(f"data_rows.csv lines {l0} and {l1}: {n0} 0x{a0:08X}+{a1 - a0} overlaps "
                            f"{n1} 0x{b0:08X}+{b1 - b0}")
    return len(records)


def load(path=DATA_ROWS):
    if not Path(path).exists():
        return []
    return [row for _, row in parse(Path(path).read_bytes()) if "_fields" not in row]


# --------------------------------------------------------------------------- verification

def _tools():
    sys.path.insert(0, str(ROOT / "tools"))
    import build
    import reloc_ledger
    return build, reloc_ledger


def cpp_name(symbol):
    """The expression naming a data symbol in its own TU: `x` for a C `_x`,
    `::A::B::x` for global, public, or protected data. Protected static data
    is probed from a derived access scope; private members remain refused."""
    return _cpp_data_access(symbol)[0]


def _data_scopes(text, pos):
    """Decode identifier scopes and templates with literal integral/type arguments.
    Backreferences and local or anonymous scopes remain unsupported."""
    primitive = {"D": "char", "E": "unsigned char", "F": "short", "G": "unsigned short",
                 "H": "int", "I": "unsigned int", "J": "long", "K": "unsigned long",
                 "M": "float", "N": "double", "_N": "bool", "_W": "wchar_t"}
    scopes = []
    while text[pos] != "@":
        if text.startswith("?$", pos):
            match = re.match(r"\?\$(\w+)@", text[pos:])
            if not match:
                raise ValueError("unsupported template name")
            pos += len(match.group(0))
            args = []
            while text[pos] != "@":
                if text.startswith("$0", pos):
                    pos += 2
                    negative = text[pos] == "?"
                    pos += int(negative)
                    if text[pos].isdigit():
                        value = int(text[pos]) + 1
                        pos += 1
                    else:
                        end = text.index("@", pos)
                        digits = text[pos:end]
                        if not digits or not re.fullmatch(r"[A-P]+", digits):
                            raise ValueError("unsupported integral argument")
                        value = int("".join(f"{ord(c) - ord('A'):x}" for c in digits), 16)
                        pos = end + 1
                    args.append(str(-value if negative else value))
                elif text[pos] in "UV":
                    nested, pos = _data_scopes(text, pos + 1)
                    args.append("::" + "::".join(reversed(nested)))
                else:
                    code = text[pos:pos + 2] if text[pos] == "_" else text[pos]
                    if code not in primitive:
                        raise ValueError("unsupported type argument")
                    args.append(primitive[code])
                    pos += len(code)
            scopes.append(match.group(1) + "<" + ", ".join(args) + " >")
            pos += 1
        else:
            match = re.match(r"[A-Za-z_]\w*@", text[pos:])
            if not match:
                raise ValueError("unsupported scope")
            scopes.append(match.group(0)[:-1])
            pos += len(match.group(0))
    return scopes, pos + 1


def _cpp_data_access(symbol):
    """(expression, declaring class, protected) for supported data names.

    MSVC access digits 1/2/3 are protected/public/global. Private 0 is not
    admitted by this grammar, so no derived probe can widen private access."""
    if not symbol.startswith("?"):
        expression = symbol[1:] if symbol.startswith("_") else None
        return expression, None, False
    m = re.match(r"^\?(\w+)@", symbol)
    if not m:
        return None, None, False
    try:
        scopes, pos = _data_scopes(symbol, len(m.group(0)))
    except (ValueError, IndexError):
        return None, None, False
    if symbol[pos:pos + 1] not in ("1", "2", "3"):
        return None, None, False
    protected = symbol[pos] == "1"
    if protected and not scopes:
        return None, None, False
    expression = "::" + "::".join(list(reversed(scopes)) + [m.group(1)])
    owner = "::" + "::".join(reversed(scopes)) if scopes else None
    return expression, owner, protected


def _protected_probe_name(source, symbol, tag):
    import zlib
    key = f"{Path(source)}:{symbol}:{tag}".encode()
    return f"data_row_protected_access_{zlib.crc32(key):08x}"


PROBE_TIMEOUT = float(os.environ.get("BFME_PROBE_TIMEOUT", "180"))
PROBE_ATTEMPTS = max(1, int(os.environ.get("BFME_PROBE_ATTEMPTS", "2")))


def _bounded_probe(build, command, env):
    """watch_compiler with a bound: a probe that hangs must not stop the census.

    subprocess.run with pipes waits for every inherited handle to close; a
    Wine service that outlives cl.exe can keep those handles open forever.
    watch_compiler writes to regular files instead and kills the process tree
    at the timeout. A timeout resets the Wine server and retries once.
    """
    import subprocess
    note = f"\ndata-row probe timed out after {PROBE_TIMEOUT:g}s; killed the process tree\n".encode()
    for attempt in range(PROBE_ATTEMPTS):
        result = build.watch_compiler(command, env, merge_output=True,
                                      timeout=PROBE_TIMEOUT, timeout_note=note)
        text = (result.stdout + result.stderr).decode(locale.getpreferredencoding(False), errors="replace")
        text = text.replace("\r\n", "\n").replace("\r", "\n")
        proc = subprocess.CompletedProcess(command, result.returncode, text, "")
        if result.returncode != 124:
            return proc
        build.wine_reset("after a data-row probe timed out", label="data_rows")
        if attempt + 1 == PROBE_ATTEMPTS:
            return proc
    return proc


def _run_probe(build, command, env):
    """Compile a probe exactly as build.try_compile_source compiles its source:
    a missing include retries once with the sweep include dirs (header
    resolution only). Without that retry a TU the byte gate compiles, such as
    Win32GameEngine_update.cpp's <windows.h>, failed every probe with C1083
    (re_attempts 59857)."""
    proc = _bounded_probe(build, command, env)
    dirs = [d for d in build._SWEEP_INCLUDE_DIRS if d.exists()]
    if proc.returncode and dirs and "Cannot open include file" in proc.stdout + proc.stderr:
        env = dict(env)
        env["INCLUDE"] = env["INCLUDE"] + ";" + ";".join(build.wine_path(d) for d in dirs)
        command = list(command) + [f"-I{build.wine_path(d)}" for d in dirs]
        proc = _bounded_probe(build, command, env)
    return proc


def compiled_size(source, symbol):
    """(bytes, how) = sizeof(the symbol) as MSVC 7.1 evaluates it in a probe TU
    that #includes `source` and is compiled with `source`'s own build command;
    (None, why) when it cannot be named or the probe does not compile."""
    import subprocess
    build, rl = _tools()
    expression, owner, protected = _cpp_data_access(symbol)
    if expression is None:
        return None, f"{symbol} cannot be named from its TU"
    import zlib
    source = Path(source) if Path(source).is_absolute() else ROOT / source
    try:
        source.resolve().relative_to(ROOT.resolve())
    except ValueError:
        return None, f"{source} is outside the repository: no build command"
    probe_dir = ROOT / "build" / "data_rows" / "probe"
    probe_dir.mkdir(parents=True, exist_ok=True)
    stem = f"{source.stem}_{zlib.crc32((str(source) + symbol).encode()):08x}"
    probe = probe_dir / (stem + source.suffix)
    obj = probe.with_suffix(".obj")
    linkage = 'extern "C" ' if source.suffix.lower() != ".c" else ""
    helper = _protected_probe_name(source, symbol, "size") if protected else None
    # a macro named like the symbol, a scope of it or the probe's own variable
    # would make sizeof measure something else: refuse (#error) instead
    tokens = set(re.findall(r"[A-Za-z_]\w*", expression)) | {"data_row_sizeof"}
    if helper:
        tokens.add(helper)
    guards = "".join(f"#ifdef {token}\n#error data_row_probe: {token} is a macro here\n#endif\n"
                     for token in sorted(tokens))
    access_scope = (f"class {helper} : public {owner} {{ public: "
                    f"enum {{ size_value = sizeof({expression}) }}; }};\n" if helper else "")
    size_expression = f"{helper}::size_value" if helper else f"sizeof({expression})"
    probe.write_text(f'#include "{source.resolve().as_posix()}"\n' + guards + access_scope
                     + f"{linkage}const unsigned int data_row_sizeof = {size_expression};\n", encoding="utf-8")
    command, env = build.compiler_command(source, obj)
    command[-1] = probe.relative_to(ROOT).as_posix()
    if obj.exists():
        obj.unlink()
    proc = _run_probe(build, command, env)
    if proc.returncode or not obj.exists():
        return None, f"the sizeof probe does not compile: {(proc.stdout + proc.stderr).strip()[-300:]}"
    sections, symbols = rl.parse_coff(obj.read_bytes())
    found = [x for x in symbols.values() if x["name"] == "_data_row_sizeof" and x["section"] > 0]
    body = sections[found[0]["section"] - 1]["body"] if found else None
    if not found or body is None:
        return None, "the sizeof probe emitted no value"
    how = f"sizeof({expression}) under the build's flags"
    if helper:
        how += f" via derived access scope {helper}"
    return struct.unpack_from("<I", body, found[0]["value"])[0], how


ARRAY_PROBE = """template<class T, int N> char (&drp_n(T (&)[N]))[2];
char (&drp_n(...))[1];
"""
ARITHMETIC_PROBE = "".join(f"char (&drp_k(const volatile {t} *))[2];\n" for t in (
    "char", "signed char", "unsigned char", "short", "unsigned short", "int", "unsigned int", "long",
    "unsigned long", "__int64", "unsigned __int64", "float", "double", "long double", "bool")) \
    + "char (&drp_k(...))[1];\n"


def _type_probe(source, symbol, tag, preamble, value):
    """Compile a probe TU (#include `source`, its own build command) holding
    `preamble` and `extern "C" const unsigned data_row_kind = <value>`; the value, or (None, why)."""
    import subprocess
    import zlib
    build, rl = _tools()
    expression, owner, protected = _cpp_data_access(symbol)
    if expression is None:
        return None, f"{symbol} cannot be named from its TU"
    probe_dir = ROOT / "build" / "data_rows" / "probe"
    probe_dir.mkdir(parents=True, exist_ok=True)
    probe = probe_dir / f"{source.stem}_{zlib.crc32((str(source) + symbol).encode()):08x}_{tag}{source.suffix}"
    obj = probe.with_suffix(".obj")
    helper = _protected_probe_name(source, symbol, tag) if protected else None
    tokens = set(re.findall(r"[A-Za-z_]\w*", expression)) | {"data_row_kind", "drp_n", "drp_k"}
    if helper:
        tokens.add(helper)
    guards = "".join(f"#ifdef {token}\n#error data_row_probe: {token} is a macro here\n#endif\n"
                     for token in sorted(tokens))
    access_scope = (f"class {helper} : public {owner} {{ public: enum {{ kind_value = {value} }}; }};\n"
                    if helper else "")
    kind_expression = f"{helper}::kind_value" if helper else value
    probe.write_text(f'#include "{source.resolve().as_posix()}"\n' + guards + preamble + access_scope
                     + f'extern "C" const unsigned int data_row_kind = {kind_expression};\n', encoding="utf-8")
    command, env = build.compiler_command(source, obj)
    command[-1] = probe.relative_to(ROOT).as_posix()
    if obj.exists():
        obj.unlink()
    proc = _run_probe(build, command, env)
    if proc.returncode or not obj.exists():
        return None, f"the type probe does not compile: {(proc.stdout + proc.stderr).strip()[-300:]}"
    sections, symbols = rl.parse_coff(obj.read_bytes())
    found = [x for x in symbols.values() if x["name"] == "_data_row_kind" and x["section"] > 0]
    body = sections[found[0]["section"] - 1]["body"] if found else None
    if not found or body is None:
        return None, "the type probe emitted no value"
    how = f"via derived access scope {helper}" if helper else ""
    return struct.unpack_from("<I", body, found[0]["value"])[0], how


def compiled_arithmetic(source, symbol):
    """(True/False/None, how): whether the compiler, in probe TUs that #include
    `source` under its own build command, types the symbol as a built-in
    arithmetic scalar (integer, character, bool, floating) or a one-dimensional
    array of one. A pointer (`int *p`), an enum, a class, a multi-dimensional
    array and anything a probe cannot name or compile are not proven numbers."""
    expression, _, _ = _cpp_data_access(symbol)
    if expression is None:
        return None, f"{symbol} cannot be named from its TU"
    source = Path(source) if Path(source).is_absolute() else ROOT / source
    if source.suffix.lower() == ".c":
        return None, "a C source: the type probe needs C++ overloading"
    try:
        source.resolve().relative_to(ROOT.resolve())
    except ValueError:
        return None, f"{source} is outside the repository: no build command"
    is_array, why = _type_probe(source, symbol, "array", ARRAY_PROBE, f"sizeof(drp_n({expression})) - 1")
    if is_array is None:
        return None, why
    form = expression if is_array else f"&{expression}"  # an array decays to its element pointer
    kind, why = _type_probe(source, symbol, "kind", ARITHMETIC_PROBE, f"sizeof(drp_k({form})) - 1")
    if kind is None:
        return None, why
    arithmetic = kind == 1
    shape = "array element" if is_array else "scalar"
    return arithmetic, (f"the compiler types {expression} as {'an arithmetic' if arithmetic else 'a non-arithmetic'}"
                        f" {shape}")


def _vftable_size(sec, symbols, sym):
    """A compiler vftable owns its read-only COMDAT: one DIR32 word per slot.

    Unlike an ordinary datum, this symbol cannot be named in a sizeof probe.
    Accept only a complete, dedicated section starting at the vftable itself;
    an RTTI prefix, another named definition, padding or missing raw data does
    not prove its extent. Pointer addends need not be zero: verify_row still
    checks every initializer byte and relocation target against retail.
    """
    flags, size, body = sec["flags"], sec["size"], sec["body"]
    required = 0x40000000 | 0x1000 | 0x40  # READ | COMDAT | INITIALIZED_DATA
    forbidden = 0x80000000 | 0x20000000 | 0x20 | UNINIT  # WRITE | EXECUTE | CODE | BSS
    if (not re.fullmatch(r"\?\?_7.+@6B.*@", sym["name"])
            or sym["storage"] != EXTERNAL or sym["type"] != 0 or sym["value"] != 0
            or flags & required != required or flags & forbidden
            or body is None or size <= 0 or size % 4 or len(body) != size):
        return None
    for other in symbols.values():
        if other is sym or other["section"] != sym["section"]:
            continue
        # The actual COFF section symbol is metadata, not a second datum.
        if (other["name"] == sec["name"] and other["storage"] == STATIC
                and other["type"] == 0 and other["value"] == 0):
            continue
        return None
    relocs = sec["relocs"]
    if (sorted(where for where, _, _ in relocs) != list(range(0, size, 4))
            or any(kind != DIR32 or index not in symbols for _, index, kind in relocs)):
        return None
    return size, "the vftable's complete dedicated COFF COMDAT section size"


def symbol_size(sections, symbols, sym, source=None, sizer=compiled_size):
    """(proven sizes, what proves them) for a defined or COMMON data symbol.

    The allocation extent (to the next symbol or the section end) includes
    alignment padding, so it only BOUNDS the size. The size is what the compiler
    itself says: sizeof(symbol) in a probe TU compiled with the source's own
    command (`sizer`), which resolves namespaces, typedefs, packing and array
    bounds as the real build does; it must fit the extent and agree with the
    mangled scalar type when there is one. A compiler vftable instead needs a
    complete, dedicated read-only COMDAT with one relocated word per slot; a
    COMMON symbol carries its own size. Anything else is refused."""
    _, rl = _tools()
    if sym["section"] == 0:  # COMMON: the value is the size
        return {sym["value"]}, "COMMON symbol size"
    sec = sections[sym["section"] - 1]
    later = sorted({s["value"] for s in symbols.values() if s["section"] == sym["section"]
                    and s["storage"] in (EXTERNAL, STATIC) and s["name"] and not s["name"].startswith(".")
                    and s["value"] > sym["value"]})
    extent = (later[0] if later else sec["size"]) - sym["value"]
    if source is None:
        return set(), f"no source to evaluate sizeof in (allocation extent {extent} is not a size)"
    table = _vftable_size(sec, symbols, sym)
    size, how = table if table is not None else sizer(source, sym["name"])
    if size is None:
        return set(), how
    scalar = rl.mangled_scalar_size(sym["name"])
    if scalar is not None and scalar != size:
        return set(), f"{how} gives {size} but the mangled type declares {scalar}"
    if size > extent:
        return set(), f"{how} gives {size}, larger than the allocation extent {extent}"
    return {size}, f"{how} = {size} (allocation extent {extent})"


class Resolver:
    """Retail VAs a relocation target name may take, from the ledgers only."""

    def __init__(self, data_rows):
        build, rl = _tools()
        self.homes = {}
        self.destructors = {}
        self.pins = {}
        self.symbol_map = None
        for row in build.load_function_rows():
            if row["target_rva"].startswith("0x"):
                va = IMAGE_BASE + int(row["target_rva"], 16)
                for key in {row["name"], build.ledger_object_symbol(row)}:
                    self.homes.setdefault(key, set()).add(va)
                    if key.startswith(("??_G", "??_E")):
                        self.destructors.setdefault(key, []).append(row)
        for row in data_rows:
            self.homes.setdefault(row["name"], set()).add(va_of(row))
        for row in rl.read_csv_rows(build.DIR32_ADDRESSES):
            self.homes.setdefault(row["name"], set()).add(int(row["va"], 16))
        with (ROOT / "targets/game/reverse/symbols.csv").open(newline="", encoding="utf-8") as handle:
            for row in csv.reader(handle):
                if len(row) >= 2 and row[1].startswith("0x"):
                    value = int(row[1], 16)
                    if row[0].startswith("??_E"):
                        self.pins.setdefault(row[0], set()).add(value)
                    readings = [value] + ([value - IMAGE_BASE] if value >= IMAGE_BASE else [])
                    self.homes.setdefault(row[0], set()).update(IMAGE_BASE + r for r in readings)

    def __call__(self, name):
        return self.homes.get(name, set())


def _weak_vftable_slot(raw, sections, symbols, table, weak, source, obj, img, resolve, actual):
    """Prove an MSVC primary deleting-destructor slot in this object only.

    The scalar fallback and an independent secondary-base adjustor referencing
    this exact weak record must both reproduce retail and converge on the slot.
    This establishes no selection for a different object or for a full link.
    """
    import link_census
    build, _ = _tools()
    match = re.fullmatch(r"\?\?_7(\w+)@@6B\w+@@@", table["name"])
    if (not match or not isinstance(resolve, Resolver)
            or not _vftable_size(sections[table["section"] - 1], symbols, table)):
        return False
    owner = match[1]
    name = f"??_E{owner}@@UAEPAXI@Z"
    scalar = f"??_G{owner}@@UAEPAXI@Z"
    if (weak["name"] != name or weak["type"] != 0x20
            or sum(s["name"] == name for s in symbols.values()) != 1
            or name in resolve.destructors
            or (name in resolve.pins and resolve.pins[name] != {actual - IMAGE_BASE})
            or resolve(scalar) != {actual} or img.section(actual) != ".text"):
        return False
    try:
        records = {s["index"]: s for s in link_census._coff_symbols(raw)}
    except (ValueError, struct.error):
        return False
    # The census parser checks the auxiliary count, search mode, undefined
    # weak and external function tag. cl may tag a declaration of the default.
    if records[weak["index"]].get("weak_default") != scalar:
        return False
    adjustors = [s for s in symbols.values() if s["section"] > 0
                 and re.fullmatch(rf"\?\?_E{owner}@@W[0-9]AEPAXI@Z", s["name"])]
    if len(adjustors) != 1:
        return False
    adjustor = adjustors[0]["name"]
    for key in (scalar, adjustor):
        rows = resolve.destructors.get(key, [])
        defs = [s for s in symbols.values() if s["name"] == key]
        if (len(rows) != 1 or rows[0]["source"] != source or rows[0]["name"] != key
                or build.ledger_object_symbol(rows[0]) != key
                or any(s["storage"] != EXTERNAL or s["type"] != 0x20 or s["value"] != 0
                       or s["section"] < 0 for s in defs)):
            return False
        defined = [s for s in defs if s["section"] > 0]
        if len(defined) != 1 or defined[0]["section"] > len(sections):
            return False
        sec = sections[defined[0]["section"] - 1]
        row = rows[0]
        va = IMAGE_BASE + int(row["target_rva"], 16)
        size = int(row["target_size"])
        if (resolve(key) != {va} or size != sec["size"] or size <= 0
                or img.section(va) != ".text" or img.section(va + size - 1) != ".text"):
            return False
        if key == adjustor:
            delta = int(key.split("@@W")[1][0]) + 1
            prefix = bytes((0x83, 0xE9, delta, 0xE9))
            if (sec["body"] != prefix + bytes(4) or sec["relocs"] != [(4, weak["index"], 0x14)]
                    or img.read(va, 8) != prefix + struct.pack("<i", actual - (va + 8))):
                return False
        if resolve.symbol_map is None:
            resolve.symbol_map = build.load_symbol_map()
        # A fallback is local to this object. A real binding must still
        # pass the existing pin checks and cannot borrow the scalar's home.
        if name not in resolve.pins and (resolve(name) or name in resolve.symbol_map):
            return False
        patch = build.compile_function(row, resolve.symbol_map, obj)
        if (patch["masked"] or patch["unresolved"]
                or not build.verified_patch_eligible(patch, img.read(va, size))):
            return False
    return True


def string_literal(sections, target, img, actual):
    """(verdict, text) for a relocation to a `??_C@` string literal.

    `verdict` is None when the target is not a literal at all (an ordinary name
    that still needs a ledger address), True when the object's own bytes for the
    literal ARE retail's bytes at the address retail's pointer holds, False with
    the reason otherwise. MSVC names a string-literal COMDAT by its content
    (`??_C@_08OGFKLPMO@teamHome?$AA@`), so the name itself cannot be wrong while
    the bytes match -- but nothing else is exempt: the check runs only for a
    `??_C@` target, and only against bytes, never against an assumed address.
    """
    if not target["name"].startswith(LITERAL_PREFIX):
        return None, ""
    section = sections[target["section"] - 1] if target["section"] > 0 else None
    if section is None or section["body"] is None:
        return False, f"{target['name']} is uninitialised"
    body = section["body"][target["value"]:]
    nul = body.find(b"\0")
    if nul < 0:
        return False, f"{target['name']} is not a NUL-terminated literal"
    literal = bytes(body[:nul + 1])
    if any(target["value"] <= w < target["value"] + len(literal) for w, _, _ in section["relocs"]):
        return False, f"{target['name']} carries a relocation"
    if not img.is_data(actual):
        return False, f"retail 0x{actual:08X} is not data, so it cannot hold {target['name']}"
    if img.read(actual, len(literal)) != literal:
        return False, (f"retail 0x{actual:08X} does not hold the {len(literal)} byte(s) of "
                       f"{target['name']}")
    return True, f"{target['name']} is retail's literal at 0x{actual:08X}"


def verify_row(row, img, resolve, compile=True, sizer=compiled_size):
    """(ok, message) for one data row against its source's current object."""
    build, rl = _tools()
    source = ROOT / row["source"]
    if not source.is_file():
        return False, f"source {row['source']} is missing"
    obj = build.obj_path(source)
    if compile and not build.compile_is_current(source, obj):
        ok, text, _ = build.try_compile_source(source, obj)
        if not ok:
            return False, f"{row['source']} does not compile: {(text or '').strip()[-300:]}"
    if not obj.exists():
        return False, f"object {obj.name} missing"
    raw = obj.read_bytes()
    sections, symbols = rl.parse_coff(raw)
    found = [s for s in symbols.values() if s["name"] == row["name"] and s["storage"] == EXTERNAL
             and (s["section"] > 0 or s["value"] > 0)]
    if len(found) != 1:
        return False, f"{row['name']} is not defined once in {obj.name}"
    sym = found[0]
    size = int(row["size"])
    sizes, why = symbol_size(sections, symbols, sym, source, sizer)
    if size not in sizes:
        return False, f"size {size} unproven: {why} gives {sorted(sizes)}"
    va = va_of(row)
    if img.section(va) != row["section"] or img.section(va + size - 1) != row["section"]:
        return False, f"0x{va:08X}+{size} is not inside retail {row['section']}"
    retail = img.read(va, size)
    sec = sections[sym["section"] - 1] if sym["section"] > 0 else None
    if sec is None or sec["body"] is None:
        # zero-filled: this symbol alone, at its own address (no TU order assumed)
        if any(retail):
            return False, f"uninitialised {row['name']} but retail holds non-zero bytes at 0x{va:08X}"
        return True, f"zero-filled {size} B at 0x{va:08X} ({why})"
    lo = sym["value"]
    body = sec["body"][lo:lo + size]
    relocs = [(w, i, k) for w, i, k in sec["relocs"] if lo - 3 <= w < lo + size]
    if any(w < lo or w + 4 > lo + size for w, _, _ in relocs):
        return False, "a relocation field straddles the symbol's extent"
    masked = bytearray(body)
    for w, _, _ in relocs:
        masked[w - lo:w - lo + 4] = retail[w - lo:w - lo + 4]
    if bytes(masked) != retail:
        diff = next(i for i in range(size) if masked[i] != retail[i])
        return False, f"initializer differs from retail at +{diff:#x}"
    literals = 0
    for w, index, kind in relocs:
        target = symbols.get(index)
        site = va + w - lo
        value = struct.unpack_from("<I", retail, w - lo)[0]
        if target is None or kind not in (DIR32, DIR32NB):
            return False, f"+{w - lo:#x}: unsupported relocation type {kind:#x}"
        addend = struct.unpack_from("<i", sec["body"], w)[0]
        target_name = target["name"]
        if target["storage"] == WEAK_EXTERNAL:
            if (kind != DIR32 or w != lo or addend or row["section"] != ".rdata"
                    or not _weak_vftable_slot(raw, sections, symbols, sym, target, row["source"],
                                              obj, img, resolve, value)):
                return False, f"+{w - lo:#x}: weak external {target['name']} cannot be placed"
            if target_name not in resolve.pins:
                target_name = "??_G" + target_name[4:]
        elif target["storage"] != EXTERNAL:
            return False, f"+{w - lo:#x}: relocation to TU-local {target['name']} cannot be placed"
        actual = value if kind == DIR32 else value + IMAGE_BASE
        want = {(home + addend - (IMAGE_BASE if kind == DIR32NB else 0)) & 0xFFFFFFFF
                for home in resolve(target_name)}
        if not want:
            verdict, why = string_literal(sections, target, img, actual)
            if verdict is None:
                return False, f"+{w - lo:#x}: {target['name']} has no retail address in the ledgers"
            if not verdict:
                return False, f"+{w - lo:#x} (0x{site:08X}): {why}"
            literals += 1
            continue
        head = img.read(actual, 5) if img.section(actual) == ".text" else None
        stub = (actual + 5 + struct.unpack_from("<i", head, 1)[0]) & 0xFFFFFFFF if head and head[0] == 0xE9 else None
        if value not in want and stub not in want:
            return False, (f"+{w - lo:#x} (0x{site:08X}): retail points at 0x{value:08X}, "
                           f"{target['name']}+{addend:#x} is " + ", ".join(f"0x{x:08X}" for x in sorted(want)))
    return True, (f"{size} B at 0x{va:08X} equal to retail, {len(relocs)} relocation(s) on target "
                  f"({why})" + (f", {literals} literal(s) by content" if literals else ""))


def verify(rows=None, sources=None, compile=True, log=print):
    """Verify data rows (all, or those of `sources`); SystemExit(1) on any failure."""
    _, rl = _tools()
    every = load()
    rows = every if rows is None else rows
    if sources is not None:
        wanted = {Path(s).as_posix().removeprefix("source:") for s in sources}
        rows = [r for r in rows if r["source"] in wanted]
    if not rows:
        return 0
    img, resolve = rl.Image(), Resolver(every)
    failed = 0
    for row in rows:
        ok, message = verify_row(row, img, resolve, compile)
        if not ok:
            failed += 1
            log(f"    {row['name']} ({row['source']}): {message}")
    if failed:
        log(f"Data rows: FAIL {failed} of {len(rows)}")
        raise SystemExit(1)
    log(f"Data rows: OK ({len(rows)} row(s) byte-verified)")
    return len(rows)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--check", action="store_true", help="integrity only")
    ap.add_argument("--verify", nargs="*", metavar="SOURCE", help="compile and verify (all rows, or these sources)")
    args = ap.parse_args(argv)
    problems = []
    n = check(DATA_ROWS.read_bytes(), problems) if DATA_ROWS.exists() else 0
    for p in problems:
        print(p)
    if problems:
        return 1
    print(f"data_rows: {n} row(s), integrity OK")
    if args.verify is not None:
        verify(sources=args.verify or None)
    return 0


if __name__ == "__main__":
    sys.exit(main())
