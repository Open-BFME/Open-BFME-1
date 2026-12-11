# Wave 9 lane C, round 4 (closing round): one repair, six stale rows, nine measured walls

Round 4 of wave 9, base `origin/master` `e7f19fd777`, model
`deepseek-v4-1-flash-1017`. Lane: the unowned slice of
`targets/game/reverse/link_queue.csv`.

Read this together with `20261210-laneC-wave9-link-queue-exhaustion.md` (the
round-3 note; its mechanics are still correct) and
`partitionfilter-vftable-126-emitters.md`. This note adds what those did not
have: the exact prerequisite each remaining row is waiting on, measured rather
than guessed.

## The one repair that landed

`f2fd98ca57` "link: rename Player.cpp's BuildListInfo::setLocation view off
retail's name", queue row 29 (827 B in `Rva001695B0AdjustBuildList.cpp`).

The pattern, and it is the only one that still works in this slice:

- a core TU compiles a Zero Hour header whose inline member is a COMDAT copy
  that is **not** retail's body (different member offset, or a different
  inlining decision);
- that TU sits early in link order, so the census's kept definition for the
  name is its copy;
- a *different*, small TU already holds retail's proven copy of the same name;
- so a TU-scoped `#define <member> <member>_LocalView` before `PreRTS.h`
  retires the wrong copy without touching a byte of the TU.

`Player.cpp` already carried the same trick for `setTemplateName` and
`markPriorityBuild` from the same `SidesList.h`, which is why the repair is one
line plus a comment.

Verification available for this shape (a census cannot see a rebuilt definer):

1. `./build.sh <the emitting TU>` -- every row of that TU must stay matched, and
   DIR32 must stay OK;
2. `python3 tools/find_emitter.py '<name>'` -- the retired emitter is gone;
3. the census index (`build/link_census/link_index.pkl`, keys `comdat`/`strong`)
   must show that **every** copy left is `retail`, which under `keep_rule` means
   no copy loses and the judged file links;
4. `link_check.py --census-only <judged file>` still prints the old
   `selected`/`losers` line, because the index is not refreshed -- say so in the
   commit instead of pretending the census agreed.

`--census-only` **does** see a change made inside the judged unit: an
`unresolved` fault turned into `alias_unknown` before my eyes when I bound a
name in the judged file (see W3). Use that asymmetry as the test of whether a
repair is verifiable here.

## Six rows that are already repaired -- the census is one day behind

Each was checked by building the TU and asking `find_emitter.py`. Do not spend a
slot on them; `link_check.py --census-only` will keep reporting them until the
next census publishes.

| row | name | current state |
| --- | --- | --- |
| 12 | `??0OverallStats@@QAE@XZ` | emitted only by `R3ScalarFieldConstructors2.cpp`; the row landed 2026-12-10 (`53ae356549`), after the census |
| 34 | `?setNextOptimized@PathNode@@QAEXPAV1@@Z` | emitted only by `PathOptimize.cpp`; `AIPathfind.cpp` no longer defines it |
| 61 | `?onPlayerRankChanged@ControlBar@@QAEXPBVPlayer@@@Z` | no built object emits it; `ControlBar.cpp`'s copy was retired |
| 112 | `?joinTeam@AIUpdateInterface@@UAEXXZ` | no built object emits it; `AIUpdate.cpp` no longer duplicates |
| 171 | `?onEnter@AIDeadState@@UAE?AW4StateReturnType@@XZ` | no built object emits it; `AIStates.cpp` no longer duplicates |
| 9 | `?isHosting@PeerThreadClass@@QAE_NXZ` | owned by another lane, left alone |

Rows 13/17/45/94 and the `Addresses` family are unchanged from the round-3 note.

## Nine measured walls

**W1. `AIStates.cpp` -> `?setDesiredSpeed@AIUpdateInterface@@QAEXM@Z` (row 223,
156 B, 2 files).** Our copy is `8b 44 24 04 89 41 38 c2 04 00`; retail's
(0x0026EDC0) is `... 89 41 44 ...` -- same instructions, member at +0x38 instead
of +0x44, because this TU takes Zero Hour's `AI.h`. Two levers, both refuse:

- renaming it off the name breaks four rows in the same TU
  (`?dup_00265bc0`, `?dup_00382730`, `?dup_004cae90`, `?dup_0055ba00` are
  `gen-alias` rows on this very symbol: size-only matches, so the ledger keeps
  them while the census calls the copy wrong);
- adding `-Iinputs/reference/shims/aiupdatelayout` (the shim five other TUs use)
  fixes the offset but breaks the TU's 7-byte `?winGetDrawFunc@GameWindow@@...`
  row, which is hosted in this file: retail is `8b 81 e0 01 00 00 c3` and the
  shim build emits `8b 81 f8 01 00 00 c3`, i.e. the shim moves that field by
  0x18. The shim's `AIUpdate.h` differs from Zero Hour's only after
  `m_turretAI` (four `_bfme_hole_*` members and two inline corrections), so the
  shift is not stated by the shim itself -- treat the shim as a poisoned lever
  for this TU until someone explains it.

Prerequisite: reconcile those five facts, then the emitted copy is retail-equal
by construction.

