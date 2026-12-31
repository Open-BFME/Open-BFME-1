# Apt source ownership and shared tables

The file evidence comes from the BFME 1 WorldBuilder rows in
`ea_evidence.csv`. The addresses below are BFME 1 retail 1.03 RVAs
unless marked VA. File evidence does not establish a class name.

## Placement

AptRenderingContext.cpp collects the frame push and pop at 008D2B50
and 008D2B80, the lookup at 008D2C10 and the second push and pop at
008D2C80 and 008D2CC0. The character render path 008AC130 calls the
last pair. The display-list pending queue constructor 008BD530 and
insertion 008BD5B0 are both visible to 008BDBB0. The latter is a
retail-run file match and calls both. Splitting the insert from the
caller moved the caller's first relocation from offset 22 to 21.

In AptAnimation.cpp the noinline accessor at 008A0C90 is the
definition visible to 008A1E80. Both original views use 20-byte
entries, pointers at offsets 0 and 4, and capacity at 12B0h.
The caller now causes emission directly. The old address-taking
helper is unnecessary. The ring methods at 008A0610, 008A0890,
008A08F0 and 008A0960 retain the same slot type and wrap rules as
the 008A09D0 removal. The picker at 008BAEA0 keeps its triangle
test and transform helpers in AptInput.cpp. The array string
writer pair stays together, as do the EA string construction and
append paths. All these moves retain their prior decorated names.

## XML constructors

The editor maps 008B38F0 to AptObject/AptXml.cpp. Both 008B38D0
and 008B38F0 call 008B2EF0 with type 21h and install the table
at VA 01136A40. The base at 008B2EF0 passes 8 to 00899F00, writes
the table at VA 011369F0, stores the incoming word at +20h and
clears +24h. The derived constructor stores a nonzero result from
the object at VA 01337820 into that same +20h word.

| Retail table VA | Slots | Observations |
| --- | ---: | --- |
| 01135D68 | 16 | Initial value table at 00899F00. The existing ledger aliases at 00891880 and 008928B0 use their object symbols. |
| 01136058 | 19 | The second store at 00899F00 agrees with the 00899380 destructor and 008D60C0 constructor. Both views use the same override list. |
| 011369F0 | 19 | Changes slots 10, 11, 13 and 14 to 008B2F50, 008B2C60, 008B2F20 and 008B2BC0. |
| 01136A40 | 19 | Changes slots 10, 13 and 14 to 008B3C40, 008B3A10 and 008B3990. |

Compared all 73 COFF entries against retail pointers, following
single-jump table methods to their actual ledger symbols. The call
at 00899F00+8Bh targets 0089C860. The shared state constructor
calls the recorded initialize member directly. This removes the
constructor alias. Keeping the pool append as an inline member
preserves the original 183-byte body. Folding its statements into
the value constructor yielded 175 bytes with different registers.

Open-BFME-2 e2e99959 Code/Libraries/Source/Apt/AptObject/AptXml.cpp
also uses a 21h tag, a virtual call and +20h. BFME2-Rebuild d4b755ce
src/Code/Libraries/Source/Apt/AptObject/AptXml.cpp and
include/Apt/AptXml.h group the node and derived XML object.
These support the relationship. No BFME 2 addresses, class names,
assertions or vtable slots were imported.

## Name comparison

* Rva008A30A0Object::clear remains in AptValue/AptValueVector.cpp.
  Retail 008A30A0 frees the pointer at +8 and clears it. The
  Rva008947A0Owner constructor at 008947A0 initializes a list and
  pending vector. They have separate rows.
* AssetManagerImpl remains the parameter class of 008AC130 in
  AptCharacter.cpp and the defining owner of its 008D2E20 callee.
  Rva00899560Value instead supplies the value header and flag
  initialization in 00899F00. No renderer class was renamed.
* The 008A1460 cleanup still calls Rva008A0E00Owner::remove at
  008A0E00. Gen_008A0690::bfmeIndexOf at 008A0690 searches a
  counted array and returns an index or -1. Both are present.
