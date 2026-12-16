# Link queue row 19: `?setDesiredSpeed@AIUpdateInterface@@QAEXM@Z` -- the aiupdatelayout shim does not fix the offset

Base `origin/master` `04d189f96d`, model `MiniMax-M4`, census `da4a40479f`
(2026-12-16 02:42). Row: 735 B unlocked in 3 files
(`AIAttackMeleeHordeApproachTargetState_update.cpp` 579 B,
`AIMoveToPositionAndEnterState_onEnter.cpp` 146 B,
`AIUpdateInterfaceSetDesiredSpeed.cpp` 10 B).

Read this with `20261211-laneC-wave9-r4-link-exhaustion.md` (wall W1) and
`partitionfilter-vftable-126-emitters.md`.

## Measured refutation of 6dda33bd2b

`6dda33bd2b` (2026-12-14, "Link repair: AIStates.cpp stops emitting Zero
Hour's +0x38 setDesiredSpeed COMDAT") states that adding the `aiupdatelayout`
shim to `AIStates.cpp`'s `cl:` line "corrects the offset". **It does not.**

- The shim IS in effect: `AIStates.cpp`'s dependency receipt
  (`build/match/game_^game^engine_^source_^game^logic_^a^i_^a^i^states.deps.json`)
  names `inputs/reference/shims/aiupdatelayout/GameLogic/Module/AIUpdate.h`,
  and that directory precedes `shims/sweep` on the `cl:` line, so it wins over
  the sweep copy.
- A clean rebuild (object and deps receipt deleted, so nothing was cached)
  still emits `8b 44 24 04 89 41 38 c2 04 00` -- `mov [ecx+0x38], eax`.
- Reason, from diffing the shim against Zero Hour's `AIUpdate.h`: the shim's
  only layout deltas are `_bfme_hole_preLocomotorSet[0x14]` (line 763) and
  `_bfme_hole_preTurretAI[4]` (line 771). Both sit DOWNSTREAM of
  `m_desiredSpeed` (line 695), so they cannot move it. The shim's other
  edits are declarations and a hand-patched `getLastCommandSource` body that
  reads `+0x48` where the class places the member at `+0x3c`.

The census still agrees with the measurement: `AIStates.obj` (object 549)
holds the `wrong` copy and `AIUpdateInterfaceSetDesiredSpeed.obj` (7729) the
`retail` one, with both judged against the name's home `0x0026EDC0`.

## Retail genuinely has both bodies

This is why neither "fix the offset" nor "delete the copy" can work.

| RVA | retail bytes | store |
| --- | --- | --- |
| `0x0026EDC0` (the name's row) | `8b 44 24 04 89 41 44 c2 04 00` | `+0x44` |
| `0x00265BC0`, `0x00382730`, `0x004CAE90`, `0x0055BA00`, `0x005B9B80`, `0x006E1960` | `8b 44 24 04 89 41 38 c2 04 00` | `+0x38` |

The six `+0x38` addresses are `AIStates.cpp`'s own matched `?dup_` rows. Its
copy is therefore retail-TRUE for those rows and must keep being emitted; only
the NAME collides with `0x0026EDC0`'s row.

## What the rename trial showed (the step W1 did not take)

`AIStates.obj` defines the symbol and never references it -- all six call sites
inline it (no undefined reference in the object), the member is non-virtual,
declared once in each of the three header copies, with no overrides anywhere.

A `#define setDesiredSpeed setDesiredSpeed_LocalView` before `PreRTS.h` (the
`Player.cpp` `addToBuildList` / `Team.cpp` `evaluateProductionCondition` pattern):

- emits `?setDesiredSpeed_LocalView@AIUpdateInterface@@QAEXM@Z` at section 876
  with bytes `8b 44 24 04 89 41 38 c2 04 00` -- byte-identical to retail at all
  six addresses;
- leaves the other 97 rows of the TU matching.

It still fails the scoped gate, on exactly the six rows: they bind through
`object-symbol=?setDesiredSpeed@AIUpdateInterface@@QAEXM@Z` in their notes, so
the gate looks for the old symbol and reports "symbol not found in object".

## The remaining prerequisite (a tool gap, not a source problem)

The notes can be repointed -- `hatch_counters.scan` keys `object_symbol` lines
by **RVA** (`_addr(cells[2])`), not by symbol name, so repointing the note is
not baseline growth. `add_match.py --replace-existing` is the sanctioned
writer. But each `add_match` run re-runs the scoped gate over the whole TU,
which fails on whichever of the six rows still names the old symbol. Running
all six still fails every one of them, because each run verifies the other
five. `add_match.py` restores its row on failure, so nothing lands.

What is needed is a way to land SIX same-key notes updates at once. Note
`tools/add_match_batch.py` does NOT provide it: its `replace_rva` column refuses
a same-name claim (`add_match_batch.py:188` -- "replace_rva keeps the scaffold
name ... use single-row add_match --replace-existing for a same-key metadata
update"), and a claim without `replace_rva` fails as "already in the ledger".
So the batch tool cannot express this batch either. The gap is narrower than
"no batch mode": it is that no sanctioned writer can update notes on N existing
rows whose whole-TU gate depends on all N being updated.

Until then the repair is known-correct and blocked only on the tool. Do not
re-run the shim lever: it is measured not to change the offset.

Trial artefacts: none left in `game/`; the rename was reverted and the TU
re-verified at 103/103 matched. The two attempts are recorded in
`targets/game/reverse/re_attempts.log`.
