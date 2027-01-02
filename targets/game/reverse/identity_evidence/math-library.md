# BFME 1 Math library

## Current Math scope

The six implementation files cover coordinates, regions, ranges, Matrix4D
and trigonometry. They expose 203 retail exports. The original
inventory below included ten color exports and excluded the seven trig
functions subsequently identified in the library. Those historical counts
describe the audit at the time of the move.

The FXParticleSystem keyframe and its assignment now live with the
particle types. See [the ownership evidence](0005C720-fx-rgb-keyframe.md).
The RGB and RGBA operators return to WWVegas/WWMath/color.cpp beside
color.h, their location before 4f4fd865b5. This keeps them outside the
Math archive. The original EA archive name remains unknown.

## Integer coordinate and region declarations

The hash-verified BFME 1 WorldBuilder executable identifies the same
header for integer coordinates and regions. Follow each named export
through its ILT entry. The assertion code refers to
`z:\lotr\code\libraries\include\rts\../../source/math/math.h` at
RVA 0x00CDC7DC. The following lines are the first reported for each
method.

| Editor body RVA | Method | Line |
| --- | --- | ---: |
| 0x0001AAB1 | ICoord2D::operator== | 376 |
| 0x0001ABC9 | ICoord2D::operator!= | 382 |
| 0x0001B0B3 | ICoord3D::length | 442 |
| 0x0001DED0 | IRegion2D::expandBy | 407 |
| 0x0001E219 | IRegion3D::expandBy | 529 |

These sites support the Math family for both sets of methods. The header
names alone cannot establish the original implementation filenames.
Open-BFME-2 e2e99959 uses WWVegas/WWMath/icoord.cpp and region.cpp.
Zero Hour GeneralsMD puts both sets of types in Libraries/Include/Lib/BaseType.h.
The editor records the BFME 1 path directly.

The game declares the integer types in math/icoord.h so clients that
need only the layout can include it without the region types. The old
WWMath/icoord.h path forwards to it. The two comparisons and integer length
are inline in math/math.h, with exported copies emitted by math/icoord.cpp.
WorldBuilder reuses that source for ten functions. Its default ICoord2D and
ICoord3D constructors live together in the corresponding editor icoord.cpp.
Both load the marker from editor RVA 0x00CFE3B0 once per component. Neither
game constructor initializes the components.

On 128 initialized inputs per method, the editor and game comparisons and
length agreed on the return value and coordinate memory. The editor's CRT
sqrt import was modeled. These checks do not cover the editor's assertion
branches. Those branches call RVA 0x0012E0E0, which lacks an independent
callee identity. The three editor exports remain outside the verified
ledger. See the WorldBuilder handoff
[on coordinate assertions](../../../worldbuilder/reverse/attempt_support/20261211-laneWB-wave11-wwmath-coordinates.md).

## Source attribution in the original audit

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

## Historical retail scope before separating color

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

## Standalone Math archive

WorldBuilder verifies Sin, Cos, Tan, ACos, ASin, deg2rad and rad2deg from
the same Trig.cpp as the game. The five trig exports at editor RVAs
0x00119710 through 0x00119750 have the same ordering as the game at
0x00873910 through 0x00873950. Both calls in the game's Coord2D::toAngle
reach 0x00873940. The existing Libraries/Include/Lib/trig.h declares all
seven functions. Keeping the intact unit under Libraries/Source/math is a
structural inference. Neither image establishes its original directory.

Open-BFME-2 e2e99959 places the free wrappers in
Code/Libraries/Source/WWVegas/WWMath/wwmath.cpp and the conversions in
Code/GameEngine/Source/Common/System/Trig.cpp. Its neighboring coord2d.cpp
uses literal bounds and calls ACos. BFME2-Rebuild d4b755ce has no named
ACos in src/Code/Libraries/Source/WWVegas/WWMath/wwmath.cpp. Zero Hour's
GeneralsMD/Code/Libraries/Include/Lib/BaseType.h also uses literal bounds.
Its GameEngine trig tables do not describe these BFME 1 wrappers.