* The inline bool add in Rva00899560AptValueCtor.cpp still appends
  to a pool. Rva00899560Pool::rva008A30C0 drains it in a loop.
  The latter was already declared in the pool header before this
  pass added the separate addPooled declaration.

See apt-pool-and-display-list.md for the retained notify method
of Q4Base00D35D68 and the value table used by Rva00899560Value.

## String and loader providers

BfmeConv1402.cpp already defined Rva8CD130String as a private
subclass of a local StringBase<char>. The local constructor forwarded
to BfmeStrVKI::bfmeSetVKI at 0089E680, which uses the Apt allocator
pair at VA 01337A30 and empty block at VA 012D5298. The engine's
72-byte StringBase<char> constructor at 00888BC0 in
Libraries/Source/string/StringBase.cpp instead measures the input
and selects ensureUniqueBufferOfSize or releaseBuffer. Giving both
providers the same template name allowed the linker to select the
wrong constructor. The Apt wrapper retains its existing name and
owns its constructor and destructor directly in BfmeConv1402.cpp
and Apt/string/EAString.cpp. The two objects agree on the emitted
19-byte constructor and 22-byte destructor, including relocations.

Moving the string routines into EAString.cpp makes four calls local
(one to ChangeBuffer at 0089E570, two to 0089E680 and one to
0089E2B0). The first allocator slot marked unused in the old file
is now called as allocate. BfmeConv1402.cpp already called that slot
m_unused and still uses only the second slot for deallocation.
EAStringC's search still calls strstr on its character buffer.
Rva008953C0Copy copies object pointers in the 00895F30 vector swap.

AptAnimationPoolData still owns tickIntervalTimers at 008A15F0.
Rva008A1940Holder describes the separate global g_bfmeHolderBU
accessed for timerCapacity. The pool remains the receiver.

AptLoad.cpp now provides the sole 35-byte 00892CA0 cleanup. It calls
the existing decrement at 00894DB0 and bfmeDropB at 008961C0.
The latter call crosses into S3ChildTeardown.cpp after the move.
Removing the visible cleanup definition changed the stack slot at
offset 988 in 00896AF0 from 34h to 20h in a private trial. Keeping
the definition visible and noinline preserves both retail bodies.
The before and after relocation ledgers for the 61 affected rows
agree on all 110 compiler-generated sites.

## Remaining WorldBuilder placements

The WorldBuilder file matches include the tick, playback and shutdown
paths in Apt.cpp. The manager at 00892F00 takes the handle at the
start of each four-byte entry. BfmeTracker4310.h supplies that member.
The shutdown path at 00894A90 still calls AptAnimationPoolData::PreDestroy.
The separate 008A0C20 setter used by 00893410 stores a selection.

In AptAnimation.cpp the two stack headers used by 008A1940 are at
+0 and +30h. The import array at +24h in 008A25C0 has 16-byte entries
with the same slot index at +8 as the named records in 008A12C0.
RefHandle008958D0 already used m_value for its sole pointer in the
008A2130 path. The old m_item view used the same reference operations
at 00894D80 and 00894D90 and the same final drop.

AptInput.cpp now has one slot dispatcher. The 512 entries at +18h,
64 slots at +824h, 64 mirror entries at +928h and 512 secondary
entries at +A2Ch fit without overlap. The route-key macro previously
expanded to bfmeObjDAE. The typed array supplies the same four-byte
keys and the local g_bfmeRouteKeys1282 view in bfmeResolve1281.
The 008BB720 bounds test still calls contains. The bfmePushLP calls
submit events separately.

AptCharacter.cpp retains both R4Word lookups in 008AF650 and the
independent 008AD8F0 method. The former emit unit spelled its
Rva00899770 type through a typedef named AptValue. Using that type
directly avoids a conflict with the class declaring toInteger and
toNumber. In AptActionInterpreter.cpp BfmeStringData3AF0 retains
m_flags at +6. AptStringHeader retains its own m_unknown06.
See apt-interpreter-holder-allocation.md for the two allocation calls.

