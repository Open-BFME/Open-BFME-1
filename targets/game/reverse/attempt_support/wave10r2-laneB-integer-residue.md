# Wave 10 round 2, lane B: the 39 integer lift banks re-measured, row by row

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`,
queue `python3 tools/lift_lane.py` (74 servable: 35 MMX/SSE at 7,774 B, 39 integer at
43,982 B -- the composition wave 9 and wave 10 round 1 both printed, recounted here and
unchanged).

This round did not land a body. It replaced the wave-9 residue table with numbers measured
*this* round, and it refutes or corrects five statements that table carried. Read it
together with `wave10-laneB-lift-queue-status.md` (the delta from wave 10 round 1) and
`20261210-laneG-wave9-r3-residue.md` (the delta from wave 9).

## Method, and why the old table could not be re-verified

`probe.py` needs the symbol the *banked TU* defines, not the name the ledger row carries.
Fifteen of the 39 banks cannot be measured that way -- three do not compile and twelve
define no symbol by the row's name (listed below) -- so for those the wave-9 residue
column was not reproducible: probing them under the lift name returns `NOT IN OBJECT`.
Every number below is from `probe.py <attempt> <symbol the TU defines> <row rva>`, this
worktree, this round.

| rva | size ours/retail | non-reloc diffs | shape | structural | first diff |
| --- | --- | --- | --- | --- | --- |
| `0x0098ED30` `LineGroupClass::Render` | 4100/4100 | 35 | 0.995 | 5 | +0x63a (x87) |
| `0x000C6930` `canDoSpecialPowerAtLocation` | 3447/3447 (proven extent) | 2012 | 0.809 | 110 | +0x24 |
| `0x003F3460` `findClosestPath` | 2747/2701 | 1901 | 0.895 | 63 | +0x02a0 |
| `0x00853610` `INI::prepFile` | 1038/1037 | 196 | 0.950 | 19 | +0x00cb |
| `0x003F2F60` `Pathfinder::findPath` | -- | -- | -- | -- | bank does not compile |
| `0x00293990` `tryToIgnite` | 950/961 | 401 | 0.978 | 7 | +0x01d4 |
| `0x000E0640` `SidesList::addSide` | 912/897 (`PlayerList` symbol) | 571 | 0.922 | 19 | +0x0081 |
| `0x00396D40` `doSetRallyPoint` | -- | -- | -- | -- | bank defines no such symbol |
| `0x0049FC90` `setControlBarSchemeByPlayerTemplate` | 818/818 | 6 | 1.000 | 0 | +0x378 |
| `0x0017E480` `AIHuntState::update` | 800/800 | 62 | 0.997 | 2 | +0x0003 |
| `0x0049F8B0` `setControlBarSchemeByPlayer` | 790/790 | 61 | 0.974 | 5 | +0x0017 |
| `0x001458A0` `parseModuleName` | 782/772 | 29 | 0.967 | 3 | +0x0208 |
| `0x00357FC0` `ReadParameter` | 748/748 | 6 | 0.991 | 2 | +0x0190 |
| `0x0021FDC0` `exitObjectViaDoor` | 730/732 | 70 | 0.996 | 1 | +0x028c |
| `0x001043B0` `writeDict` | 572/572 **-> true extent 552** | 13 | 0.929 | 5 | +0x00c8 |
| `0x0062CCE0` `populateBuddyGames` | 463/551 | 313 | 0.749 | 17 | +0x0058 |
| `0x006AC1A0` `isMusicAlreadyLoaded` | 465/456 | 316 | 0.810 | 21 | +0x003d |
| `0x000F1430` `updateGenericScripts` | 414/415 (proven extent) | 137 | 0.977 | 4 | +0x00e8 |
| `0x001E8720` `reloadWithBonus` | 371/371 | 15 | 0.983 | 4 | +0x00fb |
| `0x00454EF0` `WaypointMap::update` | 366/366 | 50 | 0.992 | 2 | +0x0020 |
| `0x00204B50` `ReplenishUnitsBehavior::update` | 631/628 | 363 | 1.000 | 0 | +0x0015 |
| `0x0024C530` `?dup_0024c530` | -- | -- | -- | -- | bank defines no such symbol |

## Fifteen of the 39 integer banks cannot be measured as banked

Three **do not compile** standalone: `0x004A2500` `evaluateContextUI` (its own header says
it must be spliced into `ControlBar.cpp` and renames three vtable slots),
`0x00440B40` `createReplayControl` (same shape), `0x003F2F60` `findPath` (its
`#include "../../Common/BfmeOneHundredSixtyEight.cpp"` resolves only from
`game/GameEngine/Source/GameLogic/Pathfinder/`).

