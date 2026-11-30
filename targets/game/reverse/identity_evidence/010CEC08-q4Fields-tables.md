# The four q4Fields FieldParse tables, 0x010CEC08 / 0x010CF0C8 / 0x010CF178 / 0x010CF35C

Measured 2026-12-02 (squad 29) on the census image (2026-11-29, bae96e9c26)
with `reloc_ledger.Image().read()`. Every table below is a const FieldParse
array whose owning translation unit was already matched while only
forward-declaring the array it pushes, so the definition is retail's own list,
not a reconstruction.

## Why these four belong to Q4IniMultiFieldParse.cpp

`Q4IniMultiFieldParse.cpp` holds eleven 96-byte `__cdecl` INI callbacks, each of
which builds a `MultiIniFieldParse` on the stack and hands it to
`INI::initFromINIMulti`. Ten of them (eleven at runtime, one is the base) push a
table that only this file names. Each of the four tables covered here has
exactly one reference in the image, an immediate `push offset` inside the
matched callback whose name carries the same address:

| table VA | size | lone reference (RVA) | inside matched row |
|---|---|---|---|
| 0x010CEC08 | 128 B | 0x002DC862 | `?Rva002DC830@@YAXPAVINI@@PAX@Z` (0x002DC830, 96 B, matched) |
| 0x010CF0C8 | 48 B | 0x002DE2B2 | `?Rva002DE280@@YAXPAVINI@@PAX@Z` (0x002DE280, 96 B, matched) |
| 0x010CF178 | 64 B | 0x002DE8C2 | `?Rva002DE890@@YAXPAVINI@@PAX@Z` (0x002DE890, 96 B, matched) |
| 0x010CF35C | 32 B | 0x002DF552 | `?Rva002DF520@@YAXPAVINI@@PAX@Z` (0x002DF520, 96 B, matched) |

The reference was found by searching the mapped image for the four-byte
little-endian VA; each VA occurs exactly once, so no second owner exists. The
callback bodies themselves are shape-identical (only the second table address
varies), which is why the row names stay address-derived.

## What the bytes say

Each entry is 16 bytes: keyword pointer at +0, four-argument `__cdecl`
INI-parser pointer at +4, null userData at +8, byte offset at +12. Every table
is closed by an all-zero 16-byte terminator; the first all-zero entry is the
extent, and nothing beyond it is claimed.

### 0x010CEC08, 128 B, seven entries (14 relocations)

| keyword | keyword VA | parser VA | resolved parser | offset |
|---|---|---|---|---|
| ContainTargetOnEffect | 0x010CEBE8 | 0x00C52E00 | `?parseBool@INI@@SAXPAV1@PAX1PBX@Z` | 0x58 |
| ImpactTargetOnEffect | 0x010CEBCC | 0x00C52E00 | same | 0x59 |
| ShockWaveAmount | 0x010CEBB8 | 0x00C52B20 | `?parseReal@INI@@SAXPAV1@PAX1PBX@Z` | 0x5C |
| ShockWaveRadius | 0x010CEBA4 | 0x00C52B20 | same | 0x60 |
| ShockWaveTaperOff | 0x010CEB8C | 0x00C52B20 | same | 0x64 |
| ShockWaveSpeed | 0x010CEB78 | 0x00C52B20 | same | 0x68 |
| ShockWaveZMult | 0x010CEB64 | 0x00C52B20 | same | 0x6C |

The two switches are adjacent bool bytes at 0x58/0x59, i.e. this table extends
a shared base block whose last field ends at 0x58. Note the five ShockWave
reals go through plain `parseReal`; the sibling table 0x010CEE68 (already owned
by this file) routes ShockWaveAmount/ShockWaveSpeed through
`?parseVelocityReal@INI` instead, so the two tables are different owners of the
same keyword text and their literals fold to one address.

### 0x010CF0C8, 48 B, two entries (4 relocations)

| keyword | keyword VA | parser VA | resolved parser | offset |
|---|---|---|---|---|
| WarheadTemplateName | 0x010CF0B0 | 0x00C51EE0 | `?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z` | 0x60 |
| ProjectileTemplateName | 0x010CF094 | 0x00C51EE0 | same | 0x64 |

### 0x010CF178, 64 B, three entries (6 relocations)

| keyword | keyword VA | parser VA | resolved parser | offset |
|---|---|---|---|---|
| ObjectTargetFilter | 0x010CF15C | 0x00439865 | `?iniParseObjectFilter@@YAXPAVINI@@PAX1PBX@Z` | 0x58 |
| SpawnedObjectName | 0x010CF144 | 0x00C51EE0 | `?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z` | 0x5C |
| SpawnOffset | 0x010A6E34 | 0x00C53380 | `?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z` | 0x60 |

The object-filter slot is the free `__cdecl` callback (not a static member), so
it is declared by its ledger spelling. `SpawnOffset`'s keyword literal is not
adjacent to the other two: it is the shared copy other tables already use.

### 0x010CF35C, 32 B, one entry (2 relocations)

| keyword | keyword VA | parser VA | resolved parser | offset |
|---|---|---|---|---|
| WeaponOCLName | 0x010CF34C | 0x00C51EE0 | `?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z` | 0x5C |

## Literal pins this needed

`add_data_match` verifies a token slot only if the ledger has an address for
that literal, and the compiler folds identical literals into one COMDAT. Eight
keywords were new here; each occurs exactly once as a standalone
NUL-terminated string in the whole image and sits at exactly the VA its slot
holds, so each pin is unambiguous (pins are RVAs, slots are VAs):

| literal | pin (RVA) |
|---|---|
| ContainTargetOnEffect | 0x00CCEBE8 |
| ImpactTargetOnEffect | 0x00CCEBCC |
| WarheadTemplateName | 0x00CCF0B0 |
| ProjectileTemplateName | 0x00CCF094 |
| ObjectTargetFilter | 0x00CCF15C |
| SpawnedObjectName | 0x00CCF144 |
| SpawnOffset | 0x00CA6E34 |
| WeaponOCLName | 0x00CCF34C |

The five ShockWave keywords were already pinned by the 0x010CEE68 table, at
the same addresses these slots hold — independent confirmation that both
tables' slots point at one folded literal.

## What would refute this

A different keyword, parser, field offset, non-zero userData or terminator
position refutes the initializer; a second reference to any of the four VAs
would split the owner. The class identity behind the tables (which
`ModuleData` these blocks describe) is NOT recovered: the callbacks, the
tables and the shared base-table getter keep address-derived names. The
`q4Fields<T>` spelling is dir32's own and already referenced by the matched
callbacks, so no mangle changes.

## Gate

`./build.sh game/GameEngine/Source/Common/Q4IniMultiFieldParse.cpp`:
`Data rows: OK (5 row(s) byte-verified)`, `Functions: OK 11/11 matched`,
`DIR32 addresses: OK`. `add_data_match` reported 128/48/64/32 B equal to retail
with 14/4/6/2 relocations on target.