**W2. `ThingFactory_newObject.cpp` -> `?getBuildVariations@ThingTemplate@@...`**
(row 119, 278 B). Retail 0x003A3D50 is `8d 81 68 01 00 00 c3`
(`lea eax,[ecx+0x168]`); the stand-in class puts `m_buildVariations` at +0x2D0.
Correcting the stand-in to 0x168 makes the COMDAT retail-exact and breaks the
TU's matched `?newObject@ThingFactory` row (it inlines the accessor). The same
digest (`364e762c5212`) is in `TeamRva000F10F0Recruit.cpp`. Prerequisite: find
which read `newObject` really inlines before moving the member.

**W3. A name bound by `/alternatename` needs a pin, and no tool writes one.**
`BfmeVolumetricShadowBufferOwnerConstructor.cpp` declares
`~Rva007B12F0Base()` with no definition; its unwind map destroys the base
through ILT 0x0003F562 (`?j_0003f562@@YAXXZ`, `game/gen_small/thunks_030.cpp`,
target 0x00baf2b0), so I bound the name there -- the same one-line repair as
`366e7fe688`. The build stays green but the link verdict becomes
`alias_unknown ... (the call resolves only through an /alternatename alias
nothing can judge: alias: no pin or row)`. The AIDeadState precedent worked
because 0x00047B9F was already a `symbols.csv` pin for the name. Prerequisite:
a sanctioned pin path (or a `route=` note) for an ILT-bound name; `symbols.csv`
is not hand-editable and `ilt_repair.py` only applies oracle renames.

**W4. `Team.cpp` -> `?evaluateProductionCondition@TeamPrototype@@QAE_NXZ`**
(row 30, 809 B). The matched 216-byte body is in `TeamPrototypeScripts.cpp`
(0x000ED850); `Team.cpp` carries a `present-unmatched` duplicate that the link
keeps (duplicates + wrong_selected on `AIPlayerIsPossibleToBuildTeam.cpp`).
Deleting the duplicate breaks six rows in `Team.cpp` -- `?setFrameToEvaluate@-
Script@@QAEXI@Z` plus five `?dup_` funclets -- because those bodies codify the
inlined emissions of that very function. Needs the body re-proven in place, not
removed.

**W5. `Weapon.cpp` cannot pass its own gate.** At HEAD its DIR32 check fails on
`?xfer@Weapon@@MAEXPAVXfer@@@Z +0x98: __TI1?AVXferException@@: retail 0x011DFE5C
is already recorded as ?g_guardTargetTypeThrowInfo@@3HA`. The `extern int
g_guardTargetTypeThrowInfo` + explicit `_CxxThrowException` idiom the four
sibling xfer TUs use would change the 625-byte matched xfer body. Every row whose
second emitter is `Weapon.cpp` is blocked on this -- row 26 (`firstWithNumeric`,
where `EmpUpdate.cpp` alone is not enough) is the visible one.

**W6. `RailroadGuideAIUpdate.cpp` -> `??1PhysicsBehaviorModuleData@@UAE@XZ`**
(row 220, 156 B). The TU never names the class; the dtor COMDAT arrives through
`AIUpdate.h`. The class-view rename (`#define PhysicsBehaviorModuleData
PhysicsBehaviorModuleDataZhView`) fails to compile: `PhysicsUpdate.h:139` uses
`getPhysicsBehaviorModuleData()`, which the macro renames into nothing. Needs a
shim or a narrower lever.

**W7. No lever at all for these.** `??4MapMetaData@@QAEAAV0@ABV0@@Z` (row 156)
and `??RMapHelper@?$SparseMatchFinder@...` (row 213) are an `operator=` and an
`operator()`, so a macro cannot rename them; `??_7AutoFindHealingUpdateModuleData@-
@6B@` (row 168) is a vftable whose store is inside the TU's matched constructor,
so `__declspec(novtable)` would break that row; `?tryToIgnite@FlammableUpdate`
(row 58) has retail's only copy as a `__declspec(naked)` §5 lift -- converting it
is the lift lane's job, not a link repair.

**W8. `??1RefHandle008958D0@@QAE@XZ`** (row 45, 552 B). The three Apt TUs inline
the reference drop because their matched parents need it, and the type name is
inside those parents' mangled names, so the wrong copies cannot be retired
without moving the parents. Documented at the class itself in
`AptReleaseUnreferenced00893820.cpp`.

**W9. The three unchanged walls** -- `??_7PartitionFilter@@6B@` (125 definers),
`??0Matrix3D@@QAE@XZ`, `?becomingTeamMember@Player` -- are as their notes
describe. `link_check.py near` is also spent: it serves 2 files, both RefHandle
(W8), 127 rows escalate to `tools/one_identity.py` and 115 skip.

## Recipe, so the next round does not re-derive it

```sh
mkdir -p build/link_census && python3 tools/link_check.py fetch-index   # match the queue's census
python3 tools/link_check.py --plan --limit 80        # greedy order, families marked
# group the census's non-retail copies by source object:
#   pickle load build/link_census/link_index.pkl, keys comdat/strong/objects/blockers
#   (object names encode the path: '^x' is 'X', '_' is '/')
./build.sh <candidate TU>                            # does it pass its own gate TODAY?
python3 tools/find_emitter.py '<name>'               # who still emits it
```

Rules that save a slot: build the candidate TU *before* designing the repair
(W5, W6 above); read the TU's own `present-unmatched` comments (W4); and treat
`git log --since=<census date> --name-only` as the staleness filter.
