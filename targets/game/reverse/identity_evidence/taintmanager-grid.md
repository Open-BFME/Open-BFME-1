# TaintManager grid and facade

WorldBuilder.exe spells the file Z:\LOTR\code\Libraries\Source\taintmanager\taintmanager_impl.cpp.
In the game, registration at 0x00074D50 and the literal TheTaintManager identify
the global at VA 0x012ED5C0. The constructor at 0x00880F00 allocates the
0x30-byte grid. All five eight-byte forwarders below load ECX from this+0x0C
and end in a direct E9 to the specified target. Each is followed by INT3
padding. The grid stores an array of eight-byte cells at +0x28 and a callback
at +0x2C. The cell byte at +0 is distinct from the state dword at +4.

| Retail RVA | Grid target | Independent caller and argument evidence |
| --- | --- | --- |
| 0x00880E10 | 0x008811B0 | PlayerList::setLocalPlayer tail-calls with the refresh callback. PlayerList::init, newGame and observeNextPlayer also pass it. |
| 0x00880E20 | 0x00881B10 | GameLogic::init and startNewGame pass a region pointer and cell size. The grid takes two stack slots and returns with RET 8. |
| 0x00880E30 | 0x00881410 | TaintBuffer::init, the per-frame update and GameLogic::startNewGame request a visit of every cell. No region is cleared. |
| 0x00880E50 | 0x008814C0 | W3DDisplay::setShroudLevel uses the byte returned for integer x and y. Out-of-grid queries yield 0x80. |
| 0x00880E60 | 0x008814A0 | AttributeModifierAuraUpdate::update passes Object+0x38 twice, at +0x471 and +0x490. The grid reads x and y and returns a state. |

0x008811B0 reads the stack argument, writes it at +0x2C and ends in RET 4
at the end of ten bytes. 0x00881410 and 0x00881530 call that field with
two coordinates and the cell byte. The four PlayerList relocations name
the recorded jump entry at VA 0x0041D98A. All three source objects emit a
five-byte E9 to `?d_001072f0@@YAXHHE@Z`, the 58-byte body at 0x001072F0.
Retain the existing jump-entry spelling for DIR32. The grid callback has
the signature of the destination. See 0x006c2710.md for the radar consumer.

0x008811A0 is a single RET before padding. The call in TaintManager init
at 0x00881070 precedes the call to bfmeSetRegion. The other single RET,
0x008811D0, is the grid update reached from 0x00880E00. Keeping the two
definitions in TaintGridUpdate.cpp preserves the call in the 82-byte reset.

## Circle update

At 0x00881B90 ea_evidence.csv records the WorldBuilder path above and the
aligned chain+direct name TaintManagerImpl::ChangeTaintLevel. This replaces
`?update@Rva00881B90Class@@QAEXHHHH_N@Z` with
`?ChangeTaintLevel@TaintManagerImpl@@QAEXHHHH_N@Z`.
The world-space update at 0x008810D0 computes x, y and cell radius and
passes them with the amount and absolute flag. The 75-byte body rejects
negative radii and relative zero changes. It calls bfmeRasterCircleFC at
0x00881770 with a 12-byte range updater and ends in RET 20. The editor comparisons below establish the other grid receivers.

## Grid identities from the two editors

All addresses here are RVAs. The BFME 2 editor is
Open-BFME-2 e2e99959 baselines/bfme2/workshop-vanilla-1.06/files/worldbuilder.exe.
The BFME 1 editor and retail executable independently establish the receivers,
arguments and calls. The BFME 2 editor supplies the full assertion labels.

| Role | Retail | BFME 1 editor | BFME 2 editor |
| --- | --- | --- | --- |
| TaintManagerImpl::_ReallocCells | 0x00881800 | 0x0097BBC0 | 0x013437A0 |
| Grid constructor | 0x00881AA0 | 0x0097BEB0 | 0x01343AA0 |
| TaintManagerImpl::SetExtents | 0x00881B10 | 0x0097BF50 | 0x01343B40 |
| TaintManagerImpl::ChangeTaintLevel | 0x00881B90 | 0x0097C070 | 0x01343C60 |

