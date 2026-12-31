# Apt ownership and display list accessors

Addresses below are RVAs in BFME 1 retail 1.03 unless marked VA.

## Interpreter

The retail and editor tables in apt-interpreter-placement.md also agree
at the remaining 22 live slots. The fourteen single-handler files follow
slots 17, 24, 2A, 50, 51, 5C, 5E, 9D, AF, B0, B1, B2, B3 and B8
(hexadecimal). Slot AF had been filed under WWLib.

Slots 29, 31, 32, 35, 36, 37, 3E and 65 select 008C57C0 through
008C5830 at intervals of 0x10. The independent targets and INT3 gaps
distinguish seven one-byte returns and one nine-byte store and return.
Only those eight bodies leave Rva00783360GapBodies.cpp. Its other 37
functions and two constants stay in Common. The 131 nonempty retail
dispatch entries now resolve to 131 distinct rows in the Apt tree.

## Animation pool

The strong WorldBuilder name and direct AptAnimation.cpp file record for
008A15F0 agree with the 00894660 caller. It loads the receiver from VA
013377D8 and passes elapsed time. The 718-byte callee ends with RET 4.
The class name also occurs on PreDestroy at 008A1460, called during
shutdown at 00894A90, and removeFromBIL at 008A0BA0. Both latter
methods use the same pool reached by the client. The layout below comes
from the BFME 1 accesses, independently of the name.

| Pool offset | Witness |
|---|---|
| +14 | PreDestroy and 008C3F10 pass this subobject to 008A0E00. Its count precedes 512 pointers, processed four at a time by remove. |
| +818, +81C | 008A0B00 and 008A0BA0 use a count and pointer to 0x1C-byte entries. PreDestroy releases the first pointer in each entry. |
| +824, +928 | PreDestroy walks two sets of 64 pointers. |
| +122C | PreDestroy passes the tail to the final cleanup. |
| +1230, +1234 | tickIntervalTimers and PreDestroy walk the same 0x20-byte timer slots and reduce the same active count. |

Open-BFME-2 e2e99959 groups these methods in
Code/Libraries/Source/Apt/AptAnimationPoolData.h and
AptAnimationPoolDataBIL.cpp. Its count and list at +10 and +14 do
not match BFME 1. No donor offsets or addresses were transferred.
The header describes the used prefix only. The pool capacity read from
the global at +12A4 lies beyond that prefix.

## Display list

The constructor lifetime proof in 008d2130-round57-native-lifetime.md
places the list at +24 in the sprite counter. At 008D2130 the code saves
the current state, installs a new state, replays frames, restores the old
pointer and passes the replacement to the merge at 008BDE60. The latter
has a direct WorldBuilder file witness for AptDisplayList.cpp and reads
the pointer at offset zero. The caller writes the frame at +4.

- 008BD690 is the complete three-byte MOV EAX,[ECX] and RET.
  The two other calls at 008C4380 and 008C4410 pass the same +24
  subobject and use the result as a pointer.
- 008BD6A0 loads its single stack argument, writes [ECX], and returns
  with RET 4. Both calls in 008D2130 supply a state pointer.

BFME2-Rebuild d4b755ce, include/Apt/AptDisplayList.h, also places a
state pointer at offset zero. Its four-byte handle does not establish
the extent of the BFME 1 structure. Both accessor names retain their
RVAs. The state role is witnessed by the callers, not a recovered EA
spelling.

## Holder virtual table

Retail 00899CB0 stores VA 011360E8 at 00899CEA. The same table is
used by 00899EB0. Apt script construction at 008D60C0 calls the
constructor. Table slots 5 and 6 are 00899D60 and 00899D40. The
former returns true in AL and returns to the caller without popping
arguments. Both table users now refer to the same address-qualified
method. The role of the Boolean result and the EA class name remain
unknown. The existing Rva89ACB0Holder spelling is retained.

## Value table consumers