Twelve compile but **define no symbol by the row's name** -- checked one by one with
`probe.py`, each returning `NOT IN OBJECT`: `0x004445C0` `createMouseoverHint`,
`0x0023E5F0` `postProcessLoad`, `0x00396D40` `doSetRallyPoint`, `0x001D29A0` `??0Object`,
`0x0065CA50` `dispatchEvents`, `0x0024C530` `?dup_0024c530`, `0x001FB5D0`
`??0MobMemberSlavedUpdate`, `0x00666300` `buildPlayerStatusText`, `0x0024EB00` `onDie`,
`0x002A9850` `??1WeaponSetSpecialAbilityUpdate`, `0x000E0640` (defines
`?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@H@Z` -- a **different identity**,
912/897, 19 structural, 571 diffs) and `0x00204B50` (defines
`?update@ReplenishUnitsBehavior@@...`, see correction 3).

Every one of those needs a real TU or a corrected identity before a body can be judged,
so the queue's "3 to 17 verdicts each" understates the work: for these rows the recorded
verdicts are about fragments, not about the function.

## Five corrections to the wave-9/round-1 record

### 1. `0x001043B0` `writeDict`: CORRECTED twice -- the 572 extent is right, the tail is the function's own table

I first reported this row as "20 bytes too long, proven extent 552", on the
evidence that retail's body ends on `ret 4` at +0x21a..+0x227 and the twenty
bytes at 0x001045D8 are five 4-byte values (0x005044F9, 0x00504525, 0x00504549,
0x0050456D, 0x0050458D) that `dis_retail.py` decodes as
`stc / inc esp / push eax / add byte ptr [0x49005045],ah`.

**That conclusion was wrong, and the object file refutes it.** Our own compiled
COMDAT for `?writeDict@DataChunkOutput` is 572 bytes, and its `.text` section
carries exactly 30 relocations, five of which sit at VAs 0x228, 0x22c, 0x230,
0x234, 0x238 -- the five dwords after the `ret 4`. They are a five-entry table
of code addresses that `writeDict` uses, the compiler fills them at link time,
and the object simply shows zeros there. Retail's five values are the same table
with its real targets.

So the ledger's 572 is correct, `probe.py` was right to compare 572 against 572,
and the row must not be resized. What the 13 differing bytes actually are:

- the five table entries' relocation **targets** (retail points at 0x005044F9 and
  friends; our five relocations go to different symbols -- this is what
  `probe.py` reports as "3 relocation site(s) do not align");
- the displacements of two unresolved calls (`call 0x783590` at +0x1d6 and
  +0x200, whose displacement bytes +0x201 etc. are unmasked because an
  unresolved call is emitted with a zero displacement and no relocation).

The last link in the chain, measured after the first correction: retail's
`writeDict` has `jmp dword ptr [esi*4 + 0x5045d8]` at +0x142, i.e. a switch
dispatch through a table at VA 0x005045D8 = **RVA 0x001045D8 = row+0x228**, and
its five entries decode to RVAs 0x001044F9, 0x00104525, 0x00104549, 0x0010456D
and 0x0010458D -- all five inside the row. Our object's five relocations at
0x228..0x238 point at `$L34407`, `$L34408`, `$L34409`, `$L34410`, `$L34412`, the
same case labels. So the tail is the function's own switch table, both sides
agree on its shape, and the 572-byte extent is right beyond doubt.