WorldBuilder records Libraries/Source/debug/debug_debug.cpp. The existing
BFME 1 Debug declaration now lives in the corresponding debug_debug.h,
following the Zero Hour header stem. Common/debug.h forwards to it for
engine callers. This preserves the stream slots used here and makes no
new claim about the full Debug layout.

On ee60381c95 the seven archive sources verified against 177 game rows
and 81 WorldBuilder rows. Four additional game consumers of Common/debug.h
verified together with Math. The scoped reloc_ledger.py comparison kept
all 86 compiler sites, kinds and targets. Of 177 rows, 173 have distinct
compiler placements. Two Tan aliases and one each for Coord2D::SetZero and
ICoord2D inequality account for the difference. All 30 referenced object
sections verified after the literal repair. The earlier overlap cleared.

Run `py -3 tools/component_link.py math` on Windows. The map accounts for
all seven members of math.lib. Only CRT symbols remain external to Math.
This tests the directory's archive, not every user of these types elsewhere
in the game.

Before the inline header repair, the public API had a separate gap. Of the 206
retail type exports counted above, 167 have external definitions in the
archive. A consumer using the library headers supplied seven more through
inline or implicit special members. Calling the remainder with MSVC 7.1
`/O2 /MD` and linking against math.lib and the CRT left 32 unresolved
symbols. These are 18 Coord3D operations, six Region3D members, three
IRegion2D members, two Region2D members, two RGBColor conversions and
the default ICoord2D constructor. The game ledger records 28 of these in
GameEngine, three Region3D special members in taintmanager_impl.cpp and
the ICoord2D constructor in WWMath/W3DGadgetTextEntryDraw.cpp.

Trig.cpp has no such dependency. A consumer including only trig.h linked
and ran all seven functions with just the Trig object selected from
math.lib. Its only undefined symbols were __CIacos, __CIasin and __fltused.

## WorldBuilder evidence for the shared inline methods

The editor and game export the same 32 decorated names. Follow the E9 at
each editor export to its body. In 22 bodies, the uninitialized-coordinate
report passes a filename and line number. The filename is pushed directly
or loaded into EBX and pushed after the line number. The other ten bodies
do not give that evidence. The editor's assertion code is editor-specific.

The first path is `z:\lotr\code\libraries\source\math\MathCoord3D.h`.
The second is `z:\lotr\code\libraries\include\rts\../../source/math/math.h`.
The table gives the first assertion line for each member.

| Header | Member | Line |
| --- | --- | ---: |
| MathCoord3D.h | length, lengthSqr | 372, 377 |
| MathCoord3D.h | add, scale, equals | 413, 431, 436 |
| MathCoord3D.h | GetLength, GetLengthSqrd2D | 466, 496 |
| MathCoord3D.h | operator+=, operator-=, operator* | 533, 544, 576 |
| MathCoord3D.h | Add, Sub(one vector), Sub(two vectors) | 650, 672, 683 |
| MathCoord3D.h | Scale, Normalize, Sub2D | 694, 725, 759 |
| math.h | Region2D width, height | 320, 326 |
| math.h | IRegion2D width, height | 394, 400 |
| math.h | Region3D width, height | 459, 465 |

The current BFME 1 emitters use select-any COMDATs for all 32 methods.
The ledger still names the objects that supply the verified copies. Prior
repairs d5043e1658, 9b63caec5f and fb1c1bba08 document the duplicate symbols
from out-of-line Coord3D definitions. The MathCoord3D.h view here retains
the Coord3DBase subobject and class key used by the game exports. The region
view retains the existing scalar bounds. WWMath/region.h now forwards to
math/math.h. Include the latter from its parent directory so the compiler
can still resolve the CRT's angle-bracket math.h.

Open-BFME-2 e2e99959 records 30 of the 32 under Code/Libraries/Source/WWVegas/WWMath
in coord3d.cpp, region.cpp and color.cpp. Its equals and ICoord2D constructor
copies come from other units. BFME2-Rebuild d4b755ce uses inline operations in
include/Common/Coord3D.h and include/Common/Region3D.h. These support the
shared use of the types. The header locations above come from BFME 1.