The first two entries at retail VAs 01135D68, 011360A8, 01136400
and 01136698 point to 008991B0 and 008991E0. These are the reference
count increment and release bodies in Bfme5FiftyFour.cpp and
AptValue.cpp. The deletion slot is 13. Eighteen consumers share the
same sixteen slot declarations. Inline constructor copies use the
existing MSVC 7.1 dllimport forceinline recipe to avoid competing
out-of-line definitions. Private object comparisons checked the
constructor definitions, table relocations and absence of new import
references. The compiler-generated unwind labels were reidentified
with eh_state_pins.py and verified against retail.

The 008D60C0 constructor keeps its original view. Changing its base
destructor changed the body from 414 to 406 bytes and affected its
destructor reference. Neither the class name nor the short table views
elsewhere are resolved by these slot observations.

## Value destruction and slot 13

Retail table VA 01135D68 is the first table installed by the verified
00899560 constructor. tools/eh_info.py on 00892DA0 shows state zero at
00C56CA0 loading the unchanged receiver and jumping to 00891800 after
state one has destroyed a subobject at +0C. The seven-byte cleanup
writes that same base table to [ECX] and returns. Another independent
receiver is documented in rva008b2df0.md. The builtins unwind paths use
the same body. This establishes the cleanup role and table independently
of the generated m() spelling.

| Table VA | Slot 13 RVA | Complete cleanup RVA | Free size |
| --- | --- | --- | --- |
| 011360A8 | 00899670 | 008996A0 | 12 |
| 01136400 | 008A11A0 | 008A11D0 | 12 |
| 01136698 | 008A4C90 | 008A4CC0 | 12 |
| 01137100 | 008CB5C0 | 008CB5F0 | 12 |
| 01137140 | 008CB690 | 008CB6C0 | 12 |
| 01136178 | 0089A110 | 0089A140 | 8 |
| 011361B8 | 0089A280 | 0089A2B0 | 8 |

Each slot target has a direct call at +3, tests the low flag bit,
conditionally passes the size and receiver to VA 01337830, returns
the receiver and pops four bytes. Every cleanup is C7 01 68 5D 13 01 C3
followed by padding. Each relocation must target the base table, even
when several bodies have identical instruction bytes. The first five
complete destructors replace the former out-of-image forwarders.
The complete-destructor views in the constructor unit emit no new
derived tables or deleting destructors. The separate sized-deletion
unit still supplies those entry points.

The last two tables share slots 2, 5 through 10, 12, 14 and 15 with
the base. Their slot 13 calls have different REL32 destinations.
0x0089A110 was filed as ?d_0089a110@@YAXXZ with the object symbol
?destroyAndMaybeDelete@Rva89A110DeletingDestructorThunk@@QAEPAXI@Z.
0x0089A280 was filed as ?dup_0089a280@@YAXXZ with that same object
symbol. Its independent receiver and call to 0089A2B0 establish the
separate ?destroyAndMaybeDelete@Rva0089A280@@QAEPAXI@Z body. Both
names retain the address. The existing 0089A140 destroyBody pin agrees
with the first direct call. The original EA class names are unknown.

Open-BFME-2 e2e99959 Code/Libraries/Source/Apt/AptValue.cpp has
AptValue::~AptValue with a destruction assertion absent from the BFME 1
body. BFME2-Rebuild d4b755ce include/Apt/AptValue.h also has a virtual
destructor. Neither establishes the BFME 1 slot positions, class names
or sizes. The BFME 1 calls and tables above determined the mapping.

## Tracker construction, destruction and ownership

In Apt.cpp the bootstrap stores a 24-byte Rva008947A0Owner at the
tracker pointer VA 013377F8. AptShutdown00894A90.cpp loads it for the
first delete. The ctor at 008947A0 zeroes the head at +0, then two words
at +4 and +8, and sets +C to the inline elements at +10. Its unwind
action 00C56F40 sends the original receiver to ILT 00894790, which
jumps to 00894160. The same list cleanup occurs in state zero of
00894A10 at 00C56FC0. The games' linkers and animation code have
different versions, so the following mapping uses BFME 1 addresses.