Both editors check m_cellSize at taintmanager_impl.cpp line 17 and
extents.width() and extents.height() at lines 106 and 107. The BFME 2
string operands at 0x013437FE, 0x01343BA7 and 0x01343C05 name the methods.
The constructor calls the allocator at 0x00881AFC, 0x0097BF3F and
0x01343B2F respectively. SetExtents calls it at 0x00881B82, 0x0097C058
and 0x01343C52. In each binary the allocator ends in RET 28 and
SetExtents ends in RET 8. This cross-check supersedes the earlier
uncertainty about the grid scope. The unrelated 0x0013B450 alignment
in ea_evidence.csv was excluded. BFME 2 has additional circle arguments
and a different cell stride.

The 48-byte allocation and unadjusted calls through the pointer at facade
offset 12 identify Gen_008812D0 as TaintManagerImpl. The two integer
lookups at 0x00881460 and 0x008814C0 match all 57 and 60 bytes of editor
0x0097B840 and 0x0097B8A0. Both index that grid's array with its width
and height, using the state at +4 and level at +0 respectively. The
second is the target of 0x00880E50 and editor 0x0097B240. The other
reader shares the same bounds, stride and neutral state as the world
coordinate lookup. This joins Gen_00881460 and Gen_008814C0 to the grid.

The jump at 0x00880E40 and editor 0x0097B230 uses the facade's grid
pointer to reach 0x008811C0 and 0x0097B5A0. Each reads the slot written
by the visitor setter at +44. This identifies Rva00880E40Forward and
Rva008811C0DwordField as the existing facade and grid views. The method
spellings forward and get are inherited. The range loop calls 0x00881BE0
on an eight-byte cell, then reads that cell's first byte. The full 68 bytes
match 0x0097C110 and the state mapping described below. This corroborates
the cell owner in the former BfmeCellFC::bfmeUpdate pin. The new
BfmeCellFC::update retains the update spelling from Rva00881BE0Class.
These descriptive aliases do not claim original EA method spellings.

### Range updater at 0x008811E0

The 25-byte constructor through RET 12 matches editor 0x0097B5C0.
The standalone stores at +0, +4 and +8 also occur in the inlined
construction at 0x00881BAC through 0x00881BC3. The first is the grid
receiver, the second the amount and the third the absolute flag.
The call at 0x00881BCC passes this record by value to 0x00881770.
The row operation at 0x00881530 uses the first field for the grid
range query and the other two for the cell update. Neither image has
a direct caller of the separate constructor. Its identity is inferred
from this construction and consumption, the matching editor sequence,
and the emitted standalone and inlined code. Open-BFME-2 e2e99959
Code/GameEngine/Source/Common/TaintManagerImpl.cpp adds a mode argument
which the BFME 1 RET and record size rule out.
Replace `??0Rva008811E0Pair@@QAE@HH_N@Z` with
`??0BfmeRangeUpdaterFC@@QAE@PAVTaintManagerImpl@@H_N@Z`.

### Names carried across the class merge

The field at facade offset 12 was m_target in the four-byte getter
view and m_bfmeGrid in BfmeTaintManager. The eight-byte forwarder
loads the grid from that offset. Both callers now use m_bfmeGrid.
The previous Rva008811E0Pair fields m_a, m_b and m_flag were placeholders
for the existing BfmeRangeUpdaterFC fields m_bfmeGrid, m_bfmeAmount
and m_bfmeAbsolute at offsets 0, 4 and 8. The construction and loop
above establish these roles. No new member spelling is introduced.
The header comparison pairs update with bfmeApplyCircleWorld in error.
The cell method update remains at 0x00881BE0, the grid update at
0x008811D0, and the world-space method at 0x008810D0.

### Raw transfer specialization at 0x00881C30

The BFME 2 editor at 0x01343D70 checks the byte count against the
same four-byte element size as editor 0x0097C160. It pushes the
unique label `XferRawBytesHelper<enum CellTaintStatus,1>::DoXfer`
at 0x01343DA4 beside the identical assertion in xfer.h. The wrapper
at 0x01343DD0 calls it at 0x01343DDB. The following cell transfer at
0x01343DF0 sends the byte at +0 then four bytes at +4 through slot 9
before the extra version-dependent field. The BFME 1 dispatch pair
and its cell transfer below agree through that second field.

