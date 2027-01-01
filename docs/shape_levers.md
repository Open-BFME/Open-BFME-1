# Shape levers: the checklist for "everything matches except..."

## Check standalone and inlined constructor stores together (2027-01-01)

In `BackAwayAndCowerStateMachineCtor.cpp`, VC7.1 with
`/O2 /DNDEBUG /MD /EHsc` and the stringinline shim needs different
orders for the AIBackAwayState table store and the byte at +0x58.
Moving the byte before the table matched the 57-byte constructor but
changed the 308-byte caller at +148. Keeping the original source order
and removing volatile from the table pointer and three ordinary
fields matched both. The compiler moved the table store after +0x58
only in the standalone body. See the [retail and unwind evidence](../targets/game/reverse/identity_evidence/001804b0-ai-back-away-state.md).

## Preserve the order of the Apt stack loads (2026-12-31)

In `game/Libraries/Source/Apt/AptArray.cpp` with MSVC 7.1
`/O2 /DNDEBUG /MD`, sharing the operand stack declaration caused
join (0x008B94F0) and splice (0x008B9A40) to read the count at +0
before the data pointer at +8. Qualifying only the pointer load as
volatile restored the retail order and both byte matches. This is a
local code generation choice. Other handlers use the ordinary view.
See [array verification](../targets/game/reverse/identity_evidence/apt-array-string-merge.md).

## Expose the cell destructor to both array owners (2026-12-31)

In `game/Libraries/Source/taintmanager/TaintSnapshot.cpp`, MSVC 7.1
with `/GX` emitted 84 bytes for the vector deleting destructor at
0x00881390. Its scalar branch set ECX and called the empty destructor.
The same helper in `taintmanager_impl.cpp` used 77 bytes because the
empty definition was visible there. Moving just that definition into
`taintmanager_impl.h` removed the extra seven bytes. Both copies retain
the destructor callback in the array branch. Check every object that
deletes the array, since the ledger owner already matched before the move.
See `targets/game/reverse/identity_evidence/taintmanager-grid.md`.

## Keep both settings pointer loads when naming the frame limiter (2026-12-30)

In `game/GameEngine/Source/Common/GameEngine_execute.cpp` (0x0006BBE0),
replacing the literal flag with its existing bool extern alone produced
945 bytes with VC7.1 `/O2 /GR- /MD /EHsc`. EBX held zero in the prologue
where retail saves the receiver. Changing the assignment from
`useFpsLimit` alone reproduced this difference.

Retail reads the settings pointer at +0x18c and again at +0x19b for
`fastMode`, across the conditional flag store. Read the pointer through
`static_cast<GlobalData *const volatile &>(TheWritableGlobalData)` in the
local layout view. This kept both loads and restored all 959 bytes after
relocation. A const reference alone still gave 945. The pointer declaration
and both fields retain their original types.

Keeping the short-circuit expression directly in the if statement moved
the continuation label and left only 14 float checks. Binding the same
expression to a local const bool before the branch kept the original
continuation label and all 24 float checks with the unchanged ledger.

## A loop keeps the wrong pointer in a register when a callee's inline body is hidden (2026-12-30)

`GeometryInfo::parseGeometryOther` (0x00880780, `game/Libraries/Source/geometry/Geometry.cpp`,
VC7.1 `/O2 /EHs-c-`) builds a local GeometryInfo, takes a reference to its first
shape and reads tokens in a loop. With the GeometryInfo constructors only
declared, the plain loop was 487 bytes: the INI pointer sat in EBP and the shape
reference was spilled. Retail keeps the shape in EBP and reloads the INI pointer.

Measured fix: define the two constructors inline in the header, as retail has
them (their selected copies live in another unit's address range), and leave the
copy constructor to the compiler. The same plain source then gives retail's 468
bytes and 26 relocations. Nothing in the loop changes; the calls stay out of
line. An earlier match forced the same code with a `volatile` reload of the INI
parameter and `extern template` on the vector destructors; neither is needed.

Hypothesis, not tested further: the compiler uses what it can see of a callee's
body when it weighs the locals around the call. Before forcing register choice
in a caller, check whether retail's callee was an inline function whose body
this unit cannot see.

## Put a unit's functions in retail address order before adding `noinline` (2026-12-30)

`game/Libraries/Source/geometry/Geometry.cpp` carried `__declspec(noinline)` on two
GeometryShape members (0x0087ED00, 0x0087ED70) so that
`GeometryInfo::calcBoundingStuff` (0x0087EE60) called them as retail does. After
the file's definitions were sorted into retail address order, all 91 rows still
matched and both markers could be removed with no byte changing. Measured only
on this unit; which earlier ordering made the compiler inline them was not
isolated.

## An empty STLport tag temporary sits in the wrong incoming-argument slot (2026-12-30)

`GeometryInfo::parseAdditionalGeometry` (0x00880020, same unit) was 167 of 168
bytes: `lea edx,[esp+0x40]` against retail's `[esp+0x38]` for the
`__false_type` object `vector::push_back` passes to `_M_insert_overflow`. The
temporary is never written, and the compiler parks it in an incoming-argument
slot.

Measured on this body (stack depth worked out by hand): the tag took the slot of
the argument that had been copied into a local (`store`, through
`GeometryInfo *geom`) and never the slot of an argument read once straight from
the stack (`ini`), whatever the statement order, parameter naming, constructor
form or later uses; about 45 variants. Copying the once-read argument into any
named local (`INI *parser = ini;`, a reference works too) frees its slot and the
tag moves to the first argument, as in retail. An inlined helper taking the
pointer as a parameter does not have this effect; a named local in the function
itself does.

This is the mirror of the saved-esp row in the table below: there an argument is
kept referenced to hold its slot, here it is copied to release it.

## Route small typed writes through the one block writer: `writeBlock(cursor, &value, sizeof(value), limit)` (2026-12-23)

`GameInfoToByteBuffer` (0x0068E090, 1037 B) inlines 18 bounded writes. With a separate body per width
(`*cursor = value`) VC7.1 kept the cursor in one register, stored literals as immediates and shared
one failure exit. Retail gives each write its own `jbe; mov out,in; jmp` exits, a new cursor
register per write, `mov al,0x50` before the limit test, and a stack round trip for the 16-bit
field. All of that is the byte, word and dword writers calling the block writer, whose `memcpy` has
a constant size once inlined. The block writer needs two separate early returns; one combined
condition merges the exits. Earlier drafts forced the round trip with a volatile union and stayed
at 1008 bytes. The matched out-of-line copies (0x0068D5A0 to 0x0068D6A0) cannot tell the two forms
apart, so they are not evidence for the open-coded one.
Measured in `game/GameEngine/Source/GameNetwork/GameInfoToByteBuffer.cpp`.
## A callee that takes the address of a local must be defined in the file, even when its body is large (2026-12-23)

`AudioManager::rva006B9500` (0x006B9500, 1071 B) stores `remove = 1`, then loads and tests a
record field, and passes `&remove` to `process006B9320` (380 B) only in the other branch. With the
callee merely declared, the store came three instructions too early and the frame reused a different
parameter slot for the next temporary. With 0x006B9320's matched body in the same file both closed.
Restructuring the source (inner scopes, `goto`, a named record) fixed one of the two and broke the
other. The same function needed `char ready = (char)info->bfmeReady(); if (!ready)` in place of
testing the call directly: that swaps EBX and EBP for the owner over the whole body.
Measured in `game/GameEngineDevice/Source/MilesAudioDevice/Rva006B9320RequestDispatch.cpp`.

## A call result held in a bool local decides which value is spilled for the whole function (2026-12-23)

`Rva006B66A0AudioOwner::rva006B66A0` (0x006B66A0, 495 B, `/O2 /Ob1 /EHsc`) starts with
`if (!canPlayNow(event)) { ... }`. Written that way VC7.1 spills the owner into a new slot and
keeps the record in EBX (494 B, slot-form EH prologue). `bool available = canPlayNow(event);
if (!available) { ... }` emits the same call and test, but keeps the owner in EBX, spills the
record into the first parameter's slot and gives retail's prologue: EXACT. About 60 earlier
spellings of the statement that showed the last two differing bytes had not moved it.
Measured with the matched source
`game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerRva006B66A0.cpp`.

## Base of a two-arm record window computed after the x87 test: index from the member in each arm, middle record by reference (2026-12-10)

`W3DView::moveAlongWaypointPath` (0x0073CB10, 1540 B, `/DNDEBUG /MD`)
picks three of the 20-byte path records around `curSegment` in each arm of
`if (factor < 0.5f)`. Retail runs `fld/fcomp/fnstsw/test ah,5`, then
`mov eax,[esi+0x2a0]; lea ecx,[eax+eax*4]; lea ecx,[esi+ecx*4]` before the
`jp`, and in each arm takes the middle record's address (`lea eax,[ecx+...]`)
before storing `start.z`. Measured with probe.py, changing only the window:

- a `const Window *w = this + curSegment * 20` view before the test (the
  0.9721 bank): 1540 B, 43 bytes; the base sits ahead of the compare and
  both `lea`/store pairs are swapped;
- `Int seg = cameraPath.curSegment;` before the test, arms on `seg`:
  1540 B, 23 bytes (store pairs fixed, base still ahead of the compare);
- arms written as Open-BFME-2's matched BFME 2 body does, indexing
  `cameraPath.waypoints[cameraPath.curSegment - 1 + k]` and reading the
  middle record through `const Coord3D &cur` (`start.y += cur.y; mid = cur;
  end = cur;`): EXACT, with or without a second reference for the next
  record;
- the same arms without the `cur` reference: 1546 B, 333 bytes.

Measured effect only; the plausible cause is that the arms begin with the
same address computation, which the compiler places once after the status
test. Earlier pointer-local, direct-indexing and declaration-order trials are
listed in `targets/game/reverse/identity_evidence/0073cb10-window-scheduling.md`.
Source:
`game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewMoveAlongWaypointPathBfme.cpp`.

## A POD copy assignment is retail's `movsd` block copy, not element stores (2026-12-11)

`Coord3D::operator=`/`Coord3DBase::operator=` (0x007B9CB0's editor twins at
0x00015DDD and 0x00014F3B, 18 B, engine profile `-O1 -Gy -GR- -EHsc`) and
`IRegion2D::operator=` (0x0001B039, 19 B) copy a 12- or 16-byte aggregate.
Retail is the compiler's own block copy: `push esi; mov esi,[esp+8]; push edi;
mov eax,ecx; mov edi,eax; movsd x3/x4; pop edi; pop esi; ret 4`. Measured with
`worldbuilder.py probe`:

- element stores (`x = that.x; y = that.y; z = that.z;`): 25 B, three `movss`,
  no `edi` push and no `movsd`;
- the same three stores in reverse order: 25 B, same shapes reordered;
- `*(Coord3DBlock *)this = *(const Coord3DBlock *)&that;` with a file-local
  `struct Coord3DBlock { float value[3]; };`: EXACT, and the 16-byte
  `IRegion2DBlock { int value[4]; }` reproduces the `movsd`-quad body.

Measured effect only. The plausible cause is that a same-sized named aggregate
selects the compiler's block-move idiom, which a member-wise assignment never
does even when the members are contiguous and scalar. Sources:
`worldbuilder/Libraries/Source/Math/MathCoord3D.cpp`,
`worldbuilder/Libraries/Source/Math/MathRegion3D.cpp`. A related trap for
template members: a shared length helper (`?stringLength@@YAHPBD@Z`, or the
template form) becomes an authored PROC in a target-owned TU and blocks the row;
`static`, `__forceinline` and template specialization of the helper all still
emit it, so specialize the *member* and take the length inline instead.

## Three-word status rotation (ESI/EDI/EBX): complement in one inline `flip()` with its high-word mask (2026-12-10)

`FireWeaponCollide::shouldFireWeapon` (0x00216690, 139 B, `/DNDEBUG /DWIN32
/D_WINDOWS /MD /EHsc`) copies an 86-bit status mask into three callee-saved
registers. It tests the copy, complements it (`not` x3, `and` high word
`0x3FFFFF`), and tests it again; each test stores the words into one 12-byte
temporary. Retail gives the words ESI/EDI/EBX and spills `this` with no help.
Measured with probe.py:

- `tmp.set(~w0, ~w1, ~w2 & 0x3FFFFF)` (the 2026-10-16 bank): 139 B, 20 bytes
  different, words in EDI/EBX/ESI, and it needed a `volatile` copy of `this`
  (without it `this` takes EBP: 144 B).
- `status.flip(); tmp = status;` with an inline member that complements the
  three words in a loop *and* masks the high word, as STLport's
  `bitset::flip` does (`_M_do_flip` then `_M_do_sanitize`): EXACT, with or
  without the `volatile`, and with `tmp` copy-initialised or assigned.
- The same loop and mask written in the body, or a `flip()` with the loop
  only and the mask in the body: 149 B, 70 bytes. Writing the complement
  straight into `tmp` from `status`: 145 B, 74 bytes.

Measured effect only. The likely cause is that the member keeps the mask
with the complement as one inlined unit, which changes the per-word weights
VC7.1 uses to order the callee-saved registers. Source:
`game/GameEngine/Source/GameLogic/Object/Collide/FireWeaponCollideShouldFireWeapon.cpp`.

## A compare chain's getters set the rotation for everything after it (2026-12-10)

`gameTooltip` 0x0062CFF0 (1656 B) sat at 1657/1656 B, shape 0.992, with 579
differing bytes. Three residues looked unrelated:
- after the hooked exe-CRC call, retail reloads `TheGlobalData` into ECX and
  compares both room words through EAX; ours used EAX, ECX and EDX;
- the `InvalidGameVersion` and `GameInfoMap` fetch blocks swap their
  vtable/sret scratch registers (EDX/EAX against EAX/EDX);
- retail shares one `mov ecx,esi` above the human/AI branch.

Fourteen respellings, plus `rotation_sweep.py` (argument copies), left all
of them unchanged. Writing the test as Zero Hour does fixed every byte:

```cpp
const UnsignedInt exeCRC = room->m_exeCRC;               // 579 bytes off
if (exeCRC != hook(g->seed, g->seed) || room->m_iniCRC != g->m_iniCRC || ...)
if (room->getExeCRC() != hook(g->seed, g->seed) ||       // EXACT
    room->getIniCRC() != g->m_iniCRC || room->get438() != g->m_bd4)
```

The getters are in-class inline `const` members returning by value.

A diagnostic that points at this lever: a named `const GlobalData *gd` local
fixed the downstream blocks, but hoisted the reload above the first compare
(11 bytes off). When a local fixes later blocks but misplaces its own load,
look for the Zero Hour accessor that costs the same rotation step without the
statement. Source:
`game/GameEngine/Source/GameNetwork/GameSpy/LobbyUtilsGameTooltip.cpp`.

## x87 `fcompp` with no `fxch`: unnamed call result on the left, const-reference getter on the right (2026-12-10)

`AIUpdateInterface::update` (0x0027E5A0, 843 B, `/DNDEBUG /MD /EHsc`)
compares a planar distance estimate (a `throw()` call returning float) with a
doubled bounding radius read from a local `GeometryInfo` copy. Retail emits
`call est; fld [geom+0x10]; fadd st0,st0; fcompp; fnstsw ax; test ah,0x41`.
Measured forms:

- `Real d = est(); in = r * 2.0f > d;` (and 24 other named-`d` spellings, an
  inline helper whose parameter receives the call):
  `fcomp st(1)` ... `fstp st(0)`, +2 B.
- `in = d < r * 2.0f;` with `d` named: `fxch st(1); fcompp; test ah,5; jp`.
- `in = r * 2.0f > est();`: the radius sum is spilled across the call.
- `in = est() < r * 2.0f;` with a by-value getter: the compare is right
  (`fcompp`, `test ah,0x41`), but the radius is copied through EDX to a
  frame slot *before* the call, because the copy's address escaped into its
  copy constructor.
- The same with `const Real &getBoundingCircleRadius() const`: retail's
  sequence, with no snapshot. The read happens through the reference after
  the call.

The residue that remained was the frame slots of two `BitFlags<86>`
temporaries (entry and end `setStatus` masks): retail lets the end mask share
the named `Coord3D offset` local's slot. Putting `offset` and the compare in
their own `{ }` block inside the branch gave EXACT. Named masks, block-scoped
masks, `const Coord3D &offset`, and an inline mask helper were all inert.
These are measured effects. The causes (load scheduling around escaped
locals, and the slot packer's ordering of scopes) are hypotheses. Source:
`game/GameEngine/Source/GameLogic/Object/Update/AIUpdateInterfaceUpdate.cpp`.

## Keep an out-of-line STLport member's template visible: retail caches the local list header across it (2026-12-10)

`HordeGarrisonContain::Rva00249820` (0x00249820, 409 B, `/DNDEBUG /MD /EHsc
/D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS`, stlport) builds a local
`list<Object*>` inline, then assigns into it with the out-of-line
`list<Object*>::operator=` (ILT 0x00049382) inside a loop. Retail drops the
inline constructor's zero store of the header pointer and keeps the header in
EDI for the whole body, across the assignment call (`mov edi,eax; mov [edi],edi;
mov [edi+4],edi; mov [esp+0x14],edi`, inner loop `cmp esi,edi`, inline
destructor on EDI). With a declaration-only specialization
`template<> list<Object*>& list<Object*>::operator=(const list<Object*>&);`
the same source keeps the zero store and reloads the header from the frame at
every use: 433 B, 300 differing bytes, wrong frame (`sub esp,8`) and
fs-first EH prologue. Deleting the specialization, so that `_list.c`'s
template body is instantiated in the unit and the call stays out of line,
gives EXACT. Measured effect only; the cause (the optimiser using the visible
callee body when it decides what the call can modify) is a hypothesis. Try it
when a declaration-only specialization was added only to force a call out of
line and the residue is a reloaded or spilled local container header. Source:
`game/GameEngine/Source/GameLogic/Object/Contain/HordeGarrisonContain.cpp`.

## A `BitFlags` test/set and the twin's `set(...)` arguments close a register and frame residue (2026-12-10)

`StructureCollapseUpdate::update` (0x002AE950, 944 B, `/DNDEBUG /MD /EHsc
/D_STLP_USE_STATIC_LIB`, stlport) sat at 945 bytes with EDI and EBX swapped
(module data and object) and the object's model-condition bit 58 folded into
`test eax,0x4000000` / `or eax,0x4000000`. The flags start at object+0x110,
so bit 58 is `0x4000000` in the word at +0x114; retail's name table at VA
0x012A6918 calls it POST_RUBBLE. Retail holds the bit in EAX for both:
`mov eax,0x4000000; test eax,ecx; jne; or ecx,eax`. Two shapes closed it:

- the flag as `if (!flags.test(58)) { flags.set(58); notifyModelConditionChanged(); }`
  over a `BitFlags<304>` view whose `test`/`set` forward to the STLport
  `bitset`, as Zero Hour's `BitFlags.h` does. The bank records that a masked
  write on a plain word folded the constant with a bare literal or a named
  constant, and that an inline helper taking the bit as a run-time argument
  kept the bit in a register but split the test into
  `mov ecx,eax; shr ecx,0x1a; test cl,1`. This change alone also fixed the
  EDI/EBX swap: 945 B, 286 bytes, shape 0.983 became 944 B, 47 bytes, shape
  1.000. The same test/set inside an in-class `Object` helper stayed out of
  line (a push of the bit index and a call). These trials used a view that put
  the flags at +0x114 and tested bit 26, the same word and mask; the landed
  layout (flags at +0x110 as object.h checks, bit 58) also probes exact;
- the shudder filled by one `set(x, y, z)` call and then `add(&origin)`, as
  Zero Hour's `shudder.Set(...)` fills it, instead of member-wise assignments.
  The right-to-left arguments park the random result for y in its own slot,
  which gives retail's 0x74 frame instead of 0x70. Collapsing branch alone:
  47 bytes to 8; both branches: exact. `Coord3D` member functions and static
  helpers over the canonical `Lib/Coord3D.h` measured the same; the landed
  source uses the helpers (`class_gate` refuses a private `Coord3D`).

Measured effect only. Source:
`game/GameEngine/Source/GameLogic/Object/Update/StructureCollapseUpdateUpdateThunk.cpp`.

## Regalloc and slot residues: restore the twin's statement shape (2026-12-10)

`InGameUI::postDraw` (0x004469F0, 3333 B) sat at 35 bytes for nine sessions:
the message-loop x/y on EBX/EBP swapped, the superweapon `startX` and list
cursor on each other's slots, and the named-timer coordinates on fresh slots
where retail reuses the dead `bottomMargin`/`mapIt` slots. Declaration orders,
scopes of single locals, accessor spellings and compiler flags had all failed.
The bank had tidied three Zero Hour statements; restoring them as GeneralsMD
writes them closed it (VC7.1, `/DNDEBUG /MD /EHsc`, STLport, probe.py):

- one block-scoped `startX`/`startY` pair per timer section instead of one
  function-scope pair shared by both;
- the three-way draw `if (isReady) { if (flash) {...} else {...} } else {...}`
  instead of `if (isReady && flash) {...} else {...}`; the two identical
  branches merge in the output, so the size does not change;
- `GameFont *font = ds->getFont(); y += font->height;` instead of
  `y += ds->getFont()->height;`.

Shared pair with the two-way test: 35 bytes. Block-scoped pairs alone: 57.
Three branches alone: 39. Both: 7, only the x/y register swap. All three:
exact. Comment padding (2-240 KB), local renames and 37-1500 dummy
declarations left the 35-byte bank unchanged, so here the allocation followed
the statements, not the unit's size or symbol table. Before chasing a frame or
register residue in a body with a Zero Hour twin, diff the bank's statement
shapes against the twin. Likely cause, not measured: merged branches, shared
locals and folded temporaries change the per-variable weights VC7.1 uses to
order slots and registers.
Source: `game/GameEngine/Source/GameClient/InGameUIPostDraw.cpp` (aeb244e34).

## STLport `bitset` views give retail's OR chain on global flag words (2026-12-10)

`GiantBirdAIUpdate::GiantBirdAIUpdate` (0x002C2430, 418 B, `/DNDEBUG /MD /EHsc
/D_STLP_USE_STATIC_LIB`, stlport) ORs bits into five 32-bit globals. Retail
keeps the first word in EAX and builds every other word in ECX as
`mov ecx,[w1]; or ecx,eax; or ecx,4; mov [w1],ecx`, with the `[w0]` store
sunk below the next load. Plain spellings over named globals all compile to
the same 422 B with 136 bytes different: int or unsigned words, array
elements, struct fields, pointer casts, a hand-written class with inline
`set`, compound or split statements. They compute `bits | 4` first through a
copy (`mov edx,eax; or edx,4; or ecx,edx`). Absolute-address macros gave
retail's grouping but one scratch register off (25 bytes) and no relocations.
The exact body views each word as `_STL::bitset<32>` and writes the updates as
`set(bit)` and `operator|=` calls in source order:
`w0.set(3); w0.set(5); w1 |= w0; w1.set(2); ...`. Order matters: `set(bit)`
before `|= w0` swaps the two ORs (17 bytes). `BitFlags<16>` gives the same
bytes. Measured effect only. The likely cause is that each inlined bitset
member stays a separate read-modify-write of the word, which the optimiser
does not regroup. Source:
`game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdateCtorThunk.cpp`.

## `inline` -> `static` retires a TU-local free function's duplicate COMDAT (2026-12-03)

Symptom: a TU writes its own `inline bool operator==(const AsciiString &, const
AsciiString &)` (or any other free function) beside a private class view whose
`str()`/`compare()` it needs. The call sites inline the body, and cl.exe *also*
emits a COMDAT under the real mangled name, so the census charges the TU with a
duplicate of the body another source owns (`??8@YA_NABVAsciiString@@0@Z`: 100
objects, 11 distinct bodies, 62 charged).

Lever: `inline` -> `static`. Internal linkage means no COMDAT is emitted for the
byproduct copy; the call sites still inline exactly the same instructions, so
every row stays byte-identical. Measured on 81 TUs at once (GameEngine finder /
hash TUs 1/1-12/12, WWLib hash-resize TUs 24/24): each TU keeps all its rows,
`link_check.py CameraMarkerListFind.cpp` loses its `duplicate ??8@...` line, and
`RvaHashFindAsciiString.cpp` goes 1 -> 0 duplicate lines with 24/24 rows.

Three shapes refuse it, all measured: a TU that also *declares* the function
(`inline bool operator==(...);` above the definition) gets C2375 (different
linkage) until the declaration is reconciled; a `_Rb_tree::insert_unique` row
reordered when the operator lost external linkage (UpgradePairTreeWideInsert
Unique.cpp, reverted); and a body reached through a reference header (the
`??M@`/`?removeLastChar@UnicodeString@@` families come from
`inputs/reference/shims/*/Common/AsciiString.h`, which is a shim edit and
therefore a full gate).

Same test for a file-scope helper that *is* meant to be per-TU:
`?SetLobbyAttemptHostJoin@@YAX_N@Z` is rowed in WOLLobbyMenu.cpp, and two sibling
TUs spelled it `inline`, so both became `static` (7/7 and 5/5 rows kept, the
duplicate line gone).

## An in-class stand-in keeps its instructions but loses the retail name (2026-12-03)

Symptom: a private view implements a retail member in class
(`void clearModelConditionState(ModelConditionFlagType bit) { ... }`), so the
object defines `?clearModelConditionState@Object@@QAEXW4ModelConditionFlagType@@@Z`
beside the rowed body. Deleting the definition changes the unit's code (measured:
pulling LANDisplayGameList's `operator=(const WideChar*)` moved the row), so do
not delete it.

Lever: rename the member and every in-TU call site (`getLANSlot` ->
`getLANSlotLocal`, `setSeed` -> `setSeedViaILT`, `setState` -> `setStateLocal`).
The bodies, their inlining and every other instruction are untouched; only the
local mangled name changes, so one body keeps one name. Measured:
GameInfoParseOptions.cpp goes from 7 duplicate lines to 1 by renaming five
GameSlot stand-ins (4/4 rows), GenerateGameSpyGameResultsPacket.cpp to 0
(`getGameSpySlot`, 4/4), LanGameOptionsMenu_StartPressed.cpp to 0 (`getLANSlot`,
1/1). Name the replacement descriptively -- `tools/name_regression.py` refuses
`bfme*` as a converter placeholder, so the `bfmeGetSlotBounded` spelling needs a
`name_corrections.json` entry instead.

## Un-odr-use a non-retail inline COMDAT instead of swapping its header (2026-12-02)

Symptom: a unit compiles every ledger row exactly, yet its object defines a
COMDAT retail cannot have, e.g. `??4AsciiString@@QAEAAV0@ABV0@@Z` as Zero
Hour's 61-byte body (its inline `set` expanded: `InterlockedDecrement` +
`freeBytes`) where retail's is 19 bytes at 0x0005C500 and calls `?set@` out of
line. Ordinary asciistring shims cannot fix it: `asciistring_outofline` removes
the copy-assignment *and* unsets the C-string constructor and `releaseBuffer`,
which changes the by-value `AsciiString` frame layout, so the unit's unwind
funclets stop matching (measured: ReplayMenu `uw_00c3318d` wants
`lea ecx,[ebp-0x2e0]`, the shim build puts the temporary at `[ebp-0x2ec]`;
Player `uw_00c30026` swaps its two slots and merges two funclets).

Lever: an inline member is only *emitted* because the unit odr-uses it, so
remove the odr-use instead of the definition. AsciiString's retail
copy-assignment is exactly `{ set(stringSrc); return *this; }`, so spelling
`a = b;` as `a.set(b);` is the same code at the call site (the discarded return
value and the empty `validate()` cost nothing) and the COMDAT disappears with
no other row moving.

Find the sites without guessing: temporarily route the TU through
`/Iinputs/reference/shims/asciistring_outofline` (which leaves the member
declared only), compile once, and read the relocations that bind
`??4AsciiString@@QAEAAV0@ABV0@@Z` (`build/findrefs.py <source> <symbol>`); each
relocation names the enclosing function. Revert the shim, rewrite those sites,
recompile, and confirm the symbol is absent from the object before running the
gate.

Sites that live in a reference header are unfixable this way and keep the unit
blocked: `setTemplateName` in Zero Hour's `SidesList.h` (Player.cpp),
`PlayerInfo`/`setLadderIP` (WOLLobbyMenu.cpp), the STL `__copy` instantiations
over `vector<AsciiString>` (ModuleFactory.cpp, GameAudio.cpp), the
W3DModelDraw/GameState header inline assignments, and ScriptActions.cpp, whose
`copyConstructStringBaseArg` use no existing shim can compile. Measured: an
unrelated `$L`-pinned EH row can also move when such a rewrite lands (AIUpdate
`?Rva00C102B0Cleanup@@YAXXZ`, baseline OK 63/63, FAIL 1/63 after the rewrite),
so re-run the scoped gate on every TU you touch.

The char* overload `??4AsciiString@@QAEAAV0@PBD@Z` has the same problem: retail's
body is 59 bytes at 0x00062040 (inline strlen plus a two-argument set), the
header's inline member compiles to a 19-byte `call set(const char*)` wrapper,
and `s = <char*>` / `s = "literal"` / `s = 0` all odr-use it. Spelling those as
`s.set(<char*>)` removes it too; `set(0)` for a null pointer constant is
unambiguous because the literal null pointer prefers `const char*`.

Landed: ReplayMenu.cpp (3 + 1 sites), W3DTreeBuffer.cpp (2), BridgeBehavior.cpp
(7), CommandLine.cpp (1), INIMapCache.cpp (1), LadderDefs.cpp (2), MapUtil.cpp
(3), WOLLobbyMenu.cpp (2), GameState.cpp (3), Player.cpp (4).

## Biased EBP frames: `lea ebp,[esp-X]` is a layout decision, not a flag (2026-11-17)

Symptom: retail opens `push ebp; [mov eax,N;] lea ebp,[esp-X]` and closes
`add ebp,X; leave`; ours has `mov ebp,esp` and every EBP displacement is off by
X. Measured on MSVC 13.10.3077 `/O1 /G6`: X is always 0x78-4*declared_args, and
the frame is biased when at least three references hit frame SLOTS whose base,
plus 4 per unreferenced argument, lies in [-0x80-X, -0x81]. Only slot bases
count (element displacements do not), a base of exactly -0x80 is already near,
and a struct or union slot with exactly three references also needs a fourth or
two distinct referenced arguments. The rule held for 2330 `/FAsc`-checked micro
functions (`attempt_support/dxerr9-summer2003/tracea-bias-model-20261117.md`,
repro `tracea-bias-model-micro.cpp.txt`, checker `tracea-bias-validate.py.txt`).
No flag, pragma or declaration order changes it. When retail's own layout gives
no such slot, check the object's `@comp.id`: dxerr9/d3dx9 members are 13.00.9178,
which biased such frames. Biased `__chkstk` frames from 13.10 already have
retail's prologue order.

**Landed lever (DXTraceA, 0x00AFD388, 374 B):** since only the slot base counts,
keep the hot buffer's address and lower its slot's base. The 128-byte line text
lives at `lineSlot + 4` of a `char lineSlot[4 + 128]` (spelled
`char* const strBufferLine = lineSlot + 4;`): it is still emitted at
`[ebp-0x80]`, its three references hit a slot based at -0x84, and the frame is
biased by 0x64. The buffer below was declared four bytes shorter (`[256]`, still
passed 260) so every other address stayed retail's. Plain body 369 B unbiased;
with the lever EXACT 374/374, 22 relocations
(`game/Libraries/Source/DirectX/dxtracea.cpp`, e599927f1). Equivalent object, worse
source: a never-written array packs end-aligned into the hot buffer's slot
(`long q[33]` beside the line buffer), but its one read costs an instruction
unless it aliases an argument out of bounds (the first landing, 87bbdd2a2,
returned `q[37]`, the `hr` slot). A struct does not do the same job: references
to an address-taken struct member needed six, not three, in the round-3 micro.
Use the lever only when the `@comp.id` explains the bias and the buffer below the
slot can give up the slot's extra bytes, and say in the source that it is a
layout device.

## TU declaration lines can be real diagnostic-argument codegen (2026-11-12)

Adding10 declaration lines in ParticleSys changed29 actual PUSH `__LINE__`
arguments, not merely local-label hashes. In WOLQuickMatchMenu a single
canonical member declaration instead replaces blank72: all2499 line positions
and random-call lines1938/1972 stay unchanged. All464 retained runtime-section
bodies then remain identical (SafeSEH indexes/checksum and section emission
order are separately accounted for). Measured MSVC7.1 13.10.3077 `/O2 /MD
/EHsc`; see `identity_evidence/20261112-bool-vector-emission-owner.md`. This
preserves a known source context, not proof of unverified native line constants.

## A global STL linkage flag can hide a large COMDAT side effect (2026-11-11)

TunnelTracker's imported68-byte Object-list base destructor became native66B
under `_STLP_USE_STATIC_LIB`, and all42 rowed callers still matched—but the
flag also emitted542 unrelated COMDATs. Reject that as a narrow provider fix.
A declaration-only `_List_base<Object*,allocator<Object*> >::~_List_base()`
suppressed the wrong imported copy with zero added COMDATs and kept the
original allocator/consumer context. Compare the complete definition/undefined/
COMDAT footprint, not only the repaired helper or matched caller rows. Measured
with MSVC7.1 13.10.3077 `/O2 /MD /EHsc`, unchanged canonical66B OpenContain
provider, native pointer/size bucket allocator82E5F0. See
`identity_evidence/20261111-object-list-base-contract.md`.

## Canonical type adoption can masquerade as changed array cleanup (2026-11-11)

After MilesAudioManager's opaque12-byte array became the independently proven
`set<AsciiString>[3]`, its1550-byte constructor and1256-byte destructor still
matched, but two24-byte cleanup rows appeared to call unrelated list destructors
or destroy the wrong array. Their old `$L` names still existed and named other
actions. Native unwind-map owner/state anchoring with `eh_state_pins.py --fix`
repointed all12 cleanup labels (final ordinal shift11), recovering every row
without new callee pins. A private destructor-specialization removal control
preserved all495 nondebug sections: the declaration had no lowering effect
and was removed. Do not infer changed teardown from a stale label's bytes.
Constructor specialization was independently rejected because it suppressed
the required inline set initialization at+64. Measured with MSVC7.1 13.10.3077,
`/O2 /MD /EHsc`, static STLport and `_STLP_NO_EXCEPTIONS`; normal provider/consumer
gate228/228. See `identity_evidence/20261111-miles-ascii-set-constructor.md` and
`game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerConstructor.cpp`.

## One-bit bit-fields move a loop count from EBX to EBP (2026-11-04)

The two 146-byte PathfindCellInfo list walks at 0x003F6F60 and 0x003F7020
(MSVC 7.1 `/O2 /DNDEBUG /MD /EHsc`) were stuck at 5 bytes: the walk count
sat in EBX where retail keeps it in EBP and never touches EBX. More than 60
spellings and 15 flag sets had no effect, including loop forms, count types,
helper visibility and byte-typed locals. The fix was the record's type, not
the walk. Declare its +0x24 flags as one-bit bit-fields
(`unsigned int lo:3; unsigned int m_open:1; unsigned int m_closed:1; ...`),
then write the clear as `cur->m_closed = 0` and the test as
`!info->m_open && !info->m_closed`. The instruction bytes are the same as the
`&= ~0x10` and `& 0x18` mask forms (`and ecx,0xffffffef`,
`test byte ptr [ecx+0x24],0x18`), and the count then lands in EBP. A second
change put the prologue in order: test the `void *` parameter before casting
it (`if (p == 0) return 0; T *list = (T *)p;`). That gives retail's
`push edi; mov edi,[esp+8]` where the cast-first form loads EAX. Measured
effect only. The likely cause is that the allocator ranks EBX by byte-register
demand. Bit-field reads and writes are scored as such, and mask arithmetic is
not. This has not been tested elsewhere. Source:
`game/GameEngine/Source/GameLogic/AI/PathfindCellReleaseLists.cpp`.

## Argument temporaries: ECX/EDX order and slot reuse (2026-11-04)

`W3DShaderManagerStartRenderToTextureShim::start` (0x007171F0, 445 B,
`/DNDEBUG /MD`). Retail loads the opacity global into EDX and takes the blit's
`(1,1)` scale address with `lea ecx,[esp+4]`. Filling a union slot before the
call (alpha first or stores first, about 30 spellings) always swapped the two
registers. Building the scale as a temporary in the argument list fixed the
registers (`ViewportScale(1.0f, 1.0f)` with an `operator Coord2D *()`,
because the pinned callee takes `Coord2D *`). The temporary then landed 8
bytes too high. Putting the earlier `ShaderClass shader` local (passed by
reference to `Set_Shader`) in its own `{ }` block let the temporary reuse the
shader's slot at -0x14. Passing the opacity through an inline getter call
inside the `Clear` arguments keeps retail's stack copy of the float, which a
named local loses. Source:
`game/GameEngineDevice/Source/W3DDevice/GameClient/W3DShaderManagerStartRenderToTexture.cpp`.

## A list-head register exchange fixed by a named count local (2026-11-04)

`Rva00694570::run` (0x00694570, 315 B, MSVC 7.1 `/O2 /Ob2 /EHsc`, STLport
node allocator) takes the first entry of a `list<T*>`. Retail loads the
sentinel into ECX and the first node into EAX
(`mov ecx,[edi]; mov eax,[ecx]; cmp eax,ecx; ... mov esi,[eax+8]`). With
`it != end()`, `end() != it` or `!empty()`, VC7.1 loads the sentinel into EAX
every time, which leaves 3 or 4 bytes wrong. More than 40 spellings across
sessions did not change this. The fix was a later statement: read the entry's
use count into a named local before testing it
(`int count = selected->m_count; if (count == 0) ...` instead of
`if (!selected->m_count)`), with `it = begin(); if (it != end())`. The result
was exact. Neither `volatile` nor `register` is needed. Measured effect: the
named local moves the allocator's choice for the iterator's node load several
instructions earlier. The cause is not known. The spelling was carried from
Open-BFME-2 `AudioFileCacheLoader.cpp` (`rva000A8437`). Source:
`game/GameEngineDevice/Source/MilesAudioDevice/Rva00694570AudioWorkerRun.cpp`.

## Head-tested found loop and an uncached element address (2026-11-02)

`Rva0061A0F0Owner::rva0061A0F0` (0x0061A0F0, 213 B, MSVC 7.1 `/DNDEBUG /MD
/EHsc`) walks a vector of 0x24-byte records until the first one whose flag
byte is clear. Retail keeps the loop head-tested (`xor cl,cl; xor esi,esi;
test cl,cl; jne exit`, back-edge `jmp` to the test) and reads the flag as
`mov dl,[esi+eax+0x18]`, then recomputes `lea ecx,[esi+eax]` for the getter's
receiver. `for (i = 0; !found; ++i)` and every while/continue/goto form rotate
the loop (219 B, 90 diffs). A foldable first term,
`bool searching = true; ... searching && !found`, keeps the head test (211 B,
81 diffs; same lever as Path::computePointOnPath, s512). With the record
pointer CSE'd (`m_entries[i]` on a raw pointer or an inline `operator[]`) the
receiver stays live in ECX and this/index/flag take ESI/EDI/AL. Spelling each
use `m_entries.begin()[i]` (inline `begin()` on a vector view at +0x9C) gave
the exact body: the address is recomputed per use and the allocation follows.
Source: `game/GameEngine/Source/GameLogic/LivingWorld/Rva0061A0F0Dispatch.cpp`,
handoff `targets/game/reverse/attempt_support/0061a0f0-unrotated-loop-20261102.md`.

## By-value owning handle built from a returned handle: auto_ptr_ref transfer (2026-11-02)

`ControlBar::bfmeShowDN` (0x004C15D0, 678 B, MSVC 7.1 `/DNDEBUG /DWIN32 /MD
/EHsc`) passes a clone handle returned by value into the by-value parameter of
the matched `Rva004C1510Handle::operator=` (0x004C1510). Retail builds the
argument as `mov ecx,[eax]; push ecx; mov edx,esp; mov dword [eax],0;
mov [edx],ecx` (pointer in ECX, argument slot in EDX, source cleared before the
store). A converting constructor `Handle(Other &o) : m_ptr(o.release())`, and
about twenty member/template/body-assign/conversion-operator spellings, give
the swapped registers (3 bytes). The STLport `auto_ptr_ref` shape matches:
the source handle gets `operator Ref() { return Ref(*this, get()); }`, the ref
holds `Other &m_r; T *const m_p` with `release() const { m_r.m_ptr = 0; return
m_p; }`, the destination has `Handle(Ref r) { m_ptr = r.release(); }`, and the
call is spelled `dst = Handle(src->clone());` (two user conversions need the
explicit constructor). Measured effect: the pointer load moves before the
argument-slot materialisation. Hypothesis: the value is captured when the ref
is built, before the inlined constructor's `this` exists. Same session the
global at VA 0x012F368C had to be a file static of the unit holding all four
bodies that reference it (Zero Hour's `theAnimateWindowManager`); an extern
leaves 13 bytes. Source: `game/GameEngine/Source/GameClient/GUI/GUICallbacks/
ControlBarPopupDescription.cpp`, evidence
`targets/game/reverse/identity_evidence/20261102-004c15d0-popup-unit.md`.
Not transferable as-is to a by-value STLport list iterator argument
(0x006ADAE0: building the iterator from its node pointer stays at 7 bytes).

## Keep a TU-specific FP operation out of a shared COMDAT (2026-10-31)

`MemberMotion00230BF0.cpp` needs a local x/z/y squared-distance sum under
MSVC 7.1 `/O2 /DNDEBUG /MD`. Its inlined expression matches all 1,020 native
caller bytes, but its external `Coord3D::length` copy does not match the
existing 33-byte x/y/z provider at `000B6CA0`. `__forceinline` alone leaves
all 47 definitions unchanged. Expand the three-step sum into a local float
at the sole call site and remove this TU's method definition: all 46 retained
code bodies/relocations stay identical, only the wrong debug-referenced copy
disappears, and the real provider remains exact. No shared-header or flag
change is needed. This observation is specific to the witnessed inline
operation; it does not establish general FP reassociation equivalence.
See `targets/game/reverse/attempt_support/member-motion-length-emitter-20261031.md`.

At RVA 00793260, an empty default constructor on the four local ICoord2D
views fixes the progress register home in the 553-byte draw callback.
Restore the native enabled-color assignment order at the same time: the
POD bank's reversed barBorder/barColor order was an obsolete workaround.
Size construction alone restores the full body except one LEA SIB byte;
constructing all four coordinates makes the canonical home-TU bank exact.
This recovery remains banked because another callback prevents the home
file from linking. See identity_evidence/00793260-empty-coordinate.md.

At `0x007CCF50`, the 3931-byte road shader bank differed in seven stack
operands: shroud return storage and the last diagnostic string. Expose the
actual noinline 29-byte `W3DShroud::getShroudTexture` counted-member return and
scope `blendVector` with its pixel-constant call. Neither change works alone;
together they reproduce every byte and all 18 unwind receiver offsets,
including state 17 at EBP-0x1F4. See
`identity_evidence/007ccf50-road-shader.md` for the verified combination.

Run `python3 tools/probe.py <file.cpp> "<symbol>" 0x<RVA>` first: it compiles, diffs against retail with relocations masked, and prints the symptom row below with its lever.

Read this before banking a near-miss. Each lever below turned a 0.9+ partial into
a byte-exact landing on 2026-09-02. Each row states its own mechanism.

| Symptom in the byte diff | Lever |
|---|---|
| Halving a narrow unsigned field: retail `shr eax,1`, ours `cdq; sub eax,edx; sar eax,1`, often with the following `-1` folded into a `lea` | Read the field directly in the expression (`unsigned grown = m_data->capacity + m_data->capacity / 2;`) so the `unsigned short` promotion keeps the division unsigned; binding it to a `const int` local first makes it signed. Apply the `-1` at the comparison (`if ((int)grown - 1 > newLen) newLen = (int)grown - 1;`) rather than in the accumulator, which kept retail's register choice. Landed both `StringBase<T>::ensureUniqueBufferOfSize` instantiations (0x008879D0, 0x00888260) on 2026-09-27. |
| Retail zero-extends a narrow field with `xor edx,edx` then `mov dx,word ptr [m]` (or `mov dl`) and later stores or tests the full register, while ours emits one `movzx` and is two bytes short | Look for a narrow LOCAL that lives in memory. At `0x000CFF80` four sessions widened the field (casts, `/G5`-`/G7`, `/O1`, bit-fields) and all got `movzx`; the exact spelling was `unsigned short key = input->key; list.erase(&key);` -- a short local whose address is taken, which VC7.1 loads narrow and stores as a dword into the dead parameter slot. `bfmeInsertMask` at `0x00373E30` shows the same shape for a short loop variable kept both in `di` and on the stack. A byte pushed straight to a call (`0x0033C9E0`, `0x00751970`) takes the same form when the callee's PARAMETER is `unsigned char`; a `bool` or `int` parameter gives `movzx` or a different body (exact in `game/GameEngine/Source/GameLogic/ScriptEngine/Rva0033C9E0ScriptFlagSync.cpp`). |
| Every byte matches except that a hard-coded global address and the displacements reading through it are all shifted by a constant | Stop writing the address as a numeric literal. A literal is a plain immediate the byte gate has to reproduce exactly, and MSVC 7.1 is free to re-base it: it normalises a cursor to the LOWEST offset the loop reads, so `p = (T *)0x01303808 + 1` with `p[-1]` comes back as base `0x01303808` with `[edi]`, and no spelling of the initialiser (`+1`, `&buf[1]`, a struct field, a volatile pointee, a second pointer for the negative access, inline asm) moves it. Declare the global as an `extern` array instead: both references become DIR32 sites the patcher fills from retail, so the absolute values stop mattering and only the displacements have to agree -- and `verify_dir32_consistency` still proves the two sites name one object, because it subtracts each site's addend. Then address the buffer from its own base with non-negative indices and let the compiler pick the cursor; the assignment ORDER of the loads is the remaining lever (here `r`, `g`, `b` for a BGRA row). Landed `WorldHeightMap::readTiles` 0x00747100 (614 B) on 2026-09-22 after eight sessions had blocked on the literal. |
| Two call arguments have the same stack address, but a repeated output pointer emits `mov` where retail uses a second `lea` | Decode the callee before treating both arguments as output pointers. At `0x00585CF0`, the four-argument helper is STLport `__find`: a pointer range, a value reference, and an empty iterator tag. Native `std::find` lets the empty tag share the value home and reproduces both address computations, landing 90 bytes on the first probe after the 88-byte fake-output model resisted repeated alias and flag changes. The independently decoded callee at `0x005853B0` is a four-element unrolled equality search, not a calculation with two outputs. |
| An empty three-word by-value temporary matches except retail clears EDX while the reconstruction clears ECX | Verify the callee receiver as well as its stack arguments. At `0x000BE410`, the bank modeled a stdcall free function and an opaque three-word value. Independent decoding of `0x000BE300` proved a thiscall resize taking an unsigned count and a native `ScienceVec` by value (`ret 16`); ECX must remain the receiver. The native member wrapper matched all 34 bytes on its first probe. The apparent zero-register residue was a wrong ABI, not evidence that the allocator needed forcing. |
| A complete grid scan is seven bytes short and keeps newly stored coordinates in registers instead of reloading the pair | Express the final pair comparison through an inline `operator!=(const ICoord2D &, const ICoord2D &)` rather than two scalar member comparisons. At 0x003D86E0 the complete scalar model was 471/478 bytes with 158 differing bytes; the coordinate operator reproduced all 478 bytes, including the prologue, induction variables, and final reloads. The result also held with the existing TerrainLogic header and its coordinate types. This is a measured source-shape lever, not evidence for an otherwise unproven class identity. |
| A ring scan nearly matches but manual stride counters and repeated guards change initialization, stack slots, and loop branches | Express the native induction: subtract `4 * delta + 2` from the budget, use two loops of `count = delta; count > 0; --count`, then two inclusive loops of `count = 0; count <= delta; ++count`, and advance `delta += 2`. VC7.1 derives the stride counter and the otherwise puzzling repeated sign guards. At 0x003F5340 this reproduced all 527 bytes; manually spelling the stride and guards had left 382 differing bytes. Recheck the algorithm first: this instance returns after the first ring with a successful closest-cell test. Do not introduce volatile counters to imitate the derived stores. |
| Allocating a record and then calling an initializer leaves a parser short, with a smaller frame and missing construction cleanup | Verify whether the initializer is really a constructor: its own stores/base calls, return-this ABI, and the caller’s allocation/unwind path must agree. Then use an actual `new T(args)` expression. At 0x000941D0, splitting allocation from initialization gave 216 bytes; declaring an address-derived constructor taking `const AsciiString&` and using `Register(ini, AsciiString(name), new T(name, value))` kept both string temporaries alive through registration and reproduced 233 bytes. A `void*` parameter suppressed the implicit string temporary and remained 221 bytes. The constructor is pinned at its independently decoded body 0x000947F0 (called through ILT 0x0003D30C); byte shape alone did not justify it. |
| A script seconds-to-counter arm calls `__ftol2` or changes its frame under `/QIfist`, while retail stores a float then reloads it with `fld; fistp` | Preserve the named float temporary after imported `bfmeMathVE(double)` and use the two-instruction `fast_float2long_round` helper in `ScriptEngineExecuteActions.cpp`. This is a proven x87 codegen blocker, not permission to lift a body. At 0x00346560 it landed the 1118-byte dispatcher. The 1632-byte COFF section also contains alignment and jump tables: all 36 pointer entries and the remaining tail bytes were independently compared with retail; the ledger claims only the executable body. Derive switch case values from the retail tables (373/374/375 here), not a neighbouring game’s enum. |
| Body five bytes short: retail materialises a boolean with `test <mem>,<reg>` / `setne al` / `test al,al` / `je`, ours branches straight off the first `test` | The boolean is a variable ASSIGNED INSIDE A GUARD and tested after the merge, not a condition. Declare `Bool hit = 0;` before the guard, assign it in the guard (`if (bit != -1) hit = flags->test(bit);`) and test it after. MSVC 7.1 folds `setcc` into the branch whenever the byte's only consumer is that branch, so no spelling of a single `if` reaches retail's shape: an inline accessor returning `Bool`, a second accessor wrapping it, a two-return `if (x) return 1; return 0;` body, a masked-int accessor narrowed by the caller, the mask written on the left, a named `Bool` local in the same scope, one declared in the enclosing scope, a `static` helper folding the -1 check in, and the /DWIN32 /O2 /Ob1 /GX /Gy /Ot /Op flag sweep all leave the five bytes missing. The dead-path merge is what gives the byte a second reaching definition and forces it into a register. Landed the 141-byte Lua status binding at 0x002E7740 on 2026-09-22, which was otherwise exact. |
| Retail stores a constant byte from a register materialised as `or dl,0xff` (80 CA FF) while ours stores `mov byte [m],0xff` immediates (any `unsigned char` spelling folds) or `or edx,0xff` (81 CA FF ... from a `short`/`int` temp) | OR a re-evaluated non-constant select into the byte: `unsigned char opaque = (unsigned char)fill; opaque |= white ? 0xff : 0;` inside `if (white)`. VC7.1 /O2 (G6) folds it late to 0xFF but keeps the value in `dl` and emits the byte-wide `or r8,-1` materialisation, as the `255 - x` idiom in `Rva007985E0InvertColor.cpp` does. /G7 also narrows the OR but changes loop counters to `sub [m],1`. Landed `W3DRadarResetSurface::clear` 0x008FC830 (508 B, `game/Libraries/Source/WWVegas/WW3D2/SurfaceClass_DrawPixel.cpp`) on 2026-10-30. |
| `!call()` on a one-byte return: ours `neg al; sbb al,al; inc al`, retail `test al,al; sete al` | Land the call result in an `unsigned char` local first, then negate the local. MSVC 7.1 negates a call result branchlessly and negates a named one-byte local with `setcc`. Landed 0x0055DCB0 (756 B) on 2026-09-16 after a bool parameter, a bool return, `== 0`, `== false`, a ternary, an inline accessor and the /G5 /G6 /G7 /O1 /Os /Og /GB flag sweep all left the six-byte sequence. |
| A constructor is short by the width of the stores a base writes and the derived class immediately overwrites | The optimiser drops a plain store it can see overwritten. Write only the BASE pair through a volatile cast (`*(volatile unsigned *)&m_v4 = ...`) and leave the derived stores plain. Marking the members themselves volatile also keeps the stores, but then the zero constant cannot be materialised ahead of them and `xor ebx,ebx` lands three instructions late. Landed 0x007F7FA0 (228 B) on 2026-09-16. |
| One ModRM/SIB byte: ours `[edi+edx]`, retail `[edx+edi]` | Add the pointer as an INTEGER on the right of the counter: `*(const char *)(i + (unsigned int)p)`. `p[i]`, `*(p+i)`, `i[p]` all give the other order. |
| `mov ecx,esp` before `mov [esp+N],esp` (EH saved-esp) at a by-value string arg | The string class must be `class AsciiString : private StringBase<char>` with INLINE forwarding copy ctor/dtor to the base; use `inputs/reference/shims/stringinline/StringInline.h`. Out-of-line ctor/dtor on the string class itself transposes it on every flag. |
| Scoped parser constructor remains 142/144 bytes versus retail 146, with the saved-`this` slot or EH state wrong despite matching registration calls | Model the receiver's real 12-byte registration base and put the temporary in its initializer: `: BfmeParserRegistrationVE(table, (AsciiString *)&AsciiString("chunk"), label ? label : &AsciiString::TheEmptyString)`. Use the existing `stringbaseascii/Common/AsciiString.h` shim; do not add a second string-base destructor or manually destroy a named local. The temporary ends after base initialization, before derived context/vptr stores. Matched witnesses: `Rva00450460ParserRegistrationCtor.cpp` (146 B), `Rva00352AB0ParserRegistrationCtor.cpp` (153 B with two extra fields), and `Rva0074A680ParserRegistrationCtor.cpp` (139 B with no extra field). Derive each literal, vptr and argument count independently; `registerParser` returns `UserParser*`, not `void*` or `void`. This is a receiver-initialization lifetime issue, distinct from the by-value string-argument row above. |
| Scratch registers only (EAX/ECX/EDX), shape 1.000, and the mismatched temps after some point are all shifted one place along EAX→ECX→EDX (a vtable temp EDX where retail has EAX, a pushed load ECX where retail has EAX) | The cause is upstream. MSVC 7.1 hands scratch registers out round-robin, and a load pushed as a call argument only takes a turn when the source copies it first. Toggle the nearest pushed memory load ABOVE the first mismatch between `f(p->m)` and `T v = p->m; f(v)` (or the upstream accessor, e.g. `getObject()`). See "Scratch registers rotate" below: landed 0x00271630, 0x0021B310, 0x0029BDE0, 0x0024C420. |
| Whole body one callee-saved register apart (esi/edi, esi/edx) | Register assignment follows local DEFINITION ORDER. Define locals in the order retail first materializes each value (`const T *q = s2; const T *p = s1;`). |
| A file-stream open wrapper matches except the EAX/ECX pair in its virtual-base state update | Use the native STLport stream and `rdbuf()->open(...); setstate(failbit)` rather than a hand-written vbtable walk. At `0x0084ADA0`, the +0xc buffer and +0x54 `_Filebuf_base` offsets identify the `basic_fstream<char>` layout view; `basic_ofstream<char>` fixed the register pair but put the buffer at +4, while the wide specialization also changed +0x54 to +0x24. The native fstream wrapper matched all 81 bytes and both real callees. The character specialization remains a layout view, not an independently proven source identity. |
| EBP/EBX mirror between a local name address and an argument pointer with otherwise identical code | Factor repeated `Object::getControllingPlayer` calls through one `static __forceinline Player *controllingPlayerOf(const Object *)`; at 0x0024E990 this resolved the register mirror without changing the 163-byte instruction shape. Probe before generalizing the lever. |
| A large matrix consumer is byte-exact except two independent x87 products exchange their world/view elements (`world[0][0]*view[0][2]` versus `world[0][3]*view[3][2]`) | Keep the observed matrix-column dot product and read only `world[0][0]` through `*(const volatile float *)&world[0][0]` before its multiply. MSVC 7.1 then emits the retail product order without an extra instruction; swapping the terms in the expression did not change its schedule. At `SortingRendererClass::Flush_Sorting_Pool` (0x00939FC0), this removed the final four differing bytes of a 2,122-byte BFME renderer body. The matched 7-byte `DynamicIBAccessClass::Get_Default_Index_Count` callee at 0x0091CD70 resolves its otherwise-unpinned REL32, and all 37 canonical TU claims verify. |
| A callback matches except its private helper uses EDI for scan data instead of retail's EAX-to-ESI handoff, and STLport list insertion calls global `operator new` rather than `__new_alloc::allocate` | Keep callback and helper in one translation unit. Do not cache the helper's healer pointer across checks; reload it for each virtual timestamp call, materialize the body receiver before the frame value, and use the status byte for the off-map test. At 0x001EE670 this restored the compiler-private EAX/EBX ABI and both timestamp sequences; `if (maxHealth <= health) return false; return true;` preserved the retail unordered-float branch. At 0x001EED80 use the existing direct 12-byte STLport list-node insertion pattern (`Bfme5ListSurgery.cpp`) so allocation binds to 0x0082E540 rather than global new. Both bodies byte-verified in `AutoHealBehavior_playerScan.cpp` (223 B and 66 B). |
| A peeled range scan loads the iterator payload into EDX rather than ECX and lacks the first cursor copy | Put inline `next()` on the one-pointer range handle. At RVA 00218270, moving the cursor comparison and postfix advance out of the pointed-to payload and onto the handle changed the two register assignments and restored the first `mov edx,eax`. Keeping the first fetch outside the loop matters: a single fetch in the while condition produced 54 bytes. VC7.1 /O2 /MD /EHsc, STLport vector, [SalvageCrateCollide evidence](../targets/game/reverse/identity_evidence/00218270-salvage-range-sweep.md). |
| A virtual call uses the wrong vtable temporary register at one site but a later call to the same proven slot already matches | Model the first site's proven slot with a typed vtable struct and a one-argument `__fastcall` function pointer: on x86 its receiver goes in ECX, matching this no-explicit-argument `__thiscall` slot. At 0x0023A380 (369 B), this selected the retail EAX vtable temporary at the first site; retaining the virtual-member call at the second preserved retail's EDX temporary, making the body exact. The slot, return width, and receiver ABI are supported by the call site and matched build. This is a C++ codegen-shape lever for a proven slot, not permission to guess a method name or lift bytes. |
| A pure volatile-register mirror (eax/edx swapped everywhere) that NO spelling flips, in a body claimed under an address-derived name | Before blaming the allocator, check the placeholder ABI: read what retail leaves in EAX at EVERY exit (including early-out paths). If one value consistently reaches EAX at `ret`, the function RETURNS it and the placeholder's `void` return is wrong — EAX is reserved for the return value, so no void-typed source can ever claim it for that value. Correcting the mangled name's return type made 0x00133F50 (a 53 B `uninitialized_copy`-style copier whose advancing destination exits in EAX) byte-exact on the FIRST probe after the void-typed form had been banked as unreachable, and it retired that body's naked-asm lift. Retract the old row in its own commit, land under the corrected name, and update any `gen-alias` rows whose `object-symbol=` names the old spelling. |
| Loads retail hoists above a guard (`test ecx,ecx; mov esi,[a]; mov edx,[b]; jle`) | Copy the parameters into locals AFTER the preceding computation and BEFORE the `if`. Inside the guard they sink; at the top they change the prologue. |
| Import called twice: retail `mov edi,[__imp_X]; call edi ... call edi` | Call the real `__declspec(dllimport)` function directly. MSVC CSEs the IAT load into a callee-saved register allocated after existing locals; a pointer global or a cached local allocates first and mirrors ESI/EDI (and flips the vtable temp eax/edx nearby). |
| `flag = 1` reached by two forward jumps, placed after the main path | One fall-through tail: `if (a) { ... if (b) { ...; return; } } flag = 1;` -- never two inline `{ flag = 1; return; }`. |
| PMF constants `{pfn, -100, 0}` and a `[obj+0x68]` vbtable walk | `inputs/reference/shims/objectdlink/ObjectDlinkPmf.h`: Object's vbptr is inherited from a base at +0x68 (vbtable[0]==0), DLINK base at +4; pass the PMF as a value. |
| Two parameter loads swapped: retail `mov eax,[esp+8]` (arg2) before `mov edx,[esp+4]` (arg1), body otherwise exact | The allocator claims registers in the order values are first MATERIALIZED, and a field address counts before a field load. Take the address of a field of the later-used pointer into a local before the first expression: `const float *tp = &other->m_x;` then use `tp[0]`, `tp[1]`. It folds into the addressing mode, so only the load order changes. Landed 0x001E24F0 (78 B) on 2026-09-04 after 25 min of local-definition-order and reference-parameter variants had failed. |
| One displacement byte in `mov [esp+N],esp` (the EH saved-esp of a by-value temporary): retail N points at a LATER incoming-argument slot than ours | With no frame locals MSVC parks that saved-esp in a dead argument slot, choosing the first argument that is dead when the temporary is built. Reference the earlier argument in every expression that needs it (`(T *)b - 1` three times) instead of copying it to a local once: its slot stays live past the temporary and the allocator moves on to the next dead slot. Landed 0x002EADF0 (47 B) on 2026-09-04; class-size, typing and copy-order variants all left the byte alone. |
| An 861-byte constructor matches except `mov [esp+0x4c],esp` before a by-value string call while retail stores at `[esp+0x58]` | Narrow the immediately preceding `Coord2D direction` local to a nested block ending after `setOrientation`; it is dead before the `findBridge(name)` by-value copy. VC7.1 reuses the later argument slot for that copy's EH saved-esp without changing any other instruction or the 30 relocation slots. At `Bridge::Bridge(BridgeInfo&, Dict*, AsciiString, int)` 0x001A98A0 this replaced the 861-byte emitted body with exact native C++. |
| A two-byte vector load temporary uses the version local's slot; separating it grows the frame by four bytes instead of reusing an incoming argument slot | Keep the version in its existing four-byte union, and declare a separate `union { Element value; unsigned char padding[4]; }` inside the load branch. At `0x003C2830` this preserves the 12-byte frame while placing the count and element in the two dead argument homes; a plain two-byte element local grew the frame to 16 bytes. Landed the 326-byte `Rva003C2830XferMissionObjectiveStateVector.cpp` after six stack-displacement differences. The matched Xfer siblings ruled out a virtual-call ABI change; do not change callee declarations to force this frame. |
| Frame the right size, but a contiguous run of locals sits on each other's slots, and reordering the declarations changes nothing | Retail holds one more object than your source, packed onto a user local that is already dead. Find the in-place update that should have produced a value and write it as an expression: `offset = offset * r * 0.5f` instead of `offset *= r; offset *= 0.5f;`. See "A run of locals on the wrong slots" below. Took `0x002C8A20` (1154 B) from 58 differing bytes to exact on 2026-09-15. |
| Frame 4 bytes off and a group of locals sits on the wrong shared slot; moving declarations or wrapping them in blocks changes nothing | VC7.1 packs locals by measured rules, so predict the layout before editing. Measured in minimal `/O2 /EHsc` TUs on 2026-10-22: (1) two locals with disjoint lifetimes share a slot only when their sizes are within a factor of two of a member already in that slot (4 joins 8, 12 joins 20, 16 joins 20; 4 never joins 12 or 20 directly, but 8 then 4 can chain into a 12-byte slot); (2) the last candidate the compiler created (the highest `$N`/`$TN` in the `/FAsc` listing; by-value saved-esp temporaries number after every named local) never shares, so `{S a;}{S b;}` gives two slots and `{S a;}{S b;}{S c;}` gives a and b one slot; (3) a function-scope local whose address is taken is live for the whole function and never shares; (4) a block local or saved-esp temporary can take a dead incoming-argument slot instead (negative offset absent, positive offset in the listing). Get the slot map from `/FAsc /Fa<file>` on the cl line and retail's from `tools/eh_info.py`. Lifetimes are not the code range between first and last `[esp]` reference: a greedy simulation of rules 1-2 over those ranges did not reproduce our own grouping at `GameLogic::startNewGame` 0x00394260 (frame 0x344 vs 0x340), so treat these rules as constraints, not a full model. |
| Frame larger than ours by the size of a small struct (`sub esp,0xC` vs `sub esp,8`), spill slots otherwise identical, no extra stores | Retail kept an aggregate local whose stores were forwarded away but whose frame space stayed. Declare `float v[3]` (or the struct) and fill it from the calls, then build the return value from `v[0..2]`: the array gets the frame, the loads are forwarded, and the body is otherwise unchanged. A `volatile` or an address-taken scalar does NOT do it. Landed 0x005F9DE0 (65 B) on 2026-09-04. |
| A temporary's or RAII local's destructor call (string releaseBuffer, Release_Ref reload-and-branch) sits LATER in ours than in retail, e.g. after a `return expr;` copy-construct or at the end of the enclosing block | The destructor fires at the end of the object's OWN scope. Wrap the local in its own nested `{ }` block ending where retail's destructor call sits; the rest of the body is unchanged. Landed 0x0010D940 (326 B, 137-byte diff -> exact) and 0x0071B1F0 (384 B) on 2026-09-05. |
| Identical-looking return tails NOT merged (an extra `call` + epilogue per `return f(v).first;` site, body ~30 B long, one relocation more than retail), and a pointer loaded before an out-of-line comparator/functor call is RELOADED from memory after it | The callee is opaque: MSVC 7.1 assumes a declared-only function may write the object it gets a pointer into, so it reloads and cannot cross-jump the tails. Give the callee a VISIBLE body and `__declspec(noinline)` (`__declspec(noinline) bool operator()(const K &a, const K &b) const { return a.m_bits < b.m_bits; }`): the call stays out of line (still a REL32 to pin) but the compiler now knows it has no side effects. Landed the two 629 B SparseMatchFinder MatchMap hinted insert_unique bodies 0x001429C0 / 0x001426A0 on 2026-09-05 after key size, const-ness, ctor/dtor triviality, allocator and include-order experiments all left the body at 661 B. |
| An EH state store (`mov byte ptr [esp+N],K`) appears in ours around a call that retail makes with NO state change (typically a by-value string temporary passed to a lookup: retail goes ctor, call, dtor with no state bytes between) | Retail knew that callee cannot throw. Declare it `throw()` (`PreferenceNode *find(const AsciiString &) const throw();`): MSVC 7.1 then elides the unwind state for the temporary across that call. Landed the three 377 B getPreferredMap bodies 0x0009E470 / 0x00086A20 / 0x0009E830 on 2026-09-05 (together with the StringInline shape for the by-value temporary and the ZH `isValidMap(ret, TRUE)` tail). |
| No EH state byte differs, yet a zero register (`ebx`/`ebp` = 0) stays live far longer than retail's, a `bool` that retail keeps in a register is spilled, per-branch scope records are merged, and the local pool is rotated -- blockers that read as regalloc, EH-scope and frame-layout at once | One EH registration can cause all of them: a method called on a by-value temporary (`getText().compare(x)`) that the TU-local facade declares out of line, where the real source had it inline over a CRT call (and so nothrow under `/EHsc`). The temporary then needs an unwind state across the call, and that state keeps the zero register alive and pins the frame. Declare the facade method `const throw()` before treating the symptoms separately. 0x00418880 `Drawable::setCaptionText` (381 B) sat at three separate blockers over several sessions; `int compare( const UnicodeString & ) const throw();` removed all three. A 2026-09-28 scan of 11 banked near-misses with by-value string temporaries found no second instance, and neither did 0x0019C920 or 0x002E4030. So this is a diagnostic rule, not an untried lever for the whole pool. |
| Split epilogue with `xor eax,eax` vs a folded one | `return new X;` splits; `new X;` as a statement folds. |
| A hand-declared STL list matches except for `fs:[0]` restoration versus `pop ebx` | Try the actual STLport `<list>` implementation before declaring a compiler wall. At `0x001F5500`, native list plus the witnessed out-of-line `_Construct<BridgeFXInfo, BridgeFXInfo>` call matched all 231 bytes; the canonical `BridgeFXInfo` member layout also matched. At `0x0043A3B0`, native list removed the same epilogue mismatch but left two source-register bytes. Do not inline the element-construction call when retail's separate callee is independently proven. |
| A trivially-copyable class arg gets built as a local + pushed copy | Give the class a declared copy ctor/dtor (non-trivial) so it is constructed in place. |
| A const-reference color helper copies a 16-byte `Vector4` before clamping, leaving a larger frame and nonmatching conversion code | Pass the `Vector4` temporary by value to the inline helper and clamp that parameter in place; keep per-vertex input copied so the source array remains unchanged. At `PointGroupClass::rva00913AF0` (0x00913AF0), the const-reference/local-copy form emitted 3,442 bytes with a `0x14c` frame; the by-value form matched all 3,438 bytes modulo relocations with retail's `0x148` frame. |
| A call to a C runtime function comes out as `call rel32` where retail has `call dword ptr [__imp__name]` | The translation unit is compiling against the static C runtime. Retail links the C runtime as a DLL, so every call reaches it through an import pointer. Give the source a `// cl:` line carrying `/MD`. Add `/D_STLP_USE_STATIC_LIB` to that line when the file is an STLport one, or `inputs/vendor/stlport/stl/_ios.h` fails with an explicit-specialization error. A `game/stlport/*.cpp` file with no `// cl:` line gets no `/MD` at all. That is what kept `__write_formatted_time` at 0x00846320 compiling 172 bytes long over its seven `sprintf` calls until 2026-09-16. |
| Retail sets up an inline `rep stosd` as `lea edi,<dest>` then `mov ecx,<count>` then `xor eax,eax`, and ours emits those three in the order `mov ecx`, `xor eax`, `lea edi` | Clear the array with the upstream `for` loop over its elements instead of calling `memset`. MSVC 7.1 recognizes the loop and emits the destination address first. `memset` emits it last, whether the destination is the array expression or a pointer local. The loop removed 48 of the 54 differing bytes in `DX8Caps::Vendor_Specific_Hacks` at 0x0091BE00 on 2026-09-16, over its four render-to-texture clears. |
| A body compiled `/Od` matches up to an `__asm` block and then every instruction after it picks the next temp register along (`mov edx,[ebp+8]` where retail has `mov eax,[ebp+8]`), often one byte short overall | Delete the `__asm` block and write the same thing in C. Under `/Od` MSVC hands each statement its temp registers in a rotation, and an `__asm` block takes a turn the C statement it replaced would not have taken, so the whole tail shifts by one register. Two blocks in `_Rva0080ADE0` at 0x0080ADE0 (542 B) hid this: the first only called a cdecl function pointer out of a table, the second only stored 0 and 1 into two fields. Replacing the call block moved the first divergence from +0x60 to +0x8a, and replacing the store block too made all 542 bytes exact on 2026-09-16. Read the block before you assume it needs assembly: neither of those two touched anything C cannot say. |
| Every EH state constant in a constructor is one lower than retail, the final state store lands well before retail puts it, and the body is otherwise instruction-identical | Run `python3 tools/eh_info.py <rva>` and count the states against your tracked members. A state whose cleanup funclet adds nothing to `this` before it jumps destroys the BASE subobject, so the base class needs a destructor. Declaring one is enough, and an empty inline `virtual ~Base() {}` links with no pin. On `??0StealthUpdateModuleData@@QAE@XZ` at 0x0012A3A0 (372 B) retail's map has eight states where the build had seven, the missing one being state 0 at this+0 jumping to 0x00122D40. Adding the base destructor took the body from 43 differing bytes to exact on 2026-09-16. |
| A member is cleared twice, once where it is built and once from the constructor body, and retail computes `lea <callee-saved>,[this+N]` once and stores through a copy in ECX where ours folds both runs onto `[this+N]` and saves one register fewer | Clear the member with one `memset` over an array instead of assigning its fields one at a time. Three plain field assignments let MSVC fold the address into every store and drop the register save. The memset makes it materialise the address once, keep it in a callee-saved register across the function, and copy it into ECX for the first run. Field assignments, an out-of-class constructor definition, a three-iteration `for` loop, a `clear()` returning a reference, volatile fields and a nested struct assigned by value all left the folded form. This is the opposite direction from the `rep stosd` row above, which needs the loop and not the memset, so read which register retail spends before choosing. Landed as part of 0x0012A3A0 on 2026-09-16. |
| A constructor that only writes constants has every store and both `rep stosd` runs right, but MSVC reorders the stores among themselves and slides the `push esi` / `push edi` saves in between them | Mark EVERY scalar member volatile, not the two or three the first divergence points at. A half-volatile class still lets MSVC sink a late store below the ones after it, and the store that moves is rarely the one the diff names first. Then put one `_ReadWriteBarrier()` between the last store before the first array clear and the pointer local that clear reads, which stops MSVC hoisting a register save over those stores. On `??0Rva009A45A0CollisionData@@QAE@XZ` at 0x009A45A0 (117 B) the two together took the diff from 67 bytes to 30 on 2026-09-16, where six earlier sessions had stalled at 67. Barriers at eight other positions, a doubled barrier, one reused pointer local, an inner scope, a member initializer list, and the /G5 /G6 /G7 /GB /Og /Oy /Oa /Ow /Op /Oi /Os /Ot /Gy /Gf /GF /Ob1 sweep all left the residue unchanged. |
| A constructor that clears two arrays puts a callee-saved register push in the middle of the leading stores, and computes the second array pointer ahead of the stores that precede it | Retail wrote each array and the scalars that sit right after it as one nested struct with an inline clear function. Give the struct the array plus the volatile members that follow it, and call the clear once per array. The inline region pins the register save next to the other pushes, and it holds the array pointer back until the stores ahead of it are done. On `??0Rva009A45A0CollisionData@@QAE@XZ` at 0x009A45A0 (117 B) this took the diff from 30 bytes to 7 on 2026-09-16, where the volatile and barrier lever above had stalled at 30. One `pop esi` lands two stores late and nothing else differs. Nine further source shapes and the /G5 /G6 /G7 /GB /Os /Ot /Oy- /Gy sweep all left that pop where it was. |
| A vtable slot holds a body whose argument count and `ret N` belong to a different overload of the name you expected, and two neighbouring slots look swapped | MSVC 7.1 writes an overload set into the vtable in REVERSE declaration order. `_STL::ctype<char>` in `inputs/vendor/stlport/stl/_ctype.h` declares do_toupper(char), do_tolower(char), do_toupper over a range and do_tolower over a range, and the retail vtable at VA 0x0112F254 runs range-toupper, char-toupper, range-tolower, char-tolower. Match each slot on its argument count and its stack cleanup before you name it. This named 0x008407D0 and 0x008407C0 on 2026-09-16. |
| An STLport facet body built from the vendored headers runs hundreds of bytes long because `equal`, `_M_getc` and `sbumpc` are inlined where retail calls them, and the frame carries one extra eight-byte local | Read `stl/_streambuf.h` under `#pragma auto_inline(off)` after including `stl/_ios_base.h` and `stl/_stdio_file.h` outside the pragma, so only the narrow streambuf loses automatic inlining. The wide streambuf comes from the primary template instead, so give its `sbumpc` a `__declspec(noinline)` explicit specialization and leave it to the link. Replace the vendored `istreambuf_iterator` behind `#define _STLP_INTERNAL_ISTREAMBUF_ITERATOR_H` with a model whose `equal` and `_M_getc` carry real bodies under `__declspec(noinline)`. A body-less declaration keeps the iterator address alive and costs the extra local, while the real body lets VC7.1 fold the returned iterator onto the incoming one. Retail also inlines `locale::~locale`, so complete the opaque `_Locale_impl` and define that destructor as the landed 0x00832170 body spells it. Whether `equal` is inlined varies per body, so read the retail call first: the num_get bool readers call it and the money_get long double reader inlines it. This landed 0x00838CE0 (704 B), 0x0083ABE0 (628 B) and 0x00837620 (325 B) on 2026-09-16. |
| Retail opens `push ebp`, `mov ebp,esp`, `and esp,0xfffffff8` and our build emits no frame pointer at all, so the body fails at offset zero | Two triggers for that prologue are measured under this toolchain, and the guess that it means a `double` or an `__int64` is wrong. A local declared `__declspec(align(8))` produces it. So does a loop of whole-object assignments out of a member array into a local array, which MSVC 7.1 collapses into one `rep movsd` and then aligns the destination frame for, as `GarrisonContain_redeployOccupants.cpp` shows at 0x0021F850. Direct tests rule out a `double` local, a `long double` local, an `__int64` local, a 1024-byte char array, an 800-byte struct array written field by field, a struct holding a `double`, a struct holding an `__int64`, an array of doubles, an eight-byte POD returned by value, and the flags `/arch:SSE2`, `/Op` and `/Zp16`. Read the retail body for a `rep movsd` first, because a body with one is the second case and a body without one needs a third trigger nobody has named. This was measured on 2026-09-16 against the money_put digits writers at 0x008379C0 and 0x00839850, which have no `rep movsd` and no x87 instruction, and it applies to the same open question on `LANAPI::update` at 0x006870F0. A third trigger was measured on 2026-09-26 in minimal TUs (one compile per case): an 8-byte local declared inside a loop body, when it is a class with a user constructor or destructor, or a `double` (with or without its address taken). The lock object and a `double` declared outside a loop do not trigger it, which agrees with the `double` test above, and neither do 4, 12, 16, 24 or 32-byte objects with a destructor, an 8-byte POD struct filled through a pointer, an `int[2]` or an `__int64` inside the loop. The real case is the vertex-buffer `WriteLockClass` in the per-buffer loop of the tree and shrub vertex updates at 0x00734270 and 0x0071D5E0: both landed with retail's frame and no block operation, and removing the lock object removes the frame from each. So when the retail body has no `rep movsd`, look for such a loop-local object next. Whether this trigger explains the money_put writers or `LANAPI::update` has not been checked. |
| Every instruction matches but the EH state constants are all one higher in retail than in ours | Read the retail unwind map instead of guessing which object is missing. The second dword the prologue pushes is the handler thunk, whose first instruction loads the FuncInfo address, and that record holds `maxState` and a pointer to an unwind map of `{toState, action}` pairs. Each action is an eleven-byte funclet that does one `lea ecx,[ebp-N]` and jumps to a destructor, so the map names every tracked object and its frame slot in order. On the wide money_put long double writer at 0x00836140 the map has three entries where our build has two, and the extra one destroys a one-byte object through an empty out-of-line body, which is the allocator temporary of the string constructor. VC7.1 drops both the call and the unwind entry for a destructor defined empty inside the class. A body-less explicit specialization restores the entry but adds a normal-path call. **Landed lever:** specialize `allocator<wchar_t>::~allocator()` with an intrinsic `_ReadWriteBarrier()` body (`extern "C"` declaration and `#pragma intrinsic`). This retains the allocator cleanup state without emitting a normal-path instruction; `MoneyPutWideLongDouble.cpp` now matches all 217 bytes. Preserve the vendor flags and the bank's noinline node deallocator. Apply this only when the retail unwind map independently proves the missing lifetime; never patch EH state literals. |
| "Owning class unidentified" | `python3 tools/vtable_lookup.py <vtable VA>` -- retail slot table, ledger names per slot, and the ctors/dtors that install it. If only the body RVA is known, use `--target 0x<RVA>` to find candidate table heads through bounded slots and retail thunks; verify the installing constructor and caller ABI before assigning a name. |
| Callee "unpinned" in an old stash | Look it up again -- `targets/game/reverse/zh_sweep/requeue_resolved_callees.csv` lists 72 bodies whose blockers have since been pinned. |
| Extra register saves or local copies around a non-inlined helper taking a local's address | Check the real helper's definition in the original TU. MSVC 7.1 uses knowledge that the helper does not retain the pointer even with `__declspec(noinline)`. `python3 tools/callee_visibility.py` reproduces this; [controls and limits](../targets/game/reverse/analysis/callee_visibility.md). Do not invent a non-retaining stub. |
| Two `if` arms test the same value against two constants, and ours folds the first arm's exit into the second arm's (`jmp <je>` where retail has its own `je`) | MSVC propagates the first constant into the second test, so the first arm's false edge skips the second compare and the two identical exits cross-jump. A `_ReadWriteBarrier()` between the two `if` statements stops both and emits no byte. Read the field into a local BEFORE the barrier, or the barrier forces a reload and adds a byte. Landed 0x008D20F0 (52 B) on 2026-09-11 after 8 phrasings and a flag sweep had left the fold. |
| A 12-bit bitfield store emits the MSVC insert (`shl; xor; and; xor`) where retail has `and <keep-mask>; or` | Retail knew the value fits the field, and a clamp written as an `if` does not tell MSVC that. Declare the word as a union of the bitfield struct and a plain `unsigned int`, read the count through the bitfield so retail `xor esi,esi; mov si,[p+6]; and esi,0xfff` survives, and write through the dword with an explicit keep-mask and shift. Took 0x008D6010 (163 B) from 52 differing bytes to 11 on 2026-09-11. |
| A member read that retail performs twice is served once, and the live pointer steals the register retail spends on the next value | MSVC keeps the first read alive across the guard chain. Qualify the member `volatile`, as `Rva008D2070AvailabilityScan.cpp` does for `m_owner`, or put a `_ReadWriteBarrier()` before the second read. Both restore the second load. Recovered the size and the register assignment of 0x008D6010 on 2026-09-11. |
| The SEH registration prologue is in the wrong order. Ours is `push -1`, `push <scopetable>`, `mov eax,fs:[0]`, `push eax`. Retail is `mov eax,fs:[0]`, `push -1`, `push <scopetable>`, `push eax` | One thing decides the order, whether the function allocates a frame slot. A function that emits `push ecx` or `sub esp,N` for a local or a compiler temporary reads `fs:[0]` third. A function that allocates none reads it first. So stop respelling the local as a temporary or a reference, and find what wants the slot instead. Usually it is the raw pointer MSVC parks for a `new` expression while the constructor may still throw. MSVC puts that pointer in a dead incoming-argument slot when one is free, and an argument is only dead once it has been read into a callee-saved register and never reloaded. Two probe functions that differ only in how many values stay live across the `new` print both forms side by side. The matched witness for the no-slot form is `?apply@SkirmishScreenState@@QAE_NPAXH@Z` (443 B) in `SkirmishScreenStateApply.cpp`, which pushes four callee-saved registers and allocates nothing. This replaces the guess in the project note seh-prologue-has-two-forms that a named local with a constructor picks the form. |
| Every instruction matches but the argument setup before a `p->f(...)` call on a global receiver uses the wrong registers. Retail holds one argument in ecx, pushes it, then reloads ecx with the receiver. Ours loads the receiver into ecx before the pushes and parks that argument in edx | Look at the guard chain above the call. A byte-sized equality test written as a term in the `&&` chain and the same test written as a one-case `switch` both emit `movzx eax,byte ptr [esp+N]`, `dec eax`, `jne`, so the bytes before the call are identical and the diff starts at the call setup. The switch is what frees eax for the first hoisted load, which pushes the second load into ecx, which makes MSVC sink the receiver load below the last push. Landed `?bfmeKey0052CDA0@BfmeA1021@@QAEHHHEE@Z` (99 B) after five sessions had banked the `&&` spelling at 0.97 with a 15-byte residue. The matched neighbour `?bfmeHandleAI@BfmeOwnAI@@QAEHPAXHEH@Z` at 0x005597B0 needs the same switch. |
| A float guard emits `fcomp; fnstsw ax; test ah,5; jp` where retail has `test ah,1; je`, or the other way round | Spell the comparison the way retail reads the status word. `a < b` tests C0 and C2 together, so it needs `test ah,5` and a parity jump to keep an unordered pair out of the true arm. `!(a >= b)` tests C0 alone and gives `test ah,1` with a plain `je`. The pair `test ah,0x41` with `jp` is what `a <= b` gives. Respelling the guard costs no bytes anywhere else. Took 0x0069AE40 from a wrong compare to a byte-exact one through +0x35 on 2026-09-15, and was one of the two changes that landed the 174 B ramp step at 0x0069ACE0. |
| Two return arms each build the same class from a different pointer, and ours pushes the string literal as an immediate where retail loads it into a register first, with one `push esi` before the branch where retail has one inside each arm | Move the choice of pointer into a `static` free function that returns it, and call that function inside the single `return Class(pick(...));`. MSVC 7.1 inlines the helper, gives its return value a register, and duplicates the construction into both arms with its own register save in each. Writing the same choice as two `return Class(...)` statements, as a local assigned in both arms, or as a ternary all fold the literal back into the push and hoist the save. This landed the 101 B room-type name accessor at 0x0069D240 on 2026-09-15 after a nine-shape search over loop and return spellings had left it two bytes short. |
| Retail keeps `this` in ECX across a call and never reloads it, and ours copies `this` into a callee-saved register | MSVC 7.1 treats ECX as surviving a `__thiscall` call whose receiver is the caller's own `this`, so a member that calls its own members keeps `this` in ECX and never reloads it. It makes no such assumption about a receiver it computed, such as `((Block *)(global + 0xb8 + i))->method(...)`, which it recomputes before every call. Read the retail call site and see whose object it passes. A receiver that is `this` reaches retail's shape as soon as the callee is declared a member of the same class. A computed receiver does not reach it at all, so bank the body rather than respell it, as 0x00699AF0 and 0x00699B90 had to be. Register pressure also beats the assumption. At 0x0069F3B0 the search loop claimed ECX for its candidate pointer and `this` spilled to EBX anyway. |
| Retail keeps two identical return tails, one reached by falling through a guard and one reached by a jump, and ours keeps only the first with the second arm jumping back into it | MSVC 7.1 cross-jumps identical tails. One barrier intrinsic is not enough, because the arm without it still jumps backwards into the arm with it. Put a DIFFERENT barrier intrinsic in each arm, `_WriteBarrier()` in the early return and `_ReadWriteBarrier()` in the late one. The same intrinsic in both arms merges the tails again, and `_ReadBarrier` costs five bytes. Neither `_WriteBarrier` nor `_ReadWriteBarrier` emits an instruction or a relocation. Took the second retail copy of STLport `basic_string<char>::find(char, size_type)` at 0x00653990 from 61 bytes to all 69 on 2026-09-15, after four sessions had banked it at 0.82 and ruled out condition polarity and `#pragma optimize`. A third site returning the same value picks whichever copy carries the SAME intrinsic it does, so tag it with that one to choose which copy retail jumps back into. That took `LinePassableStruct::linePassableCallback` at 0x003E5950 from 191 bytes to all 203 the same day, where retail keeps two copies of a twelve-byte `return 1` tail and a third site jumps back into the first. Order the arms so the copy retail falls through to is the fall-through in the source too, or the block layout still differs. |
| A shared `return x` block that retail places between the guard and the body, and ours sinks below the body (both guard branches point at the far copy and the second test comes out inverted) | Write the guard as two separate early-return statements instead of one `||` conjunction. With `if (a >= b || b - a < 1) return a;` MSVC 7.1 treats the merged return as cold and moves it past the body; with the two tests as two statements it leaves the block in source position, so the first test jumps to it and the second jumps over it. Landed the bounded string append `?rva68d730@@YAPADPAD00@Z` at 0x0068D730 (129 B) on 2026-09-16, where the conjunction left 48 differing bytes and the split guard was exact. This is the complement of the bounds-test section below, where four early returns had to become one conjunction: read the block ORDER in the diff to decide which way to go. |
| A local class with an array member: ours stores the vtable BEFORE the EH vector constructor arguments and stores it again at the head of the inlined destructor, retail stores it once just before the `??_L` call and starts the destructor at the `??_M` arguments | Delete the user-written constructor and destructor and let the class take the compiler-generated pair. A user-written empty pair pins the vtable store to the top of each body, which also gives the constant two uses in a loop and makes MSVC hoist it into `ebp`; the implicit pair sinks the store to just before the array constructor call and emits none at the head of the destructor. Modelling the base as a polymorphic MEMBER at +0 instead fixes the destructor but leaves the constructor store early, so the base has to stay a base. Landed the 225-byte record scan `?bfmeGo7530@BfmeOwnerBR@@QAEXPAUBfmeMaskYN@@0PAVObject@@@Z` at 0x002E7530 on 2026-09-16, where the written pair cost 14 bytes and the implicit pair was exact. |
| Two adjacent stores into neighbouring fields come out in source order, and writing them in retail's order changes the instruction selection: retail copies the value into a second register before both stores, ours consumes it in place after the first store | Declare the two fields as a nested struct and assign them as ONE struct value: `Pair updated = { p, (p != 0) ? -1 : 0 }; m_pair = updated;`. Building the struct makes MSVC materialize both halves before either store, and it then emits the stores in field order. A local for the second value, an inline two-field setter, a helper returning the pair by value and a `_ReadWriteBarrier()` all let the second value sink below the first store. This took the texture setter at 0x006EB000 (54 B) from a four-byte store transposition to six bytes that only swap eax and ecx on 2026-09-16; the body is in `targets/game/reverse/attempt_history/0x006eb000/`. |
| An accumulator that retail keeps in a stack slot comes out in a callee-saved register for us, so our body saves one more register, allocates one fewer frame slot and runs short | Declare the accumulator in the scope ABOVE the branch that uses it and assign its first value inside the branch. A declaration inside the branch lets MSVC 7.1 enregister it. A declaration with an initialiser above the branch keeps it in memory but starts its live range too early, so it cannot share the slot the dead incoming argument left behind. The split form does both: the variable lands in that argument slot and the store stays where retail put it. On AptInGameChat::Send at 0x00514000 (778 B) the inner declaration cost EBX and 21 bytes, the initialised outer declaration left 38 bytes differing, and the split form was exact on 2026-09-16. |
| One displacement byte points at a different stack slot and no source change moves it | Add `/FAsc /Fa<path>.cod` to the `// cl:` line and read the `_name$ = N` table. A negative N is a frame slot and a POSITIVE N is an incoming argument slot that MSVC reused after that argument died, so the table names which object won the slot. Retail and our build often disagree about that, not about the frame. At 0x003C2830 retail puts the element count in the xfer argument slot and shares the vector argument slot between the `"std::vector"` string-pointer temporary and the two-byte element value; declaring that value as a local gives the local the xfer slot and pushes the count into the frame. At 0x0035F600 retail allocates three four-byte slots and our build merges two of them, which the banked `char m_pad[4]` on UnicodeString hides. |
| The `/FAsc` table shows the right objects with two slots exchanged, and declaration order changes nothing | VC7.1 places frame objects by reference weight, with heavier objects at lower addresses. The dead argument slot goes to the heaviest block-scoped object, and every object whose scope does not overlap that one can share the slot. To move an object, change how many references it has, or which scopes overlap, without changing the code. At 0x004A2CB0 (576 B) an early `return` on a null pointer, instead of an `if` block around the tail, swapped a string copy and the shared string temporary. At 0x0024ABA0 and its twin 0x0022C2A0 (559 B each, the latter a former "MASM codegen blocker") three changes together gave retail's slots. One function-scope `objectID` shared by both list loops outweighs the map count and takes the argument slot. Each map branch gets its own `count` local. The save loop copies key and value into two `int`s instead of a `std::pair`, so the load loop's key and value can share their halves. A grid script that writes the variants and greps each `.cod` table found this in one run. |
| Retail loads a value (an argument's AsciiString data, a member) once before a loop and keeps it in a stack slot across a call in the loop body; ours reloads it after every call | The call is to a function whose body MSVC 7.1 can see, so interprocedural analysis proves it writes no memory. Give the callee its real body in the TU and mark it `__declspec(noinline)` so the call still binds to the pinned symbol. A declaration-only callee forces the reload; an inline body gets partially inlined instead. `/Oa` also caches the load but drops retail's other reloads, so it is the wrong lever. Landed the LightPointSystem level-index collector at 0x0039CB60 (314 B) on 2026-09-24 with the recursive `Overridable::friend_getFinalOverride` given its body. |
| Retail keeps an out-parameter local in a dead incoming-argument slot and ours gives it a frame slot, and `/FAsc` shows the argument slot unused | Pass the dead parameter itself as the out-parameter (`GadgetComboBoxGetSelectedPos(box, &itemData)` once `itemData` is no longer needed) instead of declaring a new local. Declaring the local at function scope, in a block, or with a split initialiser left it in the frame. Landed 0x00523460 (258 B) on 2026-09-24. |
| Retail's unwind map (`tools/eh_info.py`) has a state with no cleanup action, ours lacks it, and retail also holds zero in `ebx` (`push ebx; xor ebx,ebx`, `cmp eax,ebx`, a `mov byte [state],bl`) where ours uses immediates and `test` | A null-action state can be a destructible local in code the optimizer deleted after EH states were numbered. On 0x0013BE40 (152 B) a loop over a just-constructed, still-empty `DynamicVectorClass<StringClass>` (`for (i = 0; i < list.Count(); ++i) { AsciiString item; }`) is removed because `ActiveCount` is the stored 0, yet it leaves state 2 with no action, and the extra state use makes MSVC 7.1 (/O2 /EHsc) keep zero in ebx: 158 B/97 diffs became exact. An empty-destructor or empty-constructor local gave no state. The dropped loop's real contents are not recoverable from the bytes; verified source `game/GameEngine/Source/Common/Rva0013C720OwnerBuild.cpp`. |
| Retail is a frame-only EH stub: `push -1; push handler; mov eax,fs:[0]; push eax; mov fs:[0],esp`, then the restore and `ret`, with no frame allocation and no state store. Its FuncInfo has only NULL-action states and no try block; ours drops the frame (`ret`), or keeps a real funclet and comes out fs-first | Give the function an object whose class has an EMPTY user-declared destructor (a callee-destroyed by-value argument, or a plain local), plus destructible locals in code the optimizer deletes (`for (int i = 0; i < 0; ++i) { L a; L b; L c; }`, `L` with a non-empty destructor). The empty-destructor object becomes state 0 with a NULL action, k dead locals (k >= 2) add k-2 nested NULL states, and MSVC 7.1 (/O2 /EHsc) keeps the frame with no allocation and no state store: push-first in a call-free body, fs-first in a body that calls (measured on 0x004C6AA0). Without the empty-destructor object, or with a single dead local, the frame is dropped; with a non-empty destructor its funclet stays and the prologue is fs-first. Exact on 0x003C7D20 (37 B, two states, by-value argument): `game/GameEngine/Source/Common/Rva003C8340.cpp`, and on 0x004C6A70 (37 B, two states, plain local, no argument): `game/GameEngine/Source/Common/Rva004C6A40.cpp`, and on 0x004C6AA0 (51 B, three states {0: -1}, {1: 0}, {2: -1}): one block with the object and three dead locals (states 0 and 1), then a second block with the object and two dead locals (state 2), `game/GameEngine/Source/Common/BfmeConv1033.cpp`; trials in `targets/game/reverse/attempt_support/003c7d20-frame-only-eh-stubs-20261101.md`. Also exact on 0x0072EAA0 (35 B, plain `ret`, no argument): a plain empty-destructor local plus two dead locals gives retail's single state {0: -1, NULL}, read from our `.xdata$x` (`game/GameEngine/Source/Common/GridDispatch006D2130.cpp`). The same pair also works around real code: on the RankPoints constructor 0x004DAFA0 (206 B, nine virtual calls) it gives retail's fs-first frame with `push esi` after the registration, one NULL state and no state store around the calls; without it the body has no frame (171 B) (`game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/PopupPlayerInfo_RankPoints_ctor.cpp`). In a body that already has a frame (three static guards in the ControlBar scheme setters 0x0049FC90/0x0049F8B0), k dead locals at top level give k-1 NULL states with parent -1 and no empty-destructor object is needed: two give retail's extra {3: -1, NULL}; there it changed no byte. The deleted code is not recoverable. |
| Retail keeps a `push ecx` slot and a store into it that nothing reads, inside a push-first EH frame with no state store, and its FuncInfo has one NULL-action state and no try block; ours either deletes the object (no slot, no store, fs-first frame) or keeps it with a real unwind funclet and an 8-byte state store | Give the object's class an EMPTY destructor (NULL action) and take the object's address in deleted code that also holds a destructible local: `if (0) { L local; use(&object); }`, with `use` declared and never defined. The address keeps the object's storage and its store, the dead local keeps the frame, and no state store is emitted. Measured on 0x002C4910 (86 B, MSVC 7.1 /O2 /EHsc): empty destructor plus dead locals without the address use, 71 B (object deleted, fs-first); a destructor that writes or reads the member (`m_p = 0`, `if (0) sink(m_p)`), 94 B with a funclet and a state store; `if (0) use(&object)` with no dead local, 52 B with the slot but no frame. The object's constructor also chose the argument registers: `if (owner->m_04) m_p = owner->m_04;` gave retail's eax/ecx, `if (p) m_p = p;` gave ecx/edx (4 bytes). Verified source `game/GameEngine/Source/Common/BfmeConv1969.cpp`. The deleted code is not recoverable. |
| Retail materialises a repeated constant in a callee-saved register (`or esi,0xffffffff` then `push esi`) where ours pushes the literal every time | Count the constant's uses inside the arm. Retail reaches the register when the arm also writes the unwind state with it, and the arm only writes that state when it exits on its own `return` instead of falling into the shared tail. Adding `return;` at the end of the arm gave the constant its eighth use, and MSVC then held -1 in esi for six pushes, one `cmp mem,esi` and the state store. Six literal pushes alone never trigger it, and a probe body with twelve pushes still emitted `push -1`, so this is not a use-count threshold on the pushes. Took `?d_005625c0@@YAXXZ` at 0x005625C0 (2797 B) from 1156 differing bytes to twelve on 2026-09-16. |
| Retail allocates a local block four bytes larger than ours and one dword in it is dead, which `/FAsc` confirms because no instruction reads or writes it | Declare the local that sits next to the dead dword as a two-element int array and write only one element. Which element decides where the dead dword lands, so try both. At 0x005625C0 the sealed loop limit as `int limit[2]` with `limit[1]` carrying the value reproduced retail's 52-byte frame and put the dead dword at retail's offset. A volatile int nobody reads and a one-element array both vanish and leave the frame short, and widening a class by four bytes moves every other slot instead. |
| Ours reads a member as a plain int and compares it against a literal (`mov eax,[ecx+N]; cmp eax,-1`) where retail compares the member in place (`cmp dword ptr [ecx+N],esi`) | Give the member its real enum type and read it through an inline accessor that returns that enum. At 0x005625C0 modelling `m_staticLODLevel` as `StaticGameLODLevel` behind `getStaticLODLevel()` also fixed the register MSVC picked for the reload two instructions later. |
| Two arms test the same member against a threshold and share one tail block, and retail places the shared block after the else body while ours places it before | Write the condition so the branch retail takes is the one that reaches the shared block. Retail's `jg` to a shared `push esi` means the source reads `if (level <= 1) { disable } else { plain }`, and the greater-than spelling inverts both arms. Two Options checkbox arms at 0x005625C0 needed this. |
| Records in a member array are read at the right offsets, but ours builds `lea esi,[eax+ebp+0x1b0]` and reads `[esi+0x40]` where retail builds `lea esi,[eax+ebx]` and reads `[esi+0x1f0]`; the register assignment then drifts for the rest of the body | Index the member array at every access (`m_trees[index].m_treeType`) instead of through `T &tree = m_trees[index]` or a record pointer: the reference folds the array's base offset into the `lea`. For a second table indexed by a value read from the first, copy that value into an `Int` local and write `m_treeTypes[type].m_data`. At `0x00734790`, `0x00736150` and `0x0071CF40` this brought the record and type addressing into line with retail; the `0x0071CF40` bank, written with a record pointer, had scored 0.25. |
| An `int` parameter receives a `Bool`: retail materialises it with `xor`, `test` and `setne`, ours zero-extends it with `movzx` | Pass `flag ? 1 : 0` instead of the `Bool` itself. The addTree call inside `W3DTreeBuffer::xfer` 0x007371D0 (1,966 B) needed this on 2026-09-26; passing `doShadow` directly compiles to 1,960 B with a `movzx`. |
| Every instruction matches except the order in which the terms of one x87 sum are evaluated, for example one row of an inlined `Matrix3D::Transform_Vector` | Reordering the terms inside the inline does nothing: in a forced-inline copy of `Transform_Vector` all six orders of the row compiled byte-identical, because MSVC 7.1 reorders the chain itself. (Written out as a plain expression instead of through the inline's `v` pointer, the order does change the code, but none of those six spellings matched.) The order it picked moved with the number of local variables in the function: one extra local changed it the same way at each of four positions tried. At the shrub vertex update 0x0071D5E0 (809 B) the match came from `Real x, y, z` temporaries read from the vertex and fed into the `Vector3` (Zero Hour's routine has `x` and `y`) together with dropping the separate `startVertex` local that Zero Hour keeps; `x` and `y` alone did not match. Six or seven unused locals added to the version without `startVertex` also matched, which is dummy code and was not landed. It is not a guaranteed fix: at `W3DTerrainVisual::addFactionBib` 0x00732130 no count of extra locals from 0 to 12 made the body exact. On 2026-11-05, `Object::getSingleLogicalBonePositionOnTurret` 0x001C1820 (1008 B) landed the same way: the second `Translate(-x,-y,-z)` row 0 needed a net +5 or +6 locals. A dummy-local probe found +5/+6 exact, while +1..+4 and +7..+16 kept 8 diffs. Legitimate named locals were then chosen to reach +6: `Real worldX/Y/Z` from `Get_Translation()` (+3), `Int numBones` (+1), a named bone-query view (+1) and a named drawable view (+1). Each spelling's measured delta is in targets/game/reverse/attempt_support/20261105-001c1820-turret-bone-local-count.md. |

The 1540-byte `updateFormationMembers` bank at `0x00241050` is another
callee-visibility witness: direct `TheGameLogic->findObjectByID` calls plus
the canonical read-only lookup body in `GameLogicObjectLookup.h` change the
cached receiver from `ECX`-then-`EBX` to retail's `EBX`-then-`ECX`. The caller
and the 82-byte lookup both probe exact modulo relocations, and the lookup's
authoritative TU still reports `Functions: OK`. This is **banked, not landed**:
the scoped caller gate still lacks the native delay-map `find` binding and
the class/struct `Coord3D` angle-call ABI view. Do not add another lookup row
or treat a masked probe as proof that those REL32 bindings are resolved.


For the 408-byte wind update at `0x005FE480`, the whole native body already
matched except four EAX/EDX operand bytes loading its two float bounds.
Declaring the lower bound before the upper bound fixed all four, even though
the optimized instruction stream loads the upper bound first. Test the small
declaration-order change; do not infer source order solely from scheduled loads.

## Hard-lane choices generator

The recurring non-EH residues now have a bounded source-level front end:

```text
python3 tools/shape_family_levers.py BODY.cpp --families sib,register,bool,test,copy,store,loop,branch,constant,frame > choices.json
python3 tools/shape_search.py BODY.cpp "MANGLED" 0xRVA --size N --choices choices.json
```

`sib` reverses one independent integer addition, `register` swaps adjacent
independent local definitions, `bool` tries the documented call-result
`unsigned char` temporary before a negation, and `test` reverses operands in a
simple bit-test condition. `copy` inserts a typed pointer alias before one
following null guard or member load, probing whether the compiler should keep
the copy in a separate register. `store` swaps adjacent independent simple
field stores, probing retail store scheduling without reordering a dependency.
`loop` toggles a `while` header and an equivalent empty-init/increment `for`
header, and structures the narrow counted label/goto loop shape behind the
`jle`-guard/`jl`-latch versus one `jge` branch family. `branch` tries both a
folded boolean return and the polarity-inverted two-return form, probing
branch length and tail placement. `constant` materialises a literal boolean
or one-byte scalar return through a named temporary, including the
false/true EAX-versus-byte-register choice.
`frame` promotes a simple integer local to an indexed two-element array and
rewrites its uses, probing the dead-dword frame shape documented above.
Each edit is a hypothesis and `shape_search`
rejects assembly injection. The five hard-lane SIB bodies
(`0x0078D410`, `0x0078FDE0`, `0x0078FF40`, `0x007901F0`, and `0x005A0450`)
were re-probed with their first-divergence offsets; the compiler kept the
opposite base/index encoding, so these are recorded as an exhausted family,
not as a reason to add inline assembly. The two commutative TEST bodies at
`0x002D9F90` (+0x2f) and `0x002D9F30` (+0x34) likewise remained compiler-
canonical after the generated operand reversal; their body-level blocked
verdicts name that offset and the exhausted `test-operand-order` lever. The
copy-lifetime pair at `0x00347DA0` (+0x81) and `0x009F2AE0` (+0x12) also
remained non-exact after typed alias, cast, and volatile-alias alternatives;
the compiler still copy-propagated or selected the source register. Their
blocked evidence names the exhausted `copy-lifetime` choices. The
same distinction applies when a register, boolean, or TEST alternative
produces a new shape but not a masked exact match: bank the best source and
record the residue.

## Search-loop failure tails

At `0x007334B0` (161 bytes), embedding the state update inside the entry-search
loop merged retail's separate not-found and invalid-entry returns. Extracting
the search into a `__forceinline` pointer-returning member, then checking its
result and the entry fields with separate early returns, matches all 161 bytes.
An ordinary inline member was not inlined and produced a 120-byte caller;
forcing this real search operation inline recovered the full body. The witness
is `W3DTreeBufferRva007334B0.cpp`. No barrier, volatile access, or assembly is
needed. This is a source-structure lever, not proof that every duplicated tail
comes from a helper; verify each candidate independently.

The adjacent 444-byte force application at `0x007331F0` needed the same
inlined lookup and **separate** early returns for its two record guards.
Combining those guards with `||` still merged a ten-byte failure tail.
After splitting them, moving the second float multiplication before the
state stores recovered the remaining scheduling bytes. Its native matrix
identity/translation and typed FX calls then matched the complete body.
At `0x001775A0` (299 bytes), the shared failure/success exits also depend on
structure: keep the guarded work in one nested block, route its successful
exits through `goto success`, and share one failure label. Direct failure
returns moved that epilogue into the body. After the logger call, use
`m_field1c->getGoalObject()` rather than a cached `machine` local; retail
reloads the state-machine pointer from `this + 0x1c`. The `+0x44` virtual slot
and owner identity remain opaque.

## Local order keeps a frustum test's spill shape

The 91-byte sphere-visibility body at `0x0073DF50` matches with the actual
`CameraClass::Get_Frustum()` helper when its body starts with a local camera
pointer, then constructs a `Vector3`, default-constructs `SphereClass`, and
assigns `Center` and `Radius` separately. The earlier named-vector plus
`SphereClass(vector, radius)` spelling left a same-sized body with 31
non-relocation differences. Keep this compiler-facing local sequence; no
volatile access or assembly is needed.


## Compiler-private ABI: compile the static helper with its caller

At `0x0072FCA0`, the track binder passed a render object in ESI, one bone
name in ECX, and another on the stack to `computeTrackSpacing`. An external
declaration could not reproduce this private convention; an old bank even
declared the helper with unrelated argument types. Copy the actual static
helper's source into the caller TU and use its real `RenderObjClass*` and
two string arguments. With the native render-object/math headers, VC7.1
reproduced both the 155-byte caller and the already-matched 201-byte helper,
including the register convention. Verify BOTH bodies: matching the caller's
relocation-masked call alone does not prove its helper ABI. This is ordinary
C++ compiler optimization, not a reason to add an assembly adapter.

The same-TU visibility lever also applies to a normal member call: at
`0x0072EEB0`, declaring `releaseTrack` externally made the caller save its
owner in EBP. Providing the actual 137-byte definition let VC7.1 observe that
the callee preserves ECX; the 263-byte caller then matched exactly. Check the
callee too, and do not substitute an empty or simplified stand-in just to
change register allocation. Witness: `TerrainTracksSystemUpdate.cpp`.

## Private register convention needs a callee with no spare callee-saved registers (2026-11-06)

`0x0058B610` (415 B, `Rva0058D770Rank.cpp`) takes the object in ESI and two
out-pointers in EDI/EBX from its gen-dump callers and saves none of them.
With a TU-local stub caller, VC7.1 `/O2` first passed only the object (in
EBX) and left both pointers on the stack, saving EBP/ESI/EDI/EBX: the
helper copied a returned 8-byte iterator into a second local, which the
compiler kept in ESI/EDI. Reading it through
`const Iterator &next = *(Iterator *)&nextRaw;` kept it in memory; with
those registers free, all three arguments moved to ESI/EDI/EBX with no
saves and the body matched once the iterator type got a user copy ctor
(in-place argument copy) and the tail became
`return *rank > 1 || *fraction >= 0.0f;`. Parameter order was inert.
Observation: the private convention assigns register arguments only when
the callee needs no other callee-saved register; it is a hypothesis that
this generalises (0x001E49E0, which keeps EBX for a temporary, still gets
its source in EDX). Commit 961eef3a58.

## A body with no callers that reads its argument from EAX is an inlined file-local function (2026-12-28)

0x0090C260 (19 B: `cmp eax,60; jl; cmp eax,64; jg; mov eax,1; ret; xor eax,eax; ret`) and 0x0048E3F0
(4 B: `shl eax,24; ret`) have no reference anywhere in retail. When VC7.1 `/O2` inlines every call to a
`static` function it can still emit the body, with a private register convention, so the source is an
ordinary `static` function plus one use of it in the same file. Do not mark it `noinline`: the range test
then returns its bool through AL (16 bytes, not 19).
Measured in `game/Libraries/Source/WWVegas/WW3D2/Rva0090C260InRange60To64.cpp`.

## Reload a member after a native aggregate update

At `0x00733000`, native `Vector3`, `Matrix3D`, and `SphereClass` operations
matched through the sphere-center scale, but caching the scale for both center
and radius emitted 393 bytes instead of 397. Retail consumes the cached x87
value for the center's Z component, then reloads the record's scale for radius.
Keep the local for `bounds.Center *= scale`, and use the member expression in
`bounds.Radius *= records[index].scale`. This reproduces all 397 bytes without
barriers, volatile, or assembly. Inspect the actual reload before applying this
lever; a cached local and a member access carry different aliasing information.

## Coordinate setters after matrix transforms

The 1,207-byte tree toppling update at `0x00733580` uses native
`Matrix3D::In_Place_Pre_Rotate_X/Y` and `Transform_Vector`. Copying the
transformed vector into a separate coordinate with three direct stores gave
1,215 bytes and an extra 12-byte stack temporary. Passing the vector through
a layout cast removed the temporary but gave 1,205 bytes: the X result was
stored before Y was calculated, unlike retail. Using the native
`Coord3D::set(x, y, z)` operation after the transform matched all 1,207 bytes
without the cast. The setter's arguments are computed before its field stores;
do not replace it with sequential stores merely because they look equivalent.
The witness is `W3DTreeBufferRva00733580.cpp`; the setter is defined in the
reference `Lib/BaseType.h`.

## Constructor cleanup evidence

Before changing constructor cleanup states, inspect the retail unwind map with
`python3 tools/eh_info.py 0x<RVA>`. It prints each state's predecessor and cleanup
instructions, resolving one ILT jump. It deliberately does not infer names or
callee boundaries. At `0x005FFBB0`, state 0 passes the original `this` to
`0x005E9B90`, whose two vptr stores cover offsets 0 and 4; state 1 adjusts `this`
by 8 before calling `0x005E9AA0`; state 2 destroys the stack handle. These are
evidence for an eight-byte composite base and a separate values base, not three
independent four-byte bases. Inspect the full cleanup target, including branches
after its first `ret`, before assigning its identity or boundary. The tool
accepts only the witnessed VC7.1 prologue/handler form and fails explicitly on
other forms. The supported registration-load-first variant begins with
`mov eax,fs:[0]` before `push -1; push handler`: `0x00732130` has one unwind
state whose cleanup calls `0x000FFCA0` on its local geometry object. This
distinguishes a scoped copy requiring cleanup from raw stack storage. Its
output is evidence for reconstruction, not byte-match proof.

## Filter construction: visible non-retaining constructors

`Rva002622D0Collect.cpp` (532 bytes) initially kept a six-word mask
temporary in separate stack storage: frame `0x84`, retail `0x6C`.
The real `PartitionFilterAcceptByKindOf` constructor copies both masks;
it does not retain either reference. Giving the TU its complete, independently
exact 102-byte constructor at `0x000C3DD0`, with `__declspec(noinline)`,
lets VC7.1 reuse the mask's storage for the relationship-filter temporary.
This is the same callee-visibility mechanism as the pathfinding lookup below,
not permission to invent a non-retaining stub or shorten a lifetime.

Native `BitFlags<192>` construction also matters. The immediate `0x40000`
belongs to the fourth word here: bit **114**, not bit 18. Derive the word
offset before assigning a semantic flag name. Temporary filters are destroyed
after iterator initialization and before iteration, as in the other filter
witnesses.

The 193-byte dispatch body at `0x001743C0` also needs two 40-byte
`_STL::bitset<320>` values passed by value. Construct each with the
one-index `kInit` constructor (bits 280 and 279) and pass them to slot 94 in
reverse local order. A set-based wrapper remained 195 bytes with 131
differing bytes; the constructor-shaped wrapper matched all 193. The wrapper
and slot stay address-derived: this byte match does not prove semantic flag
names.

The caller's nested pointer-vector base exposed a second boundary: native
inlined node allocation emitted 130 bytes, whereas retail's 97-byte base at
`0x001D95B0` calls the 29-byte node allocator at `0x00061CE0` out of line.
A TU-local specialization of the scoped pointer allocator preserves the
zero-count check and element-size multiplication, but calls that real,
independently exact allocator through a noinline definition. This recovers
the base without changing the 532-byte caller. It is a local template
inlining decision, not a reason to change the shared allocator or pin a
130-byte emission to a 97-byte body.

The 898-byte LevelGrant action at `0x00260180` exposed the same issue for
object-status masks: use native `BitFlags<86>` (12 bytes), not a hand-written
three-word struct with chained zero assignments. Native temporary construction
removed an extra EBP lifetime. Its `0x20` store is in the second mask word,
so the absolute bit index is **37**, not 5. Two other semantic details were
necessary for the exact body: sequential, left-associated filter appends
(`a.link(&b)->link(&c)`), and the query position at the primary owner's
`this + 0xB0`, not at its nested Object pointer plus `0xB0`. Trace the receiver
reloads independently; matching field displacements do not identify the owner.

The 777-byte DominateEnemy action at `0x0025AEE0` confirms the distinction:
its 32-byte filter is two `BitFlags<86>` masks, not one `BitFlags<192>` mask
despite equal total storage. Identify the installed vtable before choosing
the mask type. Its template accessor needs an explicit null return before
following the override; the caller still dereferences that result, as retail
does. A signed-byte high-bit test `(value & 0x80) != 0` produces retail's `js`
where `value < 0` produces `jl`. Finally, its local-static key initializes from
`"TemporarilyDefectUpdate"`, not the enclosing class name: inspect string
relocations even after a masked probe says exact.

For the 806-byte GrabPassenger action at `0x0025F2D0`, finish the control-flow
inventory before changing compiler flags: retail has **three** nearest-object
queries, including the `0x2000` option path. Its two distance calculations need
different local shapes: interleave each terrain-point component copy with its
subtraction, but keep the object-position delta as a `Coord3D`. A whole-struct
copy followed by both calculations gives different x87 spill scheduling.
The final dispatch reloads Object through the secondary receiver rather than
reusing the earlier Object local. Preserve that reload and the observed
null-target branch; do not initialize or copy coordinates on a path where
retail does neither merely to make the reconstruction look safer.

The 250-byte Lightning emission velocity method at `0x005FB220` needs the
global, non-trivial `Coord3D` class and the emission interface's secondary
receiver at enclosing-object `+0x18`. A trivial namespaced return struct is
not the same ABI evidence even when its three floats fit. For the x87 body,
retain the upstream LINE algorithm's statement order: default-construct
`up`, assign its components `0.0, 0.0, 1.0` separately, perform the two native
static `crossProduct` calls, then assign each result component as
`perp.component * speed + up.component * radialSpeed` before returning the
named `Coord3D`. Value-constructor initialization and flattened scalar
reconstructions produced different x87 schedules. Independently verify the
referenced float constants and installed interface table, not just masked
bytes. This is a source-level lifetime and expression-order lever, not a
reason to insert floating-point assembly.

The Sphere emission-position body at `0x005FAA40` isolates a native copy
construction lever. `Coord3D result = *FillUnitVector(&randomPoint)` compiled
to 109 bytes and diverged at `+0x35`; spelling `Coord3D result; result =
*FillUnitVector(&randomPoint)` invokes implicit memberwise assignment and
compiled to the exact 117-byte retail body, including the three integer
loads/stores before the x87 multiplies. This is an ordinary `Coord3D` lifetime
choice; no volatility, barrier, or register forcing is involved.

## Nullable grid accessors: preserve the bounds helper

`Pathfinder::getLayer` at `0x003D93A0` landed at 105 bytes after retaining
an inline, nullable ground-cell lookup rather than flattening its four bounds
checks into the caller. The helper returns the row address plus `y * 16`
inside the valid extent and null otherwise; the caller checks that pointer
before reading packed layer bits 6..11 at cell offset `+0x0c`. The earlier
103-byte bank folded away retail's separate pointer `test` instruction.
The landed source uses ordinary, nonvolatile storage: removing an experimental
`volatile` qualifier still matched exactly, so volatility was not the lever.
This helper represents only the ground-map subset of the native layer-aware
cell accessor, not a newly discovered exported overload. Try the same source
structure on related bounds-and-cell near misses, but verify each body rather
than assuming the instruction will survive every inlining context.

## Model-condition bit masks: retain the native accessor layers

When retail materializes a constant mask in a register (`mov eax,mask;
test eax,ecx; or ecx,eax`) but a raw word expression emits an immediate OR
or a compare against the updated word, preserve the native accessor layers:
a small condition wrapper with inline `test/set/reset` forwarding to
`_STL::bitset<320>`, consumed by a free `__forceinline` conditional-update
helper that calls the real Object notifier. Calling bitset directly from an
Object member was not equivalent for VC7.1's code generation.

Verified witnesses are `Rva0025EF90ChargeApplication.cpp` (230 B),
`Rva0018E210TurretAngleConditions.cpp` (405 B), and
`TurretAI::friend_turnTowardsAngle` in `TurretAI.cpp` (274 B). The last went
from an 11-byte residual to exact with the accessor layers; direct bitset
calls still differed by 53 bytes. Its canonical-header integration also
needed BFME's callback slot `0x30`, not the reference header's `0x20`.

Keep the full field base and the bit index honest: Object's 40-byte array
starts at `+0x110`; accesses at `+0x114`, `+0x124`, and `+0x130` are interior
words, not new arrays. Derive names from the shipped enum table rather than
Zero Hour's different numbering. This lever does not validate a routine's
identity or excuse a changed lifetime or comparison.

A smaller TU-local form also reaches it: a flags struct whose inline `test`
returns the masked WORD (`m_bits[i >> 5] & (1u << (i & 31))`), not a bool.
`!= 0` makes VC7.1 emit `shr`/`test al,1` instead. `AIMoveAndDeleteState_onEnter.cpp`
(0x0017A430, 196 B) sets bits 60 and 241 through that `test` and a matching
`set`, each followed by `notifyModelConditionChanged`.

Also check that the attempts log entry is not stale: `grep ,0xRVA, targets/game/reverse/functions.csv`
-- if the row already points at a `.cpp`, someone landed it.

## Verified results from the Astra campaign (2026-09-04)

These are targeted hypotheses, not flags to apply to every translation unit.
Each landed through the ordinary relocation-aware byte and identity gates.

| Observed mismatch | Proven cause and bounded experiment |
|---|---|
| Two identical branch tails merge into one; body is seven bytes short | In `luaV_execute` (0x00997C80, 2924 B), an MSVC `_WriteBarrier` intrinsic inside one conditional-pop arm preserves both tails while emitting no instruction or relocation. `_ReadWriteBarrier` also worked; `_ReadBarrier` added five bytes. Document this as reconstruction shaping, not original source. The same experiment did not solve Weapon or road-junction register drift. |
| A large constructor lacks 16 frame bytes and several EH states | In the ParticleBuffer copy constructor (0x00989A20, 4714 B), four texture getters return owning one-pointer handles through hidden result slots. Legacy raw-pointer declarations hid their lifetimes. TU-local ABI shims, normal destructors, and the retail `else if` LOD clamp recovered the whole body. Check getter retain, setter handle-address consumption, cleanup release, and a matched caller before assigning identity. |
| Constant-2 register reuse spreads through a body with local statics | `ParticleBufferClass::Render_Line` (0x0098AD00, 1763 B) needed `/EHsc` instead of the build default `/EHsc-`. The default emitted extra EH states 0/2/4 around `atexit` registrations; that state 2 induced unrelated-looking EBX reuse. Retail omits those states. Correcting the exception model recovered the whole body without forced registers or barriers. |
| Final `rep movsd` setup has its source address and count loads swapped | In the terrain matrix helper (0x007DCF00, 281 B), put the final matrix assignment inside each branch after its last matrix multiplication. MSVC still merges the copy tails but emits retail's `lea esi` before `mov ecx,16`. Explicit intrinsic `memcpy` did not help. Independent relocation review also corrected the old bank's terrain-global name and reversed scale signs; masked equality alone hid both defects. |

## Additional verified family results (2026-09-04)

- Shader resource cleanup: an inline `int decrement(int *p) { return --*p; }`
  followed by a separate member zero test preserves retail's address materialization.
  Use the global object directly in the guarded `Release_Ref()` call; caching it
  in a local changes register allocation. This recovered shutdown (0x00717DA0,
  187 B), dependent-resource cleanup (0x00717C90, 218 B), and resource creation
  (0x00716770, 399 B). Counter wrapper classes and volatile fields were unnecessary.
  Identify the object independently: VA 0x012F9D1C holds a DX8 vertex buffer,
  proved by the matched constructor at 0x0091F2F0, despite an old bank calling it
  a texture. COM `Release` alone does not identify the resource subtype.
- Lua `codepushbool` (0x0099EF70, 151 B): `__assume(i != 0)` after instruction
  encoding preserves the encode/codelineinfo ordering without emitting bytes.
  The assumption is justified by the nonzero OP_PUSHBOOL opcode, not merely by
  the desired disassembly. Do not generalize it to opcodes that may encode zero.
- StreakLine construction: the real empty Vector3/Vector4 constructors retain
  null EH states that a POD declaration loses. Nonthrowing array deallocation
  also recovered the StreakLine and MaterialInfo destructors. Inspect the actual
  member constructors and deallocation contract before inventing guard objects.
- MaterialRemapper mesh mapping (0x0092F2C0, 493 B): retain each source owning
  texture handle as a loop local, while passing the remapped temporary to the
  setter. Nested getter/setter expressions give different cleanup lifetimes.
- Display clock wipe (0x006EBF20, 2319 B): restore the original parentheses in
  `start + (width / 2 * percent)` and equivalent height expressions. They constrain
  MSVC 7.1 x87 reassociation even when the algebra is otherwise equivalent.

These are verified source-shape examples, not claims that the reconstructed
spelling is the original EA source. Failed neighboring hypotheses remain banked.

## Solo viewport family results (2026-09-05 UTC)

- Viewport rendering at 0x00716AD0 (913 B): all instructions matched but 38
  stack-displacement bytes differed. Two separate display-dimension floats,
  instead of a `Coord2D` local or a two-element array, restore retail's stack
  placement. Constructor, assignment, inheritance, and declaration-order changes
  did not fix the aggregate version. The vertex-buffer layout and owning append
  lock came from independently matched creation and lock functions.
- The adjacent quad renderer at 0x00716F50 (532 B) reuses that model. Keep
  `inverse = 1.0f / size` and `halfTexel = inverse * 0.5f` as separate locals;
  a single expression lets MSVC fold the numerator, removing a retail FPU
  instruction. Populate each vertex's position, color, and UVs together. Both
  complete bodies passed the normal relocation-aware byte gate and have a
  matched highlight-filter caller. Neither needs new symbol pins or inline asm.

## Verify the deleting-destructor ABI before chasing frame layout

`Campaign::newMission` (RVA `0x005BC7C0`, 343 bytes) was banked as a
stack-layout near miss. The old shim emitted 337 bytes. Modeling the retail
null check and virtual deleting-destructor call (`push 1; call [edx]`) made
the complete body exact; explicit virtual destruction emitted flag zero.
Mission's retail vtable at VA `0x0110F658` leads through `0x0044534A` to
`0x009BBDF0`, whose flag-one path calls global delete at `0x00C81EB0`.
The Generals reference's get-pool / destroy / freeBlock implementation is
therefore not the lifetime model for this BFME caller. The accepted source
uses a TU-local lifetime view and emits no vtable. For another family, trace
its actual vtable and free path first; this is not a global pool-shim change.

## Fleet tools (all read-only except add_match/re_log)

| Need | Tool |
|---|---|
| Send a worker fresh, non-stale work with per-body context | `python3 tools/brief.py --dump <gen_asm file> \| --rvas ... \| --csv <worklist>` |
| Find banked bodies already landed, or whose blockers got resolved | `python3 tools/stale_partials.py [--stale] [--requeue out.csv]` |
| Find which one pin/model unlocks the most dump bodies | `python3 tools/dump_families.py [--show N]` |
| Whose function is this (vtable in the prologue) | `python3 tools/vtable_lookup.py <vtable VA>` |
| Compile, retail-diff, name the wall | `python3 tools/probe.py <cpp> "<symbol>" 0x<RVA>` |
| Per-site inline-ctor load order | Same `__forceinline` ctor inlined at N macro sites; retail loads the buffer pointer first at early sites but the terminator byte first at late sites (`mov cl,[m_NullChar]` before `mov edx,[esp+N]`), ours pointer-first everywhere (1 byte off: AL short form). | Add a tag-overloaded ctor variant reading the byte through `*(volatile char *)&m_NullChar` and use a second macro for the late sites only; the volatile read forces byte-first at those sites and leaves the others alone. Landed 0x00717E90 setShroudTex (2072 B) with the last 3 of 8 sites switched. |
| Static function with a private register convention | Retail body reads its argument from esi with no stack load and starts with `push ecx`; a standalone extern function compiles a normal prologue (twin landed inside its big ported TU, the copy did not). | Declare the function `static` and give it a TU-local caller (marked absent-from-retail); MSVC 7.1 then passes the argument in a register exactly as in the port. Landed WOLLobbyMenu and LanLobbyMenu shutdownComplete (0x004F98B0, 0x004CE910). |
| Store-before-load ordering via escaped address | Retail stores a static flag before loading through a pointer parameter; ours sinks the store next to the call. Volatile does not move it. | The flag's address escapes somewhere in the retail TU, so MSVC cannot prove the pointer does not alias it. Add an absent-from-retail helper returning `&flag`; the store then stays ahead of the pointer load. Landed 0x004CE910. |
| Twin inside a large ported file: copy the include block | Copying only the function and the obvious headers produced a wrong field offset (MeshClass::Model at 0x94 instead of 0xc8). | Header order defines the class layouts; copy the ported file's cl: line and its full #include block into the new TU. Landed 0x006F8720. |
| sret result addressed through eax | A helper returns a record by value (sret slot pushed first); retail then uses the returned eax as the record's address (`mov edi,eax; push edi; mov cl,[edi+4]`) and starts the record's EH state after the call, while a named local (or a reference bound to the result) makes MSVC re-derive the address with `lea [esp+N]` (+3 bytes). | Make the record a full-expression temporary consumed inside the next call: `insert(Record(helper(a, b)))` with a small adapter struct deriving from the pair type. Destruction order then matches retail too (pair first, record second). Landed 0x003476F0 setHumanImpassableArea (192 B). |
| STLport helper kept out of line (`_M_create_node`, `__destroy_aux`, `_M_fill_insert`...) or an extra try/catch region where retail inlines the node creation straight from `__node_alloc::_M_allocate` | Retail game TUs were built with STLport exceptions off per TU: `#define _STLP_NO_EXCEPTIONS 1` before the vendor `<map>`/`<vector>`/`<list>` (before `PreRTS.h` in port-style TUs, with `#include <map>` first so the default node allocator is kept). Landed the `_M_insert` family, hinted inserts (684, 1122, 629 B), vector twins, PSPlayerStats dtor. Second copies of a claimed name take an alias tag (empty comparator subclass / tagged element); `build/autopin.py` pins the callees. **Per-TU flag form (2026-11-09):** a TU built `/EHsc` without `/D_STLP_NO_EXCEPTIONS` emits try-wrapped, larger STLport COMDATs (list<Object*>::insert 38 B call-out vs retail 53 B inline; vector<ScienceType>::_M_insert_overflow 332 B vs retail 282 B) that are not retail's; appending the flag to the `// cl:` line fixes them with no source change (4fced9a91, f92973a65, f63758f54, cdefd60b9, dc97754ab, d72710cd7: link_check comdat lines per TU fell e.g. PeerThread 84->7, PlayerTemplate 55->3, ObjectCreationList 56->8). Check with build.sh: GSConfig.cpp FAILs `uw_00c3fefd` with the flag, so verify before batching. |
| Extra `mov [esp+N],-1` (EH state reset) after a vector-constructor iterator or array new, plus a loop-alignment `lea` NOP, 8-16 bytes long | Retail's TU saw `operator delete[]` declared `throw()`: with a nothrow array delete MSVC 7.1 has no reason to reset the EH state before the later `delete[]`. Declare `void __cdecl operator delete[](void *) throw();` before the includes (VectorClass<Vector2/3/4>::Resize, 480/515/550 B). |
| Twin of a port function blocked because adding a define to the port breaks its gen-funclet rows | The dump is a copy-paste twin in another retail TU: copy the whole port source into a new file, add the define, wrap everything after the includes in `namespace RvaXXXXXXXXTwin { }`, claim only the twin; autopin resolves its file-local statics and string literals (DIR32) to the retail copy's own (WOLWelcomeMenuUpdate twin 1164 B). |
| Body 4 bytes short: retail keeps `test edi,edi ... je` (the `delete` null test) after the next-link load; ours drops the test, or moving the store under an explicit `if` gives test/branch/store instead of retail's test/store/branch | VC7.1 folds the `delete n` null test once `n` itself has been dereferenced. Read the link through the FIELD, not the local: `e->m_list = e->m_list->m_next; delete n;`. Volatile reloads, a do-while, an explicit `if (n)`, and an inlined pop-front all still fold it (BfmeSecondZUnregister.cpp, 92 B). |
| Store-only body, every store right, but the incoming argument sits in the wrong scratch register (retail `mov edx,[esp+4]` then `mov eax,ecx`, ours `mov eax,ecx` then `mov ecx,[esp+4]`) | The allocator gives ecx to whichever value is first materialized after `this` is copied out. Move one constant store AHEAD of the argument store in the source: MSVC schedules the store anyway, but it claims ecx for the constant and pushes the argument into edx. Landed 0x001A1A40 (51 B) on 2026-09-16 after a ctor form, a reference return, a pointer return, /G5 /G6 /G7 /Ot /O1 /Os and eleven other store orders all left the two prefix instructions swapped. |
| Retail computes a count with a memory operand (`mov edx,[ecx+0x28]; sub edx,[ecx+0x24]`) and reloads the same field after the branch, while ours keeps that field in a callee-saved register and spends a `push esi` | MSVC common-subexpresses the member load across the branch because the guarded arm indexes through it. `_ReadWriteBarrier()` as the first statement of the guarded arm stops that: the count keeps its memory operand and the arm reloads. Took 0x00206100 from 64 bytes to all 61 on 2026-09-16. The same body also needs an out-pointer parameter rather than a twelve-byte return, or the allocator wants a fourth register, and an unsigned range compare, which is what makes `jae` instead of `jge`. |
| A float sum of three or four products comes out in the wrong order and no parenthesisation changes it | MSVC 7.1 canonicalises a float sum into ascending operand-address order and ignores the source tree, so parentheses buy nothing. Write the sum as a statement chain instead: `float s = c*z; s = s + b*y; s = s + a*x; result = s + d;`. That took 0x006E1BE0 from 44 differing bytes to 6 on 2026-09-16, where six parenthesisations, /Op, a by-value argument struct and array indexing had all produced the same ascending order. |
| Whole body the right size but two registers exchanged all the way through, with retail walking a chain in ecx and MSVC walking it in eax | Retail returns a small object BY VALUE through a hidden pointer, not through an out parameter. Give the returned class a copy constructor: MSVC returns a four- or twelve-byte class in registers until it has one, and the hidden pointer changes which register the allocator hands the chain. Landed 0x008951B0 (52 B) and 0x00206100 (61 B) on 2026-09-16, after local-definition order, arm order, barriers, out references and member-wise stores had all left the exchange alone. |
| Retail copies three floats with `fld`, `fld`, an integer move and an `fxch`, over a stack frame whose only surviving store is dead | The source copies the argument member by member into a local, not with a whole-struct assignment. A struct assignment gives three integer moves and no frame; the member-wise copy leaves the frame, forwards two members through the FPU and keeps the third store. Landed 0x001B49E0 (44 B) on 2026-09-16. |

| Every byte matches but this toolchain writes a `lea` or `mov edi,edi` nop ahead of a loop head and retail writes none, or retail writes one and this toolchain writes none | No FLAG moves it, but the loop BODY can (2026-09-29). The aligner is arithmetic on the head's offset from the function start: it pads a head at mod-16 9..15 (1..7 bytes: `nop`, `lea ecx,[ecx]`, `lea ebx,[ebx]`, `lea esp,[esp]`) and never at 0..8, measured with an inline-asm filler sweeping the head over offsets 0..31; preceding-function length (40 variants, with and without /Gy-) never moved it. Give the optimizer a reason to reshape the loop AFTER alignment: re-test the element pointer inside the body even though the loop condition just proved it (`while (*p) { T *e = *p; if (e) { ... } p++; }`). That dropped the 7-byte pad and landed `W3DGhostObject::removeParentObject` 0x006BC750 (72 B) instruction for instruction after ten sessions; `while`/`for`/`do`, a hoisted cursor with `break` and a `goto` loop all kept the pad. Try it before recording a pad verdict. Older notes: The sweep on `?doTeamForceEmotion@ScriptActions@@` at 0x002F75D0 (121 B, six-byte pad) tried /Os /O1 /Og- /Oy- /G5 /G6 /G7 /Gy- /Gd /Ob1 /Oi- /Gs- /GF- /Oa /Ow /Op /GX and /Zp1, and only the four that rewrite the whole body drop the pad. Putting another function ahead of this one in the file does not move it, with or without /Gy-, so the pad does not come from a location counter running across the text section. The same pad blocks `?giveUpgrade@Team@@` at 0x000ED9D0 by five bytes and 0x001A2D50 by six, while retail pads two bytes at 0x00107A50 where this toolchain pads none. All four functions start on a 16-byte boundary, so the two compilers disagree in both directions at the same offsets. |

## AI pathfinding: authentic lookup visibility

`AIUpdateInterface::doPathfind` (RVA `0x0027B3A0`, 2031 bytes) was six
non-relocation bytes short of an exact match: two independent loads after
`destroyPath` appeared in reverse order. Local ordering and volatile reads
did not recover it. The out-of-line `findObjectByID` declaration hid the real
BFME hash-map lookup, which differs from Zero Hour's later flat vector.
Giving the TU-local lookup view its authentic body with `__declspec(noinline)`
recovered the caller exactly and allowed the old volatile cast to be removed.
The visible helper independently matches all 82 bytes at `0x0009A510`, and all
69 claimed emissions in AIUpdate.cpp pass the normal gate. This is another
case where callee side-effect knowledge affects scheduling in its caller;
the helper must be real, not an invented pure stub.


The same mechanism recovered two more AI siblings from real source:

- `blockedBy` (`0x00274630`, 1052 B): the opaque
  `Thing::bfmeRelativeAngleTo` call kept address-taken coordinate locals in
  separate stack slots. Its authentic non-inlined definition lets VC7.1 prove
  the pointers are not retained, reducing the frame from 0x5C to retail 0x4C
  and restoring copy scheduling. The helper independently matches 214 B at
  `0x00150510`. Nontrivial Coord3D copying is also required; the helper's
  arithmetic-only delta stays a trivial three-float temporary.
- `setPathFromWaypoint` (`0x00270B40`, 398 B): an inline Coord3D copy constructor
  reduced the mismatch to one swapped load/store pair (seven bytes at +0x94).
  Local-order, memcpy, flag, and copy-expression variations did not fix it.
  Exposing real `Path::prependNode` with `__declspec(noinline)` and its real
  inline PathNode constructor recovered the caller exactly. The helper also
  independently matches its existing 104-byte body at `0x0026E4D0`.

For a remaining load/store swap or excess frame slots, inspect the actual
called helper's memory effects before attempting register-order variations.
Keep the authentic helper and verify its emission; a fabricated side-effect
stub would manufacture a compiler assumption rather than recover the program.

## GameSpy packets: preserve native accessor expressions

An inlined getter can affect VC7.1 register allocation even when its result is
the same member load. The BFME results packet at `0x006386F0` compiled to
1694 bytes with direct seed/quick-match field reads, against retail's 1684.
Restoring `getSeed()`, `isQuickMatch()` and `getQuickMatchType()` as ordinary
inline accessors recovered all 1684 bytes. The earlier bank had broad register
and stack-home drift, not merely ten isolated extra bytes. The complete source
is `GameSpy/GenerateGameSpyGameResultsPacket.cpp`.

The same source-level context helped the 1583-byte ladder packet at
`0x00639190`: native seed, ladder-port and quick-match getters restored the
register schedule. The final one-byte difference was a real extra leading
variadic argument at `+0x4AB`. That malformed retail call shifts the format's
values and can feed a small integer to `%s`; preserve and document it for byte
matching rather than silently correcting it. This body's previous 1580-byte
claim also omitted its final `ret 4`, proven at `+0x62C` before INT3 padding.

For `PlayerInfoMap::operator[]` at `0x006359C0`, STLport's old built-in
value-initialization workaround emitted an extra `__default_constructed`
call. Selecting direct `PlayerInfo()` construction locally before parsing
`<map>` recovered all 288 bytes and the register schedule. See
`GameSpy/PeerDefs_PlayerInfoMap_Subscript.cpp`; no vendored header was edited.

## Special-power containers: access expressions and lifetimes

At `0x0025C7C0` (266 B), caching a separate vector-entry pointer produced a
264-byte weighted-choice body with 179 non-relocation differences: VC7.1
hoisted the extent and changed the loop and register allocation. Keeping
`choices[i]` in the accumulation and string selection recovered the complete
body, including its extent reloads. The entries contain an owning AsciiString
and a float; accumulation truncates to an integer after each addition.
See `Rva0025C7C0ElvenWoodChoice.cpp` under Object/SpecialPower.

At `0x0025ED50` (355 B), the filter objects die at the end of the iterator's
initialization expression, **before** the enumeration loop. Named locals that
survive the loop change both lifetime and emitted cleanup. Genuine temporary
virtual filters, STLport's `_STLP_NO_EXCEPTIONS` configuration, and copying the
ObjectID to a local before `list::push_back` recovered the body. Passing a
reference to the Object's field instead changed the allocation/load schedule.
See `Rva0025ED50ChargeTargets.cpp`; it uses actual three-slot BFME filter
views and verified vtables, not hand-written vptr stores or dummy predicates.

## Read the member again instead of caching it in a local

Retail sometimes computes a sub-object address before it loads through that
address. The 156-byte body at `0x00615FE0` reads a pointer member at +4 as
`mov eax, [edi+8]`, `add eax, 4`, `mov eax, [eax]`. The obvious C++ spelling
compiles to the shorter `mov eax, [ecx+4]` and shifts the rest of the body by
two bytes. Five other spellings of the plain member load fold the same way:

- a cast through `char *`
- a cast through `unsigned int`
- an array member that decays to a pointer
- a second base class placed at offset 4
- a pointer local holding `&obj->member`

Caching the member in a local inside an inline accessor folds too. What splits
the address off is reading the member several times through one accessor and
letting VC7.1 common up the loads. This spelling reaches all 156 bytes:

```cpp
Overridable *getFinal() const
{
    if (m_override != 0 && m_override->m_nextOverride != 0)
        return (Overridable *)m_override->m_nextOverride->getFinalOverride();
    return m_override;
}
```

The matched `LivingWorldRegionManager::rva003C8A50` at `0x003C8A50` shows the
same shape from another angle. It passes `candidate->m_name` by const
reference into an inline `compare` that reads `that.m_data` twice.

## Write a bounds test as one conjunction, not four early returns

VC7.1 compiles `if (a < b) return fail;` to `test ah, 1` plus `jne`, and
`if (a > b) return fail;` to `test ah, 41h` plus `je`. Retail's 202-byte Apt
point-in-bounds test at `0x008C6730` uses `test ah, 1` with `jne` and
`test ah, 41h` with `jp` instead. The `jp` form also branches on an unordered
compare, which is the jump-if-false of `a <= b`, not the jump-if-true of
`a > b`. Writing the four tests as one conjunction produces exactly that:

```cpp
if (x >= bounds.left && x <= bounds.right
    && y >= bounds.top && y <= bounds.bottom)
    return AptInteger::Create(1);
return fallback;
```

The same edit also fixed which callee-saved register held the argument count
and moved the success block ahead of the failure block, so a residue that
looked like three separate problems was one.

## A frame four bytes too big: put the local in its own block

When every stack displacement in the body is exactly four higher than retail's
and nothing else differs, the frame carries one extra slot. The compiler will
say which one. Add `/FAsc /Fa<path>.cod` to the source's `// cl:` line, compile
once, and read the `_name$ = -NN` table at the top of the listing's function.
That table gives every local and every `$T` temporary its frame offset.

The 359-byte push button number draw at `0x00794B70` listed `_width$ = -48`
through `_size$ = -20`. It also gave `$T470` and `$T471` a slot of their own at
-32. Those two are the pointers MSVC keeps to each by-value `UnicodeString`
argument so the unwind funclet can destroy it. Retail allocated `0x20` of
locals where we allocated `0x24`. Declaring the two colours in their own block
moved `_textColor$` onto -32 beside the two temporaries, and the body went
exact:

```cpp
{
    Color textColor;
    Color dropColor;
    getButtonTextColors( window, instData, &textColor, &dropColor );
    ...
    text->draw( textX, textY, 1, 1 );
}
```

VC7.1 overlaps a compiler temporary with a user local only when the local's
scope says the two cannot both be live. A local declared at the top of the
function blocks the overlap even when nothing writes it until far below.
Moving the declaration down without a block does not help. `Color textColor;`
on the line above `getButtonTextColors` left the frame at `0x24`. So did
dropping `register`, reordering the six declarations, and deleting a dead
struct.

The listing catches the opposite mistake too. At `0x009C0A30` we merged the
`fild` temporary with a user integer on `[ebp-4]`. Retail kept the two apart on
-4 and -8, so every double below them sat eight bytes lower than ours.

The same scope rule decides the other two frame shapes landed on 2026-09-25:

- **A struct built only to pass by pointer.** `JoinDirectConnectGame`
  (0x004D3650) was 0x58 against retail's 0x54 because a named
  `BfmeNetAddress address;` held its own slot. Passing it as a constructed
  temporary, `TheLAN->join(BfmeNetAddress(ip, port))` with a `const &`
  parameter, let it share the by-value `UnicodeString` argument's slot.
  Wrapping the named local in a block works too.
- **One late local.** `exitObjectViaDoor` (0x002D01E0) was 12 bytes over.
  Retail packs the `std::vector exitPath` onto the dead `Vector3 loc`. Only
  `exitPath` goes in its own block, after `tmp`. Wrapping `tmp` with it
  leaves 6 bytes.

**A dead parameter slot takes only block-scoped locals.** Retail often keeps a
local in an incoming parameter's slot once that parameter lives in a register:
`[esp+N]` above the return address is written with a local's value. VC7.1 does
this only for a local declared in a nested block. A function-scope local keeps
its own frame slot, and the frame grows by four. At `0x006BDC10` the count and
the version pair had to be sibling blocks before `count` reached the dead
`xfer` slot. Which block-scoped local wins the slot is still open. There,
`version` took it as well. Nesting the version block inside the count block
swapped the two. `parseLineTable` (0x0081D600) and `isAGoodIdeaToBuildTeam`
(0x001649B0) stop at the same question.

## A run of locals on the wrong slots: retail had one more object

Read this when the frame is the right size, every local is the right size, and
a contiguous run of them still sits on each other's slots. The 1154-byte
`WorkerAIUpdate::findGoodBuildOrRepairPosition` at `0x002C8A20` spent four
sessions there. Ours listed `offset` at `esp+0x14`, `workingPosition` at
`0x20` and `theirPosition` at `0x2c`. Retail wants `workingPosition` at
`0x14`, `theirPosition` at `0x20` and `offset` at `0x2c`. The three slots
above them, `bestPosition` at `0x38`, `ourPosition` at `0x44` and the options
record at `0x50`, already agreed, and so did `sub esp,0x64`. All 58 remaining
bytes were displacement bytes.

Seven declaration orders failed, and the reason is that declaration order does
not decide this. Swapping two declarations reordered the code and left every
slot where it was. What decides it is how many objects the function holds. Add
`/FAsc /Fa<path>.cod` to the `// cl:` line and read the `_name$ = -NN` table,
then compare it against the slots the retail diff asks for. Count the objects
retail needs. Retail wrote the scaled vector to `0x44`, the slot its own
`ourPosition` occupied, and `ourPosition` is dead by then. That is a seventh
object packed onto a dead sixth, and our source only had six.

The source change that supplies the seventh object is one line. Ours scaled
the vector in place:

```cpp
offset *= targetRadius;
offset *= 0.5f;
```

Retail builds a new value instead, which MSVC materializes as a `$T`
temporary:

```cpp
offset = offset * targetRadius * 0.5f;
```

The listing then reads `$T666 = -68` beside `_offset$ = -68` and
`_halfOffset$ = -44` beside `_ourPosition$ = -44`, the whole run moves onto
retail's slots, and the body goes from 58 differing bytes to 24. The same one
line then closed the other 24 without another edit. It fixed the order of the
three squares in the inlined `Length2`, where ours summed `Z*Z` first because
`Z` sat in `st(0)`, and it fixed `fld offset.X; fadd workingPosition.x`, which
ours emitted the other way round because MSVC reads `a += b` and `a = b + a`
as the same thing and loads the destination. Neither of those is reachable by
respelling the statement that shows the residue.

So when a run of slots is rotated rather than swapped, do not respell the
declarations. Count the objects, find the in-place update that should have
produced a value, and write it as an expression.

## The two-register lea operand order is not a spelling

Four bodies sit at exactly one non-relocation byte, and in all four that byte
is the SIB of a `lea` that adds two registers. Retail writes `lea edi,
[eax+ecx]` at `0x0078D410+0x88`, `lea edi, [ecx+eax-6]` at `0x007901F0+0x9b`,
`lea edx, [ebx+ecx]` at `0x005A0450+0xde` and `lea edx, [edi+eax]` at
`0x0045C2F0+0x62`. Our build picks the same two registers every time and swaps
which one is the base.

Nothing in the C++ reaches it. On `0x005A0450` the addends were swapped, a
`__forceinline` helper was added and removed, the helper was moved onto the
sibling assignment, and the two assignments were reordered. On `0x0078D410`
twelve forms were tried, including an unsigned round trip, an assign-then-add
pair, a dead pre-store, an inline helper, and hoisting the locals to function
scope. Each one left the identical byte. `/G5`, `/G6` and `/GB` reproduce it
and `/G7` rewrites 116 bytes.

MSVC commutes the addition before it picks the base, so the source order of
the two operands never survives to the encoder. Within one body retail stays
consistent and our build does not. `0x005A0450` and `0x0078D410` each contain
two leas of the same shape, and in both we match the second and miss the first.

Those four bodies have since landed. A code-neutral IL change can still flip
the order: on `0x006870F0+0x7a1` (`lea ecx, [edi+eax+0x88]`, 30 spellings
inert) a block-scope reference alias, `RvaLANGame *const &cg = m_currentGame;`,
used through the loop that forms the address, gave retail's order at the same
size. Try an alias of the pointer member at function and block scope before
banking; BFME 2's `docs/recipes.md` records the same lever at 0x0052F63F.

## A constructor's store order comes from the initializer list

Retail constructors emit their stores in the order of the member-initializer
list, and the body's statements follow after. Writing every store as a body
statement gives MSVC one flat list to schedule, and it reorders freely. Moving
the same stores into the initializer list pins them.

An initializer list also changes how a bitfield clear compiles. A narrow bitfield initialized in the list
compiles to a register read-modify-write, `mov cl, [esi+0x20]` then `and cl,
0xf8` then the store back, while the same clear written in the body folds to a
single `and byte ptr [esi+0x20], 0xf8` and loses three bytes. Declaring the
flag word as `unsigned char m_bits : 3` and initializing it with `m_bits( 0 )`
is what produced retail's form at `0x004945E0` (72 B, landed 2026-09-16).

Do not reach for a barrier inside a constructor. `_WriteBarrier()` after a
member store does pin that store, and on `0x004945E0` it matched the first
sixteen bytes exactly. It also drags the implicit vptr store up to the barrier,
and retail writes the vptr after the member stores, so the body loses more
bytes than it gains.

## Recover the native lifetime before forcing constructor bookkeeping

At `0x005F3750` (227 B), a bank manually wrote three vtables and used
volatile storage. Native `ParticleModule005F2CA0` and `DefaultDrawModuleInfo`
bases reproduce the intermediate vtable and unwind-state transitions without
those writes. The complete body must also retain its global guard, construct
the local `AssetList` before resolving the system pointer, and insert the
asset name whether the system was already present or came from the null-system
accessor. Omitting these branches obscured the useful native shape.

Let the local's implicit destructor reach its native STLport tree destructor.
An external `AssetList::~AssetList` declaration gave the same instruction
shape but invented a callee identity: retail calls the tree destructor.
The native 124-byte destructor and its 53-byte recursive erase helper were
independently matched before adding their typed dependencies. The resulting
constructor is exact. Its class remains address-derived: the tempting
`DefaultModule<6>` name belongs to a different constructor and vtable.

The four-base constructor at `0x005FDE80` confirms the same lever: omitting
the head/intermediate virtual destructors produced 148 bytes instead of 196.
Restoring their native declarations generated the missing constructor cleanup
and an exact body. Include the actual `DefaultPhysicsModuleInfo` header, and
make the existing `GameClientRandomVariable::operator=` body visible inline:
calling its out-of-line declaration instead produced 191 bytes and an extra
call. This is a lifetime/definition-visibility issue, not a reason to write
manual exception state or duplicate the random-variable type.

## A null-first conditional can preserve the fallback branch order

The 692-byte model-name selector at `0x005F6B60` first matched its entire
641-byte random/string path, but a local pointer assignment in the fallback
emitted four fewer bytes. Selecting the pointer with `p ? p : nullSystem()`
restored the size and saved register, yet inverted the two branches.
`!p ? nullSystem() : p` retained the native conditional expression while
putting the call in retail's fall-through path: all 692 bytes then matched.
No volatile pointer, barrier, extra call, or manual register state was needed.

Keep the owning string operations native too: visible `AsciiString` copy and
destructor forwarding plus the actual `StringBase<char>::concat` length
wrapper reproduced three separate return-value lifetimes and their shared
cleanup tail. Do not flatten those branches into one mutable string merely
because the filename construction looks repetitive.

## Secondary-base calls and inline boolean setters

In terrain initialization `0x00730590` (684 bytes), calling inherited
`water->Set_Position(...)` reproduced the unconditional secondary-base
adjustment. `static_cast<RenderObjClass *>(water)->Set_Position(...)` instead
emitted a null-preserving pointer conversion before evaluating the arguments.
Use the real inheritance and call expression, not pointer arithmetic.

The same body then matched except for an eight-byte-short cloud flag update:
direct stores in the two arms became `setne`. Restoring the actual upstream
inline `toggleCloudLayer(Bool)` setter in both arms retained retail's branches
and made the complete body exact. The setter is real source behavior, not a
dummy code-generation helper. First verify all field offsets and reloads after
calls: five missing array-stride gaps and cached owner pointers initially hid
these two source-shape issues.

## Native render-state inlines and conditional handle temporaries

Terrain rendering `0x0072DC30` (1044 bytes) needs the actual `dx8wrapper.h`
render-state helper, including native `StringClass` diagnostic lifetimes.
A hand-expanded state-cache macro with raw global addresses compiled to 950
bytes; the native header restored the complete frame and cleanup structure.
Model the stored option at `+0x51` as its witnessed `Bool`, not an unsigned
byte requiring another boolean conversion: this removed an early EBX save.

The final 16 differing bytes had two causes: clearing the dirty flag before
constructing the update region, and using a positive
`if (count && returnedOwningHandle) { draw; }` block. The negated early-return
form reversed the temporary-condition flag arms. The positive form preserves
the handle's destruction before entering the draw block. Together these made
the full function exact, including both draw paths and all five unwind states.


For the narrow STLport `num_get` facet at vtable `0x0112E97C`, MSVC 7.1
places the bool overload at slot 11 (`+0x2c`) when the complete overload set
is declared in the vendor header's order. A reduced bool/long shim changed
the fallback virtual dispatch to `+4`. Restore the full witnessed ABI before
working on frame layout. The 2026-09-16 bank at `0x00838CE0` demonstrates this
correction but is **not matched**: it remains 704/704 bytes with 63 differing
stack-layout bytes. Its compiler frame is `0x24`, retail's is `0x1c`.


Renderer view/projection handoff `0x0078C440` is another native-header case.
Its retail x87 schedule uses `Matrix4::Transpose()` temporaries, not scalar
matrix assignment. The existing `DX8Wrapper::Set_Transform` inline restores
the `0x80` frame and the exact prefix through `+0x18c`. The independently
reprobed 2026-09-16 bank remains **unmatched**, at 628 versus 627 bytes with
92 differing non-relocation bytes in projection stores and the tail. Adding
an explicit extra matrix copy expands the frame to `0xc0`; it is not a fix.

For the audio helper at `0x00694130`, caller pushes alone initially suggested
an explicit output-pointer argument. Following the returned EAX and the
caller's EH cleanup proves a nontrivial four-byte handle return: the cleanup
uses ILT `0x000298e8`. Modeling that return restores the retail prefix, but
`return dispatch(filename, value)` still materializes an extra temporary.
The measured bank is **unmatched**, 219 versus 203 bytes with 73 differing
non-relocation bytes. An explicit local-output spelling grew to 261 bytes.
Prove the hidden return and destructor ABI before tuning return lifetimes.


Constructor `0x006070E0` (170 bytes) lands with the native STLport `_Rb_tree`
and a nested prefix subobject, rather than manual header-node stores. The
matched copy constructor at `0x006071C0` witnesses `0x28` POD bytes followed
by 109 owned pointer slots, then the tree at `+0x1dc`. Grouping the initialized
prefix preserves the retail EH state before the tree's allocation. The node
is `0x84` bytes: a `0x10` tree header plus a four-byte key and `0x70` mapped
value. The related tree copy constructor at `0x00606E60` independently verifies
that layout. Keep the aggregate owner opaque; a nearby generated STL name is
not evidence of the original enclosing class.


Do not infer a texture interface ABI from the historical `dx8wrapper.h` name.
The direct D3DX targets of `0x0090CAD0` are ledgered to the summer-2003
`d3dx9.lib`. Its observed texture calls use `+0x44`, `+0x48`, `+0x4c`, and
`+0x50`; a reduced D3D8 declaration does not supply that slot layout. The
2026-09-16 investigation corrected the interface declaration before probing,
but remained 539/559 bytes with 428 differing non-relocation bytes. This is
ABI evidence for future work, not a matched reconstruction.


Before using `throw()` to remove a copy-construction EH state, check whether
the callee is actually assignment. In the `PredefinedEvaEvent` parser at
`0x00425C90`, existing `??0Gen_004256E0` metadata initially suggested placement
construction. Retail `0x004256E0` copies four scalars, then calls
`0x00424AC0` through ILT `0x000083E1`. That nested tree operation compares
self/source and clears an existing tree: it is assignment. An address-derived
`operator=` declaration reproduces the complete 342-byte parser without the
incorrect construction lifetime or a `throw()` annotation. The legacy helper
name itself still requires separate correction; do not reuse it as constructor
evidence. The compiler's extra trailing `int3` is accepted as padding by the
ordinary scoped gate and is not added to claimed coverage.


When a native STLport vector assignment gains an inline cleanup path, compare
the donor TU's exception configuration before inventing element destructors.
For `0x00136C10` (258 bytes; element stride `0xEC`), plain POD and special-member
variants initially emitted 296 bytes. The verified donor at `0x003B6A40` uses
`/O2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS`; adopting that configuration
with an address-derived raw-copy element reproduced the retail instruction
shape. Four helper dependencies were established from both aligned calls and
independent bodies, then pinned to their actual body addresses. The assignment
passes five cdecl arguments to the generic copy helper, although that optimized
helper reads only the first three; a legacy three-argument declaration alone
does not describe the caller. Likewise, the uninitialized-copy fourth argument
is unused here, so its legacy “counter” spelling is not semantic evidence.


For a four-byte mapped value, matching `map<AsciiString, float>` is a type
hypothesis, not proof: a typedef does not hide `float` in the mangled name.
At `0x006AF6D0`, float value-initialization reproduces immediate-zero stores
missed by integer/aggregate variants. Independent support comes from caller
`0x006B0850`: it transfers the value through Xfer slot `0x6C`, calls the map
subscript through ILT `0xD9D1`, and stores that transferred value. The same
slot handles the floating-point record in the matched `Rva006ABC60Xfer.cpp`.
The hinted insertion at `0x006AB6D0` has a hidden iterator output pointer and
`ret 0x0C`; its delegated insertion at `0x005C7490` allocates `0x18` bytes.
Do not infer a direct scalar return or a 20-byte node from the caller alone.


A nested scope can also recover reuse between two address-taken POD locals.
The `positionStartSpotControls` bank at `0x0044F960` now combines the proven
nontrivial Region3D copy ABI with a scope ending the `lr` coordinate after
width/height calculation. VC7.1 reuses its slot for `tempPos`, restoring the
retail 427-byte instruction shape and `0x34` frame. Twenty-nine stack-home
operand bytes still differ, so this is a banked partial, not a conversion.
Changing the upper-left array to a struct or reordering its declaration did
not help; grouping its fields with the width increased the frame to `0x3C`.

### Preserve nullable helper boundaries before inlining

`Rva0090C280::Apply` at `0x0090C840` (264 bytes) retains an AddRef null
guard even after its outer texture-enabled/non-null test. A separate forced-inline
SetTexture helper with a nullable argument reproduces this guard; manually
flattening the same operations produced a 260-byte near miss. Keep the source
helper boundary when retail repeats a check that appears redundant. The owner
remains address-derived; its constructor and vtable establish layout, not a
TextureClass identity. Device slot 65 and COM AddRef/Release use stdcall.

### Native map donors and mapped-value constructor shape

The verified float-map operator at `0x006AF6D0` led to the 191-byte waypoint
map operator at `0x000C0D00`. A trivial 12-byte mapped struct emitted 182 bytes;
a witnessed empty-constructor payload reproduced retail. The retail sequence
at +0x46 copies overlapping stack dwords, not zeros. Keep the payload opaque
when the reference type's initialization semantics differ; matching its size
alone does not prove that declaration. The hinted insertion helper takes the
hidden iterator output pointer first and pops 12 bytes. Verify this in its body,
not from a guessed STL return convention or an existing ILT label.

### Cleanup-bearing members recover a destructor frame

The 339-byte destructor at `0x0058DBC0` previously emitted a 344-byte
EH-prologue shape. Its unwind entries at RVA `0x00C37420`/`0x00C3742B`
prove cleanup of fields `+0x20` and `+0x24`. Modeling those as subobjects
with conditional/unconditional delete destructors reproduces the frame;
putting equivalent deletes only in the enclosing destructor body loses
that lifetime information. The source reuses the canonical string header
and keeps the unidentified owner and cleanup views address-derived.

The same approach lands the 240-byte destructor at `0x005927F0`: unwind
cleanup on `this+8` and `this+0xC` identifies embedded one-word holders.
Their normal-path cleanup inlines, but their member lifetimes determine the
EH frame. The owner destructor is nonvirtual; adding a virtual destructor
changed the prologue. Reuse the canonical ASCII header.

This investigation also found two unused pins that confused VA with RVA:
`0x0043FA7B` and `0x004347D9` were encoded virtual addresses, whose RVAs are
`0x0003FA7B` and `0x000347D9`. Existing correct helper pins suffice. A label
mentioning an ILT does not cause the resolver to subtract the image base.
Decode the branch and inspect the target before diagnosing a missing pin;
passing `HelpBoxText` to a helper does not prove a registration operation.

### Incoming argument reuse in a vector append

The 262-byte INI callback at `0x005CC4F0` uses its incoming `data` argument
slot for the created factory result before STLport `push_back`. A separate
local value left a 41-byte stack-displacement mismatch; retaining the owner
pointer and assigning the result back to `data` reproduces the retail frame.
Use the witnessed four-byte element and native vector operation, including
the five-argument overflow helper at `0x005C6BF0` via ILT `0x00016AE5`.
The canonical ASCII header also matches when the witnessed inline comparison
is kept as a separate helper over the string's buffer layout. The factory
list proves names at +4 and links at +0xC, not an original owner identity.

### Secondary-interface donors and constructor expressions

The 593-byte Worker construction body at `0x002C96D0` follows the landed
Dozer construction shape. A nontrivial coordinate copy, the typed terrain
virtual call, and the direct health-delta expression preserve the retail
x87 and local-variable shape. Keep mask construction at the member-call
site; a wrapper can move evaluation and change the emitted sequence.

Identity also requires the receiver adjustment: constructor `0x002C9ED0`
installs table VA `0x010C9DE8` at owner+`0x340`, and slot 4 reaches the body
through ILT `0x0003DF3C`. This proves the secondary receiver and the `WDEA`
ledger spelling. An old `WCAA` candidate pin was not that proof, even though
the underlying body could match under an opaque local view.

For an EBP-framed body that saves ESP but whose bank has no `try`, inspect the
retail FuncInfo's try-block map as well as its unwind map. At `0x0019BA40`,
`eh_info.py 0x0019BA43` skips the three-byte EBP prefix; FuncInfo `0x00DF5E78`
then leads to a catch-all at `0x0019BB8B` that clears the entry's Dict and
rethrows. Restoring that `try` around the update call, and ending the temporary
entry's scope before updating the free head, matched all 331 parent bytes with
native STLport and Dict headers. Stack padding and exception-flag sweeps had
missed this behavior; the following catch remains a separate ledger extent.

Native containers can change caller register allocation without changing its
operations. At `0x006155E0` the opaque map-method bank had a three-register
cycle across a 150-byte get-or-create body. The constructor independently
identified the mapped value as `LivingWorldSound*`; native
`hash_map<AsciiString, LivingWorldSound*>` find/index operations reproduce all
150 bytes. Its 142-byte index helper was initially blocked by an overlapping
naked lift; the verified boundary repair described below now lands it too.

At `0x0077D150`, native vector `insert`/`push_back` removes synthetic stack pads
and supplies the placement-copy exception state, landing 437 bytes. The first
record member is a narrow string and the next forty bytes are condition bits,
independently witnessed by the default and copy constructors. Preserve those
contracts and include the canonical string header; a misleading old alias is
not identity evidence.

Native list also fixes the FS-restore/pop ordering in the banked Target parser
`0x0014C8E0` (nine differences reduced to five) and font parser `0x0043A3B0`
(six reduced to two). Those residuals remain unlanded; do not treat this lever
as a guarantee or repeat old register-only sweeps.

Three more native-container callers closed after that investigation:
`0x00347DA0` (143B) uses the native hash iterator's increment, eliminating a
synthetic volatile bucket load/barrier and fixing the final copied-node test;
`0x0022DA50` (223B) uses native list insertion and the canonical string header,
fixing the four-byte EH epilogue residue; `0x00494EC0` (62B) keeps its two local
key copies but uses the native const-reference lookup/erase calls, fixing the
ECX-load/count-store order that opaque pointer-to-key declarations hid. The
last helper's plain-parameter spelling is only 48B: use the observed temporary
lifetime, not an arbitrary register-local rewrite. Callee bodies and mapped
pointer usage were independently verified before pinning each native spelling.

At `0x00614F50`, manually splitting the two override-lookup branches gave 330B
because the direct clone call pushed ESI. An inline lookup which returns
`next->friend_getFinalOverride()` or `this`, consumed by the clone call,
reproduces retail's returned-pointer temporary in EAX and all 332B. The lookup
behavior follows the existing Overridable contract; no padding instruction or
member-function-pointer union is needed. See
[living-world boundary evidence](../targets/game/reverse/analysis/living_world_parser_boundary.md).

## A free-call declaration can conceal a live receiver

At RVA `0035E710`, the bank declared a five-argument `__stdcall` free
function and its three-argument helper the same way. Twenty blocked verdicts
attributed its missing byte to register allocation and loop alignment. But
the physical helper `0035E5A0` (ILT `0000CEC8`) preserves incoming ECX in
EBX and addresses that receiver at +0C/+18. The caller leaves ECX intact.
Declaring both as members of an opaque address-derived owner restores the
retail ESI save/restore and loop NOP: 56/56 bytes, one operand byte remaining
(`mov eax,[edx]` versus `[eax]` after `mov edx,eax`). This is an improved
bank at that point. With the ABI corrected, expressing the walk directly as
`while (*link != target) { if (!*link) return; link = &(*link)->next; }`
also fixes the last operand and lands all56B. The direct link-slot spelling
had no power to fix the original wrong calling convention. Production source:
`game/GameEngine/Source/Common/Rva0035E710LinkWalk.cpp`. Inspect the callee's
use of incoming ECX before treating an unused-in-the-caller ECX as spare.

The same audit **lands** `003F0EC0` (43B). Its bank forwarded six stack
arguments plus zero to `003EEB90` through ILT `0001FA14`, declaring both
functions free `__stdcall`. The helper saves incoming ECX at `003EEBA3`,
then reads receiver+8 at `003EEBCB`. Correcting **both** declarations to
member `__thiscall` and retaining the original source-field local reproduces
all43B, including the resolved call. A prior caller-only member spelling
left the helper declaration wrong and missed this lever. The helper returns
with `ret 1C` at `003EFE7E`; its generated ledger extent ends earlier, so
read through the actual return when checking the ABI. Production source:
`game/GameEngine/Source/Common/Rva003F0EC0Forward.cpp`.

## A three-word flag record may be native BitFlags

RVA `00256AE0` resisted three immediate stores versus retail's zero-register
and OR sequence. The local is `BitFlags<86>(kInit,29)`, as independently
witnessed by matched neighboring `00256970`, `002569B0`, `002569F0` and
`Object::setStatus` at `001C7370`. Its STLport bitset constructor reproduces
the exact initialization. The preceding notify also needs the incoming thing
as receiver: ILT `0000A3B2` reaches `001BF4D0`, which reads `[ecx+1E8]`.
Correcting that free-call declaration and using the native mask lands108B
without volatile, barriers or padded structs. Bank names remain in
`Rva00256AE0StatusAttach.cpp`; the unknown owner is address-qualified.

## A caller may rely on the visible callee preserving ECX

RVA `0035E510` calls `003527B0` then `0035C9C0` without reloading ECX.
The second helper consumes the receiver, so declaring it free `__stdcall`
is wrong. A member declaration alone adds a receiver reload absent in retail.
The first helper already has a verified71B C++ body (`markReleased`) that
preserves ECX. Putting the caller in that same translation unit lets MSVC
observe the real body and omit the reload. No special register contract is
asserted. Native `std::swap` then resolves the two-field store schedule and
lands108B. Both caller and original helper are reverified; the source is
`Rva003527B0TablesMarkReleased.cpp`, with no duplicate helper definition.


## Tail-call switches can hide a live receiver

`00346300` looked like a free stdcall switch whose only mismatch was ECX
versus EDX for the index. All three tail-call targets consume incoming ECX:
`003457F0` saves it in EDI, while `00345D60` and `00345FE0` save it in ESI.
They are ScriptEngine counter, flag and timer evaluators. Restoring the
caller and helpers to member declarations makes the index use EDX and lands
92B as `ScriptEngine::evaluateCondition`. The upstream switch and witnessed
`Condition::m_conditionType` prove the identities; the extent includes its
five-entry jump table at `00346348`. A tool listing only E8 calls misses
these E9 tail calls. Decode each target before calling the residue regalloc.

## Native throws need the retail exception type

`000A12B0` is `StateMachine::setDefaultState`, independently named by the
matched GiantBirdGuardMachine constructor. Native map find plus a throw
reproduces69B. Instruction matching alone cannot distinguish throwing int
from throwing ErrorCode: both match with their relocation slots masked.
Retail ThrowInfo VA `011E0004` leads through catchable array `011DFFFC` and
type `011DFFDC` to RTTI `012A716C`, whose name is `.?AW4ErrorCode@@`.
Using `Common/Errors.h` and `throw ERROR_BAD_ARG` preserves the actual
exception type and resolves the metadata relocation. Do not keep an opaque
"diagnostic" call or infer the type from the immediate value alone.

## X87 integer countdown order (HubAnalyst-2)

At `0x008A15F0`, retail subtracts an integer elapsed value from a float field
with `fild [elapsed]; fsubr [remaining]; fstp [remaining]`. The ordinary C++
spelling `remaining = remaining - (float)elapsed` emitted `fld [remaining];
fisub [elapsed]; fstp [remaining]` under MSVC 7.1. A narrowly scoped inline
assembly block emitted the witnessed three-instruction order:

```cpp
__asm {
    mov eax, timer
    fild elapsed
    fsubr dword ptr [eax + 0x0c]
    fstp dword ptr [eax + 0x0c]
}
```

Use this only when the retail disassembly proves the signed conversion and
operand direction; it is a local code-generation override, not a body lift.
The surrounding `tickIntervalTimers` attempt remains unmatched (673/718 bytes,
488 differing non-relocation bytes, score `0.19498607242339833`, with relocation-layout drift).
## Vtable register-temp call shape (RegallocLever-2)

When VC7.1 selects the wrong volatile register for a virtual call's vtable
temporary, a typed vtable view plus a typed `__fastcall` slot pointer can
select the required register without assembly. A one-register pointer keeps
the receiver in ECX while the vtable temporary stays in EAX. When retail keeps
that temporary in EDX, a second register-only `__fastcall` parameter can carry
the same table pointer; this is a codegen adapter, not evidence that the
thiscall slot has an explicit EDX argument. Prove the slot offset and dynamic
call contract independently, and do not infer a class or callee signature from
the adapter type.

At `0x0023A380` (369 B), the typed first-slot call selected EAX; retaining
the normal virtual call at the later slot preserved EDX. At `0x00172600`
(1524 B), the typed no-stack slot `+0x44` call retained the table temporary in
EDX and the later slot `+0x1D4` call used EAX. Both bodies matched exactly
modulo verified relocation operands; their dynamic slot contracts were
independently documented before choosing the adapter.
## Keep the BFME GlobalData view opt-in (GlobalDataCtor)

BFME `GlobalData` is not the Zero Hour view selected by `Common/GlobalData.h`.
Keep the BFME layout in the distinct `game/GameEngine/Include/Common/GlobalDataBFME.h`;
do not replace or shadow the existing header. An explicit view lets future BFME
callers share one layout without silently changing Zero Hour consumers.
For a recovered translation unit, add `/Igame/GameEngine/Include` to its
compile flags and include `Common/GlobalDataBFME.h` explicitly.

The field offsets have independent witnesses: stores in the constructor at
`0x00084510` through its `ret` at `0x0008571c`, cleanup order in the matched
destructor at `0x00084030`, and the parser table at `0x00c77018`.
`name_oracle.py --class GlobalData` reports 323 witnessed members. The view
starts after the 8-byte `SubsystemInterface` base, ends with `m_next` at
`+0x128c`, and checks `sizeof(GlobalData) == 0x1290`. Arrays and helper views
keep those witnessed ranges explicit; slots without a reliable semantic name
remain RVA-labeled.

Use this header only when a BFME caller and its field offsets are established.
The size check proves aggregate packing, not every type identity or emitted
function bytes; `??0GlobalData@@QAE@XZ` remains a partial, not a matched body.
Do not infer constructor stores, string literals, callback identities, or EH
ordering from a coherent layout alone.
## Push-state-before-registration EH prologues (EHLever-2)

VC7.1 emits another SEH registration order: `push -1; mov eax,fs:[0]; push
handler; push eax; mov fs:[0],esp`. The complete sequence is 21 bytes, with
the handler VA at offset `+9`. This is distinct from the existing form that
loads `fs:[0]` before `push -1`.

`tools/eh_info.py` recognizes this order only when all 21 bytes match, then
follows the same `mov eax,FuncInfo; jmp handler` stub and unwind-map layout as
the other supported form. Requiring the trailing `push eax; mov fs:[0],esp`
avoids scanning arbitrary code for a plausible handler immediate.

At RVA `0x001BA1C0`, the handler is `0x00C08BD6`, FuncInfo is `0x00DF7410`,
and the map has three states. State 0 cleans up at `0x00C08BC0`
(`lea ecx,[ebp-0x94]`, ILT to `0x000C3E50`); states 1 and 2 share
`0x00C08BCB` (`lea ecx,[ebp-0xd4]`, ILT to `0x000C5FC0`). The latter helper
decrements the referenced payload's `+0x10` count and frees it on zero, which
supports the result-handle lifetime model without asserting a class identity.

The current `targets/game/reverse/functions.csv` contains 160 rows with this exact
21-byte signature; all 160 handler/FuncInfo maps parse through the tool.
These are ledger rows, not a claim of 160 unique functions. Handler addresses
and cleanup adjustments are evidence only, not names.

## APT screen base storage view (layout cluster)

`BfmeAptScreenBaseLayout<>` names the storage after the APT screen primary
vptr. `BfmeAptScreenBaseConstructor.cpp` establishes its `0x214`-byte extent
and field order; together with the vptr, the base subobject is `0x218` bytes.
The template parameter preserves the existing typed `WinInstanceData` member
in the base constructor, while layout-only TUs use an opaque `0x1A8`-byte
member. This keeps the shared offsets usable without importing a destructor or
claiming unproven names for opaque storage. `AptMainMenu`, ScoreScreen,
SkirmishScreen and related GUI TUs now use the same view; the scoped build
matched all 60 functions across the 15 migrated/defining TUs. The header is
`game/GameEngine/Include/GameClient/BfmeAptScreenBaseLayout.h`.

## Strip earlier workarounds before hunting a new lever

Banked near misses often carry `volatile` fields, `_ReadWriteBarrier()` calls,
`register` locals and hand-duplicated statements that an earlier session added
to push one register. Probe the plain version first. At `0x00505410`
(`BfmeQuickMatchProgressBody::update`, 127 B) eleven sessions had kept a
volatile progress-bar member, a barrier and two calls; writing the single
`GadgetProgressBarSetProgress` call after the step `if`/`else` matched exactly,
because MSVC 7.1 tail-duplicates the call into both arms the way retail does.
A mechanical sweep that only removed `volatile` from 310 banks restored the
retail extent of `0x009BEBB0` (3721 B, from a size mismatch to 354 differing
bytes); it improved nothing that was already the right size.

The EDX form of the vtable register-temp lever above also landed
`Drawable::drawHealthBar` (`0x0041CA50`, 511 B): the getHealth slot `+0x10`
takes the table as the second `__fastcall` register argument. It reduced
`0x007F71B0`, `0x0024ECA0` and `0x00271630` to 2-3 bytes. That earlier sweep
tried one-register slot pointers, member pointers, locals, return/argument
types and `/G5` `/G6` `/GB`; it did not try a `__fastcall` EDX dummy while
also passing the target's real stack arguments. The expanded matrix and
site-specific results below replace the earlier negative verdict; the three
residuals above still do not match.

## An exact probe is not a landed body

`probe.py` masks relocations, so a bank can be EXACT and still fail
`add_match` on callee resolution. On 2026-09-24 nine banks were exact and
unlanded, among them `PeerThreadClass::Thread_Function` (5316 B) and
`Drawable::xfer` (4763 B). Run `add_match` as soon as a probe is exact, then:

- Read each unresolved call target from the retail call site
  (`tools/unresolved_pins.py --gate-log`, or `callees.py`). If the ledger already
  names the target, call it by that name (an inline forwarder keeps the
  bytes), rather than pinning a second name onto the same body.
- Pin through the ILT the retail call actually encodes. `route=` is admissible
  only when the pinned name is the ledger's name for the target; otherwise use a
  plain `REL32 pin from ...` row.
- A template helper with several identical copies (`vector<void*>` insert
  overflow) needs one more candidate pin for the copy this caller reaches.
- Masking also hides a wrong callee. `0x0078E570` called `winGetText`, but its
  retail ILT reaches a different 30-byte sret getter (receiver `+0x30`, not
  `+4`); it landed only after the call was modelled as that getter.
- A `__declspec(naked)` bank is a lift and is refused at commit; it still
  needs real C++.

## EAX vtable temporaries with stack arguments (RegallocLever-3)

A typed `__fastcall` table entry can put the receiver in ECX, a register-only
dummy in EDX, and the target's real argument(s) on the stack. For a
`__thiscall` target, EDX is caller-saved and is not an implicit input; only the
stack arguments participate in the callee's stack cleanup. This is an
ABI-specific typed call adapter, not a change to the target's `__thiscall`
contract. Use it only when the target slot and stack cleanup are independently
known, and when producing the EDX dummy does not add or reorder instructions.

At `0x005A6790`, the retail EDX value is the same newly stored member that is
pushed for `Mouse::setCursor`. A table view for slot `+0x38` with a
`__fastcall(Mouse *, int dummy, int cursor)` entry passes that value in EDX and
again on the stack, producing retail's `mov edx,[esi+0x1ec]; mov eax,[ecx];
push edx; call [eax+0x38]`. The body now probes exact and is a live matched
row in `game/GameEngine/Source/GameClient/Input/Rva005A6790.cpp`; the global
uses the real `Mouse *TheMouse` ABI while retaining an opaque address-derived
owner name.

### Compiler matrix

The MSVC 7.1 matrix used compiler version 13.10.3077 (SHA-256
`2ecf86a3edfd3deae498e08298e210e984537ce9e11759930561e43f40bd2515`). It
produced 1,472 rows: 1,471 successful compiles/listings and one expected
`C4234` rejection for an explicit `__thiscall` function-pointer spelling.
The complete per-case table, compiler commands and extracted instructions are
in `build/eax_vtable_lab/compiler_matrix/complete_table.csv`.

| Sweep | Full tried-list | Result |
| --- | --- | --- |
| 1,440-case call-shape factorial | Return `void`/`int`/`bool`/pointer/`float`/12-byte struct; argument `int`/pointer/`float`/struct-by-value/`const` reference; direct/single/multiple/virtual-base hierarchy; global/member/local receiver; direct virtual/member-pointer dispatch; virtual/pure virtual declaration | 180 EAX-table calls with stack arguments, all in virtual-base variants. Direct, single-base and multiple-base direct virtual calls stayed EDX across the tested types. Every member-pointer case compiled, but its caller used member-pointer dispatch rather than `[eax+slot]`. |
| Declaration/definition | Declaration only; definition before; definition after | No vptr-register change. |
| Call-state shape | Value live/dead across the call; branch/straight-line control flow | No vptr-register change. |
| Stack arity | One argument and two arguments for every argument type | No vptr-register change in the direct-hierarchy baseline. |
| Optimization flags | `/O2`, `/Ox`, `/Og`, `/Oi`, `/Ot` crossed with `/G5`, `/G6`, `/GB` | `/O2`, `/Ox`, `/Og` stayed EDX; `/Oi` and `/Ot` yielded EAX in the one-factor repro sweep across all three CPU targets. |
| Pragma/helper | `#pragma optimize` off/on; inlineable/noinline gate helper | Pragma-off and noinline-helper repros yielded EAX; pragma-on and inlineable-helper repros stayed EDX. |
| Calling convention | Explicit free-function and member-pointer `__thiscall` spellings | Rejected with `C4234` (“reserved for future use”); ordinary virtual member calls compiled. |

The virtual-base result emits a vbptr load, a vbase-offset load and an
`lea` adjustment before loading the base vptr. That is not the retail
`mov reg,[object]` call shape in these cases. Changing each receiver class to
virtual inheritance was therefore only a scratch experiment: all seven probes
grew or changed beyond the target bytes. The full-body `/Oi`, `/Ot` and
`#pragma optimize("", off)` trials likewise did not match. The 1,440-case
factorial and the flag/pragma/helper sweeps show that EAX can be generated,
but do not make those global source/layout changes valid for a real object.

### Seven retail sites

The seven listings share the x86 dispatch skeleton—receiver in ECX, a vptr
loaded from `[receiver]` into EAX or EDX, and zero or more explicit stack
arguments—but not one liveness or provenance pattern. An ignored EAX return
does not establish a `void` target.

| RVA / site | Live state and receiver provenance | Return evidence | Real-body trials and verdict |
| --- | --- | --- | --- |
| `0x005A6790`, slot `+0x38` | The global `TheMouse` pointer is loaded immediately before dispatch; the freshly stored `m_value` is reloaded to EDX and pushed. The preceding gate call returns a bool-like AL used by the branch; `this` and the saved old value remain live. | Virtual result is overwritten by the saved old value. The target contract is independently known as `Mouse::setCursor(MouseCursor)`. | Duplicate-valued fastcall dummy gives exact 60/60 and is landed. Virtual-base and pragma-off trials were not exact. |
| `0x0029BDE0`, slot `+0x20` | Incoming `this` remains in EDI; node payload is loaded from `[esi+0x10]` after `query()` returns true in AL. The payload is staged through ECX, vptr through EAX, then ECX is restored to the receiver. | Ignored; type is not evidenced. | Duplicate-payload fastcall adapter got EAX but used EDX for the payload/push; a distinct dummy recovered ECX/push but added `mov edx,esi` and grew to 100 B. `/Oi`, `/Ot`, virtual-base and pragma-off trials did not match. |
| `0x0026FDE0`, gate slot `+0x20` | Gate receiver is loaded from `this+0x30` then `[subobject+0x1c]`; there are no explicit arguments. The previous-current guard is live. | AL is tested and controls a branch, so bool-like return is evidenced. | One-register table adapter remained EDX; virtual-base and pragma-off changed the body. `/Oi` and `/Ot` did not fix the two register bytes. |
| `0x004BCCE0`, slot `+0x4c` at `+0xbf` | `ProductionUpdateInterface *` came from the preceding direct helper return and is retained in ESI. The prior check helper's AL is tested just before the call; item EDI is pushed and ECX is reset to ESI. The same slot also appears later with EDX. | Slot `+0x4c` returns a pointer-like value used in EDI, tested and revisited by the loop. | Typed fastcall duplicate-argument and inline-table trials changed the body/size; `/Oi` and `/Ot` retained the EDX/EAX mismatch. Virtual-base and pragma-off trials did not match. |
| `0x007F71B0`, failure slot `+0x2c` | On scan exhaustion, the receiver is loaded from `[edi+0x1c]`; `-0x65` and EBX=0 are pushed. No preceding call supplies the receiver. | Ignored; type is not evidenced. | Fastcall dummy-zero adapter put the table in EAX but inserted `xor edx,edx` and grew to 288 B. `/Oi`, `/Ot`, virtual-base and pragma-off trials did not match. |
| `0x00271630`, clear slot `+0x14` | State-machine receiver is loaded from `[esi+0x30]`; no explicit argument. The earlier `canEnterObject` result gates this path. | Ignored; type is not evidenced. | One-register table adapter stayed EDX. A dummy-table variant changed the neighboring slot `+0x20`; no exact result. `/Oi`, `/Ot`, virtual-base and pragma-off trials did not match. |
| `0x0024ECA0`, slot `+0x78` | Receiver ESI is the incoming secondary-interface `this-0x20`; object argument EDI is the incoming parameter. An earlier call in the same body uses a receiver returned by a direct helper; its provenance is not shared by slot `+0x78`. | Slot `+0x78` result is overwritten by the next vptr load; type is not evidenced. | Retail already uses EAX at slot `+0x78`; the residual is the adjacent `mov ecx,esi` / `push edi` order. Both local-alias orders and the fastcall table trial failed; `/Oi`, `/Ot`, virtual-base and pragma-off trials did not match. |

The exact `0x005A6790` result depends on the available duplicate value: there
the stack argument and EDX value are identical. At the other sites a dummy
requires an extra load, changes which register carries the stack value, alters
a neighboring call, or introduces virtual-base adjustment code. No other body
in this seven-site set became exact; the remaining blocker verdicts stay open.



## An x87 product loads its operands in the wrong order: make the constant a literal

When retail multiplies a local by a float constant as `fld [local]; fmul
[const]` and ours emits `fld [const]; fmul [local]`, check how the constant is
spelled. Against an `extern const Real` declaration, MSVC 7.1 puts the constant
first whichever side of the `*` it is written on, so swapping the operands, a
compound `*=`, a named temporary and `double` casts all compile to the same
bytes. Written as a literal (`angle * (PI / 180.0f)`, or `0.017453292f`), the
local loads first, as in retail. The literal becomes a `__real@` constant and
still resolves to the retail constant's address. `Rva000697B0ScanTangentAngle`
at 0x000697B0 (136 B) went from four differing bytes to exact on 2026-09-24,
after sessions had logged it as unresolved register scheduling.

## Owner from the vtable slot, then the Zero Hour source as written (2026-09-24)

Many `d_` bodies that sessions blocked as "no identity" sit in a vftable whose
slot 0 is a named `??_G` deleting destructor. The slot then names the method:
BFME's SubsystemInterface is init 1, loadIniFilesFromLegend 2, postProcessLoad 3,
reset 4, update 5, and State is onEnter 4, onExit 5, update 6, each confirmed by
named rows in the same slots. Scan the image for tables that hold a body
(directly or through its ILT thunk) before calling it anonymous; a body held by
exactly one table has exactly one owner.

Once the owner is known, write Zero Hour's source for that method literally,
with Zero Hour's own inline accessors, before inventing locals. Shapes that
closed bodies other sessions had banked:

| Symptom | Lever | Witness |
|---|---|---|
| A recursive override walk keeps its "not an override" arm inline where retail puts it after the epilogue | Write `Overridable::deleteOverrides` as the inline member it is in Zero Hour; MSVC inlines one level and calls the out-of-line copy for the recursion | `ThingFactory_reset.cpp` 0x00137D50 |
| A goal-object load lands in ECX before the saved return value instead of EAX after it | Use State's inline `getMachineGoalObject()` rather than `getMachine()->getGoalObject()` | `AIGuardInnerStateUpdate.cpp` 0x0015E180 |
| An owner test threads straight to the join where retail keeps `jmp` / `xor reg,reg` | Spell the object load through the inline `Drawable::getObject()` | `InGameUICreateMoveHint.cpp` 0x00444450 |
| A Coord3D local stays in registers where retail copies it to the frame and reloads x and y | Fill it with the inline `Coord3D::set(const Coord3D *)`, which takes its address | `InGameUICreateMoveHint.cpp` 0x00444450 |
| `list::push_front` calls `_M_create_node` out of line where retail inlines `__new_alloc::allocate(0xc)` | Compile the TU with `_STLP_NO_EXCEPTIONS`; the `_STLP_TRY` wrapper is what keeps it out of line (the compiler's own EH for a static-local init is unaffected) | `InGameUISelectDrawable.cpp` 0x004462D0 |
| A deleting-destructor call through the vtable emits a null check retail lacks | Delete through an inline `deleteInstance() { delete this; }` | `WeaponStore_reset.cpp` 0x001E27D0 |
| A switch-free loop keeps an entry `cmp ecx,N; jae` and a signed back-edge | The body is an inlined index-checked helper: `if ((unsigned)i < N)` inside the loop | `InGameUIDeselectDrawable.cpp` 0x00446490 |

The give-up-frame family (`frame + guardChaseUnitFrames` around a
`findObjectByID`) closes with the visible no-write `findObjectByID` lever
from `AIGuardAttackAggressorState_onEnter_Bfme.cpp`. It also keeps the guard
MACHINE in a callee-saved register across that call
(`AITNGuardAttackAggressorState_onEnter.cpp` 0x0018AA70). The inner, outer
and GiantBird variants (0x0018A470, 0x0018A6C0, 0x002BD6F0) landed with it.

## A float pair written through an out pointer: return it by value

For the free STLport callback-array helper at 0x0083EF20, returning the
vendored non-POD `pair<Callback *, unsigned>` also fixes its caller's
allocation. The explicit-output POD surrogate left three differing operand
bytes in `ios_base::register_callback` (0x0083F1C0, 132 B): its stderr tail
used ECX instead of retail EDX at +0x66/+0x6C/+0x6E. Using the actual pair
return supplies the hidden result argument and matches both the 147 B
helper and 132 B caller under MSVC 7.1 `/O2 /GR- /EHsc- /MD /G6 /Ob1`,
with the canonical STLport headers and exceptions disabled. This is an
observed allocation effect, not proof of the helper's original spelling;
see `targets/game/reverse/identity_evidence/0x0083f1c0-ios-callback.md` and
`game/Libraries/Source/WWVegas/WWLib/stlport_ios_base_iword.cpp`.

A member function that takes a hidden result address, returns that address in
EAX and ends in `ret 4` or `ret 8` is returning a small struct by value; MSVC
7.1 returns every class type from a member function this way, even an 8-byte
POD. Modelling it as a `Real *out` or `Coord2D *out` parameter compiles to the
same size but leaves the final stores in the wrong order, because the
compiler has no named object to copy from. Return a named local instead, and
give the result type an inline field-wise copy constructor
(`T(const T &o) : x(o.x), y(o.y) {}`, plus an empty default constructor).
MSVC then copies member by member into the return slot, moving one field from
the FPU and the other from the local's frame slot, and keeps the local's
otherwise unused frame slot too. Without the copy constructor the struct is
copied as two dwords through an integer register. Build the value in the
steps retail does: a `unit` pair of cos/sin first, then the scaled result.
On 2026-09-24 this closed `Rva0015AAC0Owner::computeSize` (0x0015AAC0, 114 B,
banked at 0.97 behind `#pragma optimize` and an int-typed float copy) and
`Rva00233F30::rotatedOffset` (0x00233F30, 154 B, banked at 0.95 with a
volatile). When the result type is unproven, give it an address-derived name.

## Heal dispatch loads the recipient before the dispatch list (2026-09-26)

`PlayerHealSpecialPower::doSpecialPowerAtObject` at 0x00263CA0 (544 B) had
two differing register bytes: retail loaded the saved owner into EDX at +0x5D
and pushed EDX at +0x67; the first reconstruction used EAX. Declaring
`healOwner = getObject()` before the independent module-data dispatch-list
lookup makes MSVC 7.1 use EDX without changing any other instruction.
`PlayerHealSpecialPowerAtObject.cpp` then matched all 544 bytes and 19
relocation sites in the strict build. The owning constructor installs vtable
0x010B6390; this body is its slot 13. The 0x001D67C0 OCL vector helper's
four-argument dispatch ABI is confirmed; its method spelling is provisional.
The 0x00268CB0 event/audio helper keeps an address-derived identity: the
existing destructor ledger label conflicts with its `ret 4` and side effects.

## Separate native bodies from unrelated naked overloads (2026-09-26)

`AsciiString::AsciiString()` at 0x00062030 is nine retail bytes. The older
`ascii_string.cpp` emits this inline COMDAT but also contains unrelated naked
bodies, so the progress classifier conservatively treated its ctor row as a
dump. The existing `GameEngine/Source/Common/System/AsciiString.cpp` emits the
same constructor through `AsciiString::TheEmptyString`; its compiled body is
byte-identical. Repointing only the ctor row to that native TU preserves the
remaining library claims and credits nine real C++ bytes without changing code.

`Matrix4D::Set(float,...,float)` at 0x007E60B0 (116 B) was real C++ in
`matrix4d.cpp`, but that TU also has a naked `Set(Coord3D,float)` overload.
Move the 16-float overload, `SetIdentity`, and `Set(Coord3D)` together:
moving the Coord3D setter alone prevents MSVC from inlining `SetIdentity`
and turns its retail 80-byte body into 35 bytes. All three methods now match
116, 57, and 80 retail bytes; all 26 claims across both TUs verify; the two
Set overloads contribute 196 source-backed bytes.

The same mixed `ascii_string.cpp` assigned five other native constructors
(114 B) to the naked `AsciiString(const UnicodeString&)` overload. Move the
native methods and their emission wrappers into `AsciiStringNative.cpp`; keep
the Unicode naked overloads in `ascii_string.cpp`. The four eight-byte unwind
funclets generated by native `operator+` and `format` must follow their parent
methods and use the labels emitted by the new TU. Keep the default constructor's
emission wrapper in `ascii_string.cpp` alongside the existing header provenance
comment: `GameEngine/.../AsciiString.cpp` also emits the identical COMDAT. All 28
claims across the three affected TUs match, and the five constructors add 114
source-backed bytes without changing coverage.

`W3DVolumetricShadow::RenderMeshVolumeBounds` at 0x007BC8B0 (1,345 B)
compiled two bytes short because the Zero Hour SDK calls its older Direct3D8
device interface. BFME binds the index buffer with one argument through device
slot 104; its stream-source call takes four arguments at slot 100, `SetFVF` uses
slot 89, and six-argument `DrawIndexedPrimitive` uses slot 82. Reusing the
existing typed BFME virtual dispatch and matching those four signatures yields
all 1,345 retail bytes and preserves the other 85 claims in the same TU.

`zh_sweep.py land-multi` can identify byte-exact vendored C++ at multiple
addresses without establishing which named template owns each copy. Preserve
the uncertain identity as `?dup_<rva>@@YAXXZ`, pin `object-symbol=` to the
compiled template, and replace each dump only after `add_match.py --replace-rva`
passes the strict per-source gate. Six such constructors/vector methods at
0x009F3A40, 0x0096A060, 0x0091A6F0, and 0x009181D0/1F0/210 now replace
283 bytes of ASM dumps with unchanged, compilable Zero Hour source. The
0x0081C860 drawable-vector candidate is **not** claimable: its one retail
callee is at 0x0081C6A0, whereas vendored C++ calls 0x009F4AA0.

## Compiler switches are not the allocation lever (measured)

When a near miss has `probe.py` shape 1.000 (same instructions once registers
and constants are normalised) it is tempting to blame the build switches.
Measured 2026-09-26 with `tools/flag_sweep.py` over the 113 banked near misses
with shape >= 0.97 (39 of them allocation-only): every combination of
`/O1 /O2 /Ox` x `/Ob0 /Ob1 /Ob2` x `/G5 /G6 /G7 /GB` x `/Oy /Oy-` was compiled,
and **none reproduced retail for any body**. The best variant was always `/O2`
with the file's existing inline level. Retail was built `/O2`; an allocation
residue comes from the source (live ranges, temporaries, what is inlined into
the body), not from the switches. `flag_sweep.py` takes ~6 s per body, so run
it once to rule a switch out rather than spending a session on it.

## Scratch registers rotate: toggle the pushed load upstream (measured 2026-09-26)

MSVC 7.1 gives EAX, ECX and EDX to short-lived temporaries round-robin, in
program order across the whole function. The pointer is not reset at calls
or at block boundaries. A temp skips a register another value holds over its
live range, so a vtable load skips ECX while ECX holds the receiver. A value
that only feeds a `test`/`cmp` branch takes EAX without moving the pointer.
The pointer counts code-generation temporaries, including ones a later fold
removes (`p->m++` becomes `inc [eax]` and still moves it). Probe TUs,
listings and the full experiment table are in
`targets/game/reverse/analysis/allocation_residue.md`.

So when a shape-1.000 bank misses only scratch registers, and every
mismatched temp from some point on is shifted one place along
EAX→ECX→EDX→EAX, respelling the mismatched instruction cannot work. The
state was set earlier. The one lever that moves it without changing a byte
is the spelling of a call argument loaded from memory:

```cpp
f(m_owner);                 // mov r,[esi+N]; push r -- no rotation step
Object *o = m_owner; f(o);  // same two instructions -- one rotation step
f(getOwner());              // inline accessor: same as the local
```

The effect is binary: `rot(rot(x))` gives the same code as `rot(x)`. Copying
a parameter or a value loaded after the mismatch does nothing. Take the
nearest pushed load above the first mismatch (other arguments of the same
call count) and try the other spelling. Where Zero Hour writes an accessor,
use it.

`python3 tools/rotation_sweep.py SRC.cpp "MANGLED" 0xRVA` tries every toggle
(each call argument, member-call receiver and memory-reading initialiser
copied, each single-use local inlined) in a few seconds and ranks them; it
finds 0x0024C420's fix first. A winner is a hypothesis: respell it as a local
copy or the ZH accessor and land only that spelling.
Measured 2026-09-26 on the 35 allocation-only banks left after the four
landings: no single toggle, and (`--pairs`, two rotation steps) no pair on the
8 scratch-only ones, moved a byte. What remains there is not reached by
argument spelling; the lever is for NEW scratch-class banks.

| body | pushed load toggled | control (direct) |
|---|---|---|
| `AIUpdateInterface::privateMoveToObject` 0x00271630 (70 B) | `getObject()` into the ActionManager test; the `__fastcall` table adapter became unnecessary | 6 bytes (all three vtable temps) |
| `Rva21B310RelationshipCapacity::accepts` 0x0021B310 (75 B) | `getOwner()` into `getRelationship`; the bank's `volatile` became unnecessary | 2 bytes |
| `Gen0029BDE0::walk` 0x0029BDE0 (98 B) | local `key` into `isEquivalentTo` | 4 bytes |
| `Rva0024C420Owner::notifyNested` 0x0024C420 (210 B) | local for the sibling argument `*(this-0x18)` | 2 bytes |
| `BfmeAptScreenSkirmish::rva0057EDB0` 0x0057EDB0 (514 B, 2026-12-10) | inline accessor on the +0x424 window link for the `GadgetTextEntrySetText` argument; a named block-scope local instead put the entry in EDI (+8 bytes, 337 diffs) | 39 bytes: four Apt dispatcher call sites and two tail-call vptr temps, each one step along |

This lever does not reach callee-saved swaps (ESI/EDI, EBX/EBP), stack-slot
or SIB residues. It also does nothing when the mismatch is in the function's
first statement (0x0020DF90), because there is no pushed load above it to
toggle. The `__fastcall` dummy-EDX adapter (RegallocLever-2/3) is the same
mechanism seen from the other side: its dummy argument is one more
allocation.

## An accessor the front end can inline is not a cast, and not an out-of-line inline (measured 2026-09-28)

The paragraph above rules the lever out of the callee-saved class, and for a
*letter* mirror (two values that took each other's register) that still holds.
It does not hold for a callee-saved **order**: two correctly-assigned
registers whose reloads at a loop back edge come out the other way round.
`ControlBarSchemeManager::setControlBarSchemeByPlayer` (0x004AE080, 590 B) sat
at exactly that for four seats -- `mov esi,[esp+0x2c]` before
`mov edi,[esp+0x18]` where retail has them the other way, four bytes, shape
1.000, everything else identical.

The address of the player's side string has to come out of a **call**, not a
cast:

```cpp
AsciiString side = *(const AsciiString *)((const char *)p + 0x28);   // 4 bytes off
AsciiString side = p->getSide();                                      // exact
```

Fourteen other spellings of the same expression do nothing: a named local for
the pointer, a `static`/`inline`/`__inline` accessor around the pointer instead
of a member, a dereferenced receiver, a cast to the same type, a comma
operator. Two details are load-bearing and both are front end, not codegen:

* **in the class body.** The same accessor defined out of line as `inline`
  after the class leaves the four bytes; only the definition site changes.
* **returns a reference.** Generals' `inline AsciiString getSide() const
  { return m_side; }` builds 587 bytes and 311 differences, because it
  constructs a temporary and copies twice. Retail's single copy constructor
  with one `releaseBuffer` is the witness that BFME's returns a reference.

The same four bytes also fall to a named member at that offset
(`p->m_side` behind a padded shim), which is the same node wearing a
different name.

Nothing about this is visible in the object file: the identity inline
`rotation_sweep.py` proposes, the cast and the accessor all emit **identical**
code, and only the `/FAsc` label counter moves (temporaries numbered from 3701
become 3707, 3712 becomes 3718, 4081 becomes 4095). So `rotation_sweep.py`
reporting EXACT on a **callee-saved-order** residue is not a probe artefact to
be discarded: respell it as the Zero Hour accessor and it lands. When Zero Hour
writes `p->getSide()` and you wrote the offset by hand, that is the difference.
Full table and evidence: `targets/game/reverse/analysis/0x004ae080-string-slot.md`.

## BFME FXListDie callback uses a compact ABI view

The 143-byte retail `FXListDie::onDie` at `0x002554C0` is identified by vtable
`0x010B2F10` slot 0 and constructor `0x00255360`. Retail reads module data from
`this - 0x0c`, the owner from `this - 0x08`, and the FX/orientation fields at
module-data offsets `0x34`/`0x38`; the upstream module-data class has a different
layout. Keep this BFME view local to the reconstructed TU.

For exact codegen, retain the module-data pointer before checking the volatile
default-FX field, then inline the blocked check and direct object/position FX
calls through the recovered thunks. The body passed scoped `add_match.py` byte
verification.

## Preserve the scan result through the loop (2026-10-02)

`ScriptEngine::getSkirmishEnemyPlayer` at 0x0034C430 was banked as a
register/global-load problem. The served body actually compiled to 66 of 69
bytes, saved ESI before the null-current-player guard, and used EAX for the
player count. Restoring the GeneralsMD twin's result lifetime fixed all three:
keep the initial `enemy` result; scan only when it is null; assign each candidate
to that same variable; set `enemy = NULL` after a failed candidate test; and
return `enemy` after the loop. EAX must then retain the result while EDX holds
the count, and the separate no-current-player return falls after the ESI
epilogue. The bank's separate candidate local and shared final return had
removed that lifetime. The existing ScriptEngine and PlayerList headers retain
the exact 69-byte shape; no compiler switches or assembly are needed.

## Keep the twin's redundant null guard in a loop (2026-10-02)

`Player::killPlayer` at 0x000CE170 was banked at 187 bytes versus retail 184:
the compiler inserted two two-byte inner-loop pads, while retail had only
one byte before the second outer loop. The GeneralsMD twin checks
`if (!team) continue;` inside each iterator loop even though the loop condition
already establishes a non-null team. Restoring that check in **both** loops
removes both unwanted pads and restores the single retail NOP. Neither check
survives as executable instructions, but they change the earlier alignment
decision. Native STLport lists and the existing `Player.cpp` declarations
retain the exact shape. The scoped gate verified all 408 claims in that TU.
The final Money call needs a direct receiver expression: saving its pointer
in a local moves the receiver LEA before the argument pushes.

### Native member declarations can settle a destructor register mirror

Waypoint::~Waypoint (0x001ABA80, 235 bytes) retained a 26-byte ESI/EDI
mirror through local, helper, and compiler-flag variants. Reusing the already
matched constructors’ native AsciiString and STLport map declarations, then
calling map.clear(), matched the destructor exactly. The handwritten bank
encoded the right instruction stream but hid the native type structure from
the compiler. Check verified sibling declarations before exhausting more
register-allocation spellings. See identity_evidence/001aba80-waypoint-native-destructor.md.

## Compile the real vector-filling helper beside its caller (2026-10-03)

`BfmeAptScreenInGameChat::OnBttnAddFriend` at 0x005151F0 stayed at
613 bytes versus retail 609 through pointer-lifetime, accessor, barrier and
flag variants. The cleanup reloaded `selected._M_start` instead of retaining
EDI from the load after the selection call. Putting the already matched
511-byte `rva00513BF0` definition before the callback in the same TU removes
that reload. Removing the bank's `_ReadWriteBarrier` then fixes the six
remaining scheduling bytes and matches all 609 bytes. Both real functions
verify together with canonical UnicodeString/StringBase headers. A declaration
alone does not supply the same compiler context; do not substitute a synthetic
helper. Evidence: `targets/game/reverse/identity_evidence/005151f0-ingame-chat-add-friend.md`.

## A push before a call can belong to the following call (2026-10-03)

At 0x003A04A0 the 72-byte bank missed only four call-setup bytes after many
scheduling trials. It assigned a pushed Player argument to a fictitious
Boolean query, then gave the final predicate two arguments. Retail actually
calls zero-argument `Object::getControllingPlayer()` and leaves the preceding
push on the stack for the final three-argument predicate. The incorrect calls
happened to consume the correct *combined* stack space. Correcting both ABIs
matches all 72 bytes with the canonical Object header and existing callee pins.
Check each callee's cleanup and return type independently, even when the
wrapper's size and stack balance look exact. Evidence:
`targets/game/reverse/identity_evidence/003a04a0-filter-player-abi.md`.

The 0x003A04A0 correction is banked at 1.000 after strict verification; its
production promotion awaits resolution of unrelated alias-guard failures in
the session worktree. No new production row or pin change was committed.
## Empty iterator tags can need the real range helper visible

`collate<char>::do_transform` at `0x00844400` (87 bytes) differed only in
one empty-tag stack displacement: `[esp+0x20]` instead of retail's hidden
result-pointer home at `[esp+0x18]`. Native STLport `<locale>` plus the real
`basic_string<char>::_M_range_initialize<const char*>` definition, kept
`__declspec(noinline)`, recovers all bytes. That helper independently matches
97 bytes at `0x002D8760`; its existing ILT pin suffices. The native string-base
destructor is also defined noinline and independently matches 39 bytes at
`0x000A41C0`, preserving the parent unwind lifetime. Default-allocator,
iterator-category-call and named-tag variants of the opaque bank retained the
one-byte residue. See `identity_evidence/00844400-collate-native-transform.md`.

## Reverse adapter parameters to recover vector-temporary construction order

The W3DView ray-check body at `0x00744360` had twelve differing bytes: two
`Vector3` call temporaries exchanged their source objects and stack homes.
Named scalar constructors, whole-vector local copies, and a const-reference
bound temporary did not match. A reconstruction-only inline adapter accepting
`(end, start)` and forwarding to the real `LineSegClass::Set(start, end)` lets
VC7.1 construct the start temporary first while preserving the actual callee's
argument order. All 358 bytes then match, including with the existing Object,
Vector3 and collision-test headers. Parse Vector3/CastResultStruct with normal
inlining before disabling automatic inlining for the real Set and ray-test
constructor calls. This adapter is a documented source-shaping choice, not an
asserted EA helper name. Apply it only when the temporaries are independent
and the retail copies establish the order. See
`identity_evidence/00744360-vector-evaluation.md`.

The same authentic lookup visibility also fixes a callee-saved register mirror:
`Pathfinder::iterateCellsAlongLine` at `0x003E3650` kept eighteen EBX/EBP
operand differences across its 538-byte coordinate walk. Enabling the existing
`GameLogicObjectLookup.h` noinline definition removed all eighteen; the lookup
itself independently emitted the exact 82 bytes with no relocations. The shared
Object header preserved the match. Earlier coordinate-order and pointer-alias
trials could not change this allocation. See
`identity_evidence/003e3650-visible-lookup.md`.

## Adopt native math before preserving an old store-order workaround

DozerAIUpdate's build/repair position helper at `0x002B6C40` emitted 445 bytes
with eighteen differences using a hand-written Vector3. The native Vector3
header fixes five; restoring `maxRadius` before `sourceToPathToDest` in the
options assignments fixes the remaining thirteen. The earlier reversed order
had helped the hand-written vector but is wrong with the native math context.
Shared Object and GeometryInfo headers preserve the exact result. Retail's
incoming ECX, forwarding call and RET12 also refute the old static declaration;
the recovery retains the method name with the correct member ABI and removes
the caller's obsolete alternate-name directive. See
`identity_evidence/002b6c40-dozer-member-and-native-vector.md`.

## Owning pointer assignment can fix adjacent pointer/mask stores

At `0x006EB000` (54 bytes), writing the mask then the pointer produced the
right EAX/ECX values but reversed the two stores. Writing the pointer first
produced 52 bytes and reused EAX for the mask. An inlined assignment operator
on the one-pointer owning texture handle, followed by the mask assignment,
reproduces both registers and the pointer-before-mask store order. The operator
adds the new low-word reference, releases the old texture, and reloads the
borrowed handle after release. Use a real handle member and reference argument;
no casts or scheduling intrinsics are needed. The native TextureBaseClass
version uses the existing independently checked release call at `0x009EB7A0`.
See `identity_evidence/006eb000-owning-texture-assignment.md`.
### Visible selection helper preserves an empty-vector reload

The 460-byte callback at `0x00532280` kept five loop-entry differences:
retail loads the vector begin into EBX and branches to its destructor reload,
while the bank reused ECX and jumped past that reload. The genuine 171-byte
selection helper at `0x00531DE0`, visible with `__declspec(noinline)`, makes
both bodies exact. Preserve the caller's witnessed member-call ECX setup;
the helper itself ignores incoming ECX and pops its two stack arguments.
A free-function declaration or a member-pointer adapter did not recover the
caller. The existing helper ledger identity is retained through object-symbol
mapping and one independently verified emitter pin. Both bodies and all eight
DIR32 references pass the strict gate. See
`identity_evidence/00532280-selection-visibility.md`; no volatile or barrier
is needed.

### Native map visibility fixes key-address/store scheduling

At `002435F0`, an external `lookup(const int&)` declaration left nine bytes
wrong in a 737-byte caller: MSVC stored the first result before preparing the
second key address. Native STLport `map<int,int>::operator[]` visibility
produces the retail ordering with unchanged size and all 13 relocation slots.
The genuine accessor at `00226FA0` independently matches 115 bytes and uses
signed key comparisons. Use an address-qualified comparator when the generic
map pin names a different retail copy; prove the native accessor ABI before
adding its binding. Local key scopes and scheduling flags had not helped.
See `identity_evidence/002435f0-native-map.md` for the boundary and binding proof.

### Empty coordinate construction changes SIB and stack allocation

The seven-byte residue in the 519-byte radio-button draw at `00796480`
vanishes when its two-integer local coordinate type has an empty default
constructor. A copy constructor is unnecessary. Operand rewrites, native text
helper substitution and thousands of older local/register variants did not
help. A TU-local class derived from canonical `ICoord2D` preserves its layout
and avoids a shared-header edit; this is a reconstruction choice, not evidence
of an EA constructor identity. The same TU's BFME text-length slot must remain
an inline member accessor: a free accessor drops a two-byte register move.
See `identity_evidence/00796480-radio-draw.md`.

### Visible selection helper also preserves vector cleanup storage

The 609-byte remove-friend callback at `00514DA0` had an extra four-byte
vector-begin reload at cleanup. Its actual, independently exact 511-byte
`00513BF0` helper, visible with noinline in the original helper TU, removes
that reload. Removing the bank's barrier then restores the early pointer-load
order. Both bodies pass the strict gate with canonical string headers; no
new pin or shared-header edit is needed. The canonical UnicodeString copy
constructor uses the established explicit qualified StringBase construction
spelling; placement-new transposes the EH saved-ESP store and ECX setup.
See `identity_evidence/00514da0-friend-selection.md`.

## An intrusive unlink can need a value copy of its header

At `0x00897360`, the outer loop keeps its successor in ESI across a virtual
cleanup call. Retail also copies that successor to EDX for the inline unlink.
Separate pointer locals and an inline remove helper let VC7.1 coalesce the
second value away, leaving the body two bytes short. Copy the actual two-field
header by value, then use its previous/next members in the unlink. This gave
all 257 bytes without volatile accesses or assembly. The strict call, literal
and DIR32 checks passed; see `identity_evidence/00897360-link-copy.md` under
`targets/game/reverse/`.

## A manual override walk can hide a two-byte register residue

The 97-byte `0x00618980` bank used a volatile receiver, a dead volatile home,
manual override resolution and an integer-shaped callee declaration. Merely
correcting the callee to pointer-plus-three-floats kept its two register bytes.
Using the native `OVERRIDE<T>` member and ordinary float fields, as witnessed
by the matched neighboring `Rva00618A90Update.cpp`, removed both differences.
The final body needs no volatile access, barrier or bit-pattern argument
facade. Preserve the opaque entry name: matching the neighboring layout is
not proof of a semantic owner name. Both direct callees and all 97 bytes
verified; see `targets/game/reverse/identity_evidence/00618980-native-override.md`.
For UpgradeDie::onDie (0x00256240, 101 bytes), exposing the existing noinline
GameLogicObjectLookup.h body fixes the five-byte producer-lookup schedule:
retail loads the ID into ECX, saves EDI, pushes ECX, then loads TheGameLogic.
A declaration-only call kept the ID in EAX and loaded the receiver early.
The full native module headers and canonical object.h preserve the match;
no artificial pure accessor or duplicate helper claim is needed. See
identity_evidence/00256240-upgrade-die.md for the slot and field evidence.


## A visible lookup can change failure-block placement (2026-10-03)

`Pathfinder::clearCellForDiameter` at 0x003DC810 compiled to 745 bytes against
retail's 729; its bank's 0.96 score measured instruction shape, with 521 actual
nonrelocation differences. Many equivalent control-flow graphs retained a
failure block after the loop and widened four conditional branches. Including
`GameLogicObjectLookup.h` with `BFME_GAMELOGIC_LOOKUP_VISIBLE` exposes the real
non-inlined 82-byte lookup and places the failure block exactly as retail does.
The complete caller passes strict byte/callee/DIR32 verification with no new
pins, and the canonical Object header preserves the exact result. Check actual
callee side effects before concluding that equivalent branch graphs prove an
unreachable compiler-layout decision. Evidence: `identity_evidence/003dc810-clear-cell.md`.

The same visibility principle fixes the 398-byte parser wrapper at 0x00190F10.
Its bank had 17 differences because the node+0x32 flag store preceded append
argument setup. Exposing the real non-inlined 85-byte
`Gen_0018F210::bfmeAppendVector3` (which copies but does not retain the local
point pointer) restores all retail bytes. Exposing the node constructor alone
does nothing. The wrapper and visible helper both pass strict call/data checks;
see `identity_evidence/00190f10-native-append.md`.

## Radius output lifetime in a cell-border scan

At RVA 003E49F0, the 753-byte bank retained 25 stack displacement differences
with a two-integer radius array. Exposing the authentic 297-byte
Pathfinder::getRadiusAndCenter reduced that to 23; replacing the artificial
array with a scalar made the caller exact. The compiler could then reuse the
dead radius output for the fld/fistp temporary and hoisted loop bound. Both
caller and helper passed strict byte and reference checks. Visibility alone
was insufficient while the array still constrained storage. See
`targets/game/reverse/identity_evidence/003e49f0-radius-lifetime.md`.

## Paired inline setters and scratch-register rotation

RVA 002C4FD0's 378-byte bank had fourteen register bytes differing from the
second object-ID store onward. Routing the two stores through ordinary inline
setters fixes the scratch-register rotation through the geometry copies and
final movement call. The exact result survives canonical Object, Snapshot,
coordinate and command-source declarations. A coordinate-copy spelling alone
does not fix it. See `identity_evidence/002c4fd0-inline-setters.md` for the
strict call and layout audit; the setters add no runtime operation.
`CastleBehavior::unpack` (0x00376590, 1104 B) is a second witness: the setter
pair in its first member loop sets the rotation retail has in the second loop.

## Getter structure can fix receiver-before-push order

The 132-byte Object body at 001C15F0 left ten differing bytes when its color
selection tree was manually expanded. Feeding Drawable::setIndicatorColor
from the authentic unsigned getter structure fixes both the night-color
register and all three MOV ECX,EDI / PUSH EAX orderings. The signed public
night getter grows this caller to152 bytes even with forceinline; an equivalent
local unsigned helper retains the color bits without inventing a second public
signature. Strict calls and global binding pass. See
`targets/game/reverse/identity_evidence/001c15f0-native-getters.md`.

The 508-byte owner body at 0x0037C600 (`Rva0037C310Owner::rva0037C600`,
EmotionNugget.cpp, MSVC 7.1 /O2 /EHsc) shows the same effect three times.
These are direct member reads that trivial inline getters fix: the frame in
`frame + delay` (the delay register takes the sum, as in retail), the delay
in `frame >= start + delay` (retail adds the delay to the start in EDI, not
the start to the delay in EDX), and the int argument
next to a temporary string (`mov ecx,[ecx+0x48]; push ecx` before
`mov ecx,[esi]`). The differing bytes went from 21 to 9 to 4 to 0. See
`targets/game/reverse/identity_evidence/0037c600-owner-deadlines-and-revert.md`.

## Store through the typed member before passing its array

RVA008B6F90's 73-byte bank stored through a separate `int *` in the first
call argument, `refresh(&(*field = value), ...)`, and emitted the store
before retail's context load. An integer array member and a separate
`self->m_rect[0] = value;` followed by the call reproduce all73 bytes.
Correcting the helper's third argument to its witnessed signed integer alone
did not fix the scheduling; neither did helper visibility. The final source
needs no barrier or volatile access. Existing call/data bindings pass strict
verification; see `identity_evidence/008b6f90-typed-array-store.md`.

## Native override handling can need visible lookup too

At00372E40, native OVERRIDE<ThingTemplate> plus the authentic visible
GameLogic::findObjectByID eliminates a14-byte ESI/EDI mirror in a280-byte
callback. Either visibility alone or native Object/direct-call declarations
alone keeps all14; removing lookup visibility from the native override form
restores them. The opaque callback and the same TU's82-byte lookup and26-byte
const override resolver all pass strict checks. See
`identity_evidence/00372e40-native-override.md` for caller ABI and extent proof.
identity_evidence/00256240-upgrade-die.md for the slot and field evidence.
unreachable compiler-layout decision. Evidence: `identity_evidence/003dc810-clear-cell.md`.

## Define a called functor or container member in its class (2026-10-15)

A member called on a parameter's address (a comparator's `operator()`, a
list's `push_back(const T &)`) that is only DECLARED marks that parameter
address-taken, and VC7.1 then refuses tail calls through it and keeps it in
memory. Defining the member inside its class, so the optimiser emits it as a
COMDAT but declines to expand it (EH temporaries under /EHsc, or too big),
reproduces retail. SiegeEngineContain::addToContainList (0x0022C160) got
back its `mov [esp+4],10 / jmp [edx+0x1FC]` tail call. Three
`__partial_sort<int*, int, Cmp>` instances (0x0034B8D0, 0x00455E20,
0x00455EC0) cache `comp` in EBP and reload `last` once the matched comparator
body is defined in-class beside the real `<algorithm>` instantiation in its
`*Comparator.cpp`. Before this, four siblings had banked the same "comparator
staging" wall. A helper holding a loop or a `new` with EH cleanup is never
expanded by VC7.1, so wrapping such code in an inline helper reproduces nothing
(0x000E15A0, 0x00139B40).

## Put a pool-overflow flag clear inside its inline append

At RVA008991E0, the 120-byte reference-count release bank had one wrong
comparison operand: retail repeats CMP ESI,EDI, while the bank reloads
capacity from memory. Directly calling an expanded pool append through the
global registry pointer preserves both guards. Keep the overflow-side value
flag clear inside that append, and return the inserted index with m_count++;
this also preserves failure-first layout and the load/increment/store count
update. A normal inline declaration remained a call under this TU's options;
__forceinline expands it and reproduces all120 bytes. Both volatile reads in
the old bank can then be removed. The existing owned registry pointer passes
strict DIR32 checks. See identity_evidence/008991e0-inline-root-pool.md.

## Visible team-position output can fix a coordinate copy

At002C0FE0, GiantBirdGuardIdleState::update kept14 differing bytes in a
290-byte body: retail loads all three object-position components before
storing the first two, while the bank interleaves them. Exposing the genuine
186-byte Team::getEstimateTeamPosition_000EDCD0 with inline
__declspec(noinline) fixes the entire caller. The helper writes its output
without retaining that pointer. Native coordinate/Object layouts and lookup
visibility alone do not fix it. Both bodies pass strict byte and DIR32 checks;
the helper's original ledger owner remains unchanged. Evidence:
identity_evidence/002c0fe0-visible-team-position.md.

The same verified Team helper also recovers AIGuardIdleState::update at
0015E510 (290 bytes). Its old drop-in bank used a ZH State layout with the
machine at+20; retail reads+1C. In the existing complete-destructor TU, the
correct BFME state view plus helper visibility reproduces every update byte
while retaining the five-byte destructor. A declaration-only control keeps
the same14-byte position-copy residue as the GiantBird case. See
identity_evidence/0015e510-visible-team-position.md.

## Callees must share the TU for a by-reference local to stay unaliased (2026-10-29)

GeometryInfo::getBestContactPoint (0x0087F590, 1066 B) kept 16 bytes at
+0x2EE: retail loads all three coordinates of a stack candidate before
storing them, ours stored x first. About 40 copy spellings were inert.
Defining GeometryInfo::bfmeIntersects (the callee that receives the
candidate by reference) in the same TU made it exact; a noinline stub that
reads its arguments works too, one that stores the pointer to a global
does not, and definition order does not matter. bfmeIntersects itself (a
MASM dump for a 6-byte reload swap at +0x1BD) went exact once the transform
0x0087E900 and BfmeObjF0::set 0x0087F0F0, which receive its stack centres,
were defined in the TU as well. Measured effect: VC7.1 /O2 /Ob2 /G6
/EHs-c- treats a local whose address only reaches visible non-capturing
callees as unaliased. Hypothesis: retail split units hide this whenever the
rows were split into one-function files. Diagnose with a stub callee, then
rehome the real rows into one TU. Source:
game/GameEngine/Source/Common/System/GeometryInfoCollidesWith.cpp (commit
dd411199b9); handoff
targets/game/reverse/attempt_support/0087f590-getbestcontactpoint-visible-intersects-20261029.md.

Session 494 confirmed it three more times on VC7.1 /O2. (1) 0x00231C50: a
local record pushed through an inlined STLport push_back. Retail copies the
element with loads running ahead of stores and keeps the angle temp in the
dead argument slot. That needed vector::_M_insert_overflow (0x00231A00)
**and** the `__uninitialized_fill_n` it hands the value to, both defined in
the TU. A declared-only callee one level down is enough to make the local
escape (commit a72edf759c). (2) 0x00150A70: both offset words load before the
first store only beside the visible rotate helper 0x00150100 (2fc4c0669c).
(3) 0x002672B0: a visible aiMoveToPosition makes the bank exact. Not landed;
attempt_support/002672b0-siegedeploy-initiate.md says why. The stub must
leave its pointees alone: one that writes through them (0x001E65C0) feeds
the caller more information and adds diffs.

2026-11-05, /DNDEBUG /MD /EHsc: ParseObjectDataChunk (0x00454760, 605 B) went
from 4-43 diffs to exact the same way. Every residue across all prior banks
was one cause: the waypoint copy, the template-branch Vector3 argument copy,
and a 4-byte scratch rotation. The local `loc` escaped only through
`list::push_back(loc)`. Defining STLport `list::insert`, `push_back` and
`_M_create_node` in the TU, in the same shape as RvaListInsertWidths.cpp, plus
a defined non-inline `_Construct(T1*, const T2&)`, made it exact. push_back
still compiles as a call, as in retail. If `_Construct` is only declared, it
goes back to 43 diffs, so the whole chain must be visible. A diagnostic
escape placed after the last use still serialised the copies, which confirms
VC7.1's aliasing is per function, not per path.
Source: game/GameEngine/Source/GameLogic/World/ParseObjectDataChunk_Thunk.cpp;
handoff targets/game/reverse/attempt_support/20261105-00454760-parseobjectdatachunk-visible-push-back.md.

2026-11-06, BfmeAptScreenLanLobby::rva00519150 (0x00519150, 884 B, `/O2 /DNDEBUG /DWIN32
/D_WINDOWS /MD /EHsc`): the same lever decides **slot sharing**. Two block-scoped
`GameInfo *game` locals (case 7 and the tail) whose address goes to
getGameInfoRva00516850 share one frame slot in retail. With the callee only declared,
each kept its own slot (frame 0x18, 14 B). Defining the matched 239-byte callee in the
same TU (it stays out of line) gives EXACT. The `selected` locals passed to the opaque
GadgetListBoxGetSelected keep separate slots, as retail does. A trivial visible stub
is worse (136 B): the real body must be visible. Source:
game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/BfmeAptScreenLanLobby_getGameInfoRva00516850.cpp;
handoff targets/game/reverse/attempt_support/20261106-00519150-lanlobby-update-visible-callee.md.

2026-12-07, Pathfinder::rva003EDF90 (0x003EDF90, 631 B, `/DNDEBUG /MD`): the same
lever sets the **frame size**. With `worldToCell(const Coord3D*, ICoord2D*)` only declared,
`&cell` escapes and the goal zone takes its own slot (frame 0x24 or 0x2C, 40 B of diffs).
Defining it in the TU as `inline __declspec(noinline)` with the matched sibling's body
(it stays a call to the 0x003D7EC0 COMDAT) lets VC7.1 put the goal zone in the dead
`cell.x` slot: frame 0x20, EXACT. Source:
targets/game/reverse/attempts/0x003edf90.cpp (exact bank; landing blocked on a pin conflict,
targets/game/reverse/attempt_support/20261207-003edf90-exact-pin-delta-ilt-deadlock.md).

## A datum that is file-static in retail cannot stay a data row (2026-10-21)

When a bank is exact only while a global is `static`, believe it: retail's
datum had internal linkage, and MSVC 7.1 schedules around a datum nothing
outside the TU can alias differently from an external one. Seen twice:

* `INI::load` 0x00853CB0 and the 5-arg load's tail: with `s_xfer` (0x0130CE54)
  external, the by-value parameter's `lea ecx,[ebp+8]` drops below the
  `unPrepFile` stores (12 bytes). `ini.cpp` already had it as
  `static Xfer *s_xfer`.
* `MemoryPool::_Allocate` 0x00882960 and the bucket refill 0x00882630: the
  guard-word count (0x0130EA00) is loaded ahead of two block stores only when
  static, and only if no function in the TU takes its address (a
  `*(volatile unsigned *)&guard` read in `check()` re-enables aliasing).

Landing: make it `static` and delete its `data_rows.csv` row (a static has no
EXTERNAL symbol, so `data_rows.py` reports "not defined once").
`tools/gate_writers.py` accepts a deleted data row; say why in the commit.
Callers elsewhere that reached the body through a retired `?d_` symbol must
call it by name in the same commit, or the pre-commit dependency check fails.


Inlined copies (2026-12-14): ControlBar::switchToContext (0x0049E780) is inlined into
setControlBarSchemeByPlayer (0x0049F8B0) and ...Template (0x0049FC90). Every inlined copy put the
selection-cache store after the chat-global load test, where retail puts it before. Two changes
were both needed: make the cache (0x012F340C) `static` (all 10 retail references are in this TU)
and write the store first, in natural order (`cache = current; current = draw; if (chat == 0 && ...)`).
With internal linkage VC7.1 sinks that early store below the chat load whenever the old pointer and
chat are in different registers; with an extern datum it never moves. The setters went from 61 and 6
diffs to EXACT. A struct-wrapped state or splitting the store across if/else arms only imitated it
out of line. Source: game/GameEngine/Source/GameClient/GUI/ControlBar/ControlBar.cpp (commit 27e61b297).

## A visible out-of-line constructor lets VC7.1 reuse an argument temporary's slot (2026-10-21)

Symptom: frame 12+ bytes bigger than retail, everything else structurally equal,
and retail's listing shows a later temporary written over the slot of an earlier
argument temporary (here a 24-byte KindOf mask passed by const reference to
`PartitionFilterAcceptByKindOf`'s constructor, then the `SamePlayer` filter built
at the same address). With the constructor only declared, VC7.1 keeps the mask's
slot for the whole full-expression: it cannot see that the callee only copies it.
Give the constructor its body in the class but keep it out of line
(`__declspec(noinline) Ctor(const Mask &a, const Mask &b) : m_a(a), m_b(b) {}`,
as `Weapon_bfmeCanAffect.cpp` already did); the call still targets retail's body
and the mask's slot is reused. Ruled out first: named locals, reference-bound
temporaries, factories, mem-initializer wrappers, implicit conversions (none
share). Witness: `findObjectToRepair` 0x002B82D0 in
`DozerPrimaryIdleState_update.cpp`.

## An inner block scope keeps x87 products on the stack (2026-10-21)

Symptom: Zero Hour's natural `v.x *= k; v.y *= k; v.x += p->x; v.y += p->y;`
spells retail's operations but VC7.1 stores each product back to `v` and
reloads it (+14 bytes), while hand-built temporaries (a two-element array)
get within one scheduling slot of retail and no closer. Retail keeps both
products on the x87 stack, `fxch`, then stores the integer `v.z` before the
first `fadd`. Cause: `v` declared in the function's outer block. Put the
locals in the inner block Zero Hour opens (`if( unloader ) { ... }` after an
early return); a bare `{ ... }` reproduces it, because the redundant test is
not in retail. Witness: `RailedTransportDockUpdate::doPushOutDocking`
0x002CEA90 (0.9843 bank to exact), next to its sibling `doPullInDocking`
0x002CE900, whose `if (docker)` block already had the scope. When a
float-heavy bank's ZH spelling "costs" stores, diff its block structure
against the ZH source before tuning statements.

At RVA `0x00346D60`, `ScriptEngine::evaluateAndProgressAllSequentialScripts`
matched its complete 1950-byte extent only with a combination: an advance flag
that avoids rereading the wait count after opaque AI calls; forced cleanup
inlining while retaining the native out-of-line non-null erase; and a negated
default-team guard around cleanup followed by one shared `continue`. The last
change lets MSVC share EH cleanup tails rather than duplicate destructors.
Force-inline alone gave 2016 B; advance flag plus forced cleanup gave 2021 B;
the combined source gives 1950 B with all four unwind actions matching. Observed
on MSVC 13.10.3077, /O2 /MD /EHsc, STLport with exceptions disabled, using the
canonical AsciiString header and a locally visible native concat body. This is
a measured combination, not a claim that these spellings always improve code.
Source: `game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngineSequentialScripts.cpp`;
evidence: `targets/game/reverse/attempt_support/00346d60-20261024/README.md`.

For `Rva009F6ADBConstructor.cpp` under MSVC 7.1 `/O1 /GS /MD`, the
included `CComCriticalSection::Init` was an 80-byte COMDAT using a shared
SEH prologue; native `0x007E5860` needs the 122-byte expanded prologue.
`#pragma optimize("t", on)` before `<atlcore.h>`, then
`#pragma optimize("s", on)` afterward, verifies that copy including relocations
and preserves the 171-byte constructor. Disabling frame-pointer omission or
changing `/GS` or `/MD` did not fix the copy. This measures a size/speed
context effect for this inline SEH body, not a general SEH rule. Witness:
`game/GameEngine/Source/Common/Rva009F6ADBConstructor.cpp` (2026-10-25).

The 93-byte terrain forwarders `BfmeConv1730.cpp` and `BfmeConv1731.cpp`
need their visible three-word argument copy/destructor lifetime. Replacing
that argument with a POD coordinate call emitted 83 bytes and lost a stack
save plus receiver reload. A union of the native and caller-shaped member
pointers preserves all eleven argument words and restores both 93-byte bodies
while referencing the rowed tree/shrub providers. Both receiver class views
must be complete: an incomplete view made VC7.1 emit general member-pointer
adjustment branches instead of a direct call. Measured with default `/O2`,
MSVC 13.10.3077; the two provider/consumer pairs pass the normal byte gates.

At RVA `0x005FAE40` (`BfmeConv1269.cpp`, 133 bytes), replacing an external
readonly `0.5f` operand with a plain literal swaps each pair of x87
multiplications: retail multiplies by the constant before the vector field,
while the literal form multiplies by the vector field first (14 differing
bytes). A function-local `static const volatile float half = 0.5f;` preserves
the original order and all 133 bytes. The normal gate verifies all three
references as local readonly loads against retail's `0x0107533C` float;
no pin or data alias is needed. Splitting the scale into float locals emitted
137 bytes, and adding `/Op` to the literal form emitted 143 bytes. Measured
with MSVC 13.10.3077, default `/O2 /GR- /EHsc-`, no headers or TU overrides.
This is a measured arithmetic scheduling effect: the same volatile form in
`INIFontDefaultSettings.cpp` reverses compare operands and grows its body;
plain `0.0f` comparisons preserve that parser's 480 bytes instead. Evidence:
`targets/game/reverse/attempt_support/20261025-readonly-float-debt.md`.

## Typed nested-pointer fixups and self-assignment comparison order

At `BfmeFixup2580::helper` (`0x008A2130`, 1,092 bytes including its switch
table), the earlier complete bank used raw word arrays, a relocation helper
that bound its field reference once, and a merged `case 5: case 9:`. That
recorded pass emitted 1,056 bytes with 785 non-relocation differences.

The matched BFME 2 `AptAnimation.cpp` homolog guided a typed character union
and import/export/action views, the repeated-lvalue macro
`if (field) (unsigned &)(field) += (unsigned)pBase`, and separate cases 5/9.
Independent BFME 1 evidence supplies the offsets, canonical calls and nested
reloads after null tests. With the existing owning string/handle temporaries,
this combined context emitted all 1,092 bytes on its first native probe,
leaving one ModRM byte in the assignment self-check. The individual effect
of each structural change was not isolated.

The remaining instruction was retail `cmp ebp,edi` versus compiled
`cmp edi,ebp`: EBP held the returned/source handle, EDI the destination.
Swapping only `if (this != &other)` to `if (&other != this)` in the existing
inline assignment changed exactly that one raw byte (`FD -> EF` at `+0x36D`),
with identical relocation lists. Both expressions are side-effect-free
pointer equality operands. Native qualification verified the complete helper
and its 56-byte wrapper, including all ten local switch-table targets, then
passed the normal commit and full pre-push gates. The table's raw disassembly
warnings were data decoded as instructions, not an additional code tail.

Context: original MSVC 7.1, normal `/O2 /GR-` settings plus
`/DNDEBUG /MD /EHsc`; no flag change, assembly or added runtime operation.
Verified source: `game/Libraries/Source/Apt/BfmeFixup008A2580.cpp`, landed in
`bb30874d1638178f4ff0ec79daa299e5c3d8e109` after native run `40194846615`.
The independent layouts, donor revision, native inputs and table audit are
in `targets/game/reverse/identity_evidence/008a2130-typed-animation-fixup.md`.
The comparison-order effect was isolated; broader applicability requires
its own register-lifetime and equality evidence.

## Volatile local clamp read constrains a following load

At RVA `0x002214F0` (62 bytes), the max-by-reference bank had the right
length but 13 differing bytes: VC7.1 moved the first source-field load
after the receiver clamp store and rotated scratch registers. Read the
selected `&argument`/`&one` through `const volatile int *`, materialize that
value and the first source-field value, then perform the original stores.
This reproduces all 62 bytes with no relocations under VC7.1 `/O2 /Ob0`
in isolation and `/O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB` in
`game/GameEngine/Source/GameLogic/Object/Contain/ContestableContain.cpp`.
Ordinary locals, const source fields and `/Oa` retained the 13-byte
residue; source-field volatility alone left 17 differences. The measured
effect is constrained scheduling in this method; an original volatile
declaration and broader applicability are unproven. See
[002214f0-containment-slot.md](../targets/game/reverse/identity_evidence/002214f0-containment-slot.md).

## Identical parent bytes can hide a wrong temporary destructor

In `game/Libraries/Source/assetmanager/RegistryPrototypeLookup.cpp`, two
nominal one-word handle types reproduced all 211 bytes and nine relocation
positions of parent `009EBCE0`, but its state-1 cleanup called an unsupported
`AssetReference` destructor. Retail's two unwind actions both reach the
already proved `Rva009EBCE0AssetReference` destructor at `0005C640`.
Using that existing opaque handle for both conditional arms and a typed
member-pointer return view of the canonical lookup provider preserves every parent
instruction and emits the correct 25-byte state-1 cleanup at `00C61819`.
The predecessor sequence remains `[-1, 0]`; the cleanup callee changes.
Measured with pinned MSVC 7.1, `/DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc`,
the unit's existing WWLib/WW3D2/WWMath includes, and normal byte verification.
This is a return-lifetime repair, not proof that arbitrary same-sized types
are interchangeable. Establish the result storage, copy/refcount behavior,
retail destructor and unwind-state ownership independently before adapting
it. Retain the producer's canonical callable symbol: a fresh view-name pin
alone can byte-match while leaving an unresolved linker reference. See
`targets/game/reverse/identity_evidence/00c61819-registry-return-view.md`.
The neighboring parents `009EBDC0` (175 bytes) and `009EBEC0` (196 bytes)
also keep their public `AssetReference` result: convert the inner opaque
handle into that result with the witnessed pointer copy/refcount increment.
This preserves both parents and emits their correct state-1 cleanups at
`00C61840` and `00C61880`; their outer cleanups remain separate work. See
the corresponding `00c61840-registry-temporary.md` and
`00c61880-registry-temporary.md` evidence in that directory.

## Compound assignment delays an x87 store past a push (2026-10-26)

Mismatch: 0x005FA450 (83 B, `/O2 /Ob2 /GX-`) builds a ground point
`{x,y,z}` and a lifted point `{x,y,z+2.0}`. With `lifted.z = (float)(z + 2.0)`
VC7.1 emits `fstp [esp+8]` before `push 0`; retail emits `push 0`, the first
ground store, then `fstp [esp+0xc]` (9 bytes). Store orders, a double
temporary and argument spellings were inert. Writing `lifted.z = z;
lifted.z += 2.0;` matched exactly with the canonical POD Coord3D (a
copy-constructor view's `Coord3D lifted(ground); lifted.z += 2.0;` too; a
POD `lifted = ground` copy did not): the compound assignment's x87 store is
scheduled later. Measured on that body only; source
`game/GameEngine/Source/GameClient/System/FXParticleSystem/PointEmissionDraw.cpp`.

## Spell a loop element's call receiver `begin() + i` to stop its address CSE (2026-10-26)

Mismatch: 0x0061B960 (163 B, `/MD /EHsc /D_STLP_NO_EXCEPTIONS`, TU-local
vector whose `operator[]` returned `_M_start[n]`) compares
`v[i].m_key == value->m_key` and then calls a predicate on the element.
With both uses spelled `v[i]` VC7.1 forms the element pointer once
(`add ecx,ebx`) before the compare, loads `value->m_key` into a register and
swaps the index and byte-offset registers (EBX/EDI): 109 bytes and 6 bytes of
size. Retail compares `cmp ecx,[ebp+8]` straight off `[edi+eax+8]` and forms
`lea ecx,[edi+eax]` only for the call. Keeping the compare as `v[i].m_key`
but passing the receiver as `v.begin() + i` (with `operator[]` defined as
`*(begin() + n)`) left only the push_back tail; the same rewrite of the call
site or of the compare alone gave the same 9-byte remainder. Measured
effect: the two spellings are separate expressions for VC7.1, so no
element-pointer CSE forms. It is inert where the STLport header already
spells `operator[]` as `*(begin() + n)` (0x0035C400, 32 trials), so it
only applies to TU-local `_M_start[n]` views. Source
`game/GameEngine/Source/GameLogic/LivingWorld/Rva003BAA70OwnerAppend.cpp`
(commit 9a5318abbf). The remaining push_back difference there was a
value-initialised `__false_type()` temporary (`mov byte [arg home],0`):
pass an uninitialised `__false_type tag;` local instead, as
`Rva000FB3F0Insert.cpp` already does.

## Iterator kept in a register and in the dead argument home (2026-10-26)

Mismatch: 0x0021D360 ContestableContain::onRemoving (245 B, `/O2 /DNDEBUG
/MD /EHsc /D_STLP_USE_STATIC_LIB`, STLport map) looks up a map iterator in
one of two `find` calls, walks the map using it, then passes its address to
a helper. Retail copies each `find` temporary into ESI in its own branch,
stores ESI once into the object argument's home (`mov [esp+1c],esi`), uses
ESI in the loop and pushes `lea edx,[esp+1c]` at the end, in an 8-byte
frame. `iterator found = c ? find(a) : find(b);` constructs in place and
keeps the iterator in memory (156 diffs, 249 B); a temporary copy at the
call (`f(iterator(found))`) fixes the register use but adds a frame slot
(10 diffs, 12-byte frame). Exact: declare `iterator found;`, assign it in an
if/else from the two finds, and pass it by value to a `__forceinline` tail
whose first statement copies the parameter (`iterator found(passed);`),
uses the copy throughout and passes `&passed`. Measured effect: the inlined
by-value parameter takes the dead argument home, the copy gets the
register, and the default constructor's zero store dies. Source
`game/GameEngine/Source/GameLogic/Object/Contain/ContestableContain_onRemoving.cpp`
(commit c3f4ba7828).


## Localize a template wrapper without changing its inline path (2026-10-26)

Team_DoXfer.cpp and XferListInt.cpp inline list<int>::push_back but also emit
non-retail external copies. An extern-template declaration prevents the required
inline expansion; importing or specializing the member changes child outlining
or register saves under native MSVC 7.1 with the existing /O2 /MD /EHsc flags.
A static inline appendListWord(list, value) adapter calling the original
list->insert(list->end(), value) keeps all 94 consumer/provider rows exact and
removes both competing push_back definitions. No shared header or runtime helper
is added. Measured evidence:
targets/game/reverse/identity_evidence/20261026-list-word-append-ownership.md.


## Unrotated outer loop: loop over an inlined pass that returns bool (2026-10-27)

Retail 0x008A30C0 (62 B) keeps a nested drain's outer loop unrotated: header
`mov eax,[esi+4]; test eax,eax; je out; mov edi,eax` at +4 and a `jmp` back
at +0x39. Every direct spelling under the default /O2 flags was rotated by
MSVC 7.1 (header duplicated at the tail, 67 or 83 B): while/do/for(;;)+break,
goto, `while ((n = m_count) != 0)`, tail recursion, up-counting inner loops
(attempt log 0x008A30C0). Exact: move one pass into a `__forceinline bool`
member (`int count = m_count; if (!count) return false; for (int n = count;
n; --n) {...} return true;`) and write the function as `while (pass()) ;`.
Measured effect: the inlined boolean return keeps the header as the loop
entry with a plain back jump, and the separate `count` local gives retail's
load into EAX followed by the copy into the EDI pass counter (testing `n`
directly loads EDI and leaves 4 diffs). Source
`game/Libraries/Source/Apt/AptValue/AptValueVector.cpp`.


## Cache a field in a local before inline flag stores to hoist its argument load (2026-10-27)

Retail 0x0027D7F0 (AIUpdateInterface::privateMoveAwayFromUnit, 687 B) loads
`mov eax,[esi+8]` (the object argument of the retry call) before the two byte
stores of the inlined setCanPathThroughUnits(TRUE) and interleaves the pushes
with them. Re-reading `fields->m_object` in the call left the load after the
stores (0.991, 3 structural diffs); an inline setter helper was inert. Exact:
`Object *self = fields->m_object;` before the setter, then pass `self`.
In the same body, `cond ? field : NULL` locals for the horde/contain/AI
pointers (instead of an `&&` chain over member reads) moved each load into
ECX ahead of its virtual call, and a ZH-style inline
`getTemporaryState() { return m_temp ? m_temp->m_id : INVALID; }` gave
retail's EAX/ECX split between the state pointer and the unit ID. MSVC 7.1
/O2 /MD /EHsc; source
`game/GameEngine/Source/GameLogic/Object/Update/AIUpdate.cpp` (commit
23fc02f39f).

## File-static save globals sink their stores below member loads (2026-10-27)

Retail 0x00743CE0 (W3DView camera save, 530 B) copies nine view fields into
globals at 0x012F9DC0..0x012F9DF8 with loads hoisted above most stores.
All-extern globals kept every store in place; all-static hoisted too much.
Exact: the two Coord3D globals `extern`, the seven scalar globals file
`static` (body guard's static_skip accepts them). Also there: a
`(3.14159265359f / 180.0f)` literal gives retail's `fld field; fmul const`
order where the recorded `g_degToRad` extern gave `fld const; fmul field`, and
Zero Hour's inline recursive getFinalOverride with an OVERRIDE-style
`if (!m_template) return 0;` produced the `xor ecx,ecx; jmp` null path.
Source `game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewRva00743CE0.cpp`
(commit 824c56f66a).

## Partition-iterate wide result: put next() on the result, compare against end

`ScriptActions::doTeamGarrisonNearestBuilding` (0x00302240, 536 B) iterates the
0x009F2960 `BfmeWideResult`. Calling `result.m_value->next()` with
`if (m_current == m_end)` emitted `mov ecx,[eax+0xc]; cmp ecx,[eax+4]`, where
retail loads end first: `mov ecx,[eax+4]; mov edx,[eax+0xc]; cmp edx,ecx;
mov ecx,edx`. An inline `Object *next()` on the result struct itself that
loads `BfmeRangeNode *end = m_value->m_end;` before comparing the cursor
(the VeterancyCrateCollideExecute.cpp `m_items.end()` spelling has the same
effect) reproduced retail and took the bank from 257 to 100 differing bytes.
The rest fell to Zero Hour's own single expression
`Int slotsAvailable = cmi->getContainMax() - cmi->getContainCount(false);`
(MSVC 7.1 calls getContainCount first); split statements left the inner
loop's latch inverted (jge outer + jmp top) or swapped EBX/EDI/EBP.
VC7.1 /O2 (TU flags `/DNDEBUG /DWIN32 /MD /EHsc`, stringinline shim).
Source `game/GameEngine/Source/GameLogic/ScriptEngine/ScriptActions_doTeamGarrisonNearestBuilding.cpp`.

Measured again on 2026-10-30 at 0x00295760 HeightDieUpdate::update (654 B):
a `__forceinline` next() that first copies `m_value` into a `payload` local
and then compares `payload->m_cursor == payload->m_finish` left every scratch
register of the inlined next() rotated by one (241 masked diffs). The plain
member `Pair *end = m_value->m_finish; if (m_value->m_cursor == end) return 0;
return (m_value->m_cursor++)->first;` was exact. Same TU flags; source
`game/GameEngine/Source/GameLogic/Object/Update/HeightDieUpdate.cpp` (259163f582).
The swap was inert on 0x00259910 and 0x002FF0C0, whose residue lies elsewhere.

Related warning from 0x002B26C0 (2026-10-30): a whole-function "zero kept in
EBP" register residue around a filter chain was a wrong ObjectStatus mask bit
in the source (26 instead of 58: retail's 0x04000000 store lands in the
mask's second dword). Fixing the constant took the bank from 551 to 210
differing bytes and removed EBP. Compare every filter mask and argument store
with retail before treating such a body as a register-allocation wall.

## Volatile float local reproduces a dead-argument-home spill reloaded after a call (2026-10-28)

Mismatch (0x0027DB50 AIUpdateInterface::privateAttackPosition, 555/562 B
across five banks): retail copies a template float through EAX into the dead
`cmdSource` argument home (`mov eax,[edx+510h]; mov [esp+80h],eax; fld
[esp+80h]`), and after `PartitionFilter::link` reloads it with `mov edx,
[esp+80h]; push edx` for getClosestObject. Plain and memcpy locals loaded the
bits into EBX and pushed EBX (seven bytes short). Source change:
`volatile float range = tmpl->continueRange;` passed as `*(float *)&range`
(a non-volatile read, so the push is `mov edx`/`push edx`, not fld/fstp).
Passing the volatile directly emitted fld/fstp (565 B). Measured effect: exact
size, the only residue left was a separate EAX/ECX choice. That one fell to
capturing the weapon-set word in a local, `unsigned int w =
object->getWeaponSetFlags().word; if ((w & 0x100) && ...)`, which loads EAX
where the inline `test(8)` spelling (and the sibling 0x00279050) loads ECX.
VC7.1 /O2, `/DNDEBUG /MD /EHsc`. Source
`game/GameEngine/Source/GameLogic/Object/Update/AIUpdateInterfacePrivateAttackPosition.cpp`.

## Early local over a call-heavy span reloads a stack-table value at its use (2026-10-28)

Mismatch (0x000AF660 Rva000AF660Owner::method, 0.88 bank at 277/275 B):
retail walks a local `{index, name}` table and reloads `entries[i].name` from
the stack (`mov ecx,[esp+10h]; push eax; mov eax,[esp+ecx*8+20h]; push eax`)
for `StringBase<char>::set(name, len)` right after the inline strlen. Spelling
`entries[i].name` at the call kept the pointer in ESI (269 B, 61 diffs). A
volatile index read forced the reload but cost two extra loads of `i` at the
latch (277 B). Source change: read `const char *name = entries[i].name;` at
the top of the iteration, before the STLport `vector::erase` loops, and use
`name` in the set call. Measured effect: the compiler rematerializes the value
from the table instead of keeping it in a register across the erase loops.
That gave exact bytes, whether the local sits before or after the `record`
reference. VC7.1 /O2, `/DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB`, STLport.
Source `game/GameEngine/Source/Common/Rva000AF660Owner.cpp`.

## Zero Hour's inline AsciiString::str() over a private label view (2026-10-28)

Mismatch (0x00436960 GameTextManager::parseStringFile, 0.85 bank at 579/587 B):
the duplicate-label scan's `labelText(info->label)`, a private
`*(const char *const *)&label` view taken from the matched sibling
parseMapStringFile, compiled to `mov eax,[ecx+esi*8]` and permuted
EBX/EDI/EBP through the whole body. Source change: Zero Hour's spelling
`_strcmpi(m_stringInfo[i].label.str(), m_buffer)` with string_base.h's
inline str() (TheNullChr). Measured effect: retail's `lea eax,[ecx+esi*8];
mov eax,[eax]` and the full register assignment, exact. The same private view
is exact in parseMapStringFile, so it is not wrong in general. VC7.1 /O2,
`/DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc`. Source
`game/GameEngine/Source/GameClient/GameTextManager_parseStringFile.cpp`.

## By-value Region3D argument copied in place with an esp spill (2026-10-28)

Mismatch (0x0079A330 W3DDrawMapPreview, 1285 B, first probe 0.982 shape):
the `findDrawPositions(..., mmData->m_extent, ...)` argument copy. Retail
copies the six words straight from `[esi+8..0x1c]` into the `sub esp,0x18`
slot through `mov eax,esp` and then stores `esp` into a frame slot
(`mov [esp+0x44],esp`); the Zero Hour plain-struct Region3D copied through a
second pointer register (`add esi,8; mov eax,esi`), and spelling the
width()/height() fields explicitly only moved the allocator onto EBX.
Source change: pass `*(const View *)&mmData->m_extent` where View is a
same-layout struct with an inline member-wise COPY constructor and an empty
destructor, called through a signature cast to the real function. A
converting constructor from Region3D built a temporary and copied it again
(0.953). Measured effect: the copy, the spill and the whole frame exact.
VC7.1 /O2 `/DNDEBUG /DWIN32 /MD /EHsc`. Source
`game/GameEngineDevice/Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DControlBar.cpp`.

## Global table read through ZH's inline name accessor (2026-10-28)

Mismatch (0x0007EEB0 GameLODManager::init, 1074 B, first probe 147 bytes,
shape 0.989): `pref["FixedStaticGameLOD"] = StaticGameLODNames[level]`
loaded the table entry into ecx where retail uses eax, and the register
choice cascaded into three later clusters (a copy through eax instead of
edx, the TheWritableGlobalData reload after a call taking ecx and the
1-byte-longer `mov ecx,[mem]` encoding, the fprintf argument registers).
Source change: read the entry through Zero Hour's in-class inline accessor
`const char *getStaticGameLODLevelName(StaticGameLODLevel l) { return
StaticGameLODNames[l]; }`. Measured effect: the whole body exact, including
the far clusters; a void callee return and a const global view changed
nothing. Like the accessor entry above, an inlined accessor call is not the
same as the bare expression. VC7.1 /O2 `/DNDEBUG /MD /EHsc`, STLport map.
Source `game/GameEngine/Source/Common/GameLODManagerInit.cpp`.

## Nearest-slot scan: STLport vector plus an early empty return (2026-10-28)

Mismatch (0x00206B40 Rva00206B40Owner::claimNearest, 295 B, bank 281 B
shape 0.85): the found Object stayed in EBP where retail spills it and
reloads it into ESI per iteration, the item array's begin was materialised
before the `count == 0` branch, and the empty case got its own epilogue.
Source changes, each measured on the probe: (1) give the item array a real
`_STL::vector<Item *>` member and use `size()` / `m_items[i]` (end loaded
first, begin saved only at the loop preheader; a local `items = m_begin`
copy cost 10-26 B); (2) write `if (count == 0) return -1;` and declare
`Int bestIndex = -1; Real bestDist = 99999.0f;` after it, in that order.
An `if (count != 0) { ... }` block over the loop kept the bestIndex spill
ahead of the branch (76 bytes), and swapping the two declarations left
10 bytes. A `volatile` Object pointer did force the reload but also added
one after the call. Measured effect: whole body exact. VC7.1
`/O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc-`, STLport. Source
`game/GameEngine/Source/GameLogic/Object/Behavior/Rva00206B40ClaimNearest.cpp`.

## Shared `return false` placement via switch default; ZH bit-field ternary (2026-10-28)

Mismatch (0x003DC780 rva003DC780, 105 B file-static cell test, bank 25
diffs): retail emits the shared `xor al,al; ret` right after the crush test
and the not-obstacle path jumps back to it; nested ifs, early returns,
positive branches and goto all put the merged block after the type test.
Source change: write the cell-type tail as `switch (type) { case CLEAR:
return true; case OBSTACLE: return crusher && cell->isObstacleFence();
default: return false; }` (a switch with no default left 25 diffs).
Remaining 4 bytes: retail extracts the fence bit as `mov eax,[eax+0x24];
shr eax,1; and eax,1`, ours `mov edx,...; shr edx,1; test dl,1` for every
shift/mask, Bool-cast or inline-getter spelling and a cast-on bit-field
view; Zero Hour's own accessor `m_info ? m_info->m_obstacleIsFence : false`
over an `UnsignedInt m_obstacleIsFence:1` member (anonymous union over the
raw word) made it exact. VC7.1 `/DNDEBUG /MD`, STLport. Source
`game/GameEngine/Source/GameLogic/AI/PathfinderClearCellForDiameter.cpp`.

## Store groups from a `__forceinline` member instead of volatile fields (2026-10-29)

Mismatch (0x003A25A0 rva003A25A0, 282 B record refill, bank 102 diffs with
`volatile` on the tail field): retail stores the waypoint id right after its
load, then the key and the ten prefix/point zeroes interleaved, and reloads
the saved fs:0 mid-run; ours sank the id store and moved the reload. Source
change: the zeroing as `__forceinline void clear() { m_key = 0; for (int i =
0; i < 10; ++i) { m_prefix[i] = 0; zeroPoint(m_points[i]); } }` (plain
`inline` was not inlined there: 140 B with a call), plus `m_name =
source->getName();` instead of `m_name.set(...)`, which fixed the push/lea
order before `StringBase<char>::set`. Measured effect: whole body exact, no
volatile. The same sub-struct idea took 0x003A1080 from 5 to 2 diffs and the
default ctor 0x003A18D0 from 55 to 12 (not exact). VC7.1 `/DNDEBUG /DWIN32
/MD /EHsc`, STLport. Source
`game/GameEngine/Source/Common/Containers/Rva003A3770LinkedRecords.cpp`.

## Double sqrt result moves the dead x87 pop after fsqrt (2026-10-29)

Mismatch (0x003A40A0 limit, 117 B, bank 4 diffs): retail `faddp; fsqrt;
fstp st(1); fstp [esp+4]`, ours popped the dead `dy` before `fsqrt` with
`float d2 = dx*dx + dy*dy; len = (float)sqrt(d2);`, and after the store with
`len = (float)sqrt(dx*dx + dy*dy);`. Source change: `double root =
sqrt(dx * dx + dy * dy); len[0] = (float)root;`. Measured effect: whole body
exact (the bank's volatile reads are still needed for the dx spill). VC7.1
`/O2`, intrinsic sqrt. Source `game/GameEngine/Source/Common/Rva003A40A0Limit.cpp`.

## Inline budget: expose the nested helper as a non-static inline (2026-10-29)

Mismatch (0x005313B0 STLport `__find<UnicodeString*>`, 627 B, bank 0.05):
retail inlines the element compare at 4 of 7 sites (calls the out-of-line
compare at the other 3), and the inline copies contain the 0x0005DC70 run
compare. A compare written as one flat member body (null-check ternaries plus
its own word loop) was never inlined; without the ternaries it inlined at 4.
Source change: the compare forwards to `compare(data, len)`, which calls the
run compare as a separate helper with the one-byte flags argument retail's
out-of-line compare pushes. Measured effects: a `static inline` or
`__forceinline` helper is never inlined (361 B, 7 calls); a non-static
`inline` helper inlines into 3 compares; a pre-tested `while` loop instead
of `if (n > 0) do {} while` inlines into all 4 (627 B, register residue only);
defining the cursors `p` then `q` loads `*q` before `*p` in the mismatch
delta (exact). The diff spelling, local temporaries and a delta helper call
had no effect. VC7.1 `/MD /EHsc`, STLport. Source
`game/Libraries/Source/WWVegas/WWLib/stlport_unicode_string_find.cpp`.

## A const-reference result keeps an x87 product at its join (2026-10-29)

Mismatch: 0x006B2110 (228 B, `/O2 /Ob1 /EHsc`, STLport) multiplies a
volume by a clamped fade factor, then tests an integer priority
(`jl`/`jg`) before comparing the product. With `Real v = helper(*it);`
VC7.1 forwards the single-use product into the equal-priority block
(`fmul st(1)` after `jne`, two x87 pops on the other paths). Writing
`const Real &v = helper(*it);`, or storing it into a record member (the
landed form, below), made it compute `fmulp st(1)` at the clamp join as
retail does; `*=`, out-parameters, compare helpers and branch
spellings were all inert. In the same body, an inline member taking the list
element by `const Ref &` and loading `AudioEventRTS *event = playing->m_event;`
into a local reproduced retail's `mov edx,ecx; mov eax,[edx+0x14]` copy, and
`if (p > priority) continue;` gave retail's `jg` (plain `==` gives `jne`).
Retail's `sub esp,8` with the volume at the upper word, and sibling
0x006B1FC0's unused word under every float, came from a `{int priority;
Real volume;}` record: the priority member stays in a register, the volume
member keeps its frame slot, and copying the winning record whole gives
retail's `mov ebp,ecx` plus one volume dword (0x006B1FC0 went 74 diffs to
exact). Unused frame words next to float locals can be enregistered members.
Sources: game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerIsPlayingLowerPriority006B2110.cpp,
MilesAudioManagerFindLowestPrioritySound.cpp.

## Tail-merged duplicate call puts the receiver before its push (2026-10-29)

PhysicsBehavior::update (0x0029B760, 862 B) kept `push 0; lea ecx,[esi-0x10]`
where retail has `lea ecx,[esi-0x10]; push 0` at a three-way join before
`rva0029A6A0(false)`. Qualified, default-argument, wrapper, local-receiver
and folded-argument spellings were all byte-identical. Writing the call in
both arms of the guarding `if` (`if (a) { if (b) {...} f(false); } else
f(false);`) lets VC7.1 cross-jump the two copies, and the merged tail keeps
the receiver-first order: exact. Other duplications (`a && b` in one test,
three copies) restructure the body. In the same body a 12-byte frame excess
(0x58 vs 0x4C) came from `2.0f * A - B` materialising the product as its own
temporary; `Vector3 b(...); Vector3 next(...); next *= 2.0f; next -= b;`
shares one slot like retail (constructing `b` first keeps retail's load
order). Source: game/GameEngine/Source/GameLogic/Object/Update/PhysicsBehaviorUpdate.cpp.

Second instance: 0x00271B40 (249 B, 55 earlier trials) had `mov ecx,edi`
before `push imm` at all three calls of one arm. Spelling `if (p &&
p->active()) A else B` as `if (!p) B else if (p->active()) A else B` (B
written twice) matched exactly; duplicating only part of B fixed only the
calls it covered. Source: game/GameEngine/Source/Common/Rva00271B40ShadowSync.cpp.

Third instance: 0x0024ECA0 (126 B, 22 trials, bank at 3 bytes) had `push
edi; mov ecx,esi` where retail has `mov ecx,esi; push edi` at a slot-30
virtual call reached by two failing tests. `if (!a() && b()) A else B; F;`
and nested two-copy forms stayed off; one if/else-if chain over all four
outcomes with the slot-30 call written in both failing arms and the shared
final call after the join, `if (deep) {...; A} else if (a()) B else if
(b()) A else B; F;`, matched exactly with plain virtual calls (the bank's
fastcall vtable adapters, used to steer the vtable register, were no longer
needed). Writing F inside each arm left it 8 bytes off. Source:
game/GameEngine/Source/GameLogic/Object/Contain/Rva0024ECA0.cpp (7087e16095).

Fourth instance: 0x001FECD0 (718 B, MASM dump) had `push eax; lea ecx,[sound]`
before `operator=` where retail leads with the lea. A dead duplicate test,
`if (m_field35) sound = *loop; else sound = *loop;`, moved the lea but kept
m_field35 live, leaving `mov dl` for retail's `mov al` (2 bytes). The real
shape, from the matched BFME 2 GettingBuiltBehaviorRva00453652.cpp, is three
arms that each test and assign their own reference (`if (m_35) { if
(ref2.p) sound = ref2; } else if (!m_33) { if (ref0.p) sound = ref0; } else
{ if (ref1.p) sound = ref1; }`), which matched exactly. When a duplicated arm
fixes the order but leaves a register letter off, look for distinct real
arms instead. Source:
game/GameEngine/Source/GameLogic/Object/Behavior/GettingBuiltBehaviorRva001FECD0.cpp
(38c88524d9).

## A body-private flag is file-static: its store sinks past the receiver copy (2026-10-29)

MpGameSetup::rva005280A0 (0x005280A0, 570 B; bank at 9 diffs) had a byte
store to 0x012B77AF ahead of `mov ecx,esi` at +0x1E0, where retail copies the
receiver first. All five retail references to 0x012B77AF lie inside this body.
A file `static bool` made it exact; `extern` and `extern volatile` both left
5 diffs, and so did the bank's `*reinterpret_cast<bool *>(0x012B77AF)`.
Check the retail references to a global first (search .text for the address
dword): if every reference is inside one function, try it as a file static.
The same toggle was inert on four other banks whose externs pass that test
(0x004C15D0, 0x008A5250, 0x008D1F10; 0x008CD2F0 needs a sized array).
Source: game/GameEngine/Source/GameClient/GUI/MpGameSetupRva005280A0.cpp
(484f23cbde).

## Two heads over shared tails: same test, opposite polarity per arm (2026-10-29)

RespawnUpdate::getDeadImage (0x002A1A80, 121 B; bank 114 B) ends in a
portrait fallback reached from two paths (failed find, empty name). Retail
keeps two copies of the 7-byte `mov eax,[edi+4]; test eax,eax; jcc` template
null test, one `jne` to the non-null tail and one `je` to the null tail, over
shared null and non-null tails. One fallback after the join, or the fallback
written in both arms with the same `m_template ? ... : 0` accessor, gives one
head (VC7.1 cross-jumps the identical copies: 114 B). Writing the fallback in
both arms with the opposite-polarity spelling `!m_template ? 0 : ...` in the
second arm keeps both heads and still merges the tails: exact. A local
`currentTemplate` in one arm (the Open-BFME-2 donor's spelling) still merged.
Signature: retail has two identical compare heads that jump into each
other's fall-through tails. Source:
game/GameEngine/Source/GameLogic/Object/Update/RespawnUpdate_getDeadImage.cpp
(4c3a25ff35). VC7.1 /O2 /MD /EHsc.

## Two pops from one array: declaration order sets the register rotation (2026-10-29)

Apt opcode handler 0x008CB3C0 (259 B, AptActionInterpreter::_FunctionRva008CB3C0)
sat at 0.64 for four sessions with normalised shape 1.000: every scratch
register rotated (retail keeps top's flag word in EDX and copies it to EAX/ECX,
ours in ECX; the release loop used EAX/ECX instead of ECX/EDX). Both builds
load `under` (`m_stack[top-2]`, EBP) before `top` (`m_stack[top-1]`, EDI), so
the load order looked settled. Declaring `top` first in the source
(`AptValue *top = ...[-1]; AptValue *under = ...[-2];`) leaves the load order
unchanged but gives retail's allocation everywhere (100 -> 10 diffs). The last
10 came from `top->slot18(under->lookup(key))`: VC7.1 loads top's vptr before
evaluating the argument; a `found` local holding the lookup result puts the
vptr load after the call, as retail does. Exact. Inert on GetProperty
0x008CD2F0, whose bank already declares top first. Signature: shape 1.000,
two values read from one array, every scratch register in a different role.
Source: game/Libraries/Source/EA/Apt/AptActionInterpreterRva008CB3C0.cpp
(fbfea42889). VC7.1 /O2 /MD /EHsc.

## Split a reassigned local into the source's named locals (2026-10-29)

Apt opcode 0x3D handler 0x008D0B00 (352 B) kept a whole-body ESI/EDI swap
(retail state=ESI, top=EDI) after every alias, order and loop spelling was
tried. One variable `top` was reassigned twice: `top = top->at(0)` and
`top = makeValue(...)`. Open BFME 2's `_FunctionAptActionCallFunction` uses
separate `name`, `params` and `function` locals, with `function = name` in
the non-string arm. Splitting it the same way was exact: the swap came from
live-range weights, not from spelling. Signature: a global callee-saved
register exchange in a body where one pointer local is reassigned along
several paths. Source: game/Libraries/Source/EA/Apt/Rva008C6320.cpp
(cebc07a933). VC7.1 /O2 /MD /EHsc.

## Fetch a table entry through an inline getter taking the index (2026-10-29)

GetProperty 0x008CD2F0 (254 B) kept 8 register differences: retail forms
`lea ecx,[eax*4+keys]` (a new register) where ours reused `lea eax,[eax*4+keys]`,
and the following release loop rotated. More than 100 spellings had left it.
Passing the key as `rva8CD2F0GetString(g_routeIndices[n])`, an inline
`return &g_bfmeRouteKeys1282[code];`, was exact. That is Open BFME 2's
`Rva0070B4F0GetString(g_aptPropertyCodes[n])` shape. An inline helper that
also takes the inner index lookup was exact too. A helper over an
already-computed local index was inert (8). Inert on 0x008D1F10, whose index
comes from a loop-found slot. Source:
game/Libraries/Source/EA/Apt/Rva8CD2F0GetProperty.cpp (b883857bb0).

## Release-and-return inside a search loop saves EBP in the prologue (2026-10-29)

MilesAudioManager 0x0069F540 (106 B, /O2, STLport vector) uses EBP only for
the loop's `end()` reload. With `if (match) { erase; flag = true; break; }`
and one `if (held) ReleaseMutex` after the loop, VC7.1 pushed EBP at the loop
entry and popped it at the exit (56 bytes off, every instruction otherwise
equal; while/do, iterator scope, flags all inert). Writing the found branch
as `{ erase; flag = true; if (held) ReleaseMutex(mutex); return; }` with the
same release after the loop was exact: the two releases tail-merge, so the
bytes after the loop are unchanged, and EBP is saved in the prologue. A
`break` followed by `if (it != end())` was worse (114 B). Also there: an
explicit specialization declaration
`template <> vector<T>::iterator vector<T>::erase(iterator);` keeps an STLport
member out of line where retail calls it. Source:
game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerRva0069F540.cpp.

## Load an array index into a local before passing it (2026-10-29)

MilesAudioManager::getMusicTrackName 0x0069D920 (277 B) had 8 bytes left:
for `getSlot(m_x604, m_current[m_x604])` retail loads the element into ECX
and the hidden return pointer into EDX; ours used EDX and EAX, and the
following block rotated. `int inner = m_current[m_x604];` before the call
was exact. A local for the outer index, a pointer to the array, a helper or a
named result were all inert. Source:
game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerGetMusicTrackName.cpp.

## Read a position through an inline pointer accessor (2026-10-29)

The 0x00261CC0 distance-record builder (298 B, VC7.1 /O2 STLport) sat at a
0.930 shape for several sessions: ours kept the output vector in EBX and the
input in EDI, read X/Y as `[eax+38h]`/`[eax+3Ch]`, and missed retail's
`fld [eax+3Ch]; add eax,38h; fld [eax]`. Reading the candidate through
`const Position *p = entry->m_subject->getPosition();` (inline
`return &m_position;`) and building `Vector3(p->x, p->y, p->z) - position`
was exact: the pointer temp forms the `add`, and the register roles and loop
alignment followed. Also needed: a POD record instead of `_STL::pair`
(pair's copy constructor adds an aligned frame and copy machinery). Source:
game/GameEngine/Source/GameLogic/Object/SpecialPower/Rva00261CC0BuildPairs.cpp.

## Two-float local with an inline constructor keeps loads on x87 (2026-10-30)

Formation pass 0x0015A960 (278 B, VC7.1 /O2): retail loads `start->x` and
`start->y` with `fld` before the per-bucket TheAI reload, uses them as
`fsubr st(2)` / `fadd st(1)` and pops both dead at the end. Plain `Real x, y`
locals folded the loads into memory operands; a `Coord2D` copy (or
field-by-field copy into the escaping offset struct) became integer moves.
`struct BucketStartPoint { Real x, y; BucketStartPoint(Real ax, Real ay) : x(ax), y(ay) {} };
BucketStartPoint pos(start->x, start->y);` was exact. Source:
game/GameEngine/Source/Common/Rva0015A960FormationProcess.cpp.

## One shared trailing call puts every save before the branch (2026-10-30)

AudioEventRTS::generateFilenameRva000B3970 0x000B3970 (400 B, /DNDEBUG /MD
/EHsc, AudioEventRTSWeightedChoice.cpp). Retail pushes EBX/EBP/EDI right after
the two early-out tests, before the music/sound-effect branch, and each arm has
its own `adjustForLocalization` call and epilogue. With
`if (!sfx) { concat; adjust; return; } ... concat; concat; adjust;` ours
pushed only EDI there and EBX/EBP at the sound-effect arm's entry (403 B,
shape 0.969); if/else, single exit and flipped arms were the same or worse.
Ending both arms in one statement after the if/else,
`if (!sfx) { concat; } else { ...; concat; concat; } adjust(m_filename);`,
gave 400/400 with 12 bytes left: MSVC tail-duplicates the shared call and
epilogue into both arms but places the saves before the branch. Two further
measured levers in the same body: the empty-name exits had to stay two
separate `name = TheEmptyString; return;` statements (one `goto` target put
the `push` before `mov ecx,ebp`), and `const T *begin = sounds->begin;
concat(begin[which].name)` let MSVC reuse the dead range register for the
element base (`mov edi,[edi]; lea edx,[edi+eax*8]`). Source:
game/GameEngine/Source/Common/Audio/AudioEventRTSWeightedChoice.cpp (bb497fd54f).

## Register-argument move order follows the helper's parameter order (2026-10-30)

Same body: the file-static weighted-choice helper 0x000B2430 takes its
arguments in EAX/EDX/CL (a compiler-private convention). With both values
already in callee-saved registers, retail sets them up as
`mov cl,..; mov eax,ebx; mov edx,edi`; ours emitted `mov edx,edi; mov eax,ebx`
under the parameter order (count, range, logical). Locals, casts, loop
spellings and a forceinline wrapper with swapped parameters were all inert.
Declaring the helper as (range, count, logical) made the caller, the helper
and its other caller generatePlayInfo all exact: MSVC evaluates register
arguments right to left, so the order of the moves exposes the declared
parameter order. A matched caller whose argument arrives in EAX from a call
cannot show this (EDX must be written first either way).

## A store repeated in both arms makes a constant worth a register (2026-10-30)

ScriptEngine camera-fade setter 0x003369D0 (VC7.1 `/O2`, no `/Ob`
override; TU ScriptEngine_updateFades.cpp). Retail does `push ebx; mov ebx,1`
before the jump table and uses EBX/BL at three sites: the `m_fade = 1` case
store, the inlined `getParameter(1)` bound compare, and the final
`m_fadeActive = true` after the optional `updateFades()` call. Ours emitted
three immediates (0.93 bank, every other byte equal). One extra
`m_fadeActive = true` before the call reproduced the EBX constant but kept the
store (268 B). Writing the flag in both arms,
`if (inc == 0) { updateFades(); m_fadeActive = true; } else m_fadeActive = true;`,
gave 264/264 exact: the arms tail-merge into one store, but the second use of
1 is already counted when the register cost is decided. Hypothesis: the
constant-to-register choice is made before cross-jumping removes duplicate
stores, so a retail constant register with "too few" uses points at a merged
duplicate. Source: game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine_updateFades.cpp.

## A switch picking a constant for one shared use: inline the use per case (2026-10-30)

ClickReactionBehavior 0x001F7B10 (VC7.1 `/O2`). Retail's case table arms
are `mov eax,mask; jmp join` and the join tests `[obj+0x120]` against EAX
with the object in ESI. The bank computed `condition` in the switch and did
one `if (!(flags & condition)) { flags |= condition; notify(); }` after it:
ECX held the mask and ESI/EDI were swapped for the whole body (41 bytes, 22
inert spellings). Calling a forceinline set-condition helper in every case
(`case 0: setBit(obj, 154); break; ...`, default repeating case 4) gave
340/340 exact: cl emits five inline copies, cross-jumps their identical
tails after the mask load into one join, and the register choice follows
those copies. Look for this when retail's switch arms load only a
constant and jump to one join. Donor hint: BFME 2's ClickReactionBehavior
calls setModelConditionState in each case. Source:
game/GameEngine/Source/GameLogic/Object/Behavior/ClickReactionBehaviorRva001F7B10.cpp.

## Do not name a CSE'd subexpression: it flips x87 operand order (2026-10-30)

U4Curve006095D0::evaluate 0x0006A520 (VC7.1, FCurve.cpp `/EHs-c- /MD`).
Retail computes `(float)cycle` and `(float)cycle * range` once into stack
slots and later uses them as `fld [offset]; fadd [time]` and
`fld [cycles]; fmul [delta]`. With `float cycles = (float)cycle;` and
`float offset = cycles * range;` as named locals every byte matched except
those two pairs, which loaded the other operand first; swapping the source
operands was inert (cl canonicalizes commutative x87 operands). Writing
`(float)cycle` and `(float)cycle * range` at each use, so the compiler's own
CSE creates the temporaries, gave 652/652 exact. Measured effect only; the
ordering rule cl uses for named locals versus CSE temps is not known.
Source: game/GameEngine/Source/Common/FCurve.cpp.

## A temp-register rotation can be the wrong container indirection (2026-10-30)

AttackPriority Target parser 0x0014C8E0 (196 B, /O2 STLport list) sat at five
bytes for 20+ attempts: retail loads store->EAX, priority->EDX, `[store]`->ECX
and `[ecx]`->EDI before allocating the node; ours rotated the three temps.
The bank read the store as a `list *` and appended with `insert(end())`. The
same two loads also fit an in-place list whose sentinel's `_M_next` is
`begin()`: `((list *)store)->push_front(entry)` (force-inlined
`insert(begin(), value)`) was exact, and it agrees with the caller handing
`initFromINI` the AINamedListNode tail list itself. Before more register
spellings, check whether a double dereference really is pointer-to-container
plus sentinel, or container sentinel plus `_M_next`. Source:
game/GameEngine/Source/GameLogic/AI/AI_parseAttackPriorityTarget.cpp.

## Polygon crossing loop: query through the pointer, vertex copy first, `++it` (2026-10-30)

InGameUI lasso point test 0x0043E260 (253 B, /O2 /Ob2 STLport list<ICoord2D>)
sat at 0.34 with the query point copied into `x`/`y` locals. Measured steps on
a fresh rewrite (probe, VC7.1): reading `point->x`/`point->y` at every use
reproduced retail's prologue, where the query lives in frame slots instead of
EBX (0.80 -> shape 0.90); separate `if (...) return false;` per bounds field
instead of one `||` chain let VC7.1 tail-merge the returns inline as retail
does (-> 253/253 B, 20 bytes); copying the vertex (`ICoord2D p1 = *it;`)
before `next = it; ++next;` fixed the y1/x2/y2 EDX/ECX/EAX rotation (-> 4
bytes); and a `for (...; ++it)` increment instead of `it = next` turned the
loop test into retail's `mov eax,esi; cmp eax,edi` (CSE of `it->_M_next`):
exact. Declaration order, load order, do-while and goto forms were inert.
Source: game/GameEngine/Source/GameClient/InGameUIRva0043E260LassoPointTest.cpp.

## Inline accessor args: all loads before the first push (2026-10-30)

Glo012F1024Item spec-list rebuilders 0x003ADCC0 / 0x003ADDB0 / 0x003ADED0
(192/224/192 B, `/DNDEBUG /MD /EHsc`, VC7.1) sat at 63-141 diffs for 50+
attempts as a this/begin/offset "regalloc" wall. Retail evaluates
`new X(width, ref-or-height, flag)` by loading every argument into a register
before the first push, and copies the flag byte through a frame temporary
(`mov cl,[e+8]; mov [esp+10],cl; ... mov edx,[esp+10]; push edx`). Plain field
reads (`begin[i].m_flag`) push the flag first, zero-extend it in a register
(`xor ecx,ecx; mov cl,..`) and rotate EBX/ESI/EDI; a 1-byte struct returned by
value from an inline helper reproduces the temp but not the order. Reading
every field through an inline accessor on the record
(`begin[i].getWidth(), begin[i].getRef(), begin[i].getFlag()` with
`char getFlag() const`) was exact for all three; the width accessor alone
fixed the argument order on 0x003ADDB0. Measured, not explained: inline calls
appear to be evaluated as a group before the pushes. Element pointer or
reference locals (`Spec &e = begin[i]`) instead make VC7.1 add base+offset
once (180 B). Source: game/GameEngine/Source/Common/Glo012F1024Entry_bfmeStep.cpp.
The same unit's 0x003AE030 (313 B) went exact the same way: a `float getN()`
accessor gives retail's x87 `fld`/`fstp` frame temporary for a float argument,
`for (unsigned i...; i < vec.bfmeSize(); ...)` through the vector view keeps
begin out of the size computation (raw `end - begin` lets VC7.1 CSE it), and
assigning a member through a named pointer local
(`Tree *map = ...m(); node->m_map = *map;`) instead of one expression lets
VC7.1 keep the EH state -1 in EBP as retail does (320 -> 313 B).

## Block-scoped argument local lets both if/else call arms hoist their loads (2026-10-31)

BfmeAptScreenMainMenu state step 0x0051D700 (484 B, `/DNDEBUG /MD /EHsc`,
VC7.1) sat at 0.80 (496 B, 73 diffs). Its state-5 `if/else` makes one
`_bfme_callAptFunction(level, name, ...)` call per arm. Retail hoists the
shared prefix of both arms above `test al,al`: `mov ecx,[manager]`, four
`push 0`, `mov eax,[this+0x250]`, `push 0`. With the member passed directly
(`mgr->f( m_movie, ... )`) VC7.1 hoisted only the pushes: the else arm loaded
the level into ECX before its pushes and the manager after, so the arms no
longer shared the load prefix. Reading the level into a block-scoped local in
each arm (`{ unsigned int level = m_movie; mgr->f( level, ... ); }`, the
spelling matched OnlineLoginUpdate.cpp already uses for the same callee) gave
both arms the same order and an exact 484 B body. Arm order, ternary and
`goto`-free early-exit variants did not move it. Measured on this body only.
Source: game/GameEngine/Source/GameClient/GUI/AptMainMenuStateStep.cpp
(1c0c3a1c78).

## STLport hash_map walks: visible begin() body, inlined `_M_skip_to_next` (2026-10-31)

Mismatch: loops over an STLport `hash_map` compiled within a few bytes of retail
but hoisted the iterator's table load above the null test, or lacked retail's
per-iteration store of the iterator's table word; with this checkout's STLport
the increment also called `_M_skip_to_next` out of line where retail inlines the
hash-and-scan. Transformation: (1) inline the advance with `/Ob2`, or with a
`__forceinline` copy of `_hashtable.c`'s `_M_skip_to_next`; (2) make the
out-of-line `hashtable::begin()` the loop calls visible in the TU
(`class RvaXTable : public Map::_Ht { iterator begin() { /* STLport body */ } }`
and an inline `hash_map::begin()` forwarder), landing that COMDAT as the begin
row; (3) where retail stores the table word every step, copy the iterator into
a `const_iterator` each iteration. Effect: 0x00425720 (204 B) and 0x00340980
(149 B, former 0.85 wall) exact, plus their begin bodies 0x00423D00/0x0033CD30
(78 B each). VC7.1 /O2 (+/Ob2 for 0x00340980). Measured on these two walks
only; the declared-only begin() was the common cause. Sources:
game/GameEngine/Source/GameClient/EvaRva00425720NameLookup.cpp,
game/GameEngine/Source/GameClient/Rva00340980FXListNameWalk.cpp (3ec9d788cd, d0f31f6951).

### Volatile loop variables loaded in the wrong order

Mismatch: a grid loop whose `x`/`y` are `volatile Real` (needed so VC7.1 stops
hoisting `y` into a callee-saved register for the inner loop) stores
`pos.x = x; pos.y = y;` with retail loading `y` first (`mov eax,[y]; mov edx,[x]`)
and ours `x` first: volatile reads follow source order, and swapping the stores,
a `Real` temp (x87 `fld/fst`) or a non-volatile read of either variable (the hoist
returns, 75 B) were all worse. Transformation: read `y` first as raw bits,
`int iy = *(volatile int *)&y; pos.x = x; *(int *)&pos.y = iy;`. Effect: the
integer temp keeps both loads in EAX/EDX in retail's order with retail's stores;
the last 4 bytes of 0x002593F0 (512 B) matched. VC7.1 `/O2 /DNDEBUG /MD /EHsc`,
STLport static. Measured on this body only. Source:
game/GameEngine/Source/GameLogic/Object/SpecialPower/Rva002593F0Finish.cpp.
Second use (s509): `_FunctionAptActionPush` 0x008CA9D0 (155 B), retail loads the register-table
base before the index (`mov eax,[esi+0x58]; mov ecx,[ecx+8]; mov ecx,[eax+ecx*4]`); reading
the base through `*(AptValue **const volatile *)&interpreter->m_registers58` in the subscript
made the last 5 bytes exact (making the index volatile too undoes it). In 0x001F9180 the same
trick fixed the load order but mirrored the registers, so check the register mapping too.
Source: game/Libraries/Source/EA/Apt/AptActionInterpreterPush.cpp.
Further s509 uses: `AIGroup::groupScatter` 0x00155490 (retail copies position x then y through
EAX one at a time; ours preloaded y into EDX): one reused `unsigned t` with volatile reads and
volatile stores (`t = *(const volatile unsigned *)&p.x; *(volatile unsigned *)&dst.x = t; t = ...y`)
is exact, separate temps leave y in EDX (2 B). `AIUpdateInterface::calculateMaxBlockedSpeed`
0x0026EED0 (x87 dot product, retail fld ourDir.y / fmul vectorToOther.y): reading both ourDir
terms through `*(const volatile Real *)&` made the last 4 bytes exact (only y: 2 B; volatile on
the other vector: inert). Sources: game/GameEngine/Source/GameLogic/AI/AIGroupScatter.cpp,
game/GameEngine/Source/GameLogic/Object/Update/AIUpdateInterfaceCalculateMaxBlockedSpeed.cpp.

Further measured use: replacing the dangling array global in
`EA/Apt/Rva008C66A0SlotRelease.cpp` (008C66A0, 129 B) with the existing
stack's +8 field reverses the EAX/ECX field loads and changes one SIB byte.
Read only the array pointer through `AptValue ** volatile *`, then index it
with the ordinary count. This restores both load order and later EDX flag
temporary. Making the count volatile too restores the SIB but changes that
temporary to EAX and shortens TEST, so is not equivalent in code shape.
VC7.1 `/O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc`; verified together with
the existing stack initializer and zero constructor (3/3 rows). See
`targets/game/reverse/attempt_support/apt-slot-stack-field-20261031.md` for
the address/relocation proof and controls. Applicability beyond the measured
cases is not established.

## Canonical coordinates: retain the original zeroing group (2026-11-01)

DozerAIUpdate's 272-byte constructor clears nine dock locations. Replacing
its private Coord3D::zero call with three direct canonical-float stores moves
the induction pointer from the final coordinate word to the first (+3E4 to
+3DC), changing four displacements. A TU-local force-inline zeroCoord3D
helper with the same X/Y/Z stores restores the original pointer and every
byte; the 24-byte array cleanup also remains exact. VC7.1 `/DNDEBUG /MD
/EHsc`; see `dozer-dock-coord3d-20261101.md` under attempt_support.
This is a measured grouping effect, not a general optimizer guarantee.
In AIPlayerFindSupplyCenter, capturing the former setter's Y input before X,
then storing X/Y, similarly preserves the original x87 schedule (886 bytes).

## One inline union call stays out of line, the later one inlines: keep it inline (2026-10-31)

Retail Render2DSentenceClass::Draw_Sentence 0x0093EB50 (1983 B) calls
`RectClass::operator+=(const RectClass&)` (0x0093C800) at its first site, the
extent pre-pass, but inlines the same union (x87 `fcomp`/`fstp` min/max) at the
second site after Add_Quad. Declaring the operator out of line gave the call at
both sites (shape 0.844); the Zero Hour rect.h inline definition with MIN/MAX
reproduced both shapes at once (0.844 -> 0.960, then exact with other levers).
Measured effect: VC7.1's per-function inline budget is spent on the later site
and leaves the earlier one as a call; hypothesis only, not tested elsewhere.
The emitted `??YRectClass` COMDAT matched retail 0x0093C800 byte for byte.
Same body: a scalar `float height` computed before a `Vector2 size` that holds
only the width reproduced retail's split spill slots (height in the dead data
pointer's slot, width in the Vector2), where `Vector2 size(w, h)` or two
scalars kept a wrong slot map. Source
`game/Libraries/Source/WWVegas/WW3D2/Render2DSentenceDrawSentence.cpp`
(`/DNDEBUG /MD /EHsc`, commit 274f3cb001); the variants are in
`targets/game/reverse/attempt_support/20261031-render2dsentence-draw-sentence-93eb50.md`.

## Calling a differently named defined body: forwarder parameter and PMF levers (2026-11-01)

Link repairs that make a caller name the ledger's defined symbol for a callee
(gen-dump `?d_XXXXXXXX@@YAXXZ`, or a matched row under another class name)
use `extern "C" void __identifier("MANGLED")();` and a member-pointer union
(`c.symbol = &__identifier(...); (this->*c.member)(args)`) in an inline
forwarder that keeps the caller's own declaration. Measured with VC7.1
`/O2`, caller bytes otherwise unchanged:

- An inline forwarder taking every argument by value swapped the scratch
  registers of the pushed arguments (retail `mov edx,[...]; lea eax,[esp+N];
  push eax; push edx`, ours eax/edx swapped). Declaring the forwarder's first
  one or two parameters `T *const &` restored retail's choice in 5 of 6
  callers (0x0027A7A0, 0x008CD740, 0x008CD8E0, 0x008CD130, 0x008CE910); which
  index needs it varies, so probe each set.
- An `(int)` cast argument at the call site kept 4 diffs; taking that
  parameter as `void *const &` and casting inside the forwarder was exact
  (0x008CD050).
- When the forwarder loaded the receiver before the pushes (0x000D6030) or
  changed the frame (0x001F08B0), building the union locally at the call site
  and calling `(obj->*u.member)(...)` there was exact.
- A callee defined as `int f()` but tested as `bool` by the caller keeps
  retail's `test al,al` only through a bool-typed member pointer union
  (0x00419E40); `!= 0` or a cast gave `test eax,eax` (1 B).
- The forwarder COMDAT the TU still emits is a 5-byte `jmp` to the defined
  name, like the retail ILT thunk; never do this for a destructor (members are
  still destroyed, and the COMDAT is a non-retail body under the pinned name).

Hypothesis only: the by-value copies give the inliner new temporaries whose
allocation order differs from the original out-of-line call's arguments.
Commits 8913dad1e2, a47c11e11b, e1b32cfad8, d28c3940b2, e5dd1e3e1f, a91f678d01.

## Clamp block after the return: nested max(min()) macro form (2026-11-01)

Retail 0x004340C0 clamps a line index to [0, 15] as `cmp esi,15; jge cold;
test esi,esi; jg join; xor esi,esi; join: ...; ret; cold: mov esi,15; jmp join`.
The upper-clamp block sits after the function's `ret`. Statement forms put it
inline: if/else-if in either polarity, two independent ifs, a ternary chain, a
goto to a label after the return and inline clamp helpers all left 53-61 bytes
of layout difference. The macro expression
`index = MAX(MIN(index, 15), 0);` with `#define MAX(a,b) (((a) > (b)) ? (a) : (b))`
and the matching MIN was exact. `MAX(0, MIN(index, 15))` left 54 bytes, and both
MIN-outer orders grew the body by 4 bytes. VC7.1 `/O2`, plain C++ TU
(game/GameEngine/Source/GameClient/SubtitleEntryRender_rva004341A0.cpp). It is
not known whether the duplicated MIN subexpression or the operand order is
what moves the block.

## Inline key accessor puts the loop's probe key in a register (2026-11-01)

Retail 0x000E15A0 (Rva000E15A0::method in PlayerTemplate.cpp) walks 0x124-byte
records, builds `AsciiString name = KEYNAME(rec.key)` each pass and compares
the record key with the `key` parameter. Retail keeps `key` in EBP, builds
`name` in key's dead argument home and so has no local slot: the prologue is
the frameless form (`mov eax,fs:[0]` before `push -1`, no `push ecx`). Reading
`m_records[index].m_at00` directly in both places kept `key` in its home,
gave `name` its own slot and cost 126 bytes. Reading the record key through a
one-line inline `getKey() const` accessor in both places (ZH
`PlayerTemplate::getNameKey()`) was exact, with no other change. A bool `found`
local also moved `key` into EBP, but its `sete` stayed. VC7.1 `/O2`, STLport
vector. This was measured on one body only.

The same body shape (helper result built in a dead parameter's home, no local
slot) is still open at 0x0068BFA0 LANAPI::handleGameStart. Accessors for the
address compare, the in-progress flag and the message payload were all inert
there (286/285 B).

## Global re-read as the receiver keeps a callee save inside the if (2026-11-01)

Retail 0x00899AF0 (AptValueShutdown in game/Libraries/Source/Apt/AptValueShutdown.cpp)
tests a global pointer in ECX, then inside the `if` block saves EDI, copies ECX
to EDI, calls the close helper on ECX and deletes through EDI, restoring EDI
before the join. `T *p = g; p->close(); delete p;` (and `T *p = g; if (p)`)
loaded the global straight into EDI in the entry block and pushed EDI at entry
(144 diffs). Exact: take the copy for the delete first and call the helper on
the global itself, `T *p = (T *)g; ((U *)g)->close(); delete p;`; the test and
the receiver share one load, and only the copy lives across the call. Measured
on this body, VC7.1 `/O2`.

## Pooled string compare: int lengths and an explicit release (2026-11-01)

Retail 0x00895510 (Rva00895510HasName.cpp) copies a table name into a pooled
string, compares it with another and releases it. Three source changes took
it from 317 B/229 diffs to exact: compare the lengths as `int` locals (a
direct `a->m_length != b->m_length` compiled to a 16-bit `cmp cx, word`
where retail `movzx`es both), release the string by an explicit inline call
instead of a destructor (a destructor added an unwind state retail lacks,
even with the fill declared `throw()`), and read the table name into a
`const char *` before declaring the string local (otherwise the load used ECX
instead of EAX before the push).

## Bool result kept in BL while one path returns a literal (2026-11-01)

Retail 0x00516850 (BfmeAptScreenLanLobby::getGameInfoRva00516850 in
game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/BfmeAptScreenLanLobby_getGameInfoRva00516850.cpp)
zeroes BL at entry and returns `mov al,bl` from its shared failure epilogue,
while the success path ends `mov al,1` in its own epilogue and reuses EBX
for the constant 2 (`test bl,al` / `or [esi+0x3D4],ebx`). A separate
`return true` (or `ok = true; return ok;`) in the success arm lets VC7.1
fold `ok` everywhere (`xor al,al`, no BL, 204-237 B); one shared
`return ok;` with `ok = true;` before the flag update kept `mov bl,1` live
across the arm. Exact: one `return ok;` at the end of the function and
`ok = true;` as the last statement of the success arm (after the flag
update). The optimiser then duplicates the return into the success arm with
the constant, while the failure copy keeps BL. Wrapping the success compare
in its own `if (*game)` block (else arm repeating the failure block) also
reproduced retail's second failure copy, the flag byte load hoisted above
the compare's jge, and the `*game` re-read (EBX is busy with `ok`, so EBP
only lives inside the count block). Measured on this body, VC7.1 `/O2`.

## MIN on a real STLport size() recomputes size-1 in the taken arm (2026-11-01)

Retail 0x001EFB20 (BezierProjectileBehavior::rva001EFB20 in
game/GameEngine/Source/GameLogic/Object/Behavior/BezierProjectileBehavior_rva001EFB20.cpp,
commit a136374cd3) computes `size-1` (imul 0x2AAAAAAB / sar), compares it
with the step index (`jae`) and recomputes `size-1` from fresh `+0x48`/`+0x44`
loads in the arm that keeps it. A raw begin/end pointer pair with an inline
count accessor lets VC7.1 CSE the second computation; a real
`_STL::vector<Coord3D>` member with the macro `MIN(m_path.size() - 1, index)`
reproduces the recompute. In the same body `MAX(0, i - 1)` emits retail's
`setl dl` clamp (`MAX(i - 1, 0)` gives `setle`), a per-field copy of
`*getPosition()` loads straight from `[esi+0x38]` instead of through a
`lea` pointer, and `const Coord3D &t = v[i]; d.x = t.x; ...; d.x -= pos.x`
keeps retail's forwarded x/y loads with the raw z store. VC7.1 `/O2`.

## A matched caller that inlines the dump's body is the donor (2026-11-01)

Retail 0x003DE940 (the ground line-walk cell callback,
game/GameEngine/Source/GameLogic/AI/GroundCellsStructCellCallback.cpp,
commit c5de10b811) was banked at 0.33. The matched line walk
`groundCellsAlongLine003E2620` in PathfinderFindGroundPath.cpp inlines the
same logic; copying its statements (and calling the out-of-line open-list
insert) was exact on the second compile once the guard was spelled
`if (!from) return 0;`, which gives retail's shrink-wrapped early exit.
Before rewriting a dump, look for matched bodies that carry the same callee
sequence (build/a1s522/inl.py in session 522 scans call sequences).

## A volatile local reproduces a value retail keeps in its stack slot (2026-11-01)

At 0x00235150 (banked, attempts/0x00235150.cpp) retail spills the owner
Object to a stack local and reloads it at each use while keeping the layer
argument in EBP, which also lets the `Real angle` out-parameter share the
layer's dead argument home. `Object *volatile owner = ...` reproduces the
spill, the reloads and the shared slot (254 -> 20 differing bytes). At
0x0016F150 (banked) a count taken from a 2D length and a normalise using
a 3D length with z = 0 reproduce retail's shared squares with two sums and
two `fsqrt`; identical length expressions are CSE'd into one `fsqrt`.

## Keep `_Construct` out of line in one vector overflow COMDAT while push_back inlines it (2026-11-01)

Retail's push_back overflow at 0x001ACA90 calls the 19-byte `_Construct`
(0x001A6D80, four sites) while the TU that places a tree (0x001AD080,
game/GameEngine/Source/GameLogic/Map/TerrainLogicPlaceTree001AD080.cpp)
needs the same `_Construct` inlined at its one push_back. The shared STLport
overflow inlined every `_Construct` and emitted a 339-byte COMDAT that was not
retail's. Measured: declaring `template<> void _Construct<R, R>(R*, const R&);`
(no body), spelling `vector<R>::push_back` as `new (_M_finish) R(x)` and
defining `vector<R>::_M_insert_overflow` with the replica's `if (first != last)
do {...} while` copy loop and `for (; count > 0; --count)` fill loop reproduces
the 340-byte retail body (identical bytes; relocations resolve to the same
addresses) and leaves the 594-byte placeAt body exact. For-loop copies in the
overflow gave 334 bytes with swapped ESI/EDI; the loop forms are the lever.
Hypothesis, untested elsewhere: the same pair of spellings applies to other
vectors whose retail overflow keeps `_Construct` out of line. VC7.1 `/O2`,
`/D_STLP_NO_EXCEPTIONS`.

## Read a field into a local before storing it to swap a callee-saved pair (2026-11-01)

At 0x002157C0 (Rva002157C0Owner::refresh, landed in
game/GameEngine/Source/GameLogic/Object/Body/Rva002157C0Refresh.cpp) a list
walk kept the entry pointer in EBP and the inlined AsciiString compare's
length in EBX, where retail has the reverse, across 17 bytes of the
295-byte body. Measured: replacing `m_fieldE4 = entry->field74;` in the
found branch with `int value = entry->field74; m_fieldE4 = value;` gives
retail's allocation exactly (the load then goes into EAX, as retail does).
The compare spelling (header AsciiString::compare, a getLength()/str()
helper, or an early-return or folded `c = lengths` result) does not matter
once that local is present. Hypothesis: the extra local changes the
weights the VC7.1 allocator uses to colour the two loop values. VC7.1
`/O2`, `/DNDEBUG /MD /EHsc`.

## Sign test of a flags byte and per-use view casts (2026-11-01)

Display::update 0x0040DE00 (game/GameEngine/Source/GameClient/Display.cpp):
- Retail reads `mov al,[esi+0x38]; test al,al; js` for bit 0x80 of an int
  flags field. `(char)m_flags & 0x80` (or any of the char/unsigned char
  casts, or `*(char *)&m_flags & 0x80`) is exact; `(signed char)m_flags < 0`
  gives the same load but `jl`, and `m_flags & 0x80` gives `test byte` with a
  different branch layout (500 bytes, 155 diffs).
- In a TU whose header layout differs from BFME's, the member was written
  through a retail-offset view. `View *self = (View *)this;` swapped the
  operands of one `int + unsigned` sum (2 diffs);
  `#define MOVIE_VIEW ((View *)this)` used at every access was exact, the
  same as a member of the view class compiled standalone.

## VC7.1 `delete[]` calls `??3` unless `operator delete[]` is declared (2026-11-01)

TerrainLogic::reset 0x001ACF90 (TerrainLogic_reset.cpp) frees a byte array
with `??_V@YAXPAX@Z`. In a TU without `<new>`, `delete[] (char *)p` compiled
to a call to `??3@YAXPAX@Z` and an explicit `operator delete[](p)` failed with
C3861. Declaring `void __cdecl operator delete[](void *p);` makes
`delete[] (char *)p` call `??_V`, as retail does.

## Vector overflow over an 8-byte pair: `_STL::pair` base vs POD element (2026-11-01)

Retail's 305-byte `vector` overflow at 0x006A3F90 moves elements as block
copies (only `_M_allocate`/`_M_deallocate`/`operator new`/`operator delete`
calls). An element deriving from `_STL::pair<void *, float>` instantiated a
306-byte overflow calling `_Construct` out of line at four sites. Measured:
plain `struct Pair006AA940 { void *first; float second; }` (same layout and
member names) emits the retail body exactly
(game/GameEngineDevice/Source/MilesAudioDevice/ResolveAudioPointers006AA940.cpp)
while the 439-byte caller stays exact. A caller's pair-shaped member accesses
do not prove an `_STL::pair` base; the overflow's copy form decides.

## Suppress a stray out-of-line COMDAT with `dllimport __forceinline` (2026-11-01)

An in-class helper that every call site inlines is still emitted as an
out-of-line COMDAT, which loses against the kept copy when its shape differs
(here a 33-byte fputs-inlined `_M_check_exception_mask` vs the kept 14-byte
caller of `_M_throw_failure`). Measured (BFME 2 donor 5452ce5952, adapted):
`__declspec(dllimport) __forceinline` on the helper keeps all call sites
inlined and the unit emits no out-of-line copy at all, while the 432-byte
`ios_base::_M_copy_state` row stays exact
(game/Libraries/Source/STLport/IosBaseCopyState.cpp).

The same suppression keeps four BFME model-condition callers exact in
`ProneUpdate_startProneEffects.cpp`, `RadarUpdate_extendRadar.cpp` and
`SlavedUpdateOnObjectCreated.cpp` (MSVC 7.1, their existing /O2 flags).
For Prone, suppressing only the outer setter stopped constant-folding its
nested BitFlags::test and emitted a call instead; marking the existing
BitFlags test/set helpers `__forceinline` restored the complete 73-byte
caller. No import reference remains. See
`targets/game/reverse/attempt_support/20261104-queue30-model-condition-inline.md`.


For `DX8ErrorTranslator` (MSVC 7.1, `/O2 /DNDEBUG /MD /EHsc`), importing
and forcing only the C-string constructor suppresses its non-retail copy
but stops automatic inlining of the nested C-string assignment: the caller
shrinks from retail's 287 bytes to 224. Forcing that existing assignment
inline as well restores all 287 bytes and leaves no constructor definition,
reference or IAT symbol. The opt-in `BFME_STRINGCLASS_INLINE_CSTR_ONLY`
keeps other translation units' defaults. See
`targets/game/reverse/attempt_support/2026-11-05-dx8-stringclass-inline-constructor.md`.


## End a dead pointer's live range before loading the next one (2026-11-01)

At 0x00176F70 (AIAttackMeleeApproachState::onEnter, landed in
game/GameEngine/Source/GameLogic/AI/AIAttackMeleeApproachState_onEnter.cpp,
commit f6daad0cdd) the second of two identical distance checks kept
`TheAI->getAiData()` in EDI where retail uses ESI, the register of the
then-dead `source` (3 bytes: the load and two `fld/fadd [reg+0x9x]`). The
bank loaded the data pointer first and then copied `*source->getPosition()`,
so `source` was still live at the load. Measured: reading source's x/y first
(`Coord3D raw; raw.y = pos->y; raw.x = pos->x;`), then loading the data
pointer, then `delta.z = 0; delta.x = raw.x; delta.y = raw.y;
delta.Sub2D(previous54);` gives retail's bytes exactly. Loading the pointer
after the delta stores also picks ESI but schedules the load late (22
diffs); a full `Coord3D raw(*pos)` copy loads x before y and adds an `fxch`
(749 B); moving the block into a forceinline helper makes the two checks
identical and they cross-jump (589 B). Hypothesis: the allocator coalesces
a new value into a register only when the old value's last IL use precedes
the new definition. VC7.1 `/Ob1`, `/O2` defaults of `build.sh`.

## Naked constructors append `mov eax,[ebp-4]`; naked dtors/voids emit exactly (2026-11-01)

`??0OpenContain@@QAE@PAVThing@@PBVModuleData@@@Z` at 0x002277A0 (722 B,
OpenContainConstructorThunk.cpp): the 722 `__emit` bytes are retail-exact,
but the object section is 725 bytes — MSVC 7.1 appends `8b 45 fc`
(`mov eax,[ebp-4]`) after the `ret 8`, where retail has `cc cc cc`.
Measured matrix under default flags (`-O2 -GR- -EHsc-`): naked void member
with 2 and 722 emits exact; the real 722-emit stream as a naked void member
exact; the same stream as a naked ctor with params +3; as a naked
param-less ctor +3; as a naked dtor exact. Minimal repro: 2 emits
(`90 c3`) as a naked ctor emit 5 bytes (`90 c3 8b 45 fc`), as a naked dtor
or void member exactly 2. Hypothesis: the ctor "return this" epilogue is
emitted even for naked. Consequence: the row-sized byte gate passes such
dumps while the census judges the full section and reports wrong_selected,
so the 7 files holding naked-ctor dumps (GameResultsQueueCtorThunk,
FireWeaponWhenDeadBehavior_ctor_Thunk, CastleBehaviorCtorThunk,
AIUpdateInterfaceCtorThunk, GiantBirdAIUpdateCtorThunk,
OpenContainConstructorThunk, fx_particle_system_bulk — 19 naked ctors
total) can only link after real C++ conversion (lift lane). Naked dtors
are unaffected. Evidence:
targets/game/reverse/attempt_support/002277a0-opencontain-ctor-phantom.md.

## ZH `DLINK_ITERATOR` PMF walk shrink-wraps callee-saved pushes (2026-11-01)

Retail 0x000D9A80 Player::update (bank `targets/game/reverse/attempts/0x000d9a80.cpp`,
VC7.1 /O2 /MD /EHsc, STLport) pushes EBX/EDI only after the `m_ai->update()`
call and pops them before the local-player test; a plain
`for (Team *t = head; t; t = t->_bfme_nextInInstanceList())` walk gave
prologue pushes and 400 differing bytes. Writing the inner walk as ZH does,
`for (DLINK_ITERATOR<Team> iter = proto->iterate_TeamInstanceList(); !iter.done(); iter.advance())`
with the const PMF `&Team::_bfme_nextInInstanceList` (the PMF call folds to a
direct call), moved the saves exactly like retail; an inline
`iterate_TeamInstanceList()` accessor on the prototype view (instead of
constructing the iterator in place) also fixed the EAX/ECX choice for `*pit`.
In the same body `--(int &)it->second; if (it->second == 0)` reproduced
retail's `mov ecx,eax / dec ecx / mov eax,ecx / test` countdown that
`(it->second = it->second - 1) == 0` and five other spellings did not.
Result 551/551 B, 10 diffs (400 before); the residue is a hoisted
`it._M_ht` load placed above the loop guard `je`. Measured on this body only.
Follow-up (2026-11-02, exact): the hash-table begin() is an out-of-line call
wrapped in an inline helper that returns a named local. Returning
`HashB::iterator(first._M_cur, first._M_ht)` instead of `first` moved the
`it._M_ht` load into its own preheader after the guard `je`, as in retail.
The body is now 551/551 B exact (`game/GameEngine/Source/Common/RTS/Player_update_Thunk.cpp`).
About 20 loop, iterator, end-local, while/do and cl-flag variants (/G5 /G7 /Oy-,
the Player.cpp node-allocator defines) had no effect. Measured on this body only.

## Keep a lookup's exception contract through a static inline adapter (2026-11-01)

The three OptionPreferences LOD getters used a throw() pin-only tree lookup.
Calling the real STLport tree through a member-pointer union changed their EH
shape. A static __forceinline throw() helper returning
`tree->find<AsciiString>(key)._M_node` preserves all three callers (106/106/87 B)
under MSVC 7.1 3077, /MD /EHsc and their existing STLport context. The helper
emits no body. Match the provider's AsciiString header and less specialization
as well: the old header emitted an 83-byte wrong _M_find while callers still
passed; the provider's context emits the exact 194-byte copy including
relocations. Declaration-only explicit _M_find specializations hit C1001 in
this context. Measured only on these getters; evidence and controls:
`targets/game/reverse/attempt_support/20261101-options-tree-lookup.md`.

## Byte compare of a held flag word; label the shared `return 0` (2026-11-02)

0x0089C290 (Apt findChild, `game/GameEngine/Source/Common/BfmeSlotTaggedReplace.cpp`,
MSVC 7.1 /O2 /MD). Two residues after a donor-shaped rewrite:

- Retail `mov edi,[edi+4]; mov ecx,edi; and ecx,0x3f; cmp cl,0x1c; ...;
  mov edx,edi; shr edx,0xf` (flag word kept whole, 32-bit `and`, byte
  compare). `(unsigned char)(f & 0x3f) == 0x1c` narrowed to `mov cl,al; and
  cl,0x3f` or a byte load; `((f & 0x3f) & 0xff) == 0x1c` with
  `f = *(volatile unsigned int *)&m_flags04` reproduced retail exactly.
- Retail lays the switch's `return 0` block before the last case group, and the
  later not-found `if (undefined) return 0` jumps back to it. Every case order
  (24 permutations) and `break`/after-switch spelling kept the copy at the
  not-found site. `default: undefined: return 0;` placed right after the
  preceding case, with `goto undefined;` at the not-found test, was exact;
  the label on `case 16`'s own `return 0` or on `case 1` was not.

Measured on this body only.

## Header-inline accessor left out of line at its third call site (2026-11-02)

0x00179740 AIFollowPathAsTeamState::onEnter (670 B,
`game/GameEngine/Source/GameLogic/AI/AIFollowPathAsTeamState_onEnter.cpp`,
MSVC 7.1 /O2 /MD /EHsc- STLport). Retail inlines the goal-path lookup twice
and calls it through ILT 0x0000A9D4 the third time. Calling that third site
through a member-pointer union over `j_0000a9d4` (or a declared-only member)
left 6 scratch-register differences (pos in ECX instead of EAX, index in EAX
instead of EDX, AL instead of CL for a byte store). Writing every site as Zero
Hour's inline `AIUpdateInterface::friend_getGoalPathPosition` over
`AIStateMachine::getGoalPathPosition` (real `_STL::vector<Coord3D>`) was exact:
MSVC 7.1 itself declines the third inline (budget), and the out-of-line copy
it emits matched the 62 B body 0x0016FFD0, whose ILT name ilt_oracle then
confirmed. The same two-level inline wrapper also fixed the loop latch
(retail `jmp`/`xor edi,edi`/`test` null join; a one-level inline getPoint was
tail-duplicated). Lesson: when retail inlines a helper at some sites and calls
it at others, write the inline helper at every site before trying call-shape
tricks, and probe the helper's emitted copy against the called body.

## Visible STL callee chain keeps a temporary's key in a register (2026-11-02)

Retail 0x0094D250 (`Rva0094D1E0List::rva0094D250`, 253 B) inserts
`make_pair(handle, Value())` into a texture-keyed tree, then destroys the
converted `pair<const Key,V>` temporary. Retail tests the key it copied in ESI
after `insert_unique` returns; our build reloaded it from the temporary
(`mov ecx,[esp+N]`) whenever any of `insert_unique`, `_M_insert` or `_Construct`
was only declared (bisected on a real-STLport diagnostic: an opaque
`_M_insert` specialization alone brings the reload back). With the whole
chain defined in the TU (still out of line) the key stays in a register. A
second, independent effect: retail's 16-byte zeroed `Value()` shares its
slot with the 8-byte `pair<iterator,bool>` result (frame 0x38); ours kept
both (0x40) until the out-of-line maker (`rva0094C5A0MakePair`, 0x0094C5A0)
had a visible `inline __declspec(noinline)` body. Retail STLport config
(`_STLP_NO_EXCEPTIONS`, `__PLACEMENT_VEC_NEW_INLINE`, as in
`Rva0094D370TextureMap.cpp`) was needed for `_M_insert` to inline its node
allocation and match its own row. Each emitted ledger-named COMDAT was
compared with retail before landing; the maker row moved into the TU and the
`_Construct` specialization elsewhere became `inline` (select-any). VC7.1
`/O2 /EHsc`. Same family as the visible-callee escape lever; measured on one
body.

## Inline intermediate base ctor keeps base-field stores ahead of argument loads (2026-11-02)

0x007C2F20 (BfmeVolumetricShadowBufferOwner ctor,
`game/GameEngineDevice/Source/W3DDevice/GameClient/Shadow/BfmeVolumetricShadowBufferOwnerConstructor.cpp`,
MSVC 7.1 /O2 /EHsc, STLport). Retail: base ctor call, then the four 0x58..0x64
default stores, and only then `mov eax,[esp+0x40]` (first ctor argument) before
the vptr store. With the four stores written in the derived ctor body, ours
hoisted the argument load above them (rest of the 662 bytes identical).
Moving the four stores into an inline default ctor of an intermediate base
class (`BfmeShadowVolumeBase : Rva007B12F0Base`) reproduced retail's order
exactly. Two more levers in the same body: re-read `vec[j]` per use around a
virtual call (a local caches it in a callee-saved register retail does not
use), and assign a `Vector2`'s X and Y one statement each before `Length()`
(the two-argument constructor interleaves the two `fabs` sums). Measured on
this body only.

## A converted temporary, not the local, binds a `T const &` argument (2026-11-02)

0x00693B90 (audio cache lookup, bank `targets/game/reverse/attempts/0x00693b90.cpp`,
MSVC 7.1 /O2 /Ob2 /EHsc, STLport). Retail keeps the freshly constructed
record in EDI across `list.push_back(...)` while passing push_back the address
of a stack slot (the dead `name` parameter home). Writing
`Gen *file = new Record(...); ...; list.push_back(file);` made `file`
address-taken: every later use reloaded it from memory, the record never got
a callee-saved register, and the whole function's register assignment and
frame (0x1C vs 0x18) shifted. Typing the local as the record class
(`Record *record = new Record(...)`) and passing `(Gen *)record` everywhere —
so push_back's reference binds a converted temporary — reproduced retail's
registers, frame and the first 0x8E bytes (shape 0.92 -> 0.977). Measured on
this body only; the remaining residue (a rotated list scan, the temporary's
store placed before the handle constructor in retail) is in
`targets/game/reverse/attempt_support/0x00693b90-cache-lookup.md`.

## Out-of-line STLport push_back means the TU had no try/unwind; locals for null checks move a byte arg to CL (2026-11-02)

0x00518FF0 (`Rva0051A5A0Host::setup`,
`game/GameEngine/Source/Common/Rva0051A5A0HostSetup.cpp`, MSVC 7.1 /O2 /EHsc
/D_STLP_USE_STATIC_LIB, STLport `list<GameWindow *>`). Retail calls
`push_front` and `push_back` out of line, and those bodies (0x004FFE70,
0x00469A90) contain `_M_create_node` inlined (allocate, null-checked
placement copy, link). Without `_STLP_NO_EXCEPTIONS`, `_M_create_node` keeps
its try/unwind and stays a call, `push_back` becomes small enough to inline,
and the caller pins the list header in a register (EBX/ESI shift, 196 diffs).
`#define _STLP_NO_EXCEPTIONS 1` before `<list>` kept both calls out of line
and left 14 diffs. Those were the enable byte in AL loaded before
`mov esi,ecx` (retail: CL after it) mirrored with the two null-check
temporaries; reading the two windows into pointer locals for the null checks
(`void *second = m_window3C8; if (second == 0) return; GameWindow *first =
m_window3BC; ...`) made it exact. Byte/bool parameter types, volatile reads,
nested ifs, rotation_sweep and flag sweeps were inert. Measured on this body
only; the same define was inert on four banks whose containers are
hand-written views.

## Copy the start point before an in-place sum; volatile reads order the fadd operands (2026-11-02)

0x00618C90 (`Rva00615D50Object::rva0004a444`,
`game/GameEngine/Source/GameLogic/LivingWorld/Rva00618A90Update.cpp`, MSVC 7.1
/O2 /EHsc, ZH `WWMath/vector3.h`, `aabox.h`, `lineseg.h`, `colmath.h`). Retail
builds `LineSegClass(start, start + dir * 3000)` but its frame shows a fourth
Vector3 whose X/Y stay on the x87 stack and whose Z alone is stored, and the
sum is written back into `start`'s own slot. `LineSegClass ray(start, start +
dir)` (bank 0.35, then 255 B on the real headers) cannot produce either; the
measured shape is `Vector3 origin = start; start += dir; LineSegClass
ray(origin, start);` (276/276, 9 diffs). The residue was retail loading each
`dir` component before the `start` component it adds (`fld dir.X; fadd
start.X`); `+=`, `start = dir + start`, `Vector3::Add(dir, start, &start)`
and scale/copy reorderings were inert or worse, while `start.X = *(volatile
float *)&dir.X + start.X` per component made it exact. On the same body
`if (Overlap_Test(...) == OUTSIDE) return false; return true;` replaced the
`!= OUTSIDE` return: it gave retail's `cmp eax,1; setne al` tail and also
moved the early `return false` block to retail's place right after the first
test. Measured on this body only.

## Try/catch body: constant register follows the return shape (2026-11-03)

Retail 0x004889A0 (`GameWindowManager::winCreateLayout`, 257 B,
`GameWindowManager_winCreateLayout_Thunk.cpp`) keeps EH state 1 in EBX
(`mov ebx,1` ... `mov byte ptr [ebp-4],bl`) and stores state 0 as immediates.
Spellings that `return` straight out of the try (`return cb(&info);`) or out of
both arms gave VC7.1 an EBX=0 register instead (`cmp al,bl`, 0.84-0.86). One
`WindowLayout *layout` assigned in the try arm and the `new` arm, a single
`return layout;` after the if/else, `catch (...) { return 0; }`, and the early
`if (!info.load(filename)) return 0;` was exact. Separately, retail pops no
argument after `call eax`, so the callback pointer is `__stdcall`. Measured on
this body only (default `/DNDEBUG /MD /EHsc`).

## Ternary argument sunk past an inline null test (2026-11-03)

Retail 0x0043DBE0 (`InGameUI::setRadiusCursor`, 461 B,
`InGameUI_setRadiusCursor_Thunk.cpp`) ends with
`m_curRadiusCursor.setColor(fourth ? 0xFFFFFFFF : 0xFFFF1414)` where `setColor`
is an inline `if (m_decal) m_decal->set(color);`. Retail computes the colour
(`neg al; sbb eax,eax; and eax,0xEBEB; add eax,0xFFFF1414`) before the
`test ecx,ecx` on the decal. Every ternary spelling (inline argument, local,
`const&`, `__forceinline`, explicit expansion, arithmetic mask) let VC7.1 sink
the computation into the taken branch (EDX, 2 bytes longer); `if (fourth) color
= A; else color = B;` emitted the same neg/sbb sequence in retail's place, exact.
A lone `Int color = B; if (fourth) color = A;` kept the position but emitted a
branch. The same body also needed `if (cursorType != m_curRcType) { ... }`
around the work, because retail's same-type early-out jumps to the shared
tint tail rather than returning. Measured on this body only.

## Block scope keeps an EH local out of a dead argument home (2026-11-03)

0x00287410 (`BloodthirstyUpdate::sacrificeHorde`,
`game/GameEngine/Source/GameLogic/Object/Update/BloodthirstyUpdateSacrificeHorde.cpp`,
VC7.1 `/MD /EHsc` STLport, 346 B, exact) ends with `PickAndPlayInfo info; ...
DrawableList list; list.push_back(o->getDrawable());` after the last use of its
first parameter. With early returns and both locals at function scope the frame
was `sub esp,0x28` (spilled `this`, info and list in separate slots). With info
and list in their own `{}` block after the parameter's last use the frame matched
(0x24) but VC7.1 put the list in the dead first argument's home and the
`push_back` temp in the second's. Retail keeps the list in the frame (sharing
the spilled-`this` slot) and the temps in the first argument home. Exact: open
the block before the parameter's last use, here `if (ai) { ...
aiForceAttackObject(target, ...); ...; DrawableList list; ... }` instead of
`if (!ai) return;`. Observed: a local whose lexical scope starts before a
parameter's last use is not packed into that parameter's home, while the
flow-based `this` spill still shares a slot with it. Also on this body, value
locals (`Int id = object->m_id; iface->set(id);`) fixed an eax/ecx/edx rotation
of the loaded IDs. Measured on this body only.

## A frame word zeroed at entry and set to 0xF = conditional temporaries' destructor bitmask (2026-11-03)

0x00204B50 (`ReplenishUnitsBehavior::update`, bank `targets/game/reverse/attempts/0x00204b50.cpp`,
VC7.1 `/MD /EHsc`, 628 B) zeroes a frame dword in the prologue (`mov [esp+0x20],ebx`
with EBX=0) and stores `0xF` into it just before the first `PartitionFilter::link` of a
four-filter chain, with only one EH state store (3) for the whole group. That is VC7.1's
destructor bitmask for temporaries constructed conditionally (here behind `||`): the
four filters are temporaries in one full expression, not named locals. Named locals or
an out-of-line helper gave 400-595 B; `Bool clear = radius == g_bfmeDefaultBR ||
mgr->find(pos, radius, 0, Rel(o,1,false).link(Root().link(ObjF(o).link(&F1(o,false))))) == 0;`
gave the retail bitmask, states and vptr layout (shape 1.000). Same body: a
`BitFlags`-style mask built as `xor edx,edx / mov eax,edx / or eax,0x20000` (not an
immediate store) came from a constructor doing `memset(m_bits,0,sizeof m_bits);
m_bits[bit>>5] |= 1u << (bit&31);` (assignments, loops and helpers all fold to the
constant), and a missing EH state store before an out-of-line filter constructor call
came from declaring that constructor `throw()`. Measured on this body only; its
remaining frame-slot packing (0x9C vs 0x90) is open.

## Chained inline accessors flip a this/argument ESI-EDI mirror (2026-11-03)

0x0039B160 `BfmeObjectReferenceStore::updateObjectReference` (264 B, /O2
/MD /EHsc) sat at 24 diffs for ~25 logged attempts: retail keeps the Object
argument in ESI and `this` in EDI, ours the reverse. Aliases, `self` locals,
combined guards, nested ifs, forceinline body helpers, visible callees and a
/G7 /O1 /Ox /Ob1 sweep were all inert. Reading the owner's template as
`object->getControllingPlayer()->getPlayerTemplate()` and its +0x118 flag
through a one-line inline accessor (instead of `->m_template`/`->m_flag`)
gave retail's roles at once; the remaining diff was an `int`-returning length
accessor (`movzx`), fixed by testing the `unsigned short` in place. Observed
effect only: the extra inlined calls change the allocator's priority order.
Source: game/GameEngine/Source/GameLogic/Object/Update/BfmeObjectReferenceStoreClear.cpp.

## DIR32-refused constructor vtables: novtable class, hand-installed tables (2026-11-03)

Not a codegen residue but a naming wall: byte-exact constructor banks of
multiple-inheritance BehaviorModule classes were refused by the DIR32 gate
because the compiler-named tables (`??_7C@@6BBase@@@`) are either unowned or
already recorded under another class's view name. 0x001F8970
`??0UpgradeModule` (139 B, was MASM) and 0x001FBC70
`??0FireWeaponWhenDeadBehavior` (395 B, was a naked lift) landed by declaring
the most-derived class `__declspec(novtable)` and storing its tables by hand
under names the gate admits: a recorded name through
`extern "C" const char __identifier("??_7...")[];`, the owned primary
`??_7C@@6B@` (its slot zero reaches the class's matched `??_G`), or
`extern const char g_Va<VA>[];` for an unowned table (the name encodes the
address). Placement decides the bytes: the stores must run after the bases and
before the members, as the compiler's round does. Putting them in a
`__forceinline int installTables()` called from the first member's
initializer (`m_lastDamageInfo( installTables() )`, with an extra
`explicit DamageInfo( int )` overload) gave 395/395 with `[edi]` reused for the
UpgradeMux subobject; a novtable holder base added an EH state store
(+8 B), and doing them in the last base's constructor lost the `edi` reuse and
let a later manual store kill that base's own vptr store. When the class has no
members, the constructor body works (0x001F8970). A base whose own table must
stay stored and is overwritten later keeps a recorded address-derived class
name (`Rva001EE620`) so the compiler round still emits it. Sources:
game/GameEngine/Source/GameLogic/Object/Upgrade/UpgradeModuleConstructor.cpp,
game/GameEngine/Source/GameLogic/Object/Behavior/FireWeaponWhenDeadBehavior_ctor_Thunk.cpp
(602b32f945, bb661d7a33).

## Empty overflow tag aliases a live local; by-value name keeps EH states apart (2026-11-04)

0x0036AA80 (`AttributeModifierPoolUpdate::xfer`, 582 B,
game/GameEngine/Source/GameLogic/Object/Update/AttributeModifierPoolUpdate_xfer.cpp,
VC7.1 `/MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS`, real STLport
`<vector>` included). Three measured effects on this body only:

- Retail passes push_back's `__false_type` tag at the load count's address,
  which is the dead `xfer` argument home, and never stores to it. A real
  `_IsPODType()` temporary (or a named uninitialised tag anywhere) took that
  home itself, pushed the count into the frame and grew `sub esp` from 0x2C
  to 0x30 (54 bytes). `/FAsc` showed `$T = 8` beside the save-branch count.
  `reinterpret_cast<const __false_type &>(count)` (the spelling already used
  in Rva003A5A10Xfer.cpp) restores the 0x2C frame and every slot.
- A record constructor taking `AsciiString` BY VALUE, inlined, gives retail's
  EH sequence state 0 (name temporary) -> -1 -> 1 (record) with dword state
  stores; a `const AsciiString &` constructor keeps the temporary alive beside
  the record (byte stores, different frame). The matched sibling
  applyAttributeModifier (0x0036A570) uses the same by-value constructor.
- With stand-in `_STL::vector` declarations and no `<vector>` the identical
  function body kept 12 bytes in three lea/push register choices (+0x59 and
  +0xBD: vtable EDX/address EAX vs retail EAX/ECX; +0x8E: ECX vs EDX). With
  real STLport included, `public_vector` exposing `_M_finish`,
  `_M_end_of_storage` and `_M_insert_overflow`, and an undefined explicit
  specialisation keeping the 16-byte `erase` out of line, all three match.
  Not yet tested on the other lea/push-temp family rows
  (targets/game/reverse/attempt_support/20261031-lea-push-temp-register-family.md);
  0x0043A3B0's bank already includes real `<list>` and keeps its residue.

## A same-TU callee definition turns an index scan into an induction pointer (2026-11-04)

0x003B9200 (`Rva003B9200Owner::rva003B9200`, 79 B,
game/GameEngine/Source/Common/Rva003B9100Contains.cpp, VC7.1 `/DNDEBUG /MD
/EHs-c- /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS`, real STLport
`<vector>`). Retail walks `vector<AsciiString>` at +0x0C with an index in EDI
and an EBX element pointer (`mov ebx,[esi+0xc]` once, `add ebx,4` per pass)
while re-deriving the count from both pointers each pass, and passes each
element to the out-of-line `Rva003B9100::contains` (0x003B9100).

- Measured: `for (unsigned i = 0; i < m_vec.size(); ++i) if
  (other->contains(m_vec[i])) return true;` compiles to 72 B / 67 diffs
  (begin re-read per pass, no induction pointer) when `contains` is only
  declared, and to the exact 79 B when the TU also DEFINES `contains`. Source
  order of the two definitions does not matter; removing the definition alone
  reverts to 72 B.
- Hypothesis (unverified): VC7.1 uses per-TU information about the already
  compiled callee (it writes no memory), so `_M_start` is loop-invariant and
  strength-reduced.
- Earlier raw two-pointer spellings (`const T *p = m_begin; ... ++p`) reached
  79 B but kept 11 bytes of EBX/EDI swap; a hoisted `names = m_begin;
  names[i]` local gave 4 bytes of load-order residue. Neither is needed once
  the callee body is visible. For a residue of this kind, land the body in the
  callee's home TU before trying register spellings.

## Two named bool locals and a ternary keep a short predicate's ESI/EDI pairing and branch tail (2026-11-05)

Retail 0x001CDBE0 (Object::rva001CDBE0, game/GameEngine/Source/GameLogic/Object/Rva001CDBE0Ready.cpp,
56 B) loads a global into EDI after pushing ESI and EDI, keeps `this` in ESI,
and ends in two full epilogues (`mov eax,1` and `xor eax,eax`) reached by
`jne`/`jb` straight from the call result and the compare. Six banked sessions
reached either the right ESI/EDI pairing with a `setb`/`sete` or `sbb`/`inc`
tail (52 B), or the right tail with the pair swapped (global in ESI, `push edi`
delayed behind the load). Measured trials (VC7.1 `/DNDEBUG /MD /EHsc`):

- `return (!self->test() && g->m_frame >= self->f) ? 1 : 0;` gives the retail
  tail and the swapped pair (9 diffs).
- `Bool bad = self->test(); if (!bad) bad = frame < f; return bad ? 0 : 1;`
  gives the retail pair and a `setb`/`sete` tail (13 diffs).
- `Bool busy = self->test(); Bool early = g->m_frame < self->f;
  return (busy || early) ? 0 : 1;` gives both, exact. Two bool locals, each
  the direct result of one call or compare, joined by a single `||` in the
  ternary. The same shape with the two tests inlined in the ternary condition
  (`(bad || frame < f) ? 0 : 1`) falls back to the swapped pair.

The early `return false` before the call stays a separate `xor al,al` epilogue.
The measured effect is the allocation and tail; the cause (both compares
becoming plain temporaries that the branch folder consumes) is a hypothesis.

## Repeat a tail call in both arms to get a cross-jumped `mov ecx,esp` before the saved-ESP store (2026-11-05)

Original mismatch: 0x005369A0 (BfmeAptScreenOnlineChat slot 4, 821 B), 6 bytes at +0x1A6.
Before a by-value AsciiString copy (StringBase<char> copy ctor 0x00887B60) inside an EH frame,
retail emits `8B CC` `mov ecx,esp` and then `89 64 24 34` `mov [esp+0x34],esp`; ours emitted the
two in the opposite order. Equivalent spellings (ternary, key local, named temporaries,
rotation_sweep) were inert.

Measured evidence: a retail-wide scan finds 1378 sites in esp-first order and only 10 in ecx-first
order. In the matched setGroup (0x0048AD80), the one ecx-first site is a cross-jumped tail. Removing
either duplicate copy turns it esp-first.

Successful transformation: write the call in both branches instead of after the if/else:
`if (c) { label = A; TheMouse->setCursorTooltip(TheGameText->fetch(label), ...); }
else { label = B; TheMouse->setCursorTooltip(TheGameText->fetch(label), ...); }`.
VC7.1 /O2 /EHsc (cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc) merges the two identical tails after
the literal push and emits retail's ecx-first pair. Duplicating the following
`m_unusedName = label;` as well does not merge (895 B).

Hypothesis: an ecx-first pair in retail marks a merged tail of two source-level copies.
Source: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptOnlineChat.cpp; handoff
targets/game/reverse/attempt_support/20261105-005369a0-onlinechat-cross-jump.md.

## Give an out-of-line destructor a visible body so an escaped local's slot can host the `fild` temporary (2026-11-06)

Mismatch: ParticleSystemManager::update (0x005C37E0, 467 B, VC7.1 `/DNDEBUG /MD /EHsc`).
Retail stores the `(Real)(end - start)` int64->`fild` temporary into the dead slot
of `start` (frame 0x24). Ours gave the temporary its own slot (frame 0x30, 42 B
different) whenever the trailing handle destructor was only declared (`~H() throw();`).

Fix: define the destructor inline in the class (the unlink body). VC7.1 still calls
it out of line (the COMDAT reproduces retail 0x001DA440 through ILT 0x00013994), but
with the body visible the call no longer pins `&start` (escaped into
QueryPerformanceCounter) as live, so the temporary packs into `start`'s slot and the
EH state -1 store before the call disappears. Write the timing like the matched
sibling ParticleSystem::update (`__int64 frequency, start, end;`, no store back into
`start`): the bank's `start = end - start` form still left 9 B with the inline body.

Measured: declared-only dtor 42 B; inline body plus store-back 9 B; inline body plus
sibling timing EXACT. Hypothesis: an opaque call keeps every escaped local live
across it. Source: game/GameEngine/Source/GameClient/System/ParticleSystemManagerUpdate.cpp;
handoff targets/game/reverse/attempt_support/20261106-005c37e0-particle-manager-update-inline-dtor.md.

## Snapshot a member array pointer for the first probe only to get `lea reg,[i*8]` before the load (2026-11-06)

Mismatch: BfmeTab1024::bfmeFind1024 (0x0089CEF0, 520 B, VC7.1 `/O2 /DNDEBUG /MD`)
force-inlines the open-address probe of 0x0089CA10. At +0x3A retail emits
`lea ebx,[esi*8]; mov ecx,[ebx+eax]; test ecx,ecx`; ours emitted
`mov ecx,[eax+esi*8]; test ecx,ecx; lea ebx,[esi*8]` (12 B over 0.9769 banks).

Fix: in the inline copy, read the first probe through a local
(`Entry *entries = m_entries; data = entries[bucket].m_data;` and
`matchEntry(&entries[bucket], key)`), but keep `return &m_entries[bucket];` on
the member. The load then uses the CSE'd `bucket*8` already in a register.
Using the local for the return too gives 516 B (454 diffs). Operand order, nested
ifs, a named mask local and `m_entries + bucket` were inert. The out-of-line
0x0089CA10 in the same TU stays exact with the plain member form.

Source: game/GameEngine/Source/Common/BfmeStringMap0089CA10.cpp; handoff
targets/game/reverse/attempt_support/20261106-0089cef0-tab1024-find-entries-snapshot.md.
Untested hypothesis: the same lever may fix 0x0089CC80's +0x45 residue.

## A raw-address float operand schedules differently from a named one: fold the scale into one expression (2026-11-06)

Mismatch: Render2DClass::Add_Line (0x006E7530 435 B and 0x006E7750 446 B, VC7.1
`/DNDEBUG /MD /EHsc`). The bodies matched only while the half-width factor was
read as `oolen *= *(const float *)0x0107533c;` (a link blocker). With the 0.5f
literal (`__real@3f000000`) or a named `extern const float`, the `fld X` moved
above `lea edx` and the `fmul st(1)` moved above `push 6`: two adjacent swaps,
10 bytes.

Fix: `float oolen = WWMath::Inv_Sqrt(len2) * width * 0.5f;` as one expression
instead of `oolen = Inv_Sqrt(len2); oolen *= width; oolen *= 0.5f;`. EXACT for both
overloads; `/ 2.0f`, `corner_offset *= oolen`, and dropping the existing volatile
Y read were all 270+ bytes off. Measured only: the absolute-address operand and the
compound-assignment chain evidently give the scheduler different dependence or
cost inputs. When removing a raw-address cast perturbs scheduling, try reshaping
the expression that uses it before keeping the cast. Source:
game/Libraries/Source/WWVegas/WW3D2/Render2DClassAddLine.cpp.

## Assign a tagged pointer in the null test, then mask it in place, to keep one register through a virtual call (2026-11-06)

Mismatch: BfmeLookup1279::bfmeErase1279 (0x0089CC80, 617 B, VC7.1 `/O2 /DNDEBUG /MD`)
releases tagged object pointers (`value & ~1`) through a virtual call. Retail:
`mov ecx,[edi+0Ch]; test ecx,ecx; je; and ecx,0FFFFFFFEh; mov edx,[ecx]; call [edx+4]`.

- `((T *)(v & ~1u))->release();` evaluated the mask twice (`mov edx,ecx; and edx,~1;
  mov eax,[edx]; and ecx,~1; call [eax+4]`). Fix: mask once into a local:
  `T *value = (T *)(v & ~1u); value->release();`.
- For a slot tested first (`... && map->m_slot`), the test load went to EAX and was
  copied to ECX before the call (+2 B). Fix: `T *p; if (... && (p = (T *)map->m_slot) != 0)
  { p = (T *)((unsigned)p & ~1u); p->release(); }`. A separate `unsigned tagged` local
  inside the block was inert.

Measured: 636 B (with the entries-snapshot lever 621 B) to EXACT. Source:
game/GameEngine/Source/Common/BfmeStringMap0089CA10.cpp; handoff
targets/game/reverse/attempt_support/20261106-0089cc80-erase1279-tagged-release.md.

## Memberwise Coord3D copies and an accumulated length fix x87 load order and in-place scaling (2026-11-06)

Mismatch: Rva0016F150::method (0x0016F150, 352 B, VC7.1 `/O2 /DNDEBUG /MD`) builds a
step direction from a destination minus the object position (z cleared), takes a 2D
length for a step count, normalizes and scales by 10. Retail: `fld [edi]; mov eax,[edi];
fld [edi+4]; ...; fxch` (x loaded first), the y scale `fxch st(1); fmul st(1)` consuming
dy in place, and the 3D sum `faddp st(1)` reusing the 2D squares.

- Field-wise `dir.x = dest->x; ... dir.x -= pos.x` loaded y first; interleaving
  candidate/dir field copies fixed the loads but kept dy alive (`fld st(0); fmul st(2)`
  then `fstp st(1)`), and the extra 2 B pulled in loop-head alignment (`jmp` + padding,
  +14 B). Scalar `dy` locals rescheduled everything (candidate/dir slots swapped).
- Fix (from the BFME 2 donor of the same body, rva00344D60): two copy-constructed
  locals `MemberwiseCoord3D direction(*dest), candidate(*dest)` with a memberwise ctor,
  `direction.sub(pos)` over all three fields, then `direction.z = 0`, a
  `sqrt(x*x + y*y)` 2D length and `Normalize()` through `a = x*x; a += y*y; a += z*z`.
  A `sqrt(x*x+y*y+z*z)` 3D length, or the 2D `float a = x, b = y` spelling, each left
  the 2D sum as `fld st(1); fadd st(1)` and a dead `fstp st(1)`.

Measured: 93 diffs (bank 0.7358) to EXACT. Source:
game/GameEngine/Source/GameLogic/AI/Rva0016F150.cpp; sibling idiom
game/GameEngine/Source/GameLogic/AI/Rva0016EE00.cpp.

Second use (same day): Rva0016F4F0::method (0x0016F4F0, 243 B), blocked for weeks at
`fld st(0)` vs retail `fxch st(2)` (106 diffs, 30+ attempts), went to 17 diffs with the
same MemberwiseCoord3D copy/sub/Normalize/scale/add helpers, and to EXACT once the
accumulated length summed in retail's order (`a = z*z; a += y*y; a += x*x`). Its 50.0f
lives at a TU-local .rdata object (0x010977EC, three references, all in this body; the
`__real@42480000` COMDAT is elsewhere): a file-scope `static const float` kept the
literal's x87 schedule and emits a static symbol the verifier resolves by address, while
an `extern const float` loaded it differently (245 B, 93 diffs).
## x87 commutative operand order follows each field's first direct access, not source operand order (2026-11-06)

Mismatch: Pathfinder::buildGroundPath (0x003E6B80, 623 B, VC7.1 `/DNDEBUG /DWIN32 /MD /EHsc`).
Retail emits `fld [nextDir.x]; fmul st(3); fsubp st(1)` for the cross product
(+0x133) and `fld [offset.x]; fadd [adjusted.x]` for a final sum (+0x1E5). Ours emitted
`fxch`-shuffled forms and the swapped sum whatever operand order the source used.

Observed rule (single-function micro TUs plus the full TU): VC7.1 orders a commutative
x87 operation by when each field symbol is first accessed directly in the source. A
field written only through an inline member function (`Coord3D::set/add/scale`) is not
"seen" until the inliner runs. The operand seen later is loaded first. Fix: build the
summed direction as `Coord3D dir; dir.set(&prevDir); dir.add(&nextDir);` and the offset
with `offset.set(&dir); offset.scale(scale); offset.scale(width + width);`, instead of
scalar field writes. With the scalar sum, all four operand orders gave the fxch form.
`lenSq = dir.x*dir.x; lenSq += dir.y*dir.y;` keeps it exact. The single expression
costs 4 B. Source: game/GameEngine/Source/GameLogic/AI/PathfinderBuildGroundPath.cpp;
handoff targets/game/reverse/attempt_support/20261106-003e6b80-buildgroundpath-field-first-access.md.
Hypothesis about the mechanism only; tested on this body.
## By-value iterator with a user-declared copy constructor flips the EH epilogue tie (2026-11-07)

Mismatch: audio cache lookup (0x00693B90, 525 B, VC7.1 `/O2 /Ob2 /EHsc /MD`, STLport). The
only residue was 4 bytes in the EH epilogue. Retail emits `pop ebp; mov fs:[0],ecx; pop ebx`;
ours emitted `pop ebp; pop ebx; mov fs:[0],ecx`.

Fix: model the list with an `iterator` that has a user-declared copy constructor, as
STLport's `_List_iterator` has. Pass it by value into the `__forceinline` `insert(iterator,
const T&)` and `erase(iterator)` on the hit path. In a testbed the epilogue order followed only
that copy constructor:

| Iterator passed by value | Epilogue order |
|---|---|
| plain struct | ours |
| struct with a base class | ours |
| aggregate | ours |
| plain struct with a copy constructor | retail |
| based struct with a copy constructor | retail |

The instruction stream was otherwise identical. Retail's two epilogue orders are roughly
50/50 overall, so the order alone does not tell you which source shape produced it.
Hypothesis only: the scheduler sinks the `fs` store and two orders tie; the copy-constructed
temporary changes the IR order that breaks the tie.

Source: game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioCacheReadAudioFile00694230.cpp.
Handoff: targets/game/reverse/attempt_support/20261107-00693b90-iterator-copy-ctor-epilogue.md.
## Member-order float stores flip a CSE-temp/local slot tie (2026-11-07)

Mismatch: Gen0000D33C ctor (0x004354F0, 517 B, VC7.1 `/O2 /Ob2 /EHsc /MD`, STLport). The
scheduled instruction stream was identical, but two frame slots were swapped: the CSE temp
for `(float)m_20` and the `halfTextWidth` local. About 40 earlier spellings kept the same 14
differences.

Fix: assign the float members in declaration order (`m_30, m_48, m_4c, m_50, m_54, m_58, ...`).
The bank's order (`m_4c, m_48, m_58, m_50, m_54, m_30`) kept the swap, even with the same
locals (`rowBottom`, `halfTextWidth`, `earlierRowWidth`). `m_58 = height;` must follow
`m_54`; moving it earlier gave 61 differences. Only the slot tie-break flipped. Measured on
this body only.

Source: game/GameEngine/Source/Common/Gen0000D33CCtor004354F0.cpp.
Handoff: targets/game/reverse/attempt_support/20261107-004354f0-member-order-floats.md.

## An inline BitFlags kind test, not an open-coded mask, flips a reload pair after a loop (2026-11-07)

Mismatch: radar object-list renderer (0x006C43F0, 1296 B, VC7.1 `/DNDEBUG /DWIN32 /MD /EHsc
/D_STLP_USE_STATIC_LIB`, STLport node allocator). The only residue was 4 bytes at +0x394,
the two reloads right after the first circle loop exits. Retail loads `mov edi,[esp+24h]`
(`longest`) and then `mov ebx,[esp+30h]` (`yDoubled`); the bank had the opposite order.
More than 200 local spellings changed nothing: declaration order, loop forms, scopes, named
temporaries and identity-inline wrappers.

Fix: both ThingTemplate kind tests were open-coded word masks, `*(unsigned*)(tmpl+0xD4) &
0x00800000` and `*(unsigned*)(tmpl+0xD0) & 0x02000000`. Write them instead as Zero Hour's
inline `isKindOf` chain, `BitFlags<192>::test -> bitset::test`, through a view with
`m_kindof` at +0xC8 (bits 119 and 89). The test instructions are the same bytes; only the
reload order after the loop changes. Each test alone is also enough.

Deletion bisection showed the order depends on context elsewhere in the function: removing
the whitening branch, the four-pixel branch, the skip block, or only the
`getRadarPriority()` term each flipped it. Hypothesis: the inline chain adds IR temporaries
that renumber the allocator's tie-break; the cause is not measured. This is the same family
as "An accessor the front end can inline is not a cast" above.

Source: game/GameEngineDevice/Source/W3DDevice/Common/System/W3DRadar_renderObjectList.cpp.
Handoff: targets/game/reverse/attempt_support/20261107-006c43f0-kindof-bitflags-reload-order.md.

## Raw-pointer begin()/end() through a range temporary re-read the base at the back-edge (2026-11-09)

Retail 0x00892FD0 (71 B, Apt entry scan) loads the entry base once before the guard, forms
the end with `mov edx,eax / add edx,esi` (count*8 kept in ESI), and re-reads `[ecx+8]` at
the loop back-edge. No store or call is in the loop.

Measured, VC7.1 `/O2 /DNDEBUG /DWIN32 /MD /EHsc`:

| Source | Result |
|---|---|
| `for (E *p = m_entries; p != m_entries + m_count; ++p)`, a one-word iterator class, or `end()` spelled inline | 54 B: the whole end is hoisted, `lea edx,[eax+edx*8]`, no reload |
| `volatile` base member | 71 B, reload present, but the guard end is `lea edx,[esi+eax]` (21 diffs) |
| loop variable is a multi-word iterator object (`cur,first,last` or `cur,last`), `end()` builds one per pass | 71 B, right shape, EAX/EDX exchanged (11 diffs): the end temporary takes EAX, the cursor EDX |
| same, `end()` as `begin() + size` | 71 B, cursor in EAX but count*8 in EDX and the end in ESI (14 diffs) |
| dead `bool` range checks with `&&` inside `operator!=` / `operator*` | back to 54 B (hoisted) |
| **`E *begin() { return range().begin(); }`, `E *end() { return range().end(); }`, `Range range() { return Range(m_entries, m_entries + m_count); }`, loop variable a raw `E *`** | **71 B exact** |

Minimal transformation: keep the cursor a plain pointer and make `begin()`/`end()` read
their pointer out of a two-pointer range temporary rebuilt on each call. Observed effect:
the per-pass aggregate keeps the end from being hoisted as one expression (only count*8
survives as a CSE from the guard), and the plain cursor takes EAX ahead of the block-local
end temporary. A third field in the range, or reading `range().first`/`.last` from the loop
directly without the pointer-returning accessors, gives the exchanged 11-diff form.
Hypothesis, not measured: the multi-word aggregate is scalar-replaced after the pass that
hoists invariant expressions.

Second body, 0x00896390 (214 B, same flags, handle vector at tracker+4), landed with the
same range temporary plus three further measured steps:

- Retail's guard there is `mov esi,edx / lea eax,[esi+eax*4]` and the loop reloads the count
  (`mov edi,[ecx] / shl edi,2`) instead of sharing a guard `shl`. Writing the loop directly in
  the member (`for (it = v.begin(); it != v.end(); ++it) if (...) return; v.push_back(x);`)
  gives that; the same loop inside an inlined `contains()` returning bool shares count*4
  between guard and loop (211 B, 50 diffs).
- The released handle's `dec [eax] / cmp [eax],0` (and load/dec/store on the found path) needs
  the decrement read back through a value-returning helper, `if (p && dec(p) == 0) delete p;`
  with `static unsigned dec(unsigned *c) { return --*c; }`. `--*p == 0` in place is 209 B.
- The last residue was an ESI/EDI exchange between the searched pointer and count*4 (9 diffs).
  Comparing through the handle's inline accessor on BOTH sides, `it->get() == x.get()`, is
  exact; `it->m_obj == x.m_obj`, `operator==`, or get() on one side only keep the exchange.
  Reading the count through a by-value `size()` also puts the pointer in ESI but turns the
  shift into `mov eax,[ecx] / lea edi,[eax*4]` (215 B).

Third body, 0x00895790 (287 B, update-or-append on the 0x00892FD0 table), is exact with the
same range temporary and the loop directly in the member. Its own measured steps:

- Counted-string equality inlined as `length() == o.length() && ...` compares the two
  `unsigned short` lengths 16-bit (`mov cx,[esi+2] / cmp cx,word [esp+0x10]`, 296 B) even with
  an `int length()` accessor. Passing both lengths as `int` parameters of a static inline
  helper, `equal(a, length(), b, o.length())`, keeps retail's `movzx` and 32-bit compare.
- `if (--m_data->m_refCount == 0) release(m_data);` reloads the data pointer between
  `dec word [eax]` and `cmp word [eax],0` (4 B long). A local, `Data *d = m_data;
  if (--d->m_refCount == 0) release(d);`, is exact.

Still untested: 0x008941A0, which shows the same back-edge tail.

Sources: game/Libraries/Source/Apt/Rva00893020KeyPairChecks.cpp,
game/GameEngine/Source/Common/Rva00896470RefHolderSubmit.cpp. Donor lead: Open-BFME-2
67a8a17e42 `Bfme5ThirtyFour.cpp` `PlaybackRange`.

## An in-class noinline member gives the caller its side-effect summary but not its register summary (2026-11-10)

Retail 0x00088480 (1019 B, MapObject ambient audio) reads a local reference's pointer
(`alternate.m_ptr`, address escaped to `operator=` and a constructor) into EDI, calls the
30-byte ready test 0x000874E0 on another object, and then uses EDI again without a reload:
`mov edi,[esp+18] ... call ready ... cmp edi,ebp / mov ecx,edi / call ready`. The same
register then carries the value into the inlined destructor at the tail.

Measured, VC7.1 `/O2 /DNDEBUG /MD /EHsc`, same body, only the ready test's declaration varied:

| Ready test as seen by the caller's TU | Result |
|---|---|
| declared only (`int bfmeReady() const;`) | pointer re-read from memory after each call, tests `cmp [esp+18],ebp`; 591-606 diffs |
| defined out of line in the TU before the caller (`__declspec(noinline) int C::bfmeReady() const {...}`) | no reload, but the pointer lives in EDX across the call and the zero register moves to EBX; 703 diffs |
| **defined in the class body with `__declspec(noinline)`** | **no reload, pointer in callee-saved EDI, zero register EBP: exact** |

Minimal transformation: give the callee's class an in-class (COMDAT) definition marked
`__declspec(noinline)` instead of a bare declaration. Observed effect: the caller knows the
call writes no memory, so an address-taken local survives it in a register, yet the call is
still treated as clobbering EAX/ECX/EDX. Hypothesis, not measured further: for a COMDAT copy
the compiler trusts the body's semantics but not this TU's code generation for it, while for
a strong definition it also reuses the callee's actual register usage. Signature in retail:
a value cached in a callee-saved register across a call to a small leaf that every other
call in the function would force to reload.

A local register copy (`T *alt = ref.m_ptr;`) imitates the no-reload part (203 diffs) but
also removes retail's reloads after the calls that do write memory; prefer the declaration
lever when retail reloads after some calls and not others.

Source: `game/GameEngineDevice/Source/W3DDevice/GameClient/MapObjectAmbientAudio00088480.cpp`;
evidence `targets/game/reverse/identity_evidence/00088480-mapobject-ambient-audio.md`.

### Delay a subobject reference until its call (MSVC 7.1)

In ThingTemplate::findArmorTemplateSet, forming the receiver+0x310 vector
reference before the cache lookup made MSVC emit two early LEAs and a71-byte
body. Forming it directly in the slow-path call retained the receiver in EDI
and delayed its ADD until the miss path, reproducing all73 retail bytes.
Measured with this TU's `/DNDEBUG /DWIN32 /MD /EHsc` STLport context, including
its existing include flags. This is an observed lifetime/code-shape effect,
not a general guarantee that moving every reference delays address formation.
Replacing the original generic call also required an explicit instantiation
to preserve the other ledgered template emissions. Evidence:
`targets/game/reverse/attempt_support/20261110-armor-finder-provider.md`;
source `game/GameEngine/Source/Common/Thing/ThingTemplate.cpp`.

### Empty tag forwarded through an opaque call (2026-11-11)

ExperienceLevel::operator= (701B, MSVC7.1 `/O2 /DNDEBUG /DWIN32 /MD
/D_STLP_USE_STATIC_LIB /EHsc`, existing WWLib/STLport includes) gained a
byte-store when a force-inline vector overflow adapter forwarded its
value-initialized `__false_type` argument to a recorded native thunk.
Ignoring the unused incoming tag and passing a separately default-initialized
`__false_type nativeTag;` removed the store and restored all701 bytes and13
relocation positions. The native helper does not inspect tag content; this
is an empty-tag forwarding observation, not permission to pass uninitialized
value-bearing objects. Evidence: `targets/game/reverse/attempt_support/20261111-experiencelevel-helper-bindings.md`.

### Constructor emission suppression can require state-map repinning (2026-11-11)

GiantBirdGuardMachineCtor.cpp, pinned MSVC7.1 `/O2 /DNDEBUG /MD /EHsc`,
stringinline header: `__forceinline` alone retained a wrong64B constructor
COMDAT. `__declspec(dllimport) __forceinline` removed it with no __imp_
reference and retained the429B parent, but renumbered four equal cleanup
actions. Use `eh_state_pins.py --fix`, not byte-only label selection: native
states1..4 uniquely proved the new labels, and the complete5/5 gate passes.
Both the parent instructions/relocations and all unwind-action signatures
remain identical. Evidence: `targets/game/reverse/attempt_support/20261111-giantbird-constructor-eh-repair.md`.

### Hand-stored destructor vftable goes in the outer body, not the inlined middle (2026-11-11)

0x008B2DF0 (`??1Rva008B2DF0TailBase@@UAE@XZ`, 97 B,
game/GameEngine/Source/Common/Rva008B2DF0Destructor.cpp, VC7.1 `/EHsc`):
retiring the middle class's unrecorded vftable name made it
`__declspec(novtable)` with a hand store of the recorded name. Measured: as
the first statement of the `__forceinline` middle destructor, the store came
after `push ebx / push ebx / mov [esp+0x1c],1` (the EH state change into the
middle body); retail stores before it. Moving the store to the end of the
novtable outer destructor's body (after its two clears) restored 97/97. The
compiler's automatic vptr store precedes the state change; a body statement
of the inlined destructor follows it.

### Explicit storage can forward a differently named small return handle (2026-11-11)

For BfmeConv1347.cpp's two43B wrappers, VC7.1 default `/O2 /GR- /EHsc-`,
copying a differently named four-byte returned handle or casting the member
pointer's return type introduced a temporary and copy-back. A force-inline
constructor on the existing result type, calling the real provider through
a member-pointer union with a void return and explicit output pointer,
then `return Result(provider,a,b)`, forwards the caller's original result
storage directly. Both43B bodies and relocations match; all five provider
rows pass together. This was measured only for these witnessed ECX plus
stack-output/row/column ABIs, not arbitrary nontrivial return types.
Evidence: `targets/game/reverse/attempt_support/20261111-counted-handle-result-forwarding.md`.

### STLport configuration decides which container COMDAT copy the link keeps (2026-11-11)

Not a body-shape lever: a translation unit's `// cl:` STLport configuration
changes the bytes of every container instantiation it emits, while its own
matched rows often stay byte-identical. When such a TU is the first emitter of
a name in link order, the census keeps its non-retail copy (`losers` /
`wrong_selected` rows). Three settings were measured, VC7.1 `/O2 /MD /EHsc`:

- Without `/D_STLP_USE_STATIC_LIB`, allocator calls become
  `call [__imp_?allocate@?$__node_alloc...]` / `__imp_...__new_alloc...`;
  retail never imports STLport.
- Zero Hour's `Common/STLTypedefs.h` defines `_STLP_USE_NEWALLOC`, so a TU
  reaching it through the ZH include paths calls `??2`/`??3` directly. Most
  retail copies bucket through `__node_alloc::_M_allocate`/`_M_deallocate` for
  n <= 0x80. `/DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc`
  ahead of the ZH paths selects the node allocator. Retail mixes the two:
  e.g. the `_Vector_base<AsciiString>` dtor most ZH-path TUs emit is a
  `__new_alloc` body, and `_Deque_base<SightingInfo*>::_M_destroy_nodes`
  (0x0063B530) is too.
- Without `/D_STLP_NO_EXCEPTIONS`, `_M_insert_overflow`, `list::insert`, tree
  `_M_copy` and similar carry an EH frame and `__CxxThrowException@8`.

Method that landed 4337cb866e, d500a906df, 6091aacf5d, a50b6d87c1,
55eb287e85, 92b67b3cfc and the follow-up: rebuild the candidate TUs with and
without the change. Compare every external COMDAT's `link_census.RetailTruth`
verdict and keep only TUs whose rows all still match and where no copy goes
from retail to anything else or from unknown to wrong. A copy that is no
longer emitted is not a regression. Each change also emits allocator helpers
the TU previously imported. About 5-10% of trial TUs regress byte matches
(funclet `$L` renumbering, EH-heavy bodies) and others lose a retail copy
because retail used the other allocator for that container. Never apply a flag
blanket-wide. Renumbered cleanup-funclet labels in kept TUs go through
`eh_state_pins.py --source F --fix`.

### Explicit scalar-delete wrapper instead of an inline complete destructor

When a synthesized deleting destructor calls an unresolved class-name cleanup,
inlining a replacement complete destructor can add a vptr store absent from
retail. For the 30-byte BfmeHolderCU wrapper at 0x005DD340, an explicit
address-derived thiscall method calls the existing qualified cleanup, conditionally
calls global delete for flags & 1, and returns this. VC7.1 /O2 /GR- /DNDEBUG /MD
/EHsc emits the exact scalar-wrapper body without another vtable or complete
destructor. The ledger keeps the independently proven wrapper identity with an
object-symbol implementation view. This is measured only for this wrapper;
verify each sibling's identity, full bytes, flags ABI and cleanup relocation.
See `targets/game/reverse/attempt_support/20261111-explicit-scalar-wrapper.md`.

### HRESULT lookup switches: return-group order is observable

In the four Summer 2003 DXErr9 lookup TUs under
`game/Libraries/Source/DirectX/`, MSVC 13.10.3077 with
`/O1 /G6 /MT /DNDEBUG` reproduces the older 13.0 archive's switches.
For the name switches, grouping target-proven cases by their native immediate
literal-return instruction and ordering those groups by that instruction's
offset removed 40/50 differing direct-branch bytes without changing the extent.
This is a measured reconstruction order, not proof of the original source order.
For the descriptions, changing the two `Invalid flags` / `Invalid group` aliases
from grouped labels to separate identical returns selected the native shared
tails and removed six extra bytes. Reordering the D3DRM description groups fixed
ten literal misbindings that an instruction comparison with copied DIR32 sites
had hidden. Do not accept the masked comparison: verify the exact literal at
every pointer site and every embedded jump-table label through the normal gate.
Only these four switches were tested; see
`targets/game/reverse/identity_evidence/dxerr9-summer2003-source.md` and its
reproducible attempt-support evidence.

### Canonical global pointer: preserve a volatile load before the local view

`BfmeTimerAZTick.cpp` reads the weather singleton through a volatile pointer
lvalue before saving `this`; that read ordering is part of its matched
108-byte body at RVA 0x006E1670. Its old declaration used the private
`BfmeModeGF *g_bfmeModeGF` spelling, while the existing data owner declares
`RetailGlobalWeatherSystem *TheGlobalWeatherSystem` at VA 0x012F0FE0.

When binding the consumer to that owner, qualify the canonical pointer
lvalue first with
`static_cast<RetailGlobalWeatherSystem *volatile &>(TheGlobalWeatherSystem)`,
then convert the loaded pointer value to the existing local `BfmeModeGF *`
view. This retains the volatile load without accessing the pointer cell
through an unrelated pointer-reference type. Taking the address of an
already converted pointer value is ill-formed; a value conversion alone
would discard the original volatile access.

With MSVC 13.10.3077 and this TU's `/O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD`
settings, all 108 bytes and the complete ordered non-debug COFF section
and relocation graph are unchanged except for the global symbol binding.
This is a measured preservation of the existing solution, not a new
claim about the original class layout or a general instruction-order rule.
See `targets/game/reverse/identity_evidence/20261115-twenty-singleton-consumers.md`.

### Typed global adoption can shift ambiguous cleanup-label pins

In `game/Libraries/Source/EA/Apt/ArrayProperties008BA0B0.cpp`, declaring the
existing fallback cell as `AptValue *g_bfmeFallbackDB` and retaining its
explicit conversion to `void *` shifted the twelve cleanup-label hints by
two. An implicit return conversion shifted them by one. The native reader
refused both variants because multiple cleanup bodies were identical.

Keep the explicit pointer-value conversion and remove the TU's unused
`void *Rva00897640(unsigned);` declaration. This retained every original
cleanup anchor, all consumer bytes and the whole ordered non-debug section
and relocation graph. The main jump-table label names can differ, but their
actual section/offset targets remain identical. No dummy declaration, pin
edit, alias or verifier exception is needed.

Measured only for this TU with MSVC 13.10.3077 and
`/O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc`; do not infer a general formula
for the compiler's internal numbering. See task 48 in
`targets/game/reverse/identity_evidence/20261115-eighty-singleton-consumers-3.md`.

### Merging singleton aliases can eliminate a required reload

`ActiveBody_attemptDamage.cpp` used TheBfmeGameLogic for the last-damage local
and TheGameLogic elsewhere, although both name VA 0x012F0898. A straight
canonical-name merge kept the extent but reused the frame-comparison load
and changed the saved-register allocation. At the proven reload site, use
`GameLogic *logic = static_cast<GameLogic *volatile &>(TheGameLogic);`.
This qualifies the canonical pointer lvalue, then loads its value into the
existing local. It adds neither a second datum nor an unrelated pointer view.

With MSVC 13.10.3077, `/DNDEBUG /MD /EHsc` and this TU's WWLib include, this
retains the complete 1,803-byte body and ordered non-debug section/relocation
graph; the standard provider/consumer gate passes. Apply only where retail
and the old source establish the separate load. See task 76 in
`targets/game/reverse/identity_evidence/20261115-eighty-singleton-consumers-4.md`.


### Preserve the coordinate receiver when expanding inline zero stores

In `AIMoveAndEvacuateStateCtorThunk.cpp` (retail 0x0017FD10, 57 bytes), replacing `m_origin.zero()` with direct `m_origin.x/y/z = 0.0f` stores moves all three coordinate stores ahead of the constructor vptr store. With the existing canonical POD Coord3D header, bind `Coord3D *const position = &m_origin` and perform the same three stores through `position`: the native vptr-before-coordinate order returns, and the normal scoped gate passes all 57 bytes and relocations. Measured with the BFME 1 default MSVC 13.10.3077, existing `/DNDEBUG /MD /EHsc` TU flags and original includes; no flag changes. The changed receiver expression is observed; alias-analysis scheduling is an explanation, not a general compiler guarantee. Evidence: `targets/game/reverse/identity_evidence/20261115-queue21-task02.md`.

## Avoid an unused incompatible inline-member COMDAT in legacy GameAudio

MSVC7.1, unchanged GameAudio.cpp release/STLport flags: its legacy isEmpty inline tests the first character, but also emits an unreferenced22B shared member copy which conflicts with the canonical Base length predicate. Replacing the two uses with the existing str()[0] ==0 API emits identical inline code while dropping only that unreferenced copy. Direct Base forwarding changed a47B body to52B; a static helper added a body; a raw logical expression moved the return block. The successful public index test preserves all1005 other ordinary runtime sections and3,030 ledger rows. See targets/game/reverse/identity_evidence/20261116-gameaudio-unused-isempty.md. This observed effect is specific to that legacy header and compiler context; do not substitute character emptiness for canonical Base length semantics generally.


### VC7.1: exact CRT callback identifiers without outlined storage helpers

In the weather ctor and matching array dtor, manually spelling the already
decorated `??_L`/`??_M` CRT names in a direct stdcall declaration produced an
extra `@20`/`@16` linker suffix. A force-inline storage destructor alone also
left an unwanted16B outlined COMDAT. Neither was a valid repair.

An address-only C-linkage declaration with cdecl spelling, invoked through
the actual stdcall function-pointer type, retains the exact CRT linker name
and callee stack cleanup. `__declspec(dllimport) __forceinline` on the local
storage constructor/destructor suppresses the outlined helper and leaves no
helper import. This reuses the established imported-inline technique from
17658e39a3; plain forceinline did not suffice.

VC7.1, original `/DNDEBUG /MD /EHsc /O2`, private controls and separate ordinary
objects: two consumers retain313B/three rows, complete object inventories
match under only the original-address-proven callback-to-ILT spellings,
and1045/1045 provider/consumer rows pass with52 DIR32 references. Physical
80B parent layouts and the40B storage at+0x28 are independently checked.
This is target-specific ABI/linker spelling, not a general C++ declaration
rule or a new claim about the original array element class.

See `targets/game/reverse/identity_evidence/20261116-fivehundred-adoption-50.md`.
Native ownership-record retirements and the one EH-locator update are part
of the same verified repair. No linked-byte total or runtime fix is inferred.


### Identical enum prerequisite during existing-header adoption (VC7.1)

Including game_logic_dispatch.h while retaining a local NameKeyType definition
fails with C2011 before a layout or byte comparison is possible. When both
definitions have exactly identical enumerator tokens, remove the local duplicate
and place the existing header include at its declaration site. Earlier enum uses
then retain visibility. Do not consolidate differing values or nested definitions.
The measured effect is successful compilation with identical complete runtime
objects, not changed code generation. Original flags remain unchanged. Tasks
354-393 retain 40 source rows; evidence: identity_evidence/20261116-fivehundred-adoption-68.md
and identity_evidence/20261116-fivehundred-adoption-69.md under targets/game/reverse/.
The method-only class facade does not establish a complete retail object size.

### Existing vector component names with a member prefix (VC7.1)

The two ctor-thunk views in tasks 346-349 used m_x/m_y/m_z/m_w, while the
existing canonical Vector3/Vector4 headers use X/Y/Z/W. Exact native float
offsets and widths, class key, size, bases and virtual state were checked first;
receiver-specific compiler diagnostics bound each token change. Removing only
the m_ prefix and adopting the existing component spelling preserves all runtime
sections, relocations and retained rows under the original flags. This is not a
general position-based rename. Evidence: targets/game/reverse/identity_evidence/
20261116-fivehundred-adoption-63.md and 20261116-fivehundred-adoption-64.md.


### VC7.1: store an owned vptr before activating a local destructor guard

A manual store in a novtable EH destructor body moved after the EH-state write. A local guard constructor that first saves this and then stores the existing owned vptr retains the73-byte primary sequence. Preserve the real guard destructor body for unwind; importing it leaves an invalid helper import. Only its always-inlined constructor uses dllimport plus forceinline suppression. Review the changed LEA-to-local-cleanup unwind path and all other retained sections, SafeSEH and COMDAT mappings, emitted helpers and provider/consumer gates. This is specific to MSVC13.10 EHsc/O2 and the observed opaque prefix, not a recovered full-class ABI. See targets/game/reverse/attempt_support/20261119-next500-1927-particle-vtable-binding.md.

### VC7.1: a TU-local out-of-line `~StringBase();` moves `??1AsciiString`'s jmp target (2026-12-01)

Symptom: the TU's own `??1AsciiString@@QAE@XZ` COMDAT copy (object_facts digest
962200cd5d8e) is judged "wrong" against retail 0x0005EE90 (`e9 ab8a8200`, a bare
`jmp 0x00887940`), while every other AsciiString copy in the same object
(`??0AsciiString@PBD`, `?str`, `??0` default) is retail. The body is five bytes
either way and the byte gate passes after relocation masking, so only the
relocation's target shows it.

Cause: the TU carries its own `template <class T> class StringBase` with
`~StringBase();` declared out of line and no `releaseBuffer` member at all, so
`inline ~AsciiString() {}` folds onto `jmp ??1?$StringBase@D@@AAE@XZ`
(0x0005E490) instead of retail's `jmp ?releaseBuffer@?$StringBase@D@@AAEXXZ`.

Lever (TU-local, two lines): inside that local StringBase, declare
`void releaseBuffer();` in the **private** section and give the base destructor
the inline body `~StringBase() { releaseBuffer(); }`. The empty derived dtor then
folds onto retail's `jmp releaseBuffer`, and the base dtor COMDAT is emitted as
the same jmp (retail's 0x0005E490 is identical to 0x0005EE90). Access digit is
part of the identity: a `public` `releaseBuffer` mangles `QAE`, which no ledger
row owns, and the gate then fails with `unresolved ?releaseBuffer@?$StringBase@D@@QAEXXZ`
even though every byte still matches. The canonical header
`game/Libraries/Source/WWVegas/WWLib/string_base.h` already spells exactly this.

Measured on 11 TUs in the `??1AsciiString` definer set (census bae96e9c26), e.g.
`game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/SkirmishPreferencesUserNameRemove.cpp`:
`./build.sh` Functions OK 1/1 both before and after, object_facts
`??1AsciiString` wrong -> retail, `??1UnicodeString` wrong -> retail in
`GameState_findNextSaveFilename.cpp`. An *include-order* fix does not help these
units: none of the 95 wrong definers puts `campaignmanagerascii` ahead of
`zhcanonascii`; the 29 units that do compile against the vendored Zero Hour
standalone `AsciiString` are a separate case.

### VC7.1: `/Ob0` also moves `??1AsciiString`'s jmp target (2026-12-01)

Symptom, same as the entry above (object_facts digest 962200cd5d8e for
`??1AsciiString@@QAE@XZ`, retail 0x0005EE90), but the TU already includes the
canonical `game/Libraries/Source/WWVegas/WWLib/ascii_string.h` -- so the header
is not the cause. A `/Ob0` on the `// cl:` line is: with inlining off, MSVC emits
the empty inline `~AsciiString() {}` as `jmp ??1?$StringBase@D@@AAE@XZ` and emits
the base destructor body separately, where retail (built with inlining on) folds
both onto `jmp ?releaseBuffer@?$StringBase@D@@AAEXXZ`.

Lever: drop `/Ob0` (it is not what fixes these two bodies -- they are
constructors and free functions that do not depend on inlining). Measured on
`game/GameEngine/Source/Common/Rva00770E70Ctor.cpp`,
`Rva002D8590Ctor.cpp` and `Gen002EADF0Forward.cpp`: `./build.sh` Functions OK
1/1, 2/2 and 1/1 respectively both before and after, and object_facts takes
`??1AsciiString` and `??1?$StringBase@D@@` from wrong to retail in all three.
Do not drop `/Ob0` blindly: it is often on the `// cl:` line because a specific
body's shape needs it, so re-run the scoped gate on the TU and re-check the
copy's verdict.

## An inlined accessor's spelling moves an unrelated temporary's register (2026-11-30)

Retail 0x00391C40 (2,323 bytes, `GameLogic::DoXfer`) walks the control-bar `hash_map` with an inlined STLport `_Hashtable_iterator::_M_skip_to_next`. Retail keeps the bucket `_M_start` temporary in EAX, so the spilled key is reloaded after the `sub`. The bank put it in ECX, leaving 10 diffs. Thirty-odd logged attempts on the loop itself did not move it.

Measured with VC7.1 (`/DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB`). The only change was the unit's explicit `StringBase<char>::str()` specialization, which the body inlines elsewhere:

| `str()` spelling | `str` bytes | Walk register | Result |
|---|---|---|---|
| `text = peek(); if (!m_data) text = &TheNullChr; return text;` | retail's | ECX | 10 diffs |
| `if (m_data) return peek(); return &TheNullChr;` | retail's (identical) | EAX | **EXACT** |

Isolation method:
1. A retail scan found a matched sibling, the for_each body 0x00462540, that reloads a spilled key the way retail does here.
2. A mini copy of the loop compiled inside that sibling's unit reproduced retail. The same copy in the bank's unit did not.
3. Swapping only the `str()` spelling between the two units moved the register.

Observed effect: the accessor's own bytes are identical either way, but its IL shape changes the allocator's state for an unrelated block of the same function. Hypothesis, not measured further: the if-converted form leaves a different live range or temporary numbering behind it.

Signature: a register-phase residue that survives every rewrite of the block itself. Try the spellings of inline helpers the function uses elsewhere, and A/B the block inside a matched sibling unit to see whether the unit's context is the cause.

Source: `targets/game/reverse/attempts/0x00391c40.cpp` (banked exact; landing blocked on a pin, `targets/game/reverse/attempt_support/20261130-00391c40-doxfer-begin-pin.md`).

## Native `OVERRIDE<ThingTemplate>` reads fix callee-saved register assignment (2026-11-30)

Retail 0x00390400 (439 bytes, `GameLogic::xferObjectTOC`) keeps constant 1 in EBX, `this` in EBP and the zero/loop pointer in EDI. The bank read each object's template with a hand-written override walk against a declared-only `Overridable::getFinalOverride`. It got `this` in EBX and zero in EBP, with 440/442 bytes and 308 diffs.

Lever: read the template the Zero Hour way. Use `Thing::getTemplate()` returning the native `OVERRIDE<ThingTemplate>`, with `Overridable::getFinalOverride` defined inline and recursive in the unit, as Zero Hour's `Override.h` does. The instruction shape stays the same, but the three callee-saved registers take retail's assignment. Measured result: EXACT at 439/439 under VC7.1 `/O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB`.

Source: `game/GameEngine/Source/GameLogic/System/GameLogicObjectTOCXfer.cpp` (landed 2026-11-30).

## A user-declared empty derived destructor suppresses a wrong 5-byte COMDAT (2026-12-02)

Symptom: a mini-TU that only exists for a constructor gives the census a `wrong`
copy of the class's complete-object destructor, e.g.
`??1BackAwayAndCowerStateMachine@@UAE@XZ` as a 5-byte `jmp ??1StateMachine` while
retail's (reproduced in
`game/GameEngine/Source/GameLogic/AI/AttackStateMachineDeletingDestructors.cpp`)
is the 11-byte body with the vftable store. Two spellings move it:

1. `virtual ~StateMachine();` under `public:` in the mini-TU's private view mangles
   the base call `??1StateMachine@@UAE@XZ`; retail's StateMachine destructor is
   *protected* (`??1StateMachine@@MAE@XZ`, ILT-oracle confirmed for
   `AttackContesterStateMachine`). Spelling the base view `protected:` alone
   changes only the relocation label, and `link_check` loses its
   `unresolved ??1StateMachine@@UAE@XZ` line.
2. Declaring the derived destructor `virtual ~X() {}` (empty, user-declared)
   makes MSVC emit retail's 11-byte shape: `mov dword ptr [ecx], offset
   ??_7X@@6B@; jmp ??1StateMachine@@MAE@XZ`. Left *implicit* the same class emits
   the 5-byte `jmp` instead -- different body, same name, so the census counts a
   duplicate.

Measured (VC7.1, `/DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline`):
`BackAwayAndCowerStateMachineCtor.cpp`, `AttackMeleeStateMachineCtor.cpp`,
`AttackFireWhileMovingMachineCtor.cpp` and `AttackFireWhileChargingMachineCtor.cpp`
each keep every ledger row (`./build.sh` 3/3, 8/8, 5/5, 2/2) and their
`??1<X>@@UAE@XZ` copy becomes byte-and-relocation identical to the retail-proven
one (census COMDAT digests 74b53c2060a1, 13575e2eec3e, fa3f89b7aca9,
c60bd7112317), retiring four duplicate families.

Do not *declare-without-defining* the derived destructor instead: it removes the
COMDAT but changes the constructor's unwind map, and the `?dup_` funclet rows of
that TU stopped matching (measured: `$L609` no longer held its funclet and two
other bodies tied). Adding the empty body is the neutral spelling.

## Match the retail provider's destructor *spelling*, not your own (2026-12-02)

The COMDAT family census (`??1X` / `??_GX` with one `retail` copy and one
`wrong` copy) is usually two TUs disagreeing about *how* a destructor is spelled,
and the two spellings MSVC turns into different bodies are:

| spelling in the wrong TU | what MSVC emits |
|---|---|
| no destructor at all (implicit) | 5-byte `jmp ??1<base>` -- no vptr store |
| `virtual ~X();` declared only | wrapper/jump *calls* the destructor out of line |
| `virtual ~X() {}` user-declared, empty | 11-byte `mov [ecx],offset vt; jmp ??1<base>`, and a `??_G` that skips the out-of-line call |

So read the retail-proven provider TU's spelling of the same member and copy
*that*: `DecalMeshClass_ctor.cpp` had `virtual ~DecalMeshClass(void) {}` where
retail (DecalMeshClassDeletingDestructor.cpp) declares it only -- switching to a
declaration made its `??_G` identical to retail's (digest 9eb15c014a49, 30 B).
`GenericObjectCreationNuggetConstructor.cpp` was the other way round: it declared
the destructor while retail (GenericObjectCreationNuggetDestructors.cpp) spells
`{}`, so the empty body made its `??_G` match d9caa195b961.
`OptionPreferences_ctor.cpp` had no destructor at all where retail's 11-byte body
in OptionsMenu.cpp sets the vtable first; adding `virtual ~OptionPreferences() {}`
matched 31118c5669f7.

Measured: three TUs, each kept every ledger row (`./build.sh` 1/1 three times),
and each emitted copy becomes digest-identical to the retail one. Do not assume
which direction: read the provider.

## A `friend` line lets a protected destructor stay protected while the wrapper still emits (2026-11-30)

Symptom: the ILT oracle says retail's class destructor is *protected*
(`??1X@@MAE@XZ`), so `tools/ilt_repair.py` wants to move the view's
`virtual ~X();` from `public:` to `protected:`, but the group dies with C2248 at
the scalar-deleting wrapper TU. That TU emits `??_GX` by *instantiating* the
class from a free function:

```cpp
void forceXDeletingDestructor() { X value; }
```

which needs an accessible destructor. `#define protected public` around the
class is the wrong bridge here: it would re-mangle the declaration back to
`@@UAE` and emit the wrong symbol. The neutral spelling is to write the
declaration at retail's access and make the wrapper a friend:

```cpp
class X
{
public:
    virtual ~X();
private:
    friend void forceXDeletingDestructor();
};
```

A friend declaration is not a member and emits nothing, so the 30-byte
`??_GX...@@MAEPAXI` wrapper body is byte-identical; only its decorated name
changes, which is what the ledger rename then records. Measured (VC7.1,
`/DNDEBUG /MD /EHsc`): `RainOfFireUpdateDeletingDestructor.cpp`,
`W3DBuffDrawDeletingDestructor.cpp` and
`AIAttackSwoopThenIdleStateMachineDeletingDestructor.cpp` each pass
`./build.sh` (11/11 rows across the six files of the family) with the wrapper,
the complete destructor and the two ILT pins renamed in place. Without the
friend line, `ilt_repair.py apply --kind tu-access` rejects all six groups.

The same C2248 also appears when the class's own *constructor* is explicitly
declared under a private label in the view (`AutoAbilityBehavior`,
`W3DRenderObjectSnapshot`): friend the wrapper there too, or the copy the row
owns cannot be instantiated.

## Declaring the destructor (with no body) deletes the implicit 5-byte copy (2026-12-02)

A third destructor spelling belongs in the table above: in a mini-TU whose class
never mentions its destructor, MSVC still emits `??1X@@UAE@XZ` (a 5-byte
`jmp ??1<base>`) because the class's vtable is emitted there. When retail's copy
is a *real* body somewhere else, writing `virtual ~X();` -- a declaration with no
definition -- removes this TU's COMDAT entirely and the link binds the retail one:

* `Rva00490350LinkedCtorAndWindowDtor.cpp` (`??1Rva00490A30@@UAE@XZ`, retail 316 B
  in Rva00490A30Destructor.cpp): its implicit copy had digest 8be2be0f5e32
  against the retail c16ec700fa92; after the declaration the object defines no
  `??1Rva00490A30` at all.
* `GameTextManager_ctor_Thunk.cpp` (`??1GameTextInterface@@UAE@XZ`): same, the
  wrong copy disappears and GameText.cpp's body is the only one left.

Both units kept every ledger row (`./build.sh` 5/5 and 2/2). Contrast the
AI-state-machine batch, where the *declare-only* spelling was the wrong choice
because there retail's copy is the 11-byte vptr-store body this TU must itself
emit; the decision rule is always "does retail's body live in another TU or in
this one".


## A FieldParse token slot verifies only if its literal is pinned, and the common tokens are already pinned elsewhere (2026-11-30)

`add_data_match` on a table whose token string is new to the ledger fails one
symbol at a time and names it:

```
+0x10: ??_C@_04PNFIKAAD@Icon?$AA@ has no retail address in the ledgers
```

Two rules decide the fix.  First, count the literal's standalone occurrences in
the retail image (`(?<![A-Za-z0-9_])TEXT\x00`, so `Icon` does not match
`IconSize`).  Exactly one occurrence means the pin is unambiguous: the slot's own
token VA, minus the 0x400000 image base, is the pin address (pins are RVAs,
slots are VAs).  `Icon` occurs once in the whole image, at VA 0x010ECFAC.

Second, if the complaint names a *common* token, do not pin it blind -- look in
`symbols.csv` first.  Earlier tables of this wave already pinned exactly those
literals, and their addresses are the addresses this table's slots hold, which
is itself positive evidence that the owner being claimed is the right one:
`Name` -> 0x0109C094, `Position` -> 0x01075380, `Faction` -> 0x0109C1BC (all for
the LivingWorld army move-to-block record at 0x010ECFF0).  Only genuinely new,
single-occurrence literals need a row.

The mangling has two spellings and the parser has to accept both:
`??_C@_06NMEBMDIN@Banner?$AA@` (hash fused into the length token) and
`??_C@_0BB@LFCCOEPB@PlayerControlled?$AA@` (separate 8-char hash field).  Split
at `@` and match the candidate against the table's own token strings.

Because the tool stops at the first missing symbol, drive it in a loop: run it,
parse the symbol, look up that token's slot in the table, append the pin, rerun.
Four pins took 0x010ECFF0 from refusal to `192 B at 0x010ECFF0 equal to retail,
22 relocation(s) on target`.

## A protected helper moved class-wide needs a pin at its own body, a friend in the stubs, and its declaration line to itself

An access-digit rename of a *member function* (not a destructor) is a
cross-TU rename: every TU that names the callee spells the access digit in the
mangled symbol, so the rename only links if each callee is pinned at its own
body address.  Leaving one unpinned shows up as
`FAIL ?update@... -> unresolved call(s): ?endPreparation@SpecialAbilityUpdate@@IAEXXZ`
and the fix is one `symbols.csv` row `<new name>,<body rva>`, not a source edit.
Six of them landed together this way (SpecialAbilityUpdate
validateSpecialObjects 0x002A68F0, createSpecialObject 0x002A7540,
endPreparation 0x002A7670, initLaser 0x002A7010, startFacing 0x002AA850, plus
the WeaponFireSpecialAbilityUpdate deleting dtor 0x0026D490 / complete dtor
0x0026D320).

Two shapes bite on the way, both in the *stub class views* the TUs carry:

- `edit_member` inserts the new access label before the whole *declaration
  statement*, so a view that puts several members on one line (`void a();void
  b();void c();`) moves all of them at once.  A member that retail keeps public
  then fails with `FAIL ?startPreparation@...` (its row still has the public
  spelling, its bytes are fine -- the symbol name is what changed).  Split that
  line first, or restore the innocent members under their own label right after.
- a view that calls the helper through a *base pointer from another stub class*
  (`SpecialAbilityUpdateInterface::update` doing `base->endPreparation()`) hits
  C2248 once the helper is protected.  One
  `friend class SpecialAbilityUpdateUpdateInterface002AA9D0;` in the base stub
  fixes it without touching a header -- the same lever as the destructor case
  above, and it never changes a byte.

A name whose every view is an uneditable many-member line
(`?isWithinAbilityAbortRange@SpecialAbilityUpdate@@QAE_NXZ` 0x002A65C0, 18
naming files) is a *declaration-shape* wall, not a byte wall: hand-splitting
those 18 stubs would land it.

## A pin records an address, not a definition — a "pinned yet unresolved" name is aliased to the rowed `?j_` stub

Measured 2026-12-01 (census `0f9e00a444`, `model=deepseek-v4-1-flash`).  Of the
link queue's unresolvable names, **70 already carry a `symbols.csv` pin** — the
caller's spelling is pinned at the address retail's instruction names, but no
object defines that spelling, so the link still reports `unresolved`.  The pin
is what the *verifier* reads; the *linker* needs a definition.

When the pinned address is a five-byte incremental-link stub (`E9 rel32`) and
that address has its own row `?j_<rva>@@YAXXZ` (the `gen-thunk` rows in
`game/gen_small/`), one pragma closes it and leaves the call site byte-identical:

```
#pragma comment(linker, "/alternatename:<name link_check calls unresolved>=?j_000246a4@@YAXXZ")
```

Worked examples: `?Rva00739900ForwardSub@@YAEPAXM@Z` (pin 0x000246A4 → the body
0x00739900 is rowed under a *different* name) landed be88688d6c;
`?setTexture006EB000@Render006F1AC0@@QAEXABVBFMEWaterTrackTextureHandle@@@Z`
(pin 0x006EB000, body rowed as `?method@Rva006EB000@@…` with a different
parameter type, so no declaration can mangle the caller's spelling) landed
12de127b51; and seven more in one batch (4bcb4eeda5: 0x000317A5, 0x00028D0D,
0x0001621B, 0x000209FA, 0x0002DE8E, 0x0001A36B, 0x000466FF).

Rules that keep it honest:

- paste the LEFT spelling from `link_check`'s own `unresolved <mangled>` line —
  a hand-written one is silently ignored and the name stays unresolved;
- `alias_guard.py --report` must list it `ok`.  It does when the alias's pinned
  address and the thunk's `jmp` target are one body ("an alias to
  `?j_XXXXXXXX` of the pinned body is ok"); +13 aliases in one batch moved
  `1,120 → 1,133` with 0 new `unknown`;
- the pin is required: a *fresh* name with no pin and no row is refused as
  `alias_unknown`;
- skip a pin that lands on another function's *body* rather than a stub (e.g.
  `??1BfmeSharedString@@QAE@XZ,0x00887940` = `releaseBuffer`'s body): that is an
  identity over-claim, not a link repair, and it stays banked.

## A `selected` blocker can be a misnamed *relocation*, not a wrong body — check the census's own judge before touching the source

`link_check` reported `selected ?HideControlBar@@YAX_N@Z (the definition the link
keeps is not retail's)` for `InGameUIBodies.cpp` while the definition's row was
matched and rebuilt green.  The two are not contradictory: `link_census`'s
`RetailTruth.verdict` compares the COMDAT against retail at the row address with
relocation fields masked, so a body can be byte-exact and still `wrong` if one
relocation *names* an address retail's instruction does not.  Reproduce it
cheaply instead of guessing:

```python
t = link_census.RetailTruth(rows)                 # rows = functions.csv
for symbol, body, relocs, digest, size in link_census._comdat_sections(obj_bytes):
    print(symbol['name'], t.verdict(symbol, body, relocs, digest, size))
```

Instrumenting `_judge` per relocation found the single offender in seconds:
retail calls ILT `0x00020347` → stub `0x0049D0A0` → `hidePurchaseScience`,
while the TU spelled `?hidePurchaseScience@ControlBar@@QAEXXZ`, whose **row**
(0x00598F30) shadows its existing pin (0x00020347) — `RetailTruth.addresses()`
uses "a ledger row first, a pin only for a name with no row", and its stub test
follows only *one* hop, so a double thunk cannot be bridged.

Fix (landed c2925f80d6): name the ILT's own row, `?j_00020347@@YAXXZ`, through
the member-pointer union idiom already used in
`GameLogic/System/GameLogicCloseWindows.cpp`:

```cpp
extern void j_00020347();
static __forceinline void hidePurchaseScienceIlt(ControlBar *bar) {
    typedef void (ControlBar::*Function)();
    union { void (*raw)(); Function member; } call;
    call.raw = j_00020347;
    (bar->*call.member)();
}
```

The relocation then resolves to retail's exact target, the copy's verdict moves
`wrong → unknown` (only the compiler's `__ehhandler` datum is left unresolved),
and no copy loses.  Generalisation: before rewriting a body to satisfy
`selected`, check whether the census is complaining about a *callee spelling*;
`--census-only` plus the judge above names it without a full build.

## Wall: a COMDAT name retail shipped in two byte-distinct bodies

`keep_rule`'s `first` rule (no retail address for the symbol) keeps the first
copy in link order and charges every copy that differs from it. That is wrong
when retail's own image holds two byte-distinct bodies the ledger gives one
name. Measured on `?isHosting@PeerThreadClass@@QAE_NXZ` (census `0f9e00a444`):
its three `?dup_` twin rows point at `0x001E1030` and `0x006429E0`
(`mov al,[ecx+0xac]; ret`) and `0x00427400` (`mov al,[ecx+0xb0]; ret`), four
objects emit the name, and `PeerThread.cpp`'s `+0xB0` copy is the kept one, so
three +0xAC copies are charged 2,364 B although a +0xAC body *is* retail's.

Before touching source, know that the two obvious repairs are both measured
dead ends:

* renaming the local views (`#define isHosting isHosting_LocalView`, the
  `hasPassword_LocalView` pattern in the same TU) clears the comdat but FAILs
  `?dup_001e1030`/`?dup_006429e0` — the only emitter of their +0xAC body is
  gone ("symbol not found in object");
* a `symbols.csv` pin cannot express it: `pin_consistency`'s invariant is one
  name, one byte-equal body, and the `+0xB0` body is not byte-equal.

What does work, and is only blocked by ledger policy: `verdict()` returns
`retail` when a copy matches **any** address in the symbol's ledger home, and
`link_census.py:764` drops a `gen-alias` row's `object-symbol=` from that home.
Dropping `gen-alias;` from the three twin rows gives the symbol
`{0x1E1030, 0x427400, 0x6429E0}` and all four copies judge `retail`, with no
source change. `AGENTS.md`'s "one body, one identity" is the only thing in the
way. Full transcript: `targets/game/reverse/attempt_support/isHosting-comdat-two-identities.md`.

## A one-use kind-word load narrows to a byte; a deleted second read keeps the dword (2026-12-05)

Mismatch: `d_000d4500` (0x000D4500, 273 B, VC7.1 `/DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc`,
STLport). Retail is `mov eax, dword ptr [tmpl+0xC8]; test al, al`. A single
`m_kindof[0] & 0x80`, including one inline `isKindOf(KINDOF_STRUCTURE)`, narrows to
`mov r8, byte ptr [tmpl+0xC8]`.

Fix: read the selected word into a named local and test it again directly. The later
pass deletes the second test, so the bytes stay the one retail test, but narrowing
already kept the dword load. At this address the second read is a file-local
`templateHasKind`, not `ThingTemplate::isKindOf`: that symbol already owns the
41-byte body at 0x000A2CB0, and emitting this spelling under that name produced a
different 41-byte COMDAT.

Source: game/GameEngine/Source/Common/RTS/PlayerRva000D4500CastleSearch.cpp.
Handoff: targets/game/reverse/attempt_support/20261110-000d4500-kindof-word-narrowing.md.

## Narrow to a byte in each arm, not once at the join (2026-12-06)

Mismatch: `LivingWorldLogic::DoXfer` (0x003C4490, 542 B, VC7.1 `/DNDEBUG /MD /EHsc`).
The bank computed a byte flag in an if/else and widened it once after the join:
`unsigned char a; if (v >= 2) a = helper(mode); else a = mode != 8; int s = a;`.
That gave 16 diffs: the else arm's `TheGameLogic` load went to ECX where retail uses EDX.

Fix: assign the int in each arm, with the narrowing cast written there:
`if (v >= 2) s = (unsigned char)helper(mode); else s = (unsigned char)(mode != 8);`.
`(bool)(...)` in the else arm is also exact. Making the helper itself return
`unsigned char` is worse (51-60 diffs).

Observed: each arm ends with its own `movzx ecx, al`, and the else-arm load moves to EDX.
Hypothesis, not proven: the true arm's ECX definition steers the allocator before the
two `movzx` are merged at the join.

Source: game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogicDoXfer.cpp.

## An inlined helper's vector `size()` rotates the whole caller's `this` (2026-12-07)

Mismatch: the 350-byte unique-name helper `0x0035A2A0`
(`?rvaUniqueName0035a2a0@...`, VC7.1 `/DNDEBUG /MD /EHsc`, STLport) with the
inlined bounds check `if (nameIndex < count)` over a `std::vector<int>`. A named
begin iterator plus a named iterator-difference count reproduces retail everywhere
except a begin/end register mirror (48 non-relocation bytes: retail `mov ecx,[ebx]`
/ `mov edx,[ebx+4]` / `sub edx,ecx`, ours swapped). Writing the same test as
`nameIndex < table->m_nameIndexes.size()` is reported in the earlier note as
keeping retail's begin/end registers but losing the table-in-EBX attractor.

Measured here, that trade is not local: the `size()` spelling (unnamed 351 B/249
diffs, named `unsigned count = (unsigned)size()` 353 B/252) rotates the *whole*
function, starting at +0x20 where retail saves `this` with `mov ebx,ecx` and the
`size()` builds save it with `mov esi,ecx`. Every later register follows, so the
attractor does not "fall out of EBX" because of the vector operation - the function
was compiled with a different callee-saved base register from the prologue on.

Lever, if a `size()` form is ever needed: restore `this`-in-EBX first (reduce
callee-saved pressure in the enclosing function), then judge the vector spelling.
Five other bounded spellings of the named form stay at 48 and do not move the
mirror: `std::distance` 50, a `const std::vector<int>&` local 48, a `const int*`
begin from `&*begin()` with a cast unnamed count 48, count declared before begin 50,
`*(begin+i)` with the `!= -1` test first 338 B/179. A record pointer local (347 B/141)
and a positive `recordIndex >= 0` test (337 B/165) are much worse.

Source: targets/game/reverse/attempts/0x0035a2a0.cpp.
Handoff: targets/game/reverse/attempt_support/lane3-donor-twin-inventory-20261207.md.

## A by-value coordinate's copy constructor changes the x86 frame (2026-12-08)

At `WeaponTemplate::adjustTargetPositionOnVictim` (0x001E65C0), the explicit
output-pointer bank reproduced 444 bytes with 34 frame-displacement differences.
The retail ILT and matched callers support a const method returning a class-keyed
Coord3D by value. With VC7.1 /O2 /DNDEBUG /MD /EHsc and the WWLib AsciiString,
plain returns with an implicit trivial coordinate copy produced 468 bytes.
Writing the three component assignments in the inline copy constructor restored
the 444-byte body. The frame shrank to 12 bytes, the local string occupied the
dead victim argument and the height delta occupied the dead flag argument.
An explicit three-float constructor at the return sites also matched the body
in a private trial. The actual row uses the copy declared in the WWMath header.

Evidence and controls are in
`targets/game/reverse/identity_evidence/001e65c0-weapon-target-position.md`.

## A shared float divisor gives retail's `fld 1.0 / fdiv st(1)` reciprocal; an address-taken Coord3D reloads (2026-12-10)

`W3DView::moveCameraOrLocatorAlongSplinePath(Int, Bool)` (0x00741360, 545 B) went from a
563-byte bank (257 diffs) to exact with three source facts, all measured with
`probe.py` in `W3DViewSetupWaypointPathBfme.cpp` (`/O2 /DNDEBUG /MD`):

| retail shape | spelling that emits it | spelling that does not |
| --- | --- | --- |
| `fild total; fld 1.0; fdiv st(1); fstp tmp; fstp st(0)` then two `fmul tmp` | `Real t = (Real)total; ease(a / t) - ease(b / t)` (VC7.1 forms the reciprocal itself) | `const Real inv = 1.0f / total;` and its variants: `fdivr [1.0]` |
| node position stored to [esp+0x14..0x1c], both branches reload it | `Coord3D pos; copyCoord3D(&pos, &node.m_position);` (a pointer helper makes the local address-taken) | `Coord3D pos = node.m_position;` keeps x/y/z in registers and drops the stores |
| `add edi,0x243C` / `add edi,0xC` into one shared 3-dword copy | plain `if (locator) a = src; else b = src;` (VC7.1 cross-jumps the tails) | `Coord3D *dest = locator ? &a : &b;` selects with `lea eax`; a `set(&src)` member per branch gives two direct copies |

Evidence: `targets/game/reverse/identity_evidence/00741360-w3dview-spline-step.md`;
exact bank `targets/game/reverse/attempts/0x00741360.cpp` (landing blocked by a stale pin).

## A block-scope ID local fixes a call-argument EAX/EDX mirror (2026-12-10)

Mismatch: `Rva00372FA0Owner::method` (0x00372FA0, 181 B, VC7.1 /DNDEBUG
/DWIN32 /D_WINDOWS /MD /EHsc, STLport) calls a four-argument cdecl helper at
two sites. The bank passed the element straight from a raw `int *` range
(`helper(context(), *entry, ...)`) and kept 14 non-relocation bytes: retail
loads the element into EAX and the +0xA0 word into EDX at both sites, while the
bank swapped them and loaded the flag first at the second site. The attempt log
records that a lone `int id = *entry;` local in that form gave 182 B/90 diffs.

Lever: the BFME 2 donor's shape (Open-BFME-2 e2e99959950e
Code/GameEngine/Source/Common/Rva003980BFSelect.cpp). It loops with a
`const_iterator` over the vector, puts a block-scope `ObjectID id = *it;` and
`int result = helper(...)` before each call, and writes the index branch as
`else if (ids->size() > 0) { ...clamp...; ObjectID id = (*ids)[index]; ... }`.
That source is EXACT. Measured on the exact source: removing the loop's ID
local gives 31 differences from +0x00 (the whole function rotates); removing
the else-branch ID local leaves 8 at +0x90; dropping the `int index = which;`
copy changes nothing. The ID local is needed, but it helps only in the donor's
loop and branch form. Why the allocator responds this way is not established.

Source: game/GameEngine/Source/GameLogic/Object/Behavior/CastleBehaviorRva00372FA0.cpp.
Evidence: `targets/game/reverse/identity_evidence/00372fa0-castlebehavior-id-vector-select.md`.

## An MMX/SSE intrinsic forces the `and esp,-8` prologue even with no `__m64` object (2026-12-10)

Mismatch: 0x009C6C20 `?bfmePackXor80Mmx@@YAXPAX0PBXH@Z` (55 B) is retail's
`push ebp / mov ebp,esp / push ebx` frame with MMX in the loop body and no stack
realignment. It is one of 35 servable `__emit` lifts whose retail body contains
MMX/XMM instructions inside a plain frame.

Two intrinsic spellings were compiled for this function this round (`/DNDEBUG
/MD /EHsc`), and both emit `and esp,0xfffffff8` at +0x03 plus a spilled 4-byte
slot, which is the whole difference:

- `const __m64 *m` dereferenced twice inside `_mm_xor_si64` — 75 B;
- **no `__m64` object of any kind**, every operand a dereferenced memory
  location and every value an intrinsic result — 69 B, same prologue.

So the trigger is not a *declared local* of aligned type, which is what the
align(8)/align(16) row above describes: the frame is realigned as soon as the
function contains an MMX/SSE intrinsic at all. That closes the "write the
intrinsics without a local" escape, and it means these bodies cannot be
authored as C++ with this toolchain — retail's source form for them was
hand-written `__asm`, which the ledger scores as `asm_only` and hooks refuse as
a conversion.

Evidence: `targets/game/reverse/re_attempts.log` entry for 0x009C6C20;
family map in `targets/game/reverse/attempt_support/wave9-laneG-lift-queue-saturation.md`.

## A `// cl:` flag overrides the base `/O2`, and `/Os` is not the spilling lever (2026-12-11)

Mismatch: every remaining integer `__emit` lift is "retail spills more than we
do" -- 0x0021FDC0 (2 B), 0x00357FC0 (6 B), 0x00204B50 (frame 12 B larger),
0x00293990 (loop cursor not spilled). A per-TU `/Os` is the obvious explanation.

Mechanism: `tools/build.py` emits `-O2 -GR- -EHsc-` and then appends the source's
`// cl:` flags (`source_extra_flags`), so a directive's `/Os` is the *last* `/O`
on the command line and wins. Two `// cl:` lines in one file are refused.

Measured on 0x00293990 `FlammableUpdate::tryToIgnite` (961 B, probe.py, same
source, only the directive changed):

- `/O2` (base): 950/961, shape 0.978, 7 structural, first diff +0x1d4;
- `/Os`: 755/961, shape 0.578, 49 structural, and the prologue itself becomes
  `mov eax,0 / call ... / sub esp,0xa8` where retail is
  `push ebp / mov ebp,esp / and esp,-8 / push -1 / ...`.

So retail's bodies are not `/Os`-built, and the extra spilling this queue keeps
meeting has another cause. Do not re-run this lever.

Evidence: `targets/game/reverse/re_attempts.log` entry for 0x00293990;
`targets/game/reverse/attempt_support/wave10r2-laneB-integer-residue.md`.

## Bytes after a lift's `ret` can be its own link-time table: check the object's relocations before resizing (2026-12-11)

Not a shape lever -- a check that cost a wrong extent claim this round, kept
because the reasoning is easy to repeat.

Mismatch: 0x001043B0 `?writeDict@DataChunkOutput` (lift row, 572 B) recompiled to
572 bytes with 13 differing bytes and five "structural differences", all after
+0x228. Retail's body ends on `mov fs:[0],ecx / pop ebx / add esp,0x1c / ret 4`
at +0x21a..+0x227, and the next twenty bytes are five dwords --
0x005044F9, 0x00504525, 0x00504549, 0x0050456D, 0x0050458D -- that
`dis_retail.py` decodes as `stc / inc esp / push eax / add byte
ptr [0x49005045],ah`.

The tempting reading ("the extent is 20 bytes too long; proven size 552") is
wrong. Our own COMDAT is 572 bytes and its `.text` section has 30 relocations,
five of them at VAs 0x228, 0x22c, 0x230, 0x234, 0x238 -- the five dwords after
the `ret 4` are a table of code addresses the compiler fills at link time, and
the object shows zeros there. Retail's five values are the same table.

How to tell the two cases apart (`build/experiments/<hash>/object-*.obj` holds
the last probe compile):

- if the object has DIR32 relocations inside the suspicious tail, the tail is
  part of the function: do not resize the row, and read the residue as
  table-target identity (`callees.py <rva> <size>` lists what it points at);
- if it has none and the bytes decode as data, the extent really is too long.

Measured residue on this row after the check: the five table entries' relocation
targets differ from retail's, and two calls (`call 0x783590` at +0x1d6 and
+0x200) have unresolved zero displacements -- so it is a callee/table-identity
row, not an allocation row, and it is the most actionable one in the queue.

Source: `targets/game/reverse/attempt_support/wave10r2-laneB-integer-residue.md`.

## `probe.py` measures the symbol the *bank* defines, not the name the row carries (2026-12-11)

Mismatch: rows that "have 11 verdicts" but read `NOT IN OBJECT` under their own
name, or measure beautifully under another one.

Measured across the 39 integer lift banks this round: **15 cannot be measured as
banked.** Three do not compile standalone (0x004A2500, 0x00440B40 -- hunks that
read ControlBar/InGameUI members -- and 0x003F2F60, whose
`#include "../../Common/BfmeOneHundredSixtyEight.cpp"` only resolves from
`game/GameEngine/Source/GameLogic/Pathfinder/`). Twelve compile and define no
symbol by the row's name; two of those carry a different identity outright
(0x000E0640 defines `?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@H@Z`,
0x00204B50 defines `?update@ReplenishUnitsBehavior@@...` where the row claims
`??1`).

Rule: before quoting a residue for a banked lift, run
`python3 tools/probe.py <attempt> <row name> <rva>`. `NOT IN OBJECT` is not a
failure of your command -- the tool then prints the `nearest` list of symbols the
TU does define, and one of those is what you must measure. A verdict on a
fragment is not a verdict on the function, and the queue does not distinguish
them.

Source: `targets/game/reverse/attempt_support/wave10r2-laneB-integer-residue.md`.

## An extent sweep must not stop at the first RET when a branch targets past it (2026-12-11)

Mismatch: a WorldBuilder engine row is rejected as "extent lacks following INT3
boundary evidence" at 51 bytes when retail is 55 and the body is exactly right.

`?normalize@Coord3D@@QAEXXZ` at 0x00015481 has **two tails**. The main path ends
at a RET at 0x000154B3; the early-out branch `jnp 0x000154B4` targets a second
three-instruction tail (`fstp st(0); pop esi; ret`) whose last byte is followed
by INT3 at 0x000154B8. A sweep that stops at the first RET tests the byte after
0x000154B3, finds 0xDD instead of 0xCC, and discards a landable row.

Rule: decode forward, record the highest immediate branch target seen, and only
accept a candidate end at a `ret`/`jmp` when that end is at or past every
recorded target; then require 0xCC. `target_verify._extent` never rejects an
inner RET itself (it decodes only the object's own bytes), so this is a sweep
bug, not a verifier limit: over 130 open WorldBuilder family exports the naive
sweep reports 65 extent-ok and the corrected one reports 125.

The converse still holds: an extent that *starts* by running into a first RET
with nothing branching past it is a one-byte body followed by the next
function, and is not landable.

Source: `targets/worldbuilder/reverse/attempt_support/20261211-laneD-wave10r4-engine-families.md`.

## Calling a StringBase member through AsciiString's inline forwarder costs a register turn (2026-12-14)

Mismatch: `Parameter::ReadParameter` (0x00357FC0, 748 B, `/DNDEBUG /MD /EHsc`). The bank
was 6 bytes off at +0x26C and +0x2C5: a scratch-register rotation one step behind retail
in the KindOf name loop.

Fix: call the base member directly, `m_string.StringBase<char>::compareNoCase(name)`,
instead of the `AsciiString::compareNoCase` inline forwarder from `ascii_string.h`. The
forwarder emits no instruction of its own, but it still moves VC7.1's EAX/ECX/EDX rotation
by one turn. Changing only the loop's first compare is already EXACT. Dead `(void)str()`
calls, which the compiler removes before register allocation, change nothing.

Source: game/GameEngine/Source/GameLogic/ScriptEngine/ParameterReadParameterThunk.cpp.

Second case, `concat` (2026-12-17): `Team::updateGenericScripts` (0x000F1430, 415 B,
same flags). Through the forwarder, `msg.concat(proto->name(i))` builds the
strength-reduced argument address proto-first (414 B, 137 diffs). A block-scoped
`TeamPrototype *p2` local restored retail's M-first `mov ecx,[esp+0x1c]` /
`add ecx,ebp` / `add ecx,edx` sum but kept proto in EAX instead of EDX (415 B,
2 diffs). `msg.StringBase<char>::concat(...)` with no local is EXACT, and adding
the `p2` local back to it gives the same 2 diffs. So the forwarder can change
operand order as well as the rotation; drop locals that compensated for it.

Source: game/GameEngine/Source/Common/RTS/Team_updateGenericScriptsMethodThunk.cpp.

## EmotionNugget::CanBeActivatedFor: a conditional `ai ? ai->state() : 0` loads the receiver into ECX (2026-12-13)

Mismatch: `EmotionNugget::CanBeActivatedFor` (0x0037C310, 465 B) ended
`mov esi,[esi+0x204]; test esi,esi; je; mov ecx,esi; call getAIStateType`,
two bytes longer than retail's `mov ecx,[esi+0x204]; test ecx,ecx; je; call`.
The pointer was null-tested and then used only as the call's `this`. Some 70 spellings of
`if (ai && ai->getAIStateType() == 45) return false;` (AI local or not, nested
ifs, `!= NULL`, reference locals, map wrappers, barriers) all kept ESI.

Fix: read the state through a conditional and compare the result:
`int state = ai ? ai->getAIStateType() : 0; if (state == 45) return false;`
(the inline `(ai ? ai->getAIStateType() : 0) == 45` form is identical).
Measured: exact 465/465 (VC7.1 `/O2`, STLport TU). Why the allocator then picks
ECX is not established. Applied to 27 `p && p->f()` spellings in 14 other banks
it closed none, so treat it as one body's lever, not a general rule.

Source: `game/GameEngine/Source/GameLogic/System/EmotionNuggetCanBeActivatedFor.cpp`.

## One volatile and one plain read of the same global: blocks hoisting but keeps retail's registers (2026-12-17)

Mismatch: 0x00374420 (386 B) walks TheBfmeGameLogic's object hash inline in a
loop. Retail reloads the global inside the loop and keeps `this`/previous/
current in EBP/EBX/EDI. Our versions failed two different ways:

- With both reads plain, the load is hoisted into EDI and `this` is spilled
  (401 B).
- With both reads through `*(GameLogic *volatile *)&g`, the id becomes a
  register variable in ESI and the callee-saved registers rotate (42 diffs).

Fix: read volatile only for the bucket count (`m_end - m_begin`) and plainly
for `m_begin[id % n]`. Exact (VC7.1 `/O2`, STLport TU). The opposite split
(plain first, volatile second) leaves 14 diffs. Measured on this body only.

Source: `game/GameEngine/Source/GameLogic/Object/Behavior/CastleBehaviorRva00374420.cpp`.

## Zero Hour OVERRIDE accessor: inline recursive getFinalOverride moves a dead-argument home (2026-12-17)

Mismatch: in 0x004B25D0 (1365 B), with `Overridable::getFinalOverride` only
declared out of line, our build homed a dead argument at [esp+0x34]. That
pushed `this` out of ESI and broke the null-template arm (30 diffs).

Fix: define it inline and recursive, as in Zero Hour:
`if (m_nextOverride) return m_nextOverride->getFinalOverride(); return this;`.
Write the accessor as `!p ? 0 : p->getFinalOverride()`. The extra inline layer
moves the home to [esp+0x38] and restores ESI and retail's `jne / xor eax,eax
/ jmp` arm. The `p ? ... : 0` order leaves 14 diffs of block order; the
statement forms leave 65. Measured on this body only (VC7.1, `/EHsc`).

Source: `game/GameEngine/Source/GameClient/GUI/Rva004B25D0.cpp`.
### VC7.1: a proved one-bit invariant selects the retail TEST encoding

The 67-byte RVA 0x002D9F90 bank differed only by `test eax,edx` instead of
`test edx,eax`. Immediately after `const unsigned int mask = 1u <<
(condition & 31)`, `__assume((mask & (mask - 1u)) == 0)` produces the retail
operand order without changing the remaining instructions. On the pinned
32-bit VC7.1 compiler the count is 0..31 and mask has exactly one set bit,
so this assumption is true for every input; it imposes no extra precondition.
The ordinary build retains the original default optimization settings and
existing notifier ILT binding. Nonzero, range and extraction-domain hints,
and adding nonzero to the one-bit hint, did not close the mismatch. This is
a measured effect in this TU, not a general optimizer rule or proof of the
original source. See `game/GameEngine/Source/GameLogic/Object/Upgrade/
Rva002D9F90ClearCondition.cpp` and
`targets/game/reverse/attempt_support/20261120-002d9f90-one-bit-invariant.md`.

### STLport vector copy: reconcile both linkage and exception context

The native STLport 4.6 vector<ICoord2D>::_M_allocate_and_copy implementation
reproduces RVA 0x009F5370's complete 94-byte loop only when both TU-local
`_STLP_USE_STATIC_LIB` and `_STLP_NO_EXCEPTIONS` are defined. Original VC7.1
`/DNDEBUG /MD /EHsc` and base options remain unchanged. Controls emit 143
bytes with neither macro, 161 with static linkage alone, and 78 with only
STL exceptions disabled. Both macros select retail's node allocator and
non-unwinding loop; they are not substitutes for proving its element layout
and allocation targets. Canonical ICoord2D is eight bytes, and both retail
call relocations verify. The six extra template helpers match existing
same-name providers. Other TUs still emit an EH variant of the primary
symbol, so this finding does not establish full-image COMDAT selection.
See `game/Libraries/Source/WWVegas/WWLib/VectorICoord2DAllocateAndCopy.cpp`
and `targets/game/reverse/identity_evidence/20261120-009f5370-vector-allocate-copy.md`.


## Preserve OVERRIDE's member object and the inline recursive walker (2026-11-20)

AIMoveToState::onEnter,0x00173470 (322B,MSVC7.1 13.10.3077,/O2 /MD /EHsc)
was banked at331B with an early-EDI-push mismatch. Normal member declarations
alone were byte-neutral. After correcting an extra null guard and retaining
the witnessed machine local for the first geometry lookup,the remaining
wrapper load folded to `[ecx+4]` instead of retail's `add eax,4;mov eax,[eax]`.
The actual GeneralsMD Thing member is OVERRIDE<ThingTemplate>. Keeping that
member object and the visible inline recursive getFinalOverride gives the
complete322B exactly; declaring the walker only gives317B. This also fixes the
fallback copy's register context. It is an observed result for this TU,not a
general claim about wrapper classes or a semantic layout proof from bytes alone.

The complete AIStates.cpp integration uses existing shared types plus scoped
BFME field views. A static __forceinline accessor returning the geometry member
by const reference gives retail's LEA and emits no helper body; direct pointer
arithmetic or direct member access gave MOV+ADD and324B. All103 existing rows
remain strict-exact in the private whole-TU control. See
identity_evidence/20261120-00173470-native-override-and-tu.md and the landed
AIStates.cpp body; ordinary gates still establish production acceptance.



## A true override wrapper and nonthrowing comparison restore conditional-string temporary scheduling (2026-11-20)

AIAttackState::update, 0x0017CAE0, 1108 B, native MSVC 7.1
13.10.3077 /O2 /DNDEBUG /MD /EHsc in AIStates.cpp. The old private
/EHs-c- bank was 1100 B with 433 positional differences. Replacing its
manual template/nextOverride unwrapping with the actual OVERRIDE<ThingTemplate>
member and visible recursive Overridable walker gives 1108 B/15 differences
under that old profile; reference-receiver aliases alone are neutral.

The proper TU uses /EHsc. With StringBase<char>::compare(const char*) declared
potentially throwing it emits a 1230-B body/EH frame. The entire native 90-B
comparison at 0x000A2BB0 contains only pointer/length reads, a byte length loop,
inline repe cmpsb and return arithmetic: no calls, allocation, callback or
C++ throw. A TU-local explicit specialization declaration `template<> int
StringBase<char>::compare(const char*) const throw();` before the new native
view's uses preserves the real provider/mangling and /EHsc and gives 1108 B
without an EH frame. It also moves the conditional temporary cleanup-bit store
from before getName to after the successful call/load/test, matching retail.
This contract is supported by that complete native provider; do not apply it
to allocating comparisons or unrelated getters by analogy.

The last four EAX/EDX differences in virtual setState disappear when the
proven native default-state ID at machine+0x18 is materialized in an unsigned
value local before the call. A const-reference-returning accessor is neutral;
the value accessor is exact. Preserving the native getMachine accessor at the
earlier shouldExit call also preserves its reload and instruction size in the
proper TU. These are measured effects, not general register-allocation laws.

Whole-TU proof: main 1108 B, 37 relocations, strict/unmasked and no unresolved
symbols; 104 existing rows remain strict/exact in fresh control/candidate
objects. Eighteen emitted small helper definitions were independently compared
under their own emitted names against the current evidenced native providers.
No new pins, aliases, compiler flags, imported helper names or gate changes.
Evidence: targets/game/reverse/identity_evidence/20261120-0017cae0-native-attack-update.md.


## Inline provenance includes COMDAT selection (2026-11-21)

With VS2003, matching body bytes alone can miss original inline provenance. The Invkerr26-byte mapper first matched raw bytes out of line but emitted NODUPLICATES1 instead of native ANY2; ordinary inline preserved the complete body and restored ANY2. ComRaise uses ordinary inline under its evidenced /O2 /G6 /Ob2 /EHsc /GR context: real calls, throw metadata and the virtual table naturally emit constructor54, copy50, destructor38 and scalar58 with the original ANY2 selections. No forced-inline or address emitter is needed. Its whole251-byte code and150-byte metadata graph also retain the native weak E-to-strong-G record and prefixed LARGEST6 vtable.

Verified sources: game/Libraries/Source/COM/ComInvokeError.cpp (7f066038212c) and ComRaise.cpp. Full identity and native selection evidence: targets/game/reverse/identity_evidence/20261121-comraise-native-member.md and the corresponding Invkerr evidence. This is measured for these members and profiles, not a general substitute for comparing every COMDAT.


### Inline without a real emission root can emit nothing (2026-11-21)

The three small ComUtil functions demonstrate the limit of the preceding inline technique. Under VS2003 /O2 /G6 /Ob2 /EHsc /DNDEBUG /MD, normal out-of-line definitions reproduce all144 bytes and the used original VARIANT API but change original ANY2 to NODUPLICATES. With the original whole member still needed, both object orders failLNK2005/LNK1169. Adding ordinary inline produces no runtime sections or function symbols. A real source emission context is required; neither a raw byte match nor a forced emitter fixes this. No candidate source/header is installed. Evidence: targets/game/reverse/attempt_support/20261121-comutil-natural-emission/BLOCKER_HANDOFF.md.

## Which duplicate `return` block survives: tail `if/else` returns versus a ternary (2026-12-23)

Mismatch: every instruction matched, but `if (x) return 0;` jumps went to the
first `return 0` block of the function where retail used the last one, and one
case shared a different block. Reordering the cases moved the targets without
ever reaching retail.

Change: end the function with one return statement,
`return IsWindowUnicode(h) ? DefWindowProcW(...) : DefWindowProcA(...);`, in
place of `if (IsWindowUnicode(h)) return DefWindowProcW(...); else return
DefWindowProcA(...);`. An inline helper called in a single return does the same.

Effect: 523 differing bytes to 0 at `0x0005CC20` (`game/GameEngineDevice/Source/Win32Device/Common/WndProc.cpp`, MSVC
7.1, `/O2 /EHsc`, switch inside a `try`). The shared return blocks flip from
first-in-source to last-in-source. Not tested on other functions. When only
return-block targets differ, look at the function's last return before
permuting its cases.

## Callee visibility decides tag stores and which value gets the register (2026-12-23)

`money_get<char>::do_get(string&)` 0x0083CB60 (2784 B) and `money_get<wchar_t>::do_get(wstring&)` 0x0083D930
(2792 B), VC7.1 `/O2 /MD /EHsc /D_STLP_USE_STATIC_LIB`, both the unedited vendored `_monetary.c` template:

- `string = string` ends in `_M_assign_dispatch(f, l, __false_type())`. When VC7.1 can see that the callee ignores
  the tag it drops `mov byte [tag],0`, and retail keeps it. Declaring the member as a body-less explicit
  specialization is an internal compiler error (C1001). Calling the member through a local member pointer compiles
  to the same direct call and keeps the store.
- In the wide body, `equal` and `_M_getc` with `noinline` bodies left the frame 4 bytes short, held the loop index in
  EDI and reloaded the `iostate &` at each use (332 differing lines). Declaring either one without a body gave retail
  exactly: `iostate &` in EBP, loop index in memory, frame 0xA0. The narrow twin needs the visible bodies.
- When a library body has the right calls but the wrong registers, toggle each `noinline` callee between
  "defined" and "declared only" before trying source changes.

## Frame a few bytes too big, spills not sharing slots with address-taken locals: make the callee bodies visible (2026-12-23)

Pathfinder::patchPath (0x003EC120, 1553 B) had every instruction right but an
0x80 frame against 0x78, and about 1,400 scope variants never gave 0x78. Two
callees take the address of a short-lived ICoord2D: `worldToCell` (0x003D7EC0)
and `bfmeAcquirePathfindCellInfo` (0x003D7DB0). While either is opaque, VC7.1
keeps the temporary alive to the end and gives later spills their own slots.
With both authentic bodies in the unit as `inline __declspec(noinline)`, the
spills reuse the temporaries and the frame is exact. Measured: neither visible
0x88, one visible 0x7C to 0x90, both 0x78 (0 bytes differing). Try this before a
scope sweep whenever retail overlays a local whose address went to a function of
the same original file.

The same lever fixed GiantBirdAIUpdate::update (0x002C1D80): the address-taken
`goal` shares its slot only with `Thing::bfmeRelativeAngleTo` visible.

## `mov eax,[eax+4]; jmp; mov eax,0F423Fh; cmp ...` that ours threads past the switch: read the ID through a second inline (2026-12-23)

`getCurrentStateID()` is `m_currentState ? m_currentState->getID() : 999999`.
With the field read written in place of `getID()`, VC7.1 threads the constant
arm straight to the comparison it fails, so the 999999 arm never rejoins. With
`getID()` as its own inline the arms rejoin before the first compare, as retail.
0x002C1D80 went from 1019 to 1015 bytes on that change alone; 0x002BC870 was
matched with the same spelling. The order of the arms and head spellings tried
(8 heads by 12 arm orders) did not matter to it.

## `mov ecx,[t]; mov [arg home],ecx; fmul [arg home]` twice: construct the vector, scale it by a repeated conversion (2026-12-25)

Retail scales a flat vector with a factor it copied through an integer
register into a second slot and never caches on the x87 stack. Assigning the
fields and calling `scale(flightTime)` propagates the copy away and emits
`fld s; fmul st(2)`. Measured on 0x0029AC40 (990 bytes, exact since the next
entry): naming the float once gave 979 bytes; `scale(frames)` with `frames` left
`unsigned int` and converted at every use gave the tail. The conversion's common
subexpression takes the first slot and the inlined by-value parameter the
second. Either half alone does not do it.

## One use of a local reloads from its member, or a derived pointer is rematerialised: make the recursive callee visible (2026-12-25)

0x0029AC40 (990 bytes, VC7.1 `/DNDEBUG /MD /EHsc`) kept `object` in EBX and
`object + 0x38` in EBP. Ours gave 989 bytes with the position rematerialised, or
990 with one `mov ecx,[ebp+8]` too many when a single call went through
`m_object`. About 9,000 spellings of the locals were inert. Defining
`Overridable::getFinalOverride()` inline and recursive, as Zero Hour does, behind
a null-checking `getTemplate()` fixed the allocation far from the call.

What remained was commutative x87 order, which source operand order did not move:

- `falling += step * mult * g` loaded `g` first. Naming the first product
  (`Real v = step * mult; falling += v * g;`) or casting it gave retail's order.
- `Coord3D travel(v->x, v->y, 0.0f)` summed z, y, x. `travel.set(v);
  travel.z = 0.0f;` gave retail's y, x, z and its `landing.z` addition.

Source: `game/GameEngine/Source/GameLogic/Object/Update/PhysicsBehaviorRva0029AC40.cpp`.

## `if (p->m && !p->test()) return p->m->f();` keeps `p->m` in a register across the call: make the callee's whole chain visible (2026-12-25)

`AIUpdateInterface::isMoving` (0x00278830, 99 bytes, VC7.1 `/DNDEBUG /MD`) had an
ESI/EDI mirror (26 bytes) in every loop or recursive spelling that held `m_ai` in
a local. Retail reads `container->m_ai` once and reuses it after
`container->isKindOf()`. VC7.1 does that by itself when it can see that the callee
writes no memory. It needs the full call chain: `Thing::isKindOf` visible with
`Overridable::getFinalOverride` only declared gave 107 bytes, and both visible
gave the match, with the plain Zero Hour-style expression and no local.
`inline __declspec(noinline)` on the callee keeps the call and the visibility.

Before calling a caller-side register mirror a wall, give each direct callee its
real body, down to the leaves. An indirect call or an undefined callee anywhere in
the chain should defeat it (inferred, not tested).

Source: `game/GameEngine/Source/GameLogic/Object/Update/AIUpdateInterfaceIsMoving.cpp`.

### JPEG forward DCT - stack slot order across the two passes

On VC7.1 /O2 /MD, D3DXJpegIntegerDct.cpp (00AD4210) matches the
855-byte jfdctint.obj body with one set of function-scope butterfly
temporaries declared before the loop counter and shared by both passes.
With locals inside each pass the length matched but 49 bytes differed,
including the first loop-count store at [esp+14h] instead of [esp+20h].
A force-inlined stride template also reproduced the mismatch.
Check the lifetime and order of the temporaries before changing the
fixed-point arithmetic. This observation concerns these specific builds.

### D3DX jpeg_idct_islow - four rows at a time

The scalar row loop gave 1335 bytes for the 3302-byte body at 00AD1AA0.
With VC7.1 /O2 /MD the original row layout needs four expansions per
iteration, reusing the same even and odd temporaries. For this decoder
the output is disjoint from the coefficient, multiplier and range tables.
Adding /Oa in this isolated TU removed 580 of 584 differing bytes.
Loading work[0] and work[4] into z3 and z2, respectively, then recovered
the four LEA index/base encodings. The two intrinsic memcpy field reads
in D3DXJpegInverseIntegerDct.cpp retain the no-relocation result.

### D3DX JPEG row-group checks at 00AC8190

In D3DXJpegCompressMain.cpp (VC 7.1 /O2 /MD /Oa), testing the
row count for equality only inside the preprocessing branch
matched 161 of 162 bytes. The forward JAE at +27h jumped to +4Ah.
Moving the equality check just after the branch reproduces +48h
and matches the full member. This also handles a count above the
eight-row limit in the same way as the original code.

### D3DX JPEG counters across callbacks at 00AC4A00

VC 7.1 /O2 /MD /Ow in D3DXJpegPostController.cpp retains reads
of the output row counter around the two callbacks. The /Oa
setting used by the main compression controller does not reproduce
this 122-byte function. Compare the counter loads after upsampling
and quantization before changing the row arithmetic.

### Reuse one string header load in VideoPlayer::init

MSVC 7.1, /DNDEBUG /MD /EHsc with STLport, retail RVA 0x0081CB30.
Calling getLength() and str() on the AsciiString member emitted a second
`mov eax,[edi+4]` at +0x10E and produced 577 bytes. Storing the length
in a local alone gave the same result. Binding the member to
`const StringBase<char> &name` and reading both accessors through name
kept eax live for the second null check and matched all 574 bytes.
Measured in game/Libraries/Source/VideoPlayer/VideoPlayer.cpp.

### Two deleting destructors and one folded base destructor

In game/GameEngine/Source/GameClient/VideoPlayerDestructorThunk.cpp,
MSVC 7.1 /DNDEBUG /MD /GX- /O2 /Ob2 originally inlined the complete
destructors into the deleting wrappers, producing 36 and 62 bytes
instead of 30 each. Marking both complete destructors noinline also
shortened VideoPlayer::~VideoPlayer from 35 to 29 bytes. Keep noinline
on the player only. Setting inline_depth(0) before the interface
constructor and restoring inline_depth(8) before the player destructor
gave both 30-byte wrappers while preserving the base table store and
tail jump in the 35-byte player destructor. Moving the first pragma
down to the interface destructor left the 36-byte wrapper.

### Subtitle entry iteration and file assignment

MSVC 7.1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB,
game/Libraries/Source/VideoPlayer/SubTitle.cpp. The indexed deletion
loop at 0x0081DBE0 produced 110 bytes. Walking begin() to end() with
a SubtitleEntry ** produced the retail 99 bytes. At 0x0081DD20 a void
inline filename setter gave the right length but 35 differing bytes.
Returning the destination by reference, even though the caller ignores
the result, placed its address calculation before strlen and matched
all 171 bytes.

### Video vector growth with STLport exception handling disabled

In game/Libraries/Source/VideoPlayer/VideoPlayer.cpp, MSVC 7.1 with
/DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB and the 28-byte Video header
produced a 346-byte _M_insert_overflow at 0x0081D160. Adding only
/D_STLP_NO_EXCEPTIONS gave the retail 286 bytes and retained copy
construction with unwind state at 0x0081C6B0 and 0x0081C8D0. The eleven
vector rows and all ten player methods verified together. The same
45-byte uninitialized copy and 41-byte fill wrappers can be checked at
0x0081C940 and 0x0081C970.

### GameLogic member pointer and the later loop reloads

In GameLogicLoadAllObjects0038F7B0.cpp, MSVC 7.1 with /MD /EHsc,
_STLP_USE_STATIC_LIB and _STLP_NO_EXCEPTIONS emitted the full 7,643 bytes
of GameLogic::startNewGame at 0x00394260 with two loads reversed at +0x131B.
Direct calls to both typed TaintManager forwarders loaded EDI from ESP+0x14
before EBX from ESP+0x2C. Calling only rva00880E20 through a local typed
pointer to member restored the retail EBX then EDI order. Using a member
pointer for rva00880E30 alone or for both calls kept the mismatch. All
three TaintManager call relocations retained their offsets in these trials.

In taintmanager_impl.cpp with /GX, a visible empty definition of the grid
reset hook at 0x008811A0 shortened bfmeResetGrid from 82 bytes to 70 even
with __declspec(noinline). Keeping its definition in TaintGridUpdate.cpp
restored the call. The same 82-byte entry now lives in TaintManager.cpp
as the subsystem init override at 0x00881070. The grid update target
at 0x008811D0 likewise must stay separate from the 8-byte forwarding
method at 0x00880E00. With the empty update visible, MSVC 7.1 emitted
only RET even with __declspec(noinline). See
targets/game/reverse/identity_evidence/taintmanager-grid.md.

## Apt value destruction and the base table

In game/Libraries/Source/Apt/Rva00899560AptValueCtor.cpp under MSVC 7.1
with the default game flags, an implicit base destructor produced the
seven bytes C7 01 imm32 C3 for 008996A0 and four siblings, but the
DIR32 at +2 referenced each derived table. An explicit empty in-class
base destructor produced the same instruction bytes with the correct
Rva00899560Value table at VA 01135D68 and eliminated the extra derived
tables and deleting destructors. The separate eight-byte object cleanup
methods use a qualified call to that base destructor. In this unit the
unqualified form also emitted a scalar deleting helper and a reference
to global delete. See targets/game/reverse/identity_evidence/apt-pool-and-display-list.md.

### Apt temporary string destruction in replace-all

In Apt/string/EAString.cpp, MSVC 7.1 with /O2 /DNDEBUG /MD /EHsc
stored eax at [esp+14h] instead of [esp+10h] at offset 108 in
0089E2B0 when an inherited template destructor released the buffer.
Later instructions also drifted by three bytes. In an isolated trial,
keeping the base storage and moving the release into the EAStringC
destructor restored all 503 bytes. The consolidated class keeps that
destructor directly on EAStringC. This test isolates destructor
ownership for this unit. It does not establish a general register
allocation rule.

### Reusing the Apt display-list base table

In AptDisplayList.cpp, MSVC 7.1 emitted a second deleting destructor
for the base. Its child call went directly to 0089CC70 instead of
the 008976E0 jump used by 008AB930. With the unit's default game
flags, novtable on the two intermediate records and an explicit
restore of the existing Gen_008AB930 table kept both call routes.
Loading the nested pointer into a local also shortened 008BE480
from 288 to 278 bytes. Reading it through the member at +0Ch on
each use restored the loads across free callbacks. See
targets/game/reverse/attempt_support/apt-display-list-deleting-slot.md.

## CollisionManager pair removal and ECX reuse

In `game/Libraries/Source/collisionmanager/collisionmanager_impl.cpp`,
MSVC 7.1 /O2 /Ob2 /MD /EHs with static STLport emitted the 127-byte
0x009A3300 table removal correctly after merging it with 0x009A3630,
but the caller loaded the table address outside the loop. The first
difference was at +0x15. The call moved from +0x6A to +0x64.
The caller needs a 0x2C stack key, while stored entries add two links.

With those types fixed, adding `inline` on the out-of-class definition
of Rva009A3300HashTable::remove restored the LEA at +0x5D and the
call at +0x6A. The compiler still emitted the standalone callee and
matched all 190 caller bytes. Marking it noinline alone did not help.
The observed difference is consistent with changed register reuse
across a visible call. It does not establish a general inlining rule.

## Releasing the device reset guard under /EHsc

In game/GameEngineDevice/Source/W3DDevice/Common/System/DeviceReset_releaseResources_rva0090F050.cpp,
MSVC 7.1 with /O2 /GR- /EHsc- emitted 193 bytes for the reset loop
with the inline virtual lock destructor. The 175-byte retail caller at
0x0090F050 lacks the store of -1 to the unwind state before the
conditional LeaveCriticalSection call. The extra code also changed
the first branch and aligned the loop differently.

Adding /EHsc to this translation unit removed the store and matched all
175 bytes. Both /EHs alone and an explicit throw() on the destructor
retained the 193-byte shape. The /EHsc result is consistent with the
compiler treating the C import as nonthrowing. The 52-byte deleting
destructor at 0x00886F80 matched under both settings.

## Apt action handler: typed local copies of the parameters

In `game/Libraries/Source/Apt/AptActionInterpreter.cpp`, the 520-byte
handler at 0x008CF1B0 matched as a free function taking its two view
types directly. Rewritten as the static member
`AptActionInterpreter::_FunctionAptActionTry(AptActionInterpreter *,
LocalContextT *)` with the views copied into two typed locals at the
top, MSVC 7.1 (`/O2 /MD /EHsc`) swapped two loads at +0x1B0: retail
reads `[esi+4]` into EDX and then `[esi]` into EBX; the compiled body
read `[esi]` into EDX and `[esi+4]` into EBX. The sum is the same.

Reordering the operands of that address expression, reordering the two
local declarations, `const` locals and reference aliases of the
parameters all left the swap in place. Casting the parameters at each
use, with no local copy, restored all 520 bytes. Ten sibling handlers
converted the same way matched with the local copies, so this is one
observation in one body, consistent with the extra locals changing
which value is assigned a register first. It does not establish a
general rule.

### Reload order at inflate state transitions

In D3DXInflateBlocks.cpp, keep the four independent LOADIN reads
in n, b, p, k order. The default LOAD macro swaps two reloads in the
1868-byte inflate_blocks dispatch under VC7.1 /O1 /Oi /Gz.
Check the resulting register choices in the block decoder. Leave the common zlib headers alone.

### Field reuse at a null check before a call

For the first blocks test in D3DXInflate.cpp (inflateEnd and
inflateSyncPoint), read the field through a volatile-qualified
internal_state pointer. VC7.1 then reloads the pointer for the
call argument. Qualifying the whole stream would affect unrelated
reads. Confirm both the compare and the push against the original.

### Preserve integer promotions when translating C ternaries

In the D3DX zlib 1.1.4 deflate and trees modules, a conditional
with two byte arms can keep a byte type in C++. Make the C integer
promotions explicit for d_code and MAX. Check the zero extensions
in both arms and in each inlined caller. Keeping the change local
avoids affecting other builds of the bundled compression sources.

### STLport bucket subscripts in SelectionTranslator

VC7.1 can emit a different out-of-line vector<void*> subscript even
when the inlined indexing in the caller is correct. In the translation
unit for 0x005B8520, specialize both const and mutable subscripts using
a local iterator initialized from _M_start. Limit
`#pragma optimize("g",off)` to the two definitions and restore the original options afterwards.
Verify the two 32-byte copies at 0x0082B250 and 0x0082B270 as well as
the 4578-byte selection caller. Recheck the link census because a
matching caller alone does not prove which copy will be selected.

### Apt value constructors: one inline form, and its out-of-line copies

Two measured effects, VC7.1 with `/DNDEBUG /MD /EHsc`, in
`game/Libraries/Source/Apt/AptValue.h` and the files under `AptValue/`.

The base constructor sets the type bits in `m_flags`. Written through a
local copy of the flags, it reproduces the inline copies in the integer,
Boolean and float factories, but in the out-of-line string constructor at
0x008A9B00 the flags land in EDX and the registry's count pointer in ECX,
the reverse of retail (11 bytes differ, same size). Updating `m_flags`
in place (`m_flags = ...; m_flags |= 0x40000000;`) reproduces all four.
Why the local changes the allocation only in the out-of-line body is not
established.

Retail also has out-of-line copies of the three inline constructors
(0x008A1110, 0x008995E0, 0x008A4C00, 101 bytes each) with the base
constructor and the registry insert inline inside them. A caller defined
under `#pragma inline_depth(0)` makes the compiler emit each copy, and the
copy itself, defined in the header before the pragma, keeps its own
inlining: all three are exact. The caller is a stand-in marked
absent-from-retail; which retail function failed to inline them is not
known. Verified in `AptValue/AptBoolean.cpp` and `AptValue/AptFloat.cpp`.

### Coord2D float constants and section placement

With MSVC 7.1 `/O2 /GR- /EHsc-`, MathCoord2D.cpp matched instruction bytes
but used two external globals for zero and one. Placing its local constants
together also contradicted retail data at the length estimate. Using
`0.0f`, `1.0f` and `0.25f` directly emitted individual `__real@` references
at the same six relocation sites. All six kept the same retail targets.
Using a named static zero instead produced conflicting section bases.
Check both the instruction bytes and the referenced sections before using
this transformation elsewhere. See
`targets/game/reverse/identity_evidence/math-library.md`.

### Keeping Coord3D subtraction inline at one call site

For MSVC 7.1 /O2 /Ob1, ordinary inline visibility of Coord3D::operator-=
made AIAttackMeleeHordeApproachTargetState::computePath at 0x00182F70
emit an extra call and shrink from 1,107 bytes to 1,083. Forcing expansion
globally changed four other callers. Selecting __forceinline just in
AIAttackMeleeHordeApproachTargetState_computePath.cpp restored both expanded
subtractions and the 1,107-byte body. Other consumers use ordinary inline.
The shared definition is in game/Libraries/Source/math/MathCoord3D.h.

### Coord3D normalization in shared headers

In the MSVC 7.1 /O2 Math header trial, keeping normalize() visible with
__declspec(noinline) preserved the 79-byte body at 0x000FB930. The callers
at 0x0016E9C0 and 0x0016EE00 shrank from 669 to 613 bytes with that call.
Selecting __forceinline in those two units restored the two expanded bodies.
At 0x002705D0 even the visible out-of-line definition changed the x87 operands
at +0x5B in a 783-byte caller. Including only the declarations in that unit
restored the retail instructions. See MathCoord3D.h and the three game sources
named for those caller addresses.