* 0x00893E00 (97 bytes) was ??1Gen_t_00894a10_p12cd@@QAE@XZ.
  Its +8 data pointer, two inline handles at +C, conditional free
  at 008939C0 and array destructor identify the 20-byte vector.
  The matched 00896710 empties m_pending by swapping it at 00895F30
  with an identically constructed local and destroying that local
  at 00893E00. This establishes ??1BfmeDropObjectAVector@@QAE@XZ
  independently of our temporary object's old generated name.
  Both array callbacks have recorded DIR32 addresses. The native
  cleanup 00C56E80 belongs to 00893E00, as confirmed by its EH map.
* 0x00894A10 (76 bytes) was
  ??1?$pair@$$CBUGen_t_00894a10_k4@@UGen_t_00894a10_p12cd@@@_STL@@QAE@XZ.
  It destroys the vector on this+4 at 00893E00 before the head at
  00894160. A four-byte key and twelve-byte payload cannot contain
  the two inline handles. BfmeTracker4310::rva00896710 uses m_chain
  at zero and the same vector at +4. The shutdown call on the same
  global and the matching cleanup states establish
  ??1BfmeTracker4310@@QAE@XZ. The generator's original exception
  action remains in its own generated object.
* 0x00894A60 (33 bytes) was ??_GRva00894A60SizedDeleting@@UAEPAXI@Z.
  This wrapper directly calls 00894A10, then conditionally deallocates
  24 bytes. The first word is the head traversed and freed by 00894160,
  initialized to null by 008947A0. Neither constructor nor destructor
  installs a virtual table. There is no table pointer to 00894A60.
  Typed deletion in the verified shutdown caller emits
  ??_GBfmeTracker4310@@QAEPAXI@Z with the two retail relocations.
  The unrelated synthetic table and jump forwarder are removed.

BFME2-Rebuild d4b755ce src/Code/Libraries/Source/Apt/AptLoad.cpp
records BfmeTracker4310 activity at 006D2580. The previous BFME 1
shutdown and tracker-link evidence identifies the shared load paths.
No donor cleanup addresses, sizes or generated pair types were imported.

## XML property allocation and deletion

The 008B2F50 property lookup has a scheduled EH prologue. The handler
operand at +9 is VA 01058BA7. The handler loads FuncInfo VA 01247E18.
The state mapping in attempt_support/20261225-eh-funclet-sweep/index.md
and the native cleanup bytes give these pairs. Addresses below are RVAs.

| Allocation call sites | Failure actions | Size | Delete |
| --- | --- | --- | --- |
| 008B3022 | 00C58AAF | 24h | 008B2B70 |
| 008B31E8, 008B32D6, 008B3405, 008B343C, 008B36D6, 008B3732 | 00C58AE4, 00C58B02, 00C58B2F, 00C58B3E, 00C58B6B, 00C58B7A | 28h | 008B2B10 |

Each action pushes the allocation's exact size and the saved pointer,
calls its delete and pops eight bytes. The two callees have no other
direct retail callers. Both call bfmeRemove on the pointer and invoke
the sized free at VA 01337830 with pointer minus eight and size plus
eight. The second argument is a byte count. The former two-pointer
signatures and the two local jump wrappers could not both describe
these same 34-byte bodies.

* 0x008B2B10 replaces ?Rva008B2B10@@YAXPAD0@Z with
  ??3Rva008B2EF0@@SAXPAXI@Z for the six Rva008B2EF0 allocations.
* 0x008B2B70 replaces ?Rva008B2B70@@YAXPAD0@Z with
  ??3Rva008D5750Object@@SAXPAXI@Z for the Rva008D5750Object allocation.

The ownership scope is limited to these two pairs. The BFME 2 XML
lookup at e2e99959 Code/Libraries/Source/Apt/AptObject/Rva006F1360XmlLookup.cpp
uses a chain block allocator. The allocation pattern is related, but
that implementation does not supply the BFME 1 header or free policy.
See also 008b2f50-native-property-dispatch.md for the caller identity.