Replace `?Rva00881C30@@YAAAVXfer@@AAV1@PAXI@Z` with
`?DoXfer@?$XferRawBytesHelper@W4CellTaintStatus@@$00@@SAAAVXfer@@AAV2@PAXI@Z`.
The source models the numeric template parameter as int and preserves
the existing Xfer reference and data pointer ABI. These are local type
choices. The editor label identifies the specialization but does not
give enum constants or a name for the separate member at 0x00881C50.

## References

BFME2-Rebuild d4b755ce src/Code/Libraries/Source/taintmanager/taintmanager_impl.cpp
and include/GameLogic/BfmeTaintManager.h corroborate the grid, visitor and
circle update. Its 12-byte cells, owner ID and int callback level differ
from BFME 1. Open-BFME-2 e2e99959 Code/GameEngine/Source/Common/TaintManagerImpl.cpp
includes code derived from BFME 1, so it cannot independently establish
BFME 1 identities. No matching TaintManager unit was found in Zero Hour
GeneralsMD. The BFME 1 call sites and both retail grid readers establish
the calling conventions used here.

## Cell vector deleting destructor at 0x00881390

Old name `??_ELODHeapNode@@QAEPAXI@Z`, corrected name
`??_EBfmeCellFC@@QAEPAXI@Z`. The two objects emit the same 77-byte
vector deleting destructor shape. The callback identity distinguishes them.

The HIGHLOW relocation at 0x008813A2 is the callback operand at +18. Its
value is VA 0x00C81210, the single-byte destructor paired with the cell
constructor at 0x00881200. The grid destructor loads the array from +0x28
and passes this same callback at 0x008813EF with stride 8. The other four
retail base relocations to this callback are at 0x00881645, 0x0088168A,
0x00881905 and 0x00881A22 in the grid transfer and configuration paths.
No retail relocation to that callback comes from the LOD heap.

The TaintManager object supplies the vector deleting destructor with
`??1BfmeCellFC@@QAE@XZ` at +18, the vector destructor iterator at +30,
array delete at +41 and scalar delete at +63. It ends with RET 4 and
padding before the grid destructor at 0x008813E0. The historical DIR32
record also assigns the empty LOD destructor to the cell address, so that
record alone would not have distinguished these names. No LOD source,
pin or address record needs to be changed.

## WorldBuilder and retail cross-check

The WorldBuilder path string is at RVA 0x00E7B5C8. Its references at
0x0097BC20, 0x0097BFB9, 0x0097C012 and 0x0097C0AF accompany the cell size,
extents and radius checks. The editor constructor at 0x0097B2F0 and
destructor at 0x0097B3B0 write the same pair of vptrs at +0 and +8.
The second base returns the literal TaintManager at 0x0097B3A0.
The game tables at VA 0x01132B54 and 0x01132B44 give the following
correspondence to the editor tables at VA 0x0127B590 and 0x0127B580.
Slot names come from the game's subsystem_interface.h and snapshot.h.

| Interface and slot | Retail RVA | WorldBuilder RVA | Evidence |
| --- | --- | --- | --- |
| SubsystemInterface 0 | 0x00881180 | 0x0097B560 | deleting destructor, conditional free |
| SubsystemInterface 1 | 0x00881070 | 0x0097B450 | init resets the grid and passes a zero region |
| SubsystemInterface 4 | 0x00880DF0 | 0x0097B1E0 | reset forwards to virtual init |
| SubsystemInterface 5 | 0x00880E00 | 0x0097B1F0 | update follows the implementation pointer at +12 |
| Snapshot 0 | 0x00880F90 | 0x0097B380 | subtract eight from this before deletion |
| Snapshot 1 | 0x00880FA0 | 0x0097B390 | LoadPostProcess returns immediately |
| Snapshot 2 | 0x00880FB0 | 0x0097B3A0 | GetSnapshotName returns TaintManager |
| Snapshot 3 | 0x00881040 | 0x0097B430 | DoXfer passes two version bytes and delegates to the grid |

