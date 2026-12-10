# Wave 9 lane G — the `__emit` lift queue is saturated, measured

2026-12-08, model=deepseek-v4-1-flash-1017. Lane: `build/dispatch100/wave9/laneG-lifts.md`.
Selection: `python3 tools/lift_lane.py` (74 servable of 94; 14 suspect extent, 6 retired).

This lane has been idle for several waves because it is the residue of every
earlier wave. This note records what the queue is made of, what each family's
wall actually is, and the only four levers that would move it. Everything below
is measured in this worktree this round unless a row says otherwise.

## Shape of the 74 servable rows

| class | rows | why it is hard |
|---|---|---|
| hand-written SIMD (MMX/SSE in retail) | 35 | retail source was inline asm; MSVC intrinsics cannot reproduce the frame |
| integer bodies with a banked attempt in `attempts/` | 29 | 3-17 prior verdicts each; all at register-coloring / frame-packing walls |
| integer bodies with no stash at all | 4 | `0x5ccab0`, `0x0077b090`, `0x00667320`, `0x000de2c0` (its body lives in another landed TU) |
| ILT-thunk clusters under a lift name | 2 | `0x00010f1e` (5 B) and `0x00024adc` (90 B, 18 thunks) are boundary errors, not bodies |
| `__alloca_probe` | 1 | `0x009f6c60` is compiler CRT machinery |
| outside the queue | 3 | the stash is for another symbol: `0x001fb5d0`, `0x001043b0` (lane E this wave), `0x00204b50` (its `update` body) |

## The 35 SIMD rows: intrinsics are structurally excluded

Measured on every retail body (`capstone`, count of MMX/XMM instructions): 4 to
228 SIMD instructions per body, all inside plain `push`/`mov ebp,esp` frames —
retail has no stack-realignment prologue. MSVC 7.1's `<mmintrin.h>` declares
`__m64` as `__declspec(align(8))` and `<emmintrin.h>` `__m128i` as `align(16)`,
so **any** function with such a local emits `and esp,-8` / `and esp,-16`. That
single fact is recorded with numbers in `docs/shape_levers.md` (the align(8)
entry) and re-measured by verdicts on 0x009C6C20, 0x009C6ED0, 0x009C6E80,
0x009C6DE0, 0x009C6C60, 0x009C7710, 0x009C76D0, 0x009C6E40, 0x009C7450 and
0x009C77C0 (1646 B against 1272 B). Six of these bodies already have a
byte-exact inline-`__asm` body in `game/` (0x009C6390, 0x009C6F20, ...), which
`progress.py` scores as `asm_only` — byte-true, zero progress. Nothing in this
lane can convert them without a policy change (accept the source-form `__asm`
body as recovered) or a different toolchain.

Recommendation: stop serving the 35 SIMD rows to lift lanes. They cannot be
authored in C++ with this compiler.

## The integer rows: current best measurements (this round)

Sizes are the ledger row; "residue" is what `tools/probe.py` reports for the
banked attempt in `targets/game/reverse/attempts/`.