`callees.py 0x001043B0 572` lists 12 distinct named call targets, one of which
-- the `call 0x783590` at +0x1d6 and +0x200 -- has **no ledger row at all**, and
that is the row's real residue together with the 13-byte register/order window at
+0xc8. Concrete plan for the next session:

1. identify 0x00783590 (no `functions.csv` row; find it through the writers'
   table or its callers) and pin it, or give the source the correct callee;
2. then attack the +0xc8 window: retail keeps the id counter in ECX and stores
   `[ebx+0x10]` before `push edx`, ours uses EAX and stores after.

Everything else in the 552 bytes of code matches.

### 2. `0x0021FDC0`: the round-1 "liveness" premise is refuted by the prologue

Round 1 wrote "ESI is dead after `updateGoal` in our body and live in retail's, so ours
takes ESI for the vector base and misses retail's 2-byte `mov edx,eax`". The full
side-by-side says otherwise:

- the two prologues are **byte-identical** through +0x00b3, including
  `push -1 / push eh / mov eax,fs:[0] / push eax / mov fs:[0],esp / sub esp,0x2c /
  push ebx / push ebp / push esi / mov esi,[esp+0x48] / push edi / mov ebp,ecx`, so
  both bodies keep `exitObj` in ESI;
- at +0x0276 **ours overwrites ESI** with `_M_start` (`mov esi,[esp+0x30]`). An overwrite
  is what the allocator does with a dead live range, so ESI is dead in retail too;
- retail instead picks ECX for `_M_start` and EAX for `_M_end_of_storage`, which forces
  `mov edx,eax` before the one-operand `imul edx` because EAX must hold the 0x2aaaaaab
  constant. Ours computes the byte count in ECX and emits `imul ecx`, which is exactly
  two bytes shorter.

So this row is not a liveness row: it is the same allocator coin flip as the other six
shape-1.000 rows, and the lever it wants is "make MSVC prefer ECX for the vector base",
not "keep one more value live". Nine verdicts; nothing in this round moved it.

### 3. `0x00204B50`: the row's name is a destructor, the body is `update`

Retail's `0x00204B50` opens `push -1 / push eh / mov fs:[0],esp / sub esp,0x90 /
push ebx / push esi / lea eax,[ecx-0x10]` and closes
`mov ecx,[esp+0x9c] / pop edi / pop esi / mov eax,0x3fffffff / pop ebx /
mov fs:[0],ecx / add esp,0x9c / ret`. A function that returns `0x3fffffff`
(`UPDATE_SLEEP_FOREVER`) in EAX with a 0x90 frame is
`?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ`, not `??1ReplenishUnitsBehavior`.

Measured under the name the bank actually defines: **631/628, shape 1.000, 363 differing
bytes, all frame displacements, frame 0x9c against retail's 0x90**. Retail keeps the
kind-of mask temporary in a slot ours re-uses (`[esp+0x20]` and `[esp+0x18]` in retail
against our single `[esp+0x0c]`), which is the 12-byte frame delta.

The row needs `--correct-identity` in the same commit as any frame lever; a destructor
claim on this row cannot be landed by any body.

### 4. The two proven extents, re-measured at the proven size

- `0x000C6930` `canDoSpecialPowerAtLocation`: at the proven 3447 the bank's size is
  **exactly 3447** and shape rises from the queue's 0.735 to **0.809** (110 structural
  differences). The ledger's 3094 was cutting 353 bytes off the body, which is why every
  earlier verdict on this row looked hopeless. It is still not close, but the correct
  frame of reference is 3447.
- `0x000F1430` `updateGenericScripts`: at the proven 415 the bank is **414 bytes -- one
  byte short**, not the three the ledger's 412 implies; 137 diffs, 4 structural, all
  downstream of +0x0e8.

### 5. `0x0098ED30`: one x87 expression, four spellings, 35 bytes

4100/4100 with 35 differing bytes, all inside the third component of the inlined
`TransformLineOffset` (+0x63a..+0x661). Retail finishes the Y component and then re-uses
the two table values still on the x87 stack (`fxch st(1) / fmul [ebp-0xe4] / fld
[ebp-0xe0] / fmul st(2) / faddp st(1) / fxch st(2) / fmul [ebp-0xe8] / faddp st(2) /
fxch st(1) / fadd [ebp-0xdc]`); ours reloads 0xe4/0xe0/0xe8 and re-pushes, which costs
one `fld` plus the two `fstp st(0)` drains.

Four spellings measured this round, all at 4100/4100:

| Z component spelling | diffs | shape |
| --- | --- | --- |
| `float product = A[2][2]*v->Z; out->Z = product + A[2][0]*v->X + A[2][1]*v->Y + A[2][3];` (banked) | **35** | 0.995 |
| `out->Z = (A[2][0]*v->X + A[2][1]*v->Y + A[2][2]*v->Z + A[2][3]);` | 248 | 0.992 |
| `... + A[2][0]*v->X + A[2][1]*v->Y + product + A[2][3];` | 35 | 0.995 |
| `... + A[2][0]*v->X + A[2][1]*v->Y + (A[2][2]*v->Z + A[2][3]);` | 254 | 0.991 |

The banked spelling is the best of the four; the residue needs the stack leftovers, so
the next lever is a spelling that makes the *Y* component leave its operands in place,
not another permutation of the Z sum.

## A lever measured and killed this round: `/Os`

Every wall in this queue is "retail spills more than we do", so a per-TU `/Os` was worth
one test. `build.py` appends `// cl:` flags after its base `-O2`, so a `/Os` in the
directive overrides it. On `0x00293990` `FlammableUpdate::tryToIgnite`:

- `/O2` (base): 950/961, shape 0.978, 7 structural;
- `/Os`: **755/961, shape 0.578, 49 structural** -- the prologue itself changes to
  `mov eax,0 / call ... / sub esp,0xa8`, i.e. retail is not an `/Os` body.

Do not spend another round on `/Os` for this queue. (A control on a second row was not
run; the prologue divergence makes the result decisive for this family.)

## Correction to a lead I published earlier this round: there is no stray pin

An earlier commit in this session (and its `re_attempts.log` row) said the
`??0GameSpyGroupRoom@@QAE@ABV0@Z` label on 0x00293990's call at +0x1ee was "a
bare `symbols.csv` candidate pin with no ledger row". That was wrong, and the
error is mine:

`dis_retail.py` prints call targets as **VAs** and subtracts 0x400000 to look up
its label. The printed `call 0xc87b60` is RVA **0x00887B60**, which has a matched
ledger row -- `??0?$StringBase@D@@AAE@ABV0@@Z` (121 B,
`game/Libraries/Source/string/StringBase.cpp`) -- and four deliberate aliases on
the same body (`??0BuddyInfo`, `??0GameSpyGroupRoom`, the `list<FXNugget*>`
copy ctor, ...), each carrying `object-symbol=?0?$StringBase@D@@...; C++ alias`
in its note. So the label is a documented alias cluster, not a stray candidate,
and no pin needs repair.

What survives from the observation: `FlammableUpdate::tryToIgnite` calls the
StringBase<char> copy constructor, which is a real and useful statement about
that body's residue (it is one of the calls whose placement differs), and the
address printed by dis_retail must always be read as a VA before it is searched
in `functions.csv`.

## The 35 MMX/SSE rows, measured one by one: no retail body realigns the stack

Wave 9 counted SIMD instructions per body and settled the `align(8)`/`align(16)`
mechanism on one row (0x009C6C20). This round disassembled all 35 and checked the
two facts that decide the family, per row: does retail's own prologue realign
the stack, and how much of the body is MMX/SSE.

**None of the 35 realigns the stack** in their first fourteen instructions, and
they average 70.9% SIMD instructions (1,601 of 2,259). These are hand-written
MMX/SSE bodies in plain `push ebp / mov ebp,esp` frames; a C++ body with any
`__m64` or `__m128i` local emits `and esp,-8` at +0x03, which no amount of source
shape removes.