The retail constructor at 0x00880F00 and destructor at 0x00880FC0
write both table addresses. The first constructs the grid at 0x00881AA0.
The second destroys it through 0x008813E0 and frees the allocation.
The COFF weak external ??_ETaintManager@@UAEPAXI@Z selects
??_GTaintManager@@UAEPAXI@Z, the matched scalar destructor
wrapper at 0x00881180. Its relocation at +4 in the adjustment thunk
reproduces the game jump. The old tree and weak alias have no remaining
source consumers.
Open2Store880FC0's map and tree destructor interpretation conflicts with
the actual allocated object and array cleanup. The call at 0x00881183
and the jump at 0x00880F93 tie both deleting paths to this destructor.
GameEngine::init at 0x00079060 allocates 16 bytes and passes the result
of 0x00880F00 to the TaintManager registration at 0x00074D50.
The Snapshot name at 0x00880FB0 independently identifies TaintManager.
These identify the former Rva00880F00Subsystem. The shared declaration
places SubsystemInterface at +0, Snapshot at +8 and the grid pointer at
+12. The 20-byte BFME 2 allocation does not fit the BFME 1 caller.
See ../attempt_support/taintmanager-facade-weak.md for donor paths.

The 16-byte Snapshot table at VA 0x01132B44 starts with the adjustor.
The 36-byte SubsystemInterface table at VA 0x01132B54 starts with
VA 0x00C81180. Its weak DIR32 record has search mode 2 and names the
scalar default defined in the same object. The secondary adjustor
subtracts eight from ECX and its REL32 to that exact weak record
reproduces the independent jump to VA 0x00C81180. Both emitted code
bodies and all 13 table relocations agree with retail.
The 0x30 byte grid and its eight-byte cells come from BFME 1.

The retail call at 0x008816D3 reaches 0x00881C60. Like WorldBuilder
0x0097C1E0 it transfers the cell byte via slot 33 and four bytes at +4
via slot 9. Retail 0x00881BE0 and editor 0x0097C110 both clamp to 0..255,
map 128 to state zero, higher bytes to one and lower bytes to two.
The grid's +0x2C getter at 0x008811C0 and the cell getters at 0x00881220
and 0x00881230 correspond to 0x0097B5A0, 0x0097B600 and 0x0097B610.
The grid forwarder at 0x00880E40 jumps to 0x008811C0. Both 0x008811E0
and 0x0097B5C0 store the two words and flag used by the range updater.

## Raw transfer helpers at 0x00881C30 and 0x00881C50

There are no direct calls or absolute references to either entry in the
game. The 20-byte sequence occurs 51 times. Its bytes alone do not name a
class. The pairing with the five-byte dispatch and the eight-byte cell
transfer distinguishes this occurrence.

WorldBuilder's 0x0097C110 is the cell update above. Between its return and
the cell transfer at 0x0097C1E0 are two helpers in the same order as in
the game. The first, 0x0097C160, tests the low two bits of the third
argument. The assertion at 0x0097C18F names `numBytes % sizeof( T ) == 0`
at string RVA 0x00D0A2A8. It gives line 525 of
`z:\lotr\code\libraries\include\rts\../../source/xfer/xfer.h` at
0x00CDC350. The success path uses argument one as the receiver and
passes the data pointer and byte count through virtual slot 9. The
second, 0x0097C1C0, pushes the two stack arguments and ECX, calls the
first at 0x0097C1CB, cleans three words and returns with RET 8.

The game table at RVA 0x00C75B08 and editor table at 0x00CDC460
resolve slot 9 to their respective exports of
`?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z` at 0x009D63C0 and 0x007B9B40.
Slot 10 selects the Version overload and slot 33 the unsigned byte
overload in each. Editor 0x0097C1EA calls through 0x00008EFE to
0x00015435, which prepares version bytes 1 and 1 and calls slot 10.
The next two calls transfer the first byte and four bytes at +4.
Retail 0x00881C60 does the same inline. At 0x008816D3 the grid passes
a BfmeCellFC array element, advancing by eight bytes per element.
The member belongs on that cell and uses the existing Xfer declaration.