The color submission path in AptDisplayList.cpp retains Value008BEBF0,
including its v0 slot and the output parameter of bfmeUnpackTwoColors1280.
BfmeObj4310::bfmeDrop instead releases old list entries in 008BDE60.
Rva008C5D70Alloc is the allocation callback. The 008BD230 insert now
shares the list's previous and next links at +54h and +58h. Its
008930C0 lookup caller stays in its own file with its existing cleanup.
See ../attempt_support/apt-display-list-deleting-slot.md for 008BE450.

## Tracker and input calls

The placement queue identifies BfmeTracker4310 as the owner of the
00896390 and 00896470 unit. Its other methods are in Apt. The shutdown
code at 00894A90 consumes this unit's receiver at VA 013377F0.
Rva00896470RefHolderSubmit.cpp moves with that datum. The wb1-run
entries for AptLoad.cpp do not identify the original filename.

BFME2-Rebuild d4b755ce67 src/Code/Libraries/Source/Apt/AptLoad.cpp
at 006D1450 and 006D1520 shows a registration followed by a conditional
update. Open-BFME-2 e2e9995995 Code/GameEngine/Source/Common/Bfme5ThirtyFour.cpp
contains the related tracker loop. BFME 1 independently fixes the calls
and the receiver. The 19-byte 008958B0 and 142-byte 00896470 both
call 00895790 with the key and 1, 3, 2. Their object relocations at
+0Ch and +57h now name the verified 287-byte member in
Rva00893020KeyPairChecks.cpp directly. The old dump binding and linker
alias are unnecessary. No donor class name or full tracker size is assumed.

In AptInput.cpp the two calls in 008BBDB0 at relocation offsets +B5h
and +1BFh both target 008BB1A0. The private inline wrapper had no
independent retail extent. Both calls now use the same declaration
as 008BB720. Across these four units, all 25 function rows verify
and all 133 compiler relocation sites and targets agree before and after.

## Display list constructor and cleanup providers

The 18-byte constructor at 008BD2B0 and the inlined construction at
008BE760 +8Dh both call 008AD3F0 and store VA 01136DD0. The allocator
requests 48 bytes. See 008be760-detail-class-rename.md for the record
identity and 008b06c0-record-lifetime.md for the use of this record.
The WorldBuilder file witness is for 008BE760. Its wb1-run neighbour
alone would not place 008BD2B0. The two identical constructor bodies
had competing tables. The middle slot in the Apt unit used an implicit
deleting destructor. The table from MidVptrOnlyDerivedCtors.cpp points
at the recorded 008BD7B0 instead. AptDisplayList.cpp now owns both
uses and the table. All three COFF slot jumps resolve to the retail
entries 008AC6B0, 008BD7B0 and 008A2C60. The constructor uses the
verified Gen_008AC620 provider instead of the earlier base alias.

The 288-byte 008BE480 releases its string through 008AD330 and global
delete at 00881EB0. Its child at +10h is destroyed through 0089CC70
and freed as 16 bytes. The local BfmeChildB and Gen_uwm_008ad330
destructors emitted extra five-byte jumps under names pinned to the
destinations. Direct calls avoid emitting those jumps. Rva00899F00Base.h
supplies the 16-byte child and includes the state declaration needed
by 008BDE60. The latter still calls 0089C880 then the 008976E0 jump
before freeing the temporary. This route differs from the direct call
at 008BE480 +FDh.

Open-BFME-2 e2e9995995 Code/Libraries/Source/Apt/AptDisplayList.cpp
at 006F8460 shows explicit destruction before a pool free. Its +10h
member and 20-byte release do not establish the BFME 1 size or target.
BFME2-Rebuild d4b755ce67 src/Code/Libraries/Source/Apt/AptDisplayList.cpp
uses list teardown with different record identities. Neither donor
supplies the BFME 1 table or a name for the kind-13 record.
