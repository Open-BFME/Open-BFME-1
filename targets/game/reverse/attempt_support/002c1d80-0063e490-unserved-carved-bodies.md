# The carved anonymous lane, measured: two bodies `carve_unclaimed.py` cannot serve
## (squad25, 2026-11-30)

Lane: anonymous bodies found by boundary evidence. This note records the *complete*
inventory of free-standing unclaimed `.text` bodies in
`inputs/baselines/bfme1/retail-1.03-unpacked` at census 2026-11-29
(`bae96e9c26`), the identity evidence for the two bodies the carver omits, and
the measured reasons the rest of the unclaimed tail is not work. No body was
landed from this lane; nothing here claims a byte match.

## 1. Inventory of the whole unclaimed tail

`python3 tools/carve_unclaimed.py` serves 8 candidates, of which 7 are real
starts and 1 (`0x0007AC77`) is a register-dependent continuation of
`GameEngine::init` already retired in `re_attempts.log` (#24024, #29117).

Sweeping `functions.csv` + `carved.csv` intervals out of `.text` and decoding
every `int3`-fenced chunk with capstone (scratch script, not committed) leaves
these free-standing bodies only:

| RVA | extent | start evidence | identity |
| --- | --- | --- | --- |
| `0x00165D50` | 2333 B | ILT `0x00026EE5` ← `AIPlayer::queueUnits` 0x00167E80 +0x22 | `?queueSupplyTruck@AIPlayer@@IAEXXZ`, banked 0.9957 |
| `0x00289E50` | 806 B | ILT `0x0002AB8A`, slot 0 of vtable `0x00CC7E54`-class table installed by ctor `0x00289880` | `?update@BroadcastStealthUpdate@@UAE?AW4UpdateSleepTime@@XZ`, banked 0.9926 |
| `0x002BB170` | 1261 B | ILT `0x00043545` ← `?bfmeRunETC@BfmeHostETC@@QAEPAXPAX00000@Z` 0x002BB7A0 +0x59 | unknown |
| `0x00394260` | 7643 B | ILT `0x00012F7B`; called by `?d_00113280@@YAXXZ` +0x551 | `GameLogic::startNewGame` (sibling callees all rowed) |
| `0x0068C400` | 2248 B | ILT `0x00006A87` ← `Rva006870F0State::step` +0x157 (= LANAPI::update) | MSG_REQUEST_JOIN handler, banked 0.17 twice |
| `0x00778590` | 3986 B | ILT `0x0001FC44`, no image dword reference | claimed `ModelConditionInfo::validateCachedBones` (disputed) |
| `0x002C1D80` | 1015 B | ILT `0x000133D6` (see §2) | GiantBirdAIUpdate command-interface slot 1 |
| `0x0063E490` | 1187 B | ILT `0x000314AD` (see §3) | GameSpy library, out of lane |

Everything else in the 83,909 uncovered bytes is one of:

* **69 fragments of 34-35 bytes** beginning `50 b8 cc cd ce cf b8 ...` and
  ending in a bare `mov eax,[ebp-0x10] / pop esi / mov esp,ebp / pop ebp /
  ret`: MSVC `/Zi` edit-and-continue pads followed by a borrowed epilogue, with
  no prologue, no in-image reference and no caller. Every one of them lies
  inside a baseline `no_ground_truth` (SafeDisc-stripped) range —
  `eligibility.no_ground_truth` returns True for `0x0006CF4A`, `0x00097ACA` and
  `0x0038449A`. They are not compiler output; no source can reproduce them.
* **the small leaves are all tombstoned, and re-landing one fails the
  pre-commit guard.** I tried to close three of them (`0x008DA830`,
  `0x0090C7D0`, `0x009E0250`, each exactly `8b c1 c3`, 16-aligned, int3 on both
  sides, no REL32 caller, no ILT thunk, no dword VA anywhere in the image) as a
  homogeneous batch in `UnclaimedThisReturners.cpp`. `add_match_batch` verified
  the TU (87/87 matched) and then `check_csv` refused all three: every one is
  already in `targets/game/reverse/deleted_rows.csv` with its reason
  ("address-derived this-returner withdrawn before push: neighbours are
  STLport/vendored/inputs-reference rows so the library identity may be
  recoverable", and for `0x0090C7D0` "symbols.csv pins
  `?Unlock@Rva0090C710SurfaceLockView@@QAEXXZ` here (W3DShroud::render
  caller)"). The same file tombstones the rest of the tail: the four
  `8bc1c3` leaves at `0x008452F0`-`0x00845440`, the dword getters around
  `0x0083FCC0`-`0x0084A6A0` (35f24f1bb8), `0x007FA660`
  (`??0Rva007FA660VfptrCtor`, "its vftable has an existing owner class whose TU
  defines no matching member"), `0x009EE5F0` (renamed twice, vftable owner) and
  `0x00AFE6A0` ("WeaponSet Lookup is a non-code .data pointer table"). **Query
  `deleted_rows.csv` before writing any address-named leaf**: the whole small
  body tail of this lane is closed on purpose, not by oversight.
* interiors of rowed bodies (`0x00634EC0`, `0x0076E7F0`, `0x001888B0`) whose
  ledger row starts 0x20-0x31 bytes later, and one 5-byte `?j_` thunk target
  (`0x009EF900`).

## 2. `0x002C1D80`, 1015 B — GiantBirdAIUpdate command-interface slot 1

Boundary: start immediately after the int3 padding that follows the 5-byte row
at `0x002C1D70`; `SEH` prologue `push -1 / mov eax,fs:[0] / push eh_00c13b1b`;
one plain `ret` at `0x002C2107`; the tail is the switch case code plus **two
inline jump tables**, dispatching at `0x002C20B0` (table RVA `0x002C213C`) and
`0x002C2119` (table RVA `0x002C2160`), so the last executable byte is
`0x002C2176` and `int3` padding resumes at `0x002C2177`. This data tail is why
`carve_unclaimed.py` refuses the chunk: there is no decoded `ret`/`jmp`
terminal immediately before the fence.

Identity, from the image (not from bytes):

* The body's only image reference is the ILT thunk `?j_000133d6` at `0x000133D6`
  (`jmp 0x6c1d80`).
* The dword `0x004133D6` occurs exactly once in the image: as **slot 1** of the
  three-slot table at RVA `0x00CC7E68`, whose slot 0 is the already matched
  `?aiDoCommand@GiantBirdAIUpdate@@UAEXPBUAICommandParms@@@Z` (`0x002C2E30`,
  397 B, `GiantBirdAIUpdate_aiDoCommand.cpp`) and whose slot 2 is the rowed
  address-named body `?dup_0027f4a0@@YAXXZ` (`0x0027F4A0`).
* That table is installed at `??0GiantBirdAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z`
  `0x002C2430`+0x52 and re-installed at `??1GiantBirdAIUpdate@@UAE@XZ`
  `0x002C2720`+0x37, both matched rows.
* Receiver adjustment: `mov esi,ecx` then `lea ebx,[esi-0x10]` ⇒ the interface
  `this` is the owner `+0x10`, and the body reads `this+0x33C` (an ObjectID
  compared to `-1`), `this+0x480` (early-out flag), `this+0x460`/`this+0x464`
  (floats scaled by `0x01096EC0` and `0x010A13C0`), `this-8` (module data) and
  `this+0x1BC`.
* `callees.py` reports 15 distinct targets, **0 unresolved**; all 15 resolve to
  matched rows:
  `Thing::getHeightAboveTerrain`, `Overridable::getFinalOverride`,
  `Rva002BC260GoalOwner::run`, `normalizeAngle`,
  `AICommandParms::~AICommandParms`,
  `AICommandParms::AICommandParms(AICommandType,CommandSourceType)`,
  `AICommandParmsStorage::reconstitute`, `Coord3D::normalize`,
  `Coord3D::GetLengthEstimate`, `Object::setStatus`,
  `Object::notifyModelConditionChanged`, `Thing::setPositionZ`,
  `Thing::setOrientation`, `Thing::bfmeRelativeAngleTo`,
  `Rva002C1480Owner::method` (PassengerRelease).

Verdict: **identity of the slot is proven, the method name is not.** BFME 2's
`AICommandInterface` has one virtual (`aiDoCommand`); BFME 1's table has three,
so slots 1 and 2 are BFME-only additions with no EA name in any reference the
repo holds. If this body is ever written it must keep the address
(`?rva002C1D80@GiantBirdAIUpdate@@UAEXXZ`), ABI `UAE` = public virtual
`__thiscall void(void)` (plain `ret`, no stack args).

Cost note for the next agent: two inline switch tables plus 15 calls, 1015 B.
The body is a *command-side* helper that builds `AICommandParms` through the
storage `reconstitute`, rewrites orientation/height above terrain, and flags
object statuses — it is **not** `aiDoCommand` (that row already exists at
`0x002C2E30`) and it is not the GiantBird flight/gravity update.

## 3. `0x0063E490`, 1187 B — GameSpy, out of the address-name lane

Extent `0x0063E490..0x0063E934` (SEH prologue, `ret 8` at `0x0063E607`, a
second dispatch tail, then `int3` at `0x0063E935`; note the extent again ends in
case/table data, which is why the carver skips it). Its only image reference is
ILT thunk `0x000314AD`, and that thunk is called from `+0` of
`?connectCallback@BuddyThreadClass@@QAEXPAVGPConnection@@PAUGPConnectResponseArg@@@Z`
— `GPConnection`, `BuddyThreadClass`, `GPConnectResponseArg`: vendored GameSpy
`Peer`/`qr2` machinery. No game-side caller, no vtable. Address-naming this
would hide a recoverable library identity, which is the same rule that withdrew
the 19 dword getters (35f24f1bb8). Recorded as a library lead, not as lane work.

## State of the lane after this pass

The only work left in this lane is the eight free-standing bodies in §1: six
served by `carve_unclaimed.py`, two recorded here. Two of them hold banks at
0.99+ that are walled on a compiler tie (measured today, see
`00289e50-tail-regalloc-20261106.md`), two are 2248 B and 7643 B with prior
0.17 selections, one is `GameLogic::startNewGame` at 7643 B, one is the
disputed `0x00778590`, and two are the bodies in §2 and §3. There is no
sub-1 KB anonymous body, no exact twin, no masked-relocation twin (checked for
all eight against every rowed body of the same size) and no unclaimed leaf.

## Next steps that are worth a body

1. `?update@BroadcastStealthUpdate` (`0x00289E50`, 806 B) and
   `?queueSupplyTruck@AIPlayer` (`0x00165D50`, 2333 B) are both at
   register/operand ties (6 and 10 bytes). Both banks stand; see
   `00289e50-tail-regalloc-20261106.md` for the variants measured refuted
   today.
2. `0x002BB170` (1261 B) is the only carved body with no attempt log at all.
   Its sole caller is the address-named forwarder
   `?bfmeRunETC@BfmeHostETC@@QAEPAXPAX00000@Z` (`0x002BB7A0`), which passes six
   arguments and ignores the first; the body scatters objects around a
   position using `BfmeGeometryInfo::boxMajorRadius`/`boxMinorRadius` scaled by
   `0x0109B46C`, `GetGameLogicRandomValueReal(-PI, PI)` and `fsin`/`fcos`.
   Identity is *not* proven, so it stays anonymous even if reconstructed.
3. `0x002C1D80` is identity-clean and worth a donor sweep in BFME 2's
   `Code/GameEngine/Source/GameLogic/Object/Update/AIUpdate/` only for the
   `AICommandParms` idioms; BFME 2 has no third command-interface virtual, so
   no donor body exists for the switch.

## 4. What slot 1 of the 3-slot table actually is (measured, closes the identity question)

`0x002C1D80` is slot 1 of the table at RVA `0x00CC7E68` (VA `0x010C7E68`). The
matched row for slot 0, `?aiDoCommand@GiantBirdAIUpdate@@UAEXPBUAICommandParms@@@Z`
(`0x002C2E30`, 397 B), already names that table in its own notes: *"constructor
`0x002C2430` installs secondary AICommandInterface vtable `0x010C7E68`; slot 0
ILT `0x00005DA8` resolves to this body."* So the table is the secondary
`AICommandInterface` vtable that `GiantBirdAIUpdate` (or the class the matched
ctor `0x002C2430` builds) installs at owner+0x10, and slot 1 is that interface's
**second virtual**.

Slot 2 looked like the informative one and is not: it is the 13-byte gen-alias
`?dup_0027f4a0@@YAXXZ` (`0x0027F4A0`, matched, `gen-alias;object-symbol=
?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ`). Its
whole body is `mov eax,[esp+4] / mov dword ptr [eax],8 / ret 4` — a constant-8
flag write, i.e. COMDAT-shared by shape, not by semantics. It tells us slot 2
returns/writes a flags word and nothing about slot 1.

The donor cannot name slot 1 either, and this is now evidence rather than
assumption: BFME 2's interface declares **one** pure virtual and then inline
non-virtual command wrappers —
`inputs/reference/open-bfme-2/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h:120-123`
(`class AICommandInterface { public: virtual void aiDoCommand(const
AICommandParms *) = 0; ... }`). BFME 1 grew the interface to three virtuals; the
donor never had virtual 2 at all, so no donor body for `0x002C1D80` exists and
the name cannot be proven from source.

Consequence for whoever takes this body: the identity of `0x002C1D80` **is**
proven (virtual 2 of `AICommandInterface` as BFME 1 extended it, installed by
`0x002C2430`), but the virtual's *name* is not, so per the identity rule it must
still ship address-derived (`Rva002C1D80::…`) with this note cited. Reconstruction
is otherwise well-supported: all 15 callees are rowed, slot 0's source
(`GiantBirdAIUpdate_aiDoCommand.cpp`) is matched and is the style template, and
the 1015 B extent contains two inline jump tables at `0x2C213C`/`0x2C2160`.

## 5. The two sub-300 B picker candidates are frame-sharing fragments, not bodies

`carve_unclaimed.py` also serves `0x0007AC77` (131 B, "rel32-call/jmp, 1 caller")
and `0x00C2C9B7` (11 B, ghidra `Unwind@0102c9b7`). Neither is a function; both
are measured here so the picker is not walked again.

**`0x0007AC77`.** It has no prologue: the first instructions are
`cmp eax,esi / je / mov edx,[eax] / mov ecx,eax / call [edx+4]`, and the body
freely reads `[ebp+0xf]`, `[ebp+0xb]`, `[ebp-0xc]` and finishes
`mov ecx,[ebp-0xc] / pop edi / pop esi / mov fs:[0],ecx / pop ebx / mov esp,ebp
/ pop ebp / ret 8` — i.e. it consumes an ebp/edi/esi frame its caller built and
restores that caller's SEH cookie. The only xref is a `jmp` from `0x0007A9FE`
inside `?b_0047a9e0@@YAXXZ` (`0x0007A9E0`, 40 B, itself an address-named
fragment), which is `test al,al / je 0x7AC72 / push 0xa; push 0xa; push 0x12c;
call ?j_0002a5ae / mov [0x12EF18C],eax / jmp 0x7AC77` — the cold half of a
`if (!global) global = alloc(...)` that rejoins at `0x7AC77`, with its warm half
at `0x7AC72` (`mov eax,[0x12EF18C] / cmp eax,esi / …`). Both entries are
fragments of one unrowed, EH-heavy enclosing function laid out in pieces; the
region's other fragments are ad-hoc rows, not the head.

**`0x00C2C9B7`.** Eleven bytes: `mov ecx,[ebp-0x1DC] / jmp ?j_0003b304`. A
frame-relative load plus a tail `jmp` is an unwind/thunk fragment, and ghidra's
own name (`Unwind@0102c9b7`) says the same. Nothing to reconstruct.

Consequence: the lane's real surface is exactly the eight bodies of §1 — the
sub-1 KB end of the carved lane is exhausted, and a reconstruction of any of the
eight would be a multi-hundred-byte blind match. The two candidates above are
false positives of the carve heuristic (a `rel32` into the middle of a function
counts as "start evidence"), which is worth knowing before trusting a carved
start again.

## 6. Shape of `0x002C1D80` measured, and which served dumps are really fragments

The body was disassembled in full (292 instructions, 1015 B, code ends about
+0x3E0 and the last 0x30 bytes are the two inline jump tables
`0x2C213C`/`0x2C2160`). Shape, for whoever reconstructs it:

* SEH frame `push -1 / push 0x01013B1B / mov fs:[0],esp / sub esp,0xB0 /
  push ebx,ebp,esi,edi`; 36 branch sites; 15 distinct callees, all rowed
  (`?j_00001c30`, `?j_000022bb`, `?j_0000795a`, `?j_0000991c` x5, `?j_00017c2e`,
  `?j_0002191d`, `?j_000281ff`, `?j_0002b9d1` (twice), `?j_0002bd82`,
  `?j_00030ea4`, `?j_000307e7`, `?j_0003371c`, `?j_00036aa2`, `?j_000399A5`,
  `?j_00049413`).
* `mov esi,ecx` then `lea ebx,[esi-0x10]`: the interface subobject is at
  owner+0x10, so `esi` walks the owner and `ebx` is the owner base. Early outs
  on the byte at owner+0x480 and on owner+0x33C == -1.
* Two in-place float scalings, `[esi+0x464] *= [0x01096EC0]` and
  `[esi+0x460] *= [0x010A13C0]`, plus `fild`/`fcompp` guarded block; the x87
  sequence is the reason this body is not a cheap match even though the callees
  all resolve.
* Reads `[esi+0x1BC]`, takes element+4, tests it and its +4 member, then calls
  through it; builds a local container with `push 2 / push -1 /
  ?j_00030ea4` + `?j_0002b9d1` and passes it to the owner vtable slot at
  owner+0x10 (`call dword ptr [edx]`). Also touches owner+0x2E0..+0x2F0 style
  AICommandParms offsets via `[esi+0x488]`, `[esi+0x48C]`, `[esi+0x490]`.

Verdict: attempted extent measured, no donor body (see §4), 1015 B with an x87
and SEH spine — the fleet's remaining carved surface stays a multi-hour blind
match and was banked rather than half-written.

**Served dump candidates that are fragments.** Sweeping the 42 items
`list_naked_candidates.py game` serves (escaping branch target, or an extent that
does not end in `ret`/`int3`) leaves 32 complete functions and 10 fragments. A
*conditional* jump out of the recorded extent means the extent is short of the
function, and five candidates do exactly that: `?d_0006bbe0` (`jne` to
`0x6BF76`), `?d_0083cb60` (`je` to `0x83CBDA`), `?d_0083d930` (`je` to
`0x83D9AA`), `?d_001107b0` (`je` to `0x110A0B`), `?d_006b8a60` (`je 0x6B912A`,
`ja 0x6B90BF`). Four more stop mid-body without a return (`?d_000f2d50`,
`?d_0024c010`, `?updateGenericScripts@Team`, `?d_006b8a60`). Escaping `jmp` alone
is a legal tail call and is *not* evidence of a short extent
(`?d_00110992`, `?onEnter@AIMoveToState`).

**The three named items in that queue are not cheap re-attempts.**
`?update@WaypointMap@@QAEXXZ` (`0x454EF0`, 366 B) is logged `blocked`
(reference C++ gives 361 B and misses retail's ESP-relative SEH frame) even
though a finished donor reconstruction is parked unlanded in
`inputs/reference/open-bfme-2/Code/GameEngine/Source/GameClient/WaypointMapUpdate.cpp`;
`?isMusicAlreadyLoaded@AudioManager` has four earlier attempts
(411/413/465 B against 456 B, +0x70 vs +0x40 hash table); `?reloadWithBonus@Weapon`
is one of the six measured codegen walls.

## 7. `WaypointMap::update`: the 5-byte gap, now attributed (probe evidence)

The donor reconstruction parked in
`inputs/reference/open-bfme-2/Code/GameEngine/Source/GameClient/WaypointMapUpdate.cpp`
compiles against the donor include roots and probes as **333 B vs retail 366**
(`python3 tools/probe.py <copy> '?update@WaypointMap@@QAEXXZ' 0x00454EF0`; the
copy needs the `// cl:` line rewritten to
`/Iinputs/reference/open-bfme-2/...` roots plus
`/Iinputs/reference/open-bfme-2/Code/GameEngine/Source/GameClient` so the
`"../../Include/Common/NameKeyGenerator.h"` spelling resolves). Measurements
taken this session:

* baseline donor body: `333 B, 23 relocs, 227 non-reloc diffs, 20 relocation
  sites misaligned`;
* the same body with `clear();` deleted: `330 B` — so our `clear()` costs **6
  bytes (a `mov ecx,ebx; call` pair) while retail inlines 36 bytes** at
  +0x43..+0x66 (`cmp [ebx+4],edi` / `je` / `mov eax,[ebx]` / `mov ecx,[eax+4]` /
  `push ecx` / `call _M_erase` / three header resets / `mov [ebx+4],edi`).
  Inlining that reset is therefore worth ~30 bytes, which is the whole size gap
  and the reason the earlier attempt measured 361: 333 − 6 + 36 ≈ 363.
* `/Ob2` on the `// cl:` line changes nothing (still 333), and the shim's
  `clear()` has no inline body to expand, so the reset has to be spelled out
  against the tree view, not forced with a flag.
* `__try`/`__except` around the find/insert region is **not** the source of
  retail's trylevel writes: MSVC rejects it with C2712 ("cannot use __try in
  functions that require object unwinding") precisely because the AsciiString
  local needs a destructor. Retail's `mov [esp+0x24],edi` (state 0 at +0x8F) and
  `mov [esp+0x20],-1` (state −1 at +0x14E) are `/EHsc` object-lifetime state
  stores around the one destructible local, not an exception region.
* What is left after the inline reset is register allocation: retail keeps
  `ebx=this`, `ebp=&numStartSpots`, `esi=node`, `edi=0` live from the prologue
  (it pushes all four at +0x1D..+0x20 and hoists `mov eax,[0x12F1588]` into the
  registration block), while ours keeps `this` in ebp, pushes esi/edi only at
  the loop, and tests `m_waypoints` after `sub esp,8`. That is what the 3-byte
  and prologue-order differences come from.

So the body is not a frame-shape or EH wall: it is one spelled-out inline tree
reset plus a register-promotion rewrite. Banked at this diagnosis rather than
half-landed.

**Also confirmed for the next agent**: the three tree operations this body calls
are three *different* STLport instantiations and all rowed —
`_Rb_tree<AsciiString,pair<const AsciiString,Coord3D>,...>::_M_erase` at
`0x00077390` (INIMapCache.cpp), `_Rb_tree<AsciiString,Rva0038BFE0Value,...>::
_M_find<AsciiString>` at `0x0038BFE0` (WWLib/RvaTreeFindAsciiString.cpp), and
`map<AsciiString,Rva000C0D00Value,...>::operator[]` at `0x000C0D00`
(GameClient/Rva000C0D00WaypointMapIndex.cpp) — which is why the source must
reinterpret_cast the same object to three views instead of using one typed map.

Two more measured facts about spelling that reset, so the next attempt does not
pay for them twice:

* `_M_node_count` on this STLport's `_Rb_tree<AsciiString, pair<const
  AsciiString,Coord3D>, ...>` is **protected**, so the reset needs the TU-local
  `#define protected public` bridge (then `#undef protected`) before `<map>`.
* With the bridge in place the compiler then rejects `_M_begin` as "not a
  member" — this STLport's `_Rb_tree` does not expose `_M_begin`/`_M_end` under
  those names, so the reset has to be written against the raw node layout
  (`[this]` is the end-node pointer, `[this+4]` the count, and the end node's
  +4/+8/+0xC are parent/left/right) rather than against STLport accessors. That
  layout is what retail's 36-byte sequence at +0x43..+0x66 proves, so a
  TU-local view struct plus the rowed `_M_erase` at `0x00077390` is the way.