The 20 bytes from 0x00881C30 through RET read three stack arguments
and transfer through +0x24. The five bytes at 0x00881C50 tail-dispatch
through the same slot with the two incoming arguments still in place.
Both end before INT3 padding. This supersedes the shared
`?dup_00881c30@@YAXXZ` alias and the interim opaque
`?Rva00881C30@@YAXPAUVirtualSlot9Dispatch@@PAX1@Z` view with
`?Rva00881C30@@YAAAVXfer@@AAV1@PAXI@Z`. The no-argument
`?invoke@Rva00881C50@@QAEHXZ` cannot describe the editor's two arguments.
Use `?invoke@Rva00881C50@@QAEAAVXfer@@PAXI@Z`. Both wrappers preserve
the Xfer reference returned by the exported method. This source choice
models EAX forwarding. No caller establishes whether EA exposed that
return value. The second editor identifies the template as detailed
above. The member wrapper keeps its address. The cell transfer
`?bfmeSeed@Gen_00881C60@@QAEXPAVBfmeSeedTarget@@@Z` becomes
`?bfmeSeed@BfmeCellFC@@QAEXAAVXfer@@@Z`.

BFME2-Rebuild d4b755ce baseline/game.dat has the same 20 and five bytes
at 0x006C1650 and 0x006C1670, followed by its cell transfer at 0x006C1680.
Its include/Common/Xfer.h agrees on slot 9. Open-BFME-2 e2e99959
Code/GameEngine/Source/Common/TaintManagerImpl.cpp and
FieldVirtualForwarders.cpp retain opaque wrappers. The former credits
a BFME 1 donor. Neither establishes EA names. BFME 2 has different
version and owner fields. The game source here uses BFME 1's header,
layout and transfer order. MSVC 7.1 /GX reproduces all 20, 5 and 61
bytes respectively without relocations in those three bodies.

## Generated member spellings

The old m in each Gen_ shim was a generator token with no EA name.
Its void() type cannot describe the visitor, region and cell-size
arguments. The int parameter of the visitor setter was a pointer-sized
stand-in for the callback described above. The visit forwarder invokes
the registered callback for every cell. The separate one-byte reset
belongs to the grid and occurs before the region is set. The caller
and ledger changes preserve the verified identities and remove this
ambiguous token. No EA spelling for those five methods was found.

## WorldBuilder layout cross-check

WorldBuilder.exe references Libraries/Source/math/MathCoord3D.h at RVA
0x00CDC404 and the path to Source/math/math.h at 0x00CDC7DC. The
width, height and depth routines at 0x0001B197, 0x0001B294 and 0x0001B391
check that hi and lo are initialized, then subtract the corresponding
components at offsets 0x0C/0, 0x10/4 and 0x14/8. Retail 0x001066B0,
0x001066C0 and 0x007E6E30 perform the same subtractions. The 43-byte
copy at editor 0x0001B870 matches retail 0x000BEC90. Both constructors
(editor 0x00015027 and retail 0x000642F0) store three floats in order.

The local taintmanager_impl.h shares the two Coord3D endpoints and grid
storage across the four game units. This header placement is local.
The editor strings identify assertion sites and do not establish the
original include chain. The existing game Coord3D contract preserves the
struct key used by the matched callers. The editor uses a class spelling.
Zero Hour GeneralsMD/Code/Libraries/Include/Lib/BaseType.h agrees on the
endpoint layout but does not establish a BFME 1 source path.

The editor's taintmanager_impl.cpp assertion path at 0x00E7B5C8 is used
by the cell size and extent checks. The grid constructors at editor
0x0097BEB0 and retail 0x00881AA0, configuration, and visitor accessors
agree on the following 32-bit layout.

| Offset | Storage |
| --- | --- |
| 0x00 | Region3D with lo and hi |
| 0x18, 0x1C | Cell size and reciprocal |
| 0x20, 0x24 | Grid width and height in cells |
| 0x28 | Pointer to eight-byte cells |
| 0x2C | Visitor callback |

Retail 0x008815A0 transfers the region through Xfer slot 22, then the
two real values through 27 and dimensions through 30. The implementation
uses the game's Common/System/xfer.h overloads. The grid methods now share a single receiver. The remaining ABI
views do not describe separate allocations.
BFME2-Rebuild d4b755ce include/GameLogic/BfmeTaintManager.h has a
similar grid with twelve-byte cells. The BFME 1 array stride and CRC
length rule out adopting that cell layout.

## Snapshot link checks

