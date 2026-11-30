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

## Batch 2: the >12-naming-file route, and three walls worth not re-deriving

Batch 1 covered every group the tool's own `apply --kind tu-access` prechecks
accept. Batch 2 drove the same writers (`rewrite_ledger`, `tombstone`,
`relabel`, `build`) for the groups that exceed the tool's twelve-naming-file cap
or whose defining TU has no class body, per AGENTS' ">12 naming files" note.

Landed this way (each: view moves to retail's access, row plus its pins renamed
in place, gate over every naming file):

  MapTransferLoadScreen 0x004912C0 + pins 0x00034081 0x0000F538   (12 files)
  LoadScreen            0x00491060 + pins 0x0004634E 0x0003A571   (13 files)
  LocomotorTemplate     0x001B60B0 + pins 0x0003296B 0x0000F9AC   (18 files)
  NetCommandList        0x00673550                                 (18 files)
  BuildListInfo         0x00194320 0x00195550                      (24 files)
  AIAttackState         0x0017CA40 0x001840E0                      (21 files)

`LoadScreen.cpp`, `Locomotor.cpp`, `NetCommandList.cpp` and friends define the
destructor *without* a class body (the spelling comes from a header those TUs
include). They need no edit; the gate proves the header already spells the
member retail's way. Only a file whose own class body declares the member is
edited.

### Wall: caller-decided bodies outrank the ILT table

`??1DozerAIUpdate@@UAE@XZ` (0x002B6640) and `??1BattlePlanUpdate@@UAE@XZ`
(0x00285650) are listed in
`targets/game/reverse/identity_evidence/caller-decided-1.md`: exactly one
matched C++ caller reaches each body and names the *public* spelling, and the
protected spelling is retired (0x002B6640 is also tombstoned in
`deleted_rows.csv`). The oracle CONFIRMS `@@MAE` there, so the two levers
disagree and the caller wins. Moving the view to `protected:` compiles and the
four rows byte-match 6/6, but `check_csv` refuses the resurrected tombstone, and
the caller evidence says the rename is wrong anyway. Both families were
reverted; `re_attempts.log` records `blocker=caller-decided-access-digit`.
**Check `caller-decided-1.md` and `deleted_rows.csv` for the row RVA and the
new name before renaming any access digit.**

### Wall: Contain-bases and other big destructors keep their public spelling

`GarrisonContain` (0x0021D9C0/0x0021E310) and `HordeContain`
(0x0023EF90/0x002408B0) compile under `protected:` but then fail their own byte
rows (2/959 and 1/87). Their callers name `@@UAE`, so the same rule applies
without needing the identity file: the body shape, not the access digit, is
what the row proves. `blocker=dtor-body-shape`.

### Wall: a cleanup funclet follows the class view

`PeerThreadClass::packStatKey` (0x00647CD0, QAE->AAE) compiles, and the row's
own bytes match, but the TU's cleanup funclet `?Rva00C42038Cleanup@@YAXXZ` goes
red: the funclet's bytes change with the class view, so the commit needs a
funclet-row repair (and a pin) in the same change. `blocker=funclet-cleanup-shape`.

### Wall: the oracle's own clash test

`InactiveBody` (0x00213E10) is refused before any edit: renaming
`??_GInactiveBody@@MAEPAXI@Z` contradicts a sibling row at 0x001CEFC0
(`blocker=oracle-clash`).

## Batch 3: const-correctness and private-member spellings

Two more T1-access rows land by the tu-access route once the *body's* own
constness/caller access is fixed, not the pin:

- `?getProfileCreatedDate@SkirmishBattleHonors@@QBE?AVAsciiString@@XZ`
  0x0009DBD0 -- retail's spelling is const (QBE). The class view's body calls
  the non-const virtual `getAsciiString`, so the const build needs one
  `((SkirmishBattleHonors *)this)->` cast at the call; the cast changes no byte
  (it is the same `this`), and the row matches 113 B.
- `?doesViolateLimit@MilesAudioManager@@ABE_NPAVAudioEventRTS@@@Z` 0x006A6590 --
  retail's spelling is private (ABE). `SoundManager::canPlayNow`, which lives in
  the same TU as a separate stub class view, calls it through a base pointer, so
  the view needs `friend class SoundManager;` in `MilesAudioManager` (again no
  byte effect). 777 B matches.

Rule that covers all three batches: an access-digit rename moves the *mangled
callee name*, so (1) pin every renamed callee at its own body address when
another TU names it, (2) give each stub view that reaches it through a base
pointer a `friend`, and (3) never let `edit_member` move a member that shares a
declaration line with the one you are renaming.