With MSVC 7.1 /O2 /MD, taking all 22 member addresses from math/math.h
emitted 22 bodies with the same code and relocations as the verified game
providers. At that stage the consumer probe resolved 196 of 206 type exports.
The ten remaining references were ICoord2D's default constructor, Region3D's
default and copy constructors, destructor and zero, IRegion2D assignment,
Coord3D::zero and normalize, and RGBColor::getAsInt and setFromInt.

Scoped builds verified 1,114 rows in 335 game units and 105 editor rows.
The four affected cleanup groups have 17 unwind-state-proven labels after
eh_state_pins.py. The two reloc_ledger.py runs have identical sites, kinds
and targets for 3,642 compiler references. Both have eight section conflicts
and one contradicted section across this larger set of consumers.

## Final ten header definitions

The headers provide the ten operations inline. The game ledger retains the
verified emitters, including the three Region3D special members in the
TaintManager object. None of those objects are needed to link a Math consumer.
The locations follow the existing game declarations. The editor confirms the
member identities but supplies no assertion path for these ten bodies.

| Members | Game target RVAs | Editor body RVAs |
| --- | --- | --- |
| ICoord2D default constructor | 00083360 | 0001AA54 |
| Region3D default and copy constructors | 000BEC80, 000BEC90 | 0001B856, 0001B870 |
| Region3D destructor and zero | 0006B0C0, 000BEC60 | 0001B86F, 0001B48E |
| IRegion2D assignment | 007E6D90 | 0001B039 |
| Coord3D normalize and zero | 000FB930, 00083340 | 00015481, 000156C9 |
| RGBColor getAsInt and setFromInt | 0008E050, 00083370 | 0001BBE7, 0001BC2D |

WorldBuilder has eight verified rows in this group. Its constructors write
initialization markers. The game default constructors return the receiver
without writing fields. Each image exports the Region3D destructor as a
single RET. The editor RGB getter reads the three floats at offsets 0, 4 and
8 and converts the scaled channels to integers. The game getter uses the
double constant 255.0 and three calls to __ftol2. Zero Hour GeneralsMD
Libraries/Include/Lib/BaseType.h and Open-BFME-2 e2e99959 WWMath/color.cpp
agree on the packing order. The latter's region.cpp and BFME2-Rebuild
d4b755ce include/Common/Region3D.h also support the empty special members.
The game preserves the existing field layout and the native four-word
assignment used by the zone manager.

At ee60381c95 with these edits, MSVC 7.1 /O2 /MD emitted all 32 formerly
unavailable members in the standalone harness. Each had the same instructions
and relocation symbols as its game provider. A separate link required every
decorated symbol in the 206-export type set with /INCLUDE. Its map selected
166 from math.lib and 40 from the consumer's inline or implicit members,
including the Coord3D destructor available in both. The seven free trig
functions are tested separately from this count. This is a link coverage
measurement. The initial executable ran 45 behavior checks.

Scoped builds covered 1,895 game rows in 413 units and 112 WorldBuilder rows.
The unwind-map checker confirmed the 23 cleanup labels in the five affected
sources. The final ten methods preserved all 6,267 compiler relocation sites,
kinds and targets. Both scoped relocation reports have 13 section conflicts
and one contradicted section. These checks cover the standalone archive and
its consumers. Whole-game link status remains unknown.

## Coord2D copy assignments

The retail exports establish separate identities for two identical 19-byte
copies. WorldBuilder also exports both. The entries below are body RVAs.

| Assignment | Game ordinal | Game RVA | Editor ordinal | Editor RVA |
| --- | ---: | --- | ---: | --- |
| Coord2D | 606 | 007E5A00 | 608 | 00016009 |
| Coord2DBase | 607 | 007E59C0 | 609 | 00015E27 |