For the numeric result path the emitted base and integer tables must
have all sixteen relocations in the same order as the constructor
objects. The four other concrete types have out-of-line constructors.
Their tables at 011367C8, 01137578, 01136D58 and 011369F0 have concrete
slots 3 and 4, unlike the abstract base. Declaring these overrides
permits construction without emitting any competing table for them.

## Registry drain callers

The WorldBuilder file witness for AptValue/AptValueVector.cpp is
recorded in the 008A30C0 provider. Its first pass reads the count at
+4 and pops entries through +8. The 0089BBF0 add path compares that
same count against capacity at +0. The previously named idle flag at
+4 in the stack wrappers is the count. The callers pass the pointer
from VA 01337810 in ECX. Calls in 0089ABC0, 0089BBF0, 008CD130,
008D19C0 and 008D1A50 now use that same declaration and provider.
No idle hook forwarding definition or linker alias is needed.

class_contract.py reports a twelve-byte majority across 63 pool
views. BFME2-Rebuild d4b755ce include/Apt/AptValueVector.h corroborates
the first three offsets but also declares a fourth high-water word.
Only the BFME 1 fields used here are shared. The existing inline
addOrClear and drainPass helpers are still inline in their owners and
do not claim independent retail addresses.

The remaining users at 00894A90 (two calls), 00894660, 008D1B60,
008D1C40, 008D1AE0, 008D1BC0, 008C7BA0, 008CAA70, 008CB350,
008CAE00 and 008BDD70 also call 008A30C0 through that pool pointer.
The sprite rebuild at 008D2130 calls BfmeD1046::bfmeReset1046(0)
on the display list at +24. The reset at 008BDD70 uses the same
AptCIH and dispatch machinery. Its callees include bfmeErase1279
at 0089CC80 and bfmeFind1024 at 0089CEF0. These relationships place
the reset in Apt and let it refer directly to the matched providers.

## Holder table

The retail table at VA 011360E8 ends at entry 15 (01136124).
0089ABC0 separately installs VA 01136128 at 0089ACC6. The next
nineteen words cannot be treated as further holder slots. Slots 0
and 1 target 00899DA0 and 00899DD0. Slot 13 targets 00899E80.
The constructor at 00899CB0 (109 bytes) and its inline copies in
0089ABC0 (4137 bytes) reproduce retail using one shared declaration.
Handler 00C574F3 has a state-zero action at 00C574E0 jumping to
00891800 and another action at 00C574E8 adjusting by +8 before
transferring to 0089CC70. The constructor and the registration
code now share one table definition.

AptTaggedValue remains the holder base and the type used by the
tagged link operations. The old inline constructor in 0089ABC0 also
used AptTaggedValue for the pointer at +18h, but each construction
there passes zero. In contrast the matched constructor in the former
WWVegas/WWLib/Rva89ACB0HolderCtor.cpp and the non-null call in
AptObject/Rva008D60C0Constructor.cpp both use BfmeHeld99CB0.
00899CB0 stores the pointer, tests it and calls slot zero if non-null.
That supports the existing narrow interface. It does not demonstrate
that the held object implements the tagged link operations. The
consolidation retains the original matched constructor signature.

## Native callbacks and the string holder

The object, array and native property lookups at 008B0EE0, 008BA0B0
and 008B3C40 each construct 0x24-byte function objects via 00899FC0.
Their 26, 12 and 4 callback arguments refer to 41 separate retail
bodies. The array join address appears twice. The original declarations
as external char arrays produced data symbols absent from the link.
Each argument now names the matched provider at the exact retail
address. The 008AE600 return type has a struct key, while 008AD750
takes the class-keyed pointer in the same unit. The former reference
therefore spells its exact COFF symbol. Neither provider is renamed.

The AptArray declaration is shared with the existing shift implementation
at 008B9080. class_contract.py measured 44 bytes with fields at 0x20,
0x24 and 0x28 in that implementation. The consumer takes only the static
function address. BFME2-Rebuild d4b755ce src/Code/Libraries/Source/Apt/
AptArray.cpp and open-bfme-2 e2e99959 Code/Libraries/Source/Apt/
AptCharacterObjectMemberLookup.cpp corroborate native property dispatch.
The signatures, callback targets and class layout come from BFME 1.
The compiler renumbered 50 cleanup labels. eh_state_pins.py matched
every one by its unwind state and the scoped build verified all 103
rows across the 41 provider and consumer sources.