Retail 0x008815A0 calls RVA 0x0000A984 at +0x17B. Its E9 reaches
BFMEComputeCRC at 0x00065250 in GameEngine/Source/Common/native_packet_crc.cpp.
The three arguments are the row address, byte length and zero. The old
CRC_Memory relocation passed the byte gate through an additional pin on
the stub, but the ledger owner for that name at 0x009E19C0 implements a
different checksum. The typed call preserves the stub's retail destination.
See also 0000a984-thunk-call.md for the jump bytes.

Before sharing the empty destructor, TaintSnapshot.cpp emitted an 84-byte
deletion helper that called the scalar destructor in the non-array branch.
The implementation emitted the retail 77-byte helper at 0x00881390.
With the destructor visible to both units, the two copies have identical
code and relocations. The one-byte destructor at 0x00881210 is unchanged.
Open-BFME-2 e2e99959 Code/GameEngine/Source/Common/TaintManagerImpl.cpp
also uses a three-argument checksum per field and an inline empty destructor.
The BFME 1 loop takes one checksum over each entire row.
BFME2-Rebuild d4b755ce include/GameLogic/BfmeTaintManager.h also
shows an inline destructor. The BFME 1 call and emitted code establish
the local choices.

## Deleting destructor cross-check

The retail and editor TaintManager name getters locate the two tables
independently in each image. The first slot of Snapshot adjusts ECX
before jumping to the first slot of SubsystemInterface. RVAs below
are relative to each image.

| Image | Snapshot adjustor | ECX delta | Scalar deleting destructor | Destructor |
| --- | --- | --- | --- | --- |
| BFME 1 | 0x00880F90 | -8 | 0x00881180 | 0x00880FC0 |
| BFME 1 WorldBuilder | 0x0097B380 | -8 | 0x0097B560 | 0x0097B3B0 |
| BFME 2 | 0x006C0980 | -12 | 0x006C0B60 | 0x006C09A0 |
| BFME 2 WorldBuilder | 0x01342EF0 | -12 | 0x013430D0 | 0x01342F20 |

All four 30-byte wrappers agree outside the two call displacements.
Each calls the destructor and tests bit zero before conditional free.
The BFME 1 calls reach 0x00880FC0 and operator delete at 0x00881EB0.
Open-BFME-2 e2e99959 Code/GameEngine/Source/Common/TaintManagerImpl.cpp
and BFME2-Rebuild d4b755ce src/Code/Libraries/Source/taintmanager/taintmanager_impl.cpp
both delete the owned grid. Its pointer moves from +12 to +16 in BFME 2.
The BFME 2 ledger and tools/build.py establish the same weak-default
relationship on the donor. The BFME 1 COFF record and retail jump above
establish it locally. Only the scalar owns 0x00881180. The weak name is
resolved inside the object and has no separate global pin.

## Remaining address names

The editor string scans in both builds identify SetExtents on the
implementation. They do not establish its spelling on the separate
forwarder at 0x00880E20. The callback pair at 0x00880E10 and 0x008811B0
and the visit at 0x00880E30 also lack independent names. The transforms
at 0x00880E70, 0x00880EA0 and 0x00880ED0 floor the two coordinates
and round distance up. The lookup at 0x00881500 returns the cell byte
or 0x80. These roles alone do not establish method names.

Neither the game nor the first editor has a direct E8/E9 or absolute
pointer reference to its two standalone cell getters. The member
wrapper at 0x00881C50 has no such retail reference either. Its helper
label establishes the helper alone. The extra BfmeTaintManager view
still serves callers including generated assembly at 0x002310F0.

## Verified scope

The 51 distinct entries from 0x00880DD0 up to 0x00881CA0, end excluded,
cover 3,351 bytes. The 441 intervening and trailing bytes are all INT3.
The four translation units also emit three Region3D members and three
cleanup actions. Their combined 57 rows cover 3,459 bytes. This count
includes the two raw transfer wrappers discussed above. It does not
identify any further unexported routines outside the interval.

The 31-source check includes callers and the files that previously
emitted these rows. tools/reloc_ledger.py matched all 969 anchored rows.
All 639 compiler relocation sites retained their section, kind and target.
The 13 table entries now resolve to the matching methods. In particular
the three Snapshot methods no longer appear as purecall references.
Both global class spellings still refer to VA 0x012ED5C0. GameEngine.cpp
owns the recorded datum. Object verification does not imply a linked build.