| rva | size | bank | residue |
|---|---|---|---|
| 0x0049FC90 `setControlBarSchemeByPlayerTemplate` | 818 | 818/818, shape 1.000 | 6 B: one EAX/ECX scratch phase at +0x179 (see its own handoff; ~150 variants tried) |
| 0x00357FC0 `Parameter::ReadParameter` | 748 | 748/748, shape 0.991 | 6 B: two spots, one +1 scratch rotation at +0x26C and +0x2C5 (rotation_sweep 45 toggles tried) |
| 0x0021FDC0 `GarrisonContain::exitObjectViaDoor` | 732 | 730/732, shape 0.996 | inlined `~vector<Coord3D>`: retail `sub eax,ecx`, ours `sub ecx,esi` — `rotation_sweep` 27 toggles run this round, best stays at 72 diffs |
| 0x000F1430 `Team::updateGenericScripts` | 412 (**true 415**) | 414, shape 0.969 | 6 B window at +0xE8: this-relative sum association; ledger size is 3 bytes short of the proven extent |
| 0x001E8720 `Weapon::reloadWithBonus` | 371 | 371/371, shape 0.983 | 15 B at +0xF7: bonus arg in EAX vs ECX before the push; 8 spellings + `permute.py` 653-1439 trials |
| 0x0017E480 `AIHuntState::update` | 800 | 800/800, shape 0.997 | 62 B: whole-body `this` ESI/EDI mirror from +0x06; 51 rotations tried |
| 0x001458A0 `ThingTemplate::parseModuleName` | 772 | 782/772, shape 0.967 | bank emits parent + its 9-byte catch; retail keeps them separate; residue is a varargs string ternary fold |
| 0x0049F8B0 `setControlBarSchemeByPlayer` | 790 | 790/790, shape 0.974 | 61 B from +0x17; same CAA/ACA family as 0x0049FC90, and the in-TU form does not improve it |
| 0x00204B50 `?update@ReplenishUnitsBehavior` (**lift name is `??1...`**) | 628 | 631/628, shape 1.000 | 12 B: frame 0x9C vs 0x90 — MSVC does not reuse the dead bitmask-guarded temporary slot; the ledger row also needs `--correct-identity` |
| 0x0024C530 `?rva0024C530` | 820 | 820/820, shape 1.000 | 38 B, all frame displacements: frame 0x6D4 vs 0x6CC from a 12-byte `Vector3` aggregate against retail's 4-byte `translation.Z` slot |
| 0x006AC1A0 `AudioManager::isMusicAlreadyLoaded` | 456 | 465/456, shape 0.810 | 21 structural diffs; +0x70 event hash table vs the ZH header's +0x40 |
| 0x0062CCE0 `populateBuddyGames` | 551 | 463/551, shape 0.749 | 17 structural diffs, frame 0x3C vs 0x38; body itself is still wrong, not just colored |
| 0x00667320 `beginPlayerLeave` | 526 | stash lost | last recorded 522/526 shape 0.977 |
| 0x00666300 `buildPlayerStatusText` | 578 | stash lost | 17 verdicts |
| 0x0077B090 `~W3DModelDraw` | 682 | stash lost | 682 B needs the whole W3DModelDraw layout restored |
| 0x001FB5D0 `MobMemberSlavedUpdate` ctor | 652 | wrong symbol in stash | 11 verdicts |
| 0x000DE2C0 `vector<AsciiString>::operator=` | 212 | body exists in `Rva000DE460RecordAssignment.cpp` | 4 call relocations only: `_M_clear`/`_Destroy` homes (see its re_attempts entry this round) |

## 0x0024C530 in detail — the one body with a fresh measurement

The bank is 820/820 B, shape 1.000, 38 non-relocation bytes that are all frame
displacements, `sub esp,0x6D4` against retail's `0x6CC`. This round:

- aliasing the `Coord3D` into the out-pointer call
  (`Get_Translation((Vector3 *)&pos)`) gives **816 B, frame 0x6C8** — 4 bytes
  *under* retail, and 338 diffs because the shape changes as well. So the delta
  is exactly one further 4-byte slot, not the whole 12-byte aggregate;
- a `Coord3D launch = pos` copy of that form gives 830 B / 350 diffs;
- reading `Row[i].W` directly with a `Real translationZ` local does not compile
  against this privates view (`Real` is undeclared there).

So the next agent should hunt a single 4-byte spilled temporary around the
`setPosition` call, not another spelling of the aggregate. The bank's `/FAsc`
slot map is the cheapest next step.

## The only four levers that would move this queue

1. **A scratch-rotation lever for a merge point.** 0x0049FC90 (6 B),
   0x00357FC0 (6 B), 0x001E8720 (15 B) and 0x0017E480 (62 B) are all one
   round-robin step behind retail at a join. `rotation_sweep.py` toggles and
   `permute.py` (653-1439 trials) do not move them, so the lever has to change
   which path's register state reaches the join, not the next statement.
2. **Conditional-temporary slot reuse.** 0x00204B50 is shape 1.000 and only
   12 bytes of frame packing away; the open question recorded there is what
   makes MSVC 7.1 reuse a dead bitmask-guarded temporary's slot.
3. **STL callee homes.** 0x000DE2C0 is done except its four `_M_clear` /
   `_Destroy` relocations, which need 0x000630B0 / 0x00063080 re-identified
   (see that row's re_attempts entry; the obvious pin swap collides with the
   names already spent at 0x007578F0 / 0x006FA4C0).
4. **A policy decision on source-form `__asm`.** The 35 SIMD rows, plus the
   already-landed 0x009C6390/0x009C6F20 family, are the original EA source
   shape (hand-written MMX). Either the ledger accepts a byte-exact `__asm`
   body as recovered, or those rows stay dumps forever.