At 008B1041 the object lookup pushes VA 01338604 and calls the same
one-pointer string setter 008A9A70 as the holders at 013385D8 and
01338524. Initialization reads one dword at 008C1886 and stores one
at 008C18B0. The cell is zero-filled in mapped .data. add_data_match.py
verified its size and initial contents with the other holders.

## Callback placement

Each of the seven Common units below contained only the callback
bodies referenced by the three lookups. The addresses are BFME 1 RVAs.
All 42 compiled callback DIR32 sites reproduce their retail target
VAs and name the matching provider. This puts the functions in Apt
without recovering a more specific original filename.

| Lookup | Callback RVAs | Moved source |
| --- | --- | --- |
| 008B0EE0 | 008ACF60 | BfmeConv568.cpp |
| 008B0EE0 | 008ACF90 | BfmeConv569.cpp |
| 008B0EE0 | 008AED50 | Rva008AED50NativeCtor.cpp |
| 008B0EE0 | 008AF2B0, 008AF2F0 | Bfme5EightySix.cpp |
| 008BA0B0 | 008B9330 | BfmeConv1234.cpp |
| 008BA0B0 | 008B9780 | BfmeConv1242.cpp |
| 008BA0B0 | 008B99B0 | BfmeConv1233.cpp |

The two callbacks at 008ACF60 and 008ACF90 both call the matched
sprite rebuild at 008D2130. The array sort callback at 008B99B0
retains its four-byte string at VA 012D5978 as described in
012d5978-data-identity.md. add_data_match.py verified the same
owner at the new path.

## Object base cleanup at 00899380

The constructor at 008D60C0 installs VA 01136058 at 008D60FD and the
derived VA 01137770 at 008D6126. The destructor installs 01136058 at
0089939D and restores 01135D68 at 008993CC. The retail constructor
unwind actions at 00C5A840 and 00C5A848 each load ECX from [EBP-10h]
and jump to 00891800 and 00899380 respectively. The separate 00C5A850
action deletes the 1Ch-byte holder. The old virtual destructors occupied
slot zero, which is an increment in retail. The derived 01137770 table
overrides both reference operations with 008D5F40 and 008D6010.

The 00899380 destructor already had a nonvirtual matched name.
Rva00899F00Base.h shares that identity and the 19-slot table between
the two units. The destructor alone established the +8 embedded cleanup
and +18h flag but did not access the final dword. The inlined base
initialization at 008D60C0 writes flags at +1Ch, and derived storage
starts at +20h. This accounts for the previous 28 versus 32 byte
class views. The state is initialized at 0089C860 and torn down via
0089CC70. The constructor now references the matched initializer
directly. The header uses the existing 16-slot value declaration.

Both compiled objects agree on the 16-slot and 19-slot relocation
lists. The 20-slot derived table also resolves to the retail object
symbols, including the final pure slot. The 414-byte and 94-byte
bodies verify together. This relies on the inlined constructor at
008D60C0. It does not resolve other callers such as 008B4630 which
also require a direct external 00899F00 constructor reference.

BFME2-Rebuild d4b755ce src/Code/Libraries/Source/Apt/AptObject/
AptObject.cpp corroborates a flags word at +1Ch and base teardown.
Its empty destructor omits BFME 1's notification and flag clear.
The name, offset checks and unwind targets here rely on BFME 1.

The naming check pairs Q4Base00D35D68 with Rva00899560Value in
the moved destructor and extracted header. Both are address-derived
views. dir32_addresses.csv maps both vftable symbols to 01135D68.
The nonvirtual value destructor at 00891800 owns the table restore
and is the direct target at 00C5A840. Q4Base00D35D68 remains the
declaring class for notify, called by 00899380 at 008993AF.
The shared base uses the established value declaration, preserving
the two provider names and their distinct calls.