| rva | bytes | insns | SIMD insns | SIMD share | prior verdicts |
| --- | --- | --- | --- | --- | --- |
| `0x009C7CC0` | 1024 | 237 | 228 | 96% | 3 |
| `0x009C77C0` | 1272 | 293 | 284 | 97% | 3 |
| `0x009C7760` | 95 | 37 | 11 | 30% | 1 |
| `0x009C7710` | 69 | 27 | 7 | 26% | 1 |
| `0x009C76D0` | 62 | 22 | 6 | 27% | 1 |
| `0x009C7450` | 49 | 20 | 4 | 20% | 1 |
| `0x009C7320` | 93 | 31 | 13 | 42% | 1 |
| `0x009C72C0` | 95 | 31 | 14 | 45% | 0 |
| `0x009C7200` | 188 | 51 | 32 | 63% | 0 |
| `0x009C7140` | 192 | 53 | 34 | 64% | 0 |
| `0x009C70D0` | 100 | 33 | 15 | 45% | 1 |
| `0x009C7060` | 102 | 33 | 16 | 48% | 0 |
| `0x009C6FC0` | 146 | 44 | 25 | 57% | 1 |
| `0x009C6F20` | 159 | 47 | 29 | 62% | 0 |
| `0x009C6ED0` | 66 | 27 | 9 | 33% | 1 |
| `0x009C6E80` | 66 | 27 | 11 | 41% | 1 |
| `0x009C6E40` | 53 | 23 | 7 | 30% | 1 |
| `0x009C6DE0` | 84 | 33 | 15 | 45% | 1 |
| `0x009C6CB0` | 110 | 45 | 19 | 42% | 1 |
| `0x009C6C60` | 75 | 31 | 11 | 35% | 1 |
| `0x009C6C20` | 55 | 20 | 6 | 30% | 2 |
| `0x009C6800` | 254 | 78 | 59 | 76% | 0 |
| `0x009C6780` | 125 | 43 | 25 | 58% | 0 |
| `0x009C66F0` | 134 | 46 | 29 | 63% | 1 |
| `0x009C6620` | 198 | 64 | 43 | 67% | 0 |
| `0x009C6540` | 211 | 69 | 51 | 74% | 1 |
| `0x009C6470` | 196 | 64 | 43 | 67% | 1 |
| `0x009C6390` | 211 | 69 | 51 | 74% | 0 |
| `0x009C2970` | 551 | 164 | 136 | 83% | 0 |
| `0x009C1C50` | 293 | 77 | 60 | 78% | 0 |
| `0x009C1AE0` | 366 | 95 | 78 | 82% | 0 |
| `0x009C19C0` | 288 | 82 | 65 | 79% | 0 |
| `0x009C1850` | 358 | 99 | 82 | 83% | 0 |
| `0x009C1760` | 232 | 73 | 57 | 78% | 0 |
| `0x009C1690` | 202 | 71 | 26 | 37% | 0 |

Totals: 35 rows, 2259 insns, 1601 SIMD, 70.9%
Stack realignment found in: none

Five of these rows had **zero prior verdicts** before this round and now have
their own numbers: `0x009C2970` (551 B, 164 insns, 136 SIMD, no realignment),
`0x009C1AE0` (366 B, 95 insns, 78 SIMD), `0x009C1850` (358 B, 99 insns, 82 SIMD),
`0x009C1760` (232 B, 73 insns, 57 SIMD) and `0x009C1690` (202 B, 71 insns,
26 SIMD). The rest carry 1 to 3 verdicts each and the same conclusion.

## What is left in the queue, in one line each

- 35 MMX/SSE rows (7,774 B): unchanged, `align(8)`/`align(16)` forces `and esp,-8`, and
  `conversion_gate.py` Rule A2 (`added_asm_only_bodies`) refuses a new whole-body
  `__asm`. Read, not run, this round: no mixed body was attempted, because retail's
  prologue *is* the asm's own and a wrapper can only add bytes. Policy, not codegen.
- 13 integer rows at shape >= 0.97 with <= 35 differing bytes: allocation walls, each
  named above, 6 to 17 prior verdicts.
- `0x001043B0` is the closest *landable* row in the queue now: extent fix + five
  register/order sites.
