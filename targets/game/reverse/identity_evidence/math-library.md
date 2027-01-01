# BFME 1 Math library

## Source attribution

WorldBuilder.exe contains these paths under z:/lotr/code/libraries/source/math.

- math.h
- MathCoord2D.h
- MathCoord3D.h
- MathMatrix4D.h

The second spelling of math.h passes through libraries/include/rts/../../source.
These are header paths. The implementation filenames under game/Libraries/Source/math
follow the header stems, the existing WorldBuilder Math sources or the existing game
units. The image does not establish original .cpp filenames. Coord2D, Coord3D and
Matrix4D stand in the headers of those names; WWMath headers still supply the other
declarations. WWMath Vector3, Matrix3D and Matrix4 remain separate. The three Matrix4D
setters that stood in Matrix4DSetNative.cpp compile to the same bytes in MathMatrix4D.cpp.
The two axis-angle bodies in MathMatrix4D.cpp retain their x87 scheduling blocks.

## Retail scope

Read each image's named PE exports. Count direct members of Coord2D, Coord3D,
ICoord2D, ICoord3D and their Base types, Region2D, Region3D, IRegion2D,
IRegion3D, Matrix4D, RealRange, RGBColor, RGBAColorInt and RGBAColorReal,
plus free operators on those types. Resolve each retail export through its actual
entry jump where present and compare to the target RVA in exports.csv.

All 206 retail exports reach distinct matched bodies covering 10,581 bytes in
27 game sources. This coverage predates the move. The editor exports those names
and four additional isInitialized members on Coord2DBase, Coord3DBase,
ICoord2DBase and ICoord3D. No corresponding retail export establishes a game
body for these four. Do not equate this export census with an inventory of
unexported helpers or an editor completion percentage.

| Retail RVA interval, end excluded | Distinct export bodies | Body bytes |
| --- | ---: | ---: |
| 0x007E5960 to 0x007E7630 | 97 | 5,331 |
| 0x007E7990 to 0x007E8420 | 12 | 2,075 |
| Other export targets | 97 | 3,175 |

Both contiguous ranges contain only 0xCC padding between and after the
recorded extents. Count the export identity once even where historical ledger
claims share an RVA. The two gen-alias rows at 0x001DB0F0 and 0x00782C40 and
FXParticleSystem::RGBColorKeyframe assignment travel with their sources and
are outside the 206.

The Math sources own 164 of those export rows. The other 42 remain at their
verified emitters. MathCoord3D.cpp includes Coord3D equality at 0x00131C40.
The operator is the retail export. The extra historical names there, at
0x00131BF0 and at 0x000C3CE0 are not additional Math bodies. Keep the
pick-any copies in consumers where the compiler emits them. See the provider
repairs in d5043e1658, 9b63caec5f, fb1c1bba08 and 4be4d70c0f.

## Region3D containment at 0x000FBA20

Retail ordinal 1658 jumps from 0x0001A1A4 to 0x000FBA20. Both images export
`?isInRegionNoZ@Region3D@@QBE_NPBVCoord3D@@@Z`. The select-any definition in
math/region.cpp emits that exact symbol. Its 66 bytes compare directly to
retail with no relocations or calls. BuildAssistant.cpp emits the same operation
with the struct-key spelling `?isInRegionNoZ@Region3D@@QBE_NPBUCoord3D@@@Z`.
Two matched callers support that ledger provider. See caller-decided-1.md
and deleted_rows.csv for the previous retirement of the class-key row.
Preserve the single provider and avoid a second claim on those bytes.

Reference checks agree on strict interior comparisons in x and y. Zero Hour
GeneralsMD/Code/Libraries/Include/Lib/BaseType.h and BFME2-Rebuild d4b755ce
include/Common/Region3D.h use lo and hi. Open-BFME-2 e2e99959
Code/Libraries/Source/WWVegas/WWMath/region.cpp uses scalar bounds.
Their implementations corroborate the operation. BFME 1 supplies its own
exports, class view and code. No donor addresses or sources were imported.

## Scoped verification

The game build covered 457 functions and 10 data rows before and after the move.
All 33 sources were checked together. WorldBuilder verification covered
105 rows including the
six editor files. All 74 rows using the moved game sources retained their
verified body hashes. The editor set includes 104 of the 210 Math exports
plus the keyframe assignment.

tools/reloc_ledger.py with the scoped object lists compared 423 anchored
rows each time, with no missing or differing rows. The same 656 compiler
relocation sites have identical kinds and targets. Three local references
carry new object paths for length_estimate_factor and bfmeOne. Section review
still reports the pre-existing overlap at VA 0x01083B6C in the Coord3D object.
The type and size review sets are unchanged. These checks cover object bytes
and relocation targets only.
