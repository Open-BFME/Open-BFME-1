# ILT tu-access sweep, batch 1 (2026-11-30, census bae96e9c26)

Family: class-declared-in-its-own-.cpp ("TU-local view") members whose decorated
name retail's incremental-link thunk table contradicts. Tool:
`python3 tools/ilt_oracle.py repair` -> `build/ilt/repairs.csv` (7,348 candidate
rows, 366 of them `tu-access` landable by `tools/ilt_repair.py plan`, 238 member
groups). This batch fed the 17 groups that also survive the tool's apply-time
prechecks (no header mention of the class, <=12 naming files, every edit shape
mechanically identifiable) through `ilt_repair.py apply --kind tu-access`.

## Landed (5 groups, 6 rows, 8 sources)

| class | old -> new | rows | body |
|---|---|---|---|
| BezierProjectileBehaviorModuleData | `??_G...@@MAEPAXI` -> `@@UAEPAXI` | 0x001EFE50 | 30 B |
| DelayedWorldTextEventModule | `??1...@@MAE@XZ` -> `@@UAE@XZ` | (dtor pair) | |
| HordeMemberCollideModuleData | `??_G...@@MAEPAXI` -> `@@UAEPAXI` | 0x00216900 | 30 B |
| TintDrawableFXNugget | `??1...@@MAE@XZ` -> `@@UAE@XZ` | (dtor pair) | |
| ScriptEngine::evaluateTimer | `@@QAE` -> `@@IAE` (public -> protected) | | |

Each pair renames the complete destructor row and the scalar-deleting destructor
row at the same edit, plus the pins each row owns, so the two spellings cannot
drift apart. `./build.sh` on the eight sources: Functions OK 15/15, Data rows
OK, string/constant/DIR32/body-guard OK.

## Measured walls in the same batch (12 groups rejected)

1. `UAE -> MAE` (public -> protected) on a deleting-destructor TU fails C2248:
   the file emits `??_G` through a free `force...DeletingDestructor()` that
   instantiates the class, and a protected destructor is inaccessible there.
   The view needs a `friend` declaration for the force function first, so this
   direction is *not* mechanically landable the way `MAE -> UAE` is.
   Rejected: RainOfFireUpdate, AIAttackSwoopThenIdleStateMachine (3 files,
   also GiantBirdAttackMoveToStateCtor.cpp), AutoAbilityBehavior, W3DBuffDraw,
   W3DRenderObjectSnapshot, WeaponFireSpecialAbilityUpdate.
2. A member moved to `protected` inside a view whose *re-identified interface
   class* calls it (`SpecialAbilityUpdateUpdateInterface002AA9D0::update()` ->
   `base->validateSpecialObjects()`) fails C2248: that caller is not a member of
   the class in this reconstruction even though retail's original C++ had it
   inside. Same shape: SkirmishBattleHonors::getProfileCreatedDate (a const
   toggle that breaks a `const` `this` conversion at the caller, C2662).
   Rejected: SpecialAbilityUpdate::{validateSpecialObjects, createSpecialObject,
   endPreparation}, SkirmishBattleHonors::getProfileCreatedDate.
3. `Data rows: FAIL` (not a compile error) when an access digit changes on a
   class whose vtable/type name a data row or DIR32 already pins:
   Network::getUnknownBytesPerSecond / getUnknownPacketsPerSecond and
   MilesAudioManager::openDevice. Those rows need the data row renamed in the
   same commit (add_data_match / dir32_record are gate-read files with sole
   writers), not just the function row.
4. Class mentioned by a header -> the tool refuses the group outright (full
   gate): the reason `ilt_repair.py plan` prints as
   "class declared or used in a header (full gate)".

## Next picks in this lane

The remaining `tu-access` groups need one of: (a) a `friend` line added beside
the protected destructor for the `UAE -> MAE` direction, (b) a caller-view edit
that keeps the member public where a re-identified interface class calls it, or
(c) a matching data-row rename. Nothing here justifies a shared-header change.
