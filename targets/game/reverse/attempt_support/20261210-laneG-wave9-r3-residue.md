# Wave 9 round 3, lane G: what is left, measured, and the two decisions only the ledger can make

2026-12-10, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave9/laneG-lifts.md`,
queue `python3 tools/lift_lane.py` (74 servable of 94; 14 suspect extent, 6 retired).

This round produced two commits of evidence and no body landing. Both commits close a
hypothesis rather than advance a body, so the useful output is this page: the queue's
composition re-measured, the two walls that are now settled, and the policy decisions
that are the only remaining ways to move any of it.

## Composition, recounted independently this round

`lift_lane.py` printed 74 rows; disassembling each retail body with capstone and
counting instructions whose operands name `mmN`/`xmmN` (plus `emms`) gives:

| class | rows | bytes |
| --- | --- | --- |
| MMX/SSE bodies | 35 | 7,774 |
| integer bodies | 39 | 43,982 |

That matches round 2's count of 35 exactly. The byte totals are new and are what a
policy decision has to weigh: **7.8 KB of the queue cannot be written in C++ with this
toolchain, and the other 44 KB is 39 bodies with 3-17 prior verdicts each.**

## Wall 1, settled this round: an MMX/SSE intrinsic forces `and esp,-8`

Round 2 recorded the align(8)/align(16) mechanism as "any `__m64`/`__m128i` *local*
forces the prologue". That leaves an escape (write the intrinsics with no object), so
it was tested directly on 0x009C6C20 `?bfmePackXor80Mmx` (55 B, retail
`push ebp / mov ebp,esp / push ebx`, no realignment, no stack slot):

- `const __m64 *m` dereferenced inside `_mm_xor_si64` — 75 B;
- no `__m64` object of any kind, every operand a dereferenced memory location and
  every value an intrinsic result — 69 B.

Both emit `and esp,0xfffffff8` at +0x03 and one spilled 4-byte slot, and that is the
entire residue. Recorded in `docs/shape_levers.md` (2026-12-10) and in the attempt log
under 0x009C6C20. Do not spend another round on intrinsics for these rows.

The six bodies that already carry a byte-exact inline-`__asm` copy (0x009C6390,
0x009C6F20, ...) show what the source form actually was: hand-written MMX.

## Wall 2, settled this round: 0x000DE2C0 is a COMDAT double, not two allocator configs

Retail ships two byte-distinct `?_M_clear@?$vector@VAsciiString...` homes. They differ
in **nine bytes**, all inside call displacements:

| call | 0x000630B0 | 0x007578F0 |
| --- | --- | --- |
| +0x12 element destructor | ILT 0x0000D828 -> `??1BFMERetailAsciiString` | ILT 0x00030652 -> 0x0045CC00 `??1BfmeHandleCX` |
| +0x37 deallocate | `0x00881EB0` `??3@YAXPAX@Z` | same |
| +0x45 pooled free | `0x0082E5F0` `?_M_deallocate@?$__node_alloc@$00$0A@@_STL` | same |

One allocator instantiation, two element types — so the earlier "different allocator
macro per TU" and "two config instantiations" explanations are both refuted. The row's
body needs no work at all: `probe` reports EXACT 212/212 modulo relocations and
`add_match` fails only the two callee homes (retail 0x0003588C/0x000630B0 and
0x0001AAF5/0x00063080, against our 0x0001C9B8 and 0x006FA4C0) plus two unpinned helper
names. Adding the four candidates does verify the row — measured in an earlier session —
and then `pin_consistency.py --check` refuses the second candidate as `divergent-bodies`.

Full call table and the exact command sequence:
`targets/game/reverse/attempt_support/000de2c0-vector-asciistring-assign-callees.md`.

## The two decisions this lane cannot make, with what each unlocks

1. **Accept a byte-exact source-form `__asm` body as recovered** for the 35 MMX/SSE
   rows (7,774 B), or retire them from the pickers so no lane is served them again.
   `progress.py` currently scores them `asm_only` and the hooks refuse a conversion, so
   they are dumps forever without this decision. The alternative is a toolchain that
   emits retail's frame — none is available.

2. **Let one mangled name own two byte-distinct retail homes.** Recorded already for
   `?isHosting@PeerThreadClass` in `docs/shape_levers.md`; 0x000DE2C0 is the second
   instance, and it is 212 B plus whatever else the STL instantiation stack unblocks.
   The precedent (`gen-alias` twin rows with `object-symbol=` dropped) is written down;
   `pin_consistency`'s one-name-one-byte-equal-body invariant is what refuses it.

## The 39 integer rows: state as of this round

Nothing in this table is new except where it says so; the point is that every row has a
named wall and the named next lever, so a wave that wants to move one should start from
the lever and not from the queue.

| rva | size | residue | next step |
| --- | --- | --- | --- |
| 0x0049FC90 `setControlBarSchemeByPlayerTemplate` | 818 | 6 B, shape 1.000 | exhausted: ~150 variants, `rotation_sweep`, fastcall phase lever; the residue is the scratch register that reaches the +0x179 join |
| 0x00357FC0 `Parameter::ReadParameter` | 748 | 6 B, two +1 rotations | `rotation_sweep` 45 toggles dead |
| 0x0021FDC0 `GarrisonContain::exitObjectViaDoor` | 732 | 730/732, inlined `~vector<Coord3D>` | 27 rotation toggles dead |
| 0x000F1430 `Team::updateGenericScripts` | 412 (**true 415**) | 414 B bank, 135 diffs | the row extent is 3 short of the proven 415; the body is not close, so fix the extent with the body, not before it |
| 0x001E8720 `Weapon::reloadWithBonus` | 371 | 15 B at +0xF7 | 8 spellings + `permute.py` 653-1439 trials dead |
| 0x0017E480 `AIHuntState::update` | 800 | 62 B, whole-body ESI/EDI mirror | 51 rotations dead |
| 0x001458A0 `ThingTemplate::parseModuleName` | 772 | bank 782/772, parent+9-byte catch merged | retail keeps the catch funclet separate; untried: make the handler unmergeable |
| 0x0049F8B0 `setControlBarSchemeByPlayer` | 790 | 61 B from +0x17 | same CAA/ACA family as 0x0049FC90 |
| 0x00204B50 `?update@ReplenishUnitsBehavior` (**lift name is `??1`**) | 628 | 631/628, shape 1.000, frame 0x9C vs 0x90 | needs `--correct-identity` as well as the frame-slot lever |
| 0x0024C530 `?dup_0024c530` | 820 | 38 B, all frame displacements, 0x6D4 vs 0x6CC | the aliased form gives 0x6C8/338 diffs; the missing piece is exactly one more 4-byte spilled temp around `setPosition` |
| 0x006AC1A0 `AudioManager::isMusicAlreadyLoaded` | 456 | 465/456, shape 0.810 | the bank already uses +0x70 (the earlier "+0x40 ZH header" note is stale); the residue is the zero register ESI vs EBX across two Interlocked calls |
| 0x0062CCE0 `populateBuddyGames` | 551 | 463/551 | body still structurally wrong |
| 0x00667320 `beginPlayerLeave` | 526 | stash lost; last 522/526 | 4 bytes short is the smallest gap in the queue but the body must be rewritten |
| 0x00666300 `buildPlayerStatusText` | 578 | 17 verdicts | - |
| 0x0077B090 `~W3DModelDraw` | 682 | needs the whole W3DModelDraw layout | - |
| 0x001FB5D0 `MobMemberSlavedUpdate` ctor | 652 | stash holds another symbol | - |
| 0x0023E5F0 `?parseHordeContainComboHorde` (**lift name is `?postProcessLoad@WeaponStore`**) | 1017 | 1018 B, 53 diffs, shape 0.990, ALL downstream of one frame word | the whole open question is spelled out in `attempts/0x0023e5f0.cpp`: the message must be destructible, its block must close, and no destructor call may be emitted |

Two more rows are boundary errors rather than bodies and are not lift work:

- 0x00024ADC (90 B, rowed as `?insert_unique@?$_Rb_tree@...NameKeyType...`): the bytes
  are **18 five-byte ILT thunks** (0x00024ADC..0x00024B36) whose neighbours all have
  their own `?j_` rows; the 90-byte row swallows them and the first thunk jumps to
  0x00768710, which is where the real `insert_unique` lives. Splitting it needs 18
  scaffold rows for `game/gen_small/`, which this lane may not write by hand.
- 0x00010F1E (5 B) is the same shape at a single thunk.
- 0x009F6C60 `__alloca_probe` is CRT machinery.

## Do not repeat

- Intrinsics for the 35 MMX/SSE rows (settled above).
- Anything in the "ruled out" lists of
  `0049fc90-setcontrolbarschemebyplayertemplate.md`,
  `0x00454ef0-waypointmap-update-coloring.md`, `0x0024eb00-slaughterhorde-ondie-s552.md`,
  `0x00204b50-replenish-update-s547.md`, `attempts/0x0023e5f0.cpp` and
  `attempts/0x006ac1a0.cpp` — those sessions already ran 20-150 variants each.
- The 0x000DE2C0 allocator hypotheses (settled above).