Both copy x and y at offsets 0 and 4 and return the destination. Neither
has callees or relocations. The exports identify Coord2D as a class and
Coord2DBase as a struct. See coord-classes.md for the class-key evidence.
Open-BFME-2 e2e99959 Code/Libraries/Source/WWVegas/WWMath/coord2d.cpp
also copies these fields, but its ledger folds the two assignments at
005CFBC2. That placement does not transfer. BFME2-Rebuild d4b755ce
include/Common/Coord2D.h and Zero Hour GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
do not establish the BFME 1 export identities.

With MSVC 7.1 /O2 /MD, taking typed member pointers in a public client
emitted two pick-any copies. The original MathCoord2D.cpp definitions
were exclusive and caused two LNK2005 errors followed by LNK1169. Merely
declaring both assignments for ordinary consumers changed the verified
STLport copy loop in LivingWorldEyeTower::DoXfer at 0060CFE0. Instead the
written-out declarations export both members and their definitions are
inline. This retains both library bodies as pick-any COMDATs and leaves
ordinary consumers' implicit assignments intact. The COMDAT choice is
a reconstruction decision. Both the client and archive emit the same bytes.

The standalone Math link uses /OPT:NOICF as in link_cycle.py. Otherwise
link.exe folds the identical bodies to one address even after LNK2005
is fixed. The test checks both emitted copies and requires exactly one
map entry per operator at distinct addresses. The expanded harness passed
99 checks. The separate 206-symbol link selected both copies from math.lib
at distinct addresses. The scoped rebuild passed 1,123 game rows across
337 sources and 112 editor rows. All 3,747 compiler relocation sites,
kinds and targets were unchanged. The smaller scope had eight section
conflicts and one contradicted section before and after the change.

## Standalone regression tests and retail execution

Run the native tests with `py -3 tools/component_link.py math` and the
per-export comparison with `py -3 -m pytest -q -s tools/tests/test_math_retail.py`.
The smoke test (`py -3 tools/component_link.py math --smoke`) selects four
archive members. The full test links all six, verifies their placement
and runs 123 checks, including a fixed-seed loop of 4,096 cases. A derived
Debug receiver checks all nine real Math stream operators for ordered
values, types, punctuation and return identity. Only the test translation
unit uses novtable for the base during receiver construction.

Both clients link the Math archive, their harness and the MSVC and Windows
runtime libraries. Both tests check the executable imports. The harness
includes the Debug interface and Lib/trig.h. It captures virtual calls
at the Debug interface, so these checks cover Math's stream operators
and leave the Debug implementation and output devices untested.

The original placement failure for Region3D::isInRegionNoZ arose because
the recorded provider uses PBUCoord3D and retail exposes PBVCoord3D. For
Math, component_link.py also checks the exact decorated name in the
hash-verified PE and follows its validated ILT. A single matched row at
the body RVA must establish the whole section size. The section must be
code, start at that symbol, have no relocations and match every byte.
Export 1658 meets those conditions for the 66 bytes at 000FBA20. The
BuildAssistant row, caller bindings and retired spelling are unchanged.

The comparison uses the MSVC 7.1 objects from the normal build. A private
client uses /Ob0 and links with /OPT:NOREF and /OPT:NOICF so empty special
members also have callable entries. The test pairs the verified PE exports
with the linked map by exact name and requires distinct entries. Using
diffexec.Image and Unicorn, it calls 187 members, nine Debug operators and seven
trig functions on eight inputs each. All 1,624
calls agreed on return values, object memory, stack cleanup and external
events. Negative controls distinguish unequal float returns, vector writes
and Debug streams. Debug virtual calls are recorded and the imported CRT
_CIasin and _CIacos use the same host math model on both sides. The test
also compares their x87 arguments. This covers the game wrappers, with
no assertion about the original CRT implementation.

For Matrix4D::Inverse at 007E7D10, the translated shear in the test gives
determinant -8. The retail first row is (0.5, -0.125, -0.25, 0.375).
The result fails the mathematical inverse property. Both tests preserve
the measured matrix while checking left and right inverses separately
on a shear without translation.
