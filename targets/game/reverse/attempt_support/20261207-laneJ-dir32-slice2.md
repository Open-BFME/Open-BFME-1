# Lane J, dispatch 100 wave 3: the dir32 data rows slice 2 could not close

Date: 2026-12-07. Model deepseek-v4-1-flash-1017.

Slice: 24 `dir32` items of the "nothing in the ledger owns 0xADDR" shape,
`build/dispatch100/wave3/laneJ-items.txt`. Five were already retired on
`origin/master` before this run (0x0109EE00, 0x00BF7970, 0x00BF83E0,
0x00C81DB0, 0x00C81EA0). Three landed in this run:

| commit | VA | what closed it |
|--------|----|----------------|
| `741f316bac` | 0x0109EDD0 | renamed Object's +0x70 base view `Rva00C9EDD0Base` -> `Rva00C9EDD0` |
| `d542c5c8e4` | 0x0109C030 | `g_0109C030` -> `g_Va0109C030` in LibraryMapsParserCtor.cpp |
| `1a746b8486` | 0x010AF400 | `FXParticleSystem::g_010AF400` -> `g_Va010AF400` |

The winning recipe for this slice's closable rows is exactly the one
`fbe9b4cff2` used for 0x0109EE00: `ENCODED_ADDRESS_RE` in `tools/build.py`
accepts a name only when it carries an `rva|va|obj|dat|addr` token followed by
6-8 hex digits of the VA **or** the RVA it is compared against, and no hex
digit after them. So `...EDD0Base` reads as `0x00C9EDD0B` and fails; `...EDD0`
and `g_Va0109C030` pass.

## Emitting units and offsets (measured, not guessed)

`repair_queue.py pass-test` cannot run for most of these lines: for a `dir32`
row `item["source"]` is empty, so the tool falls back to `locate_source`, which
greps for a decorated name no C++ source spells and then for the mangling's
identifiers. When both fail the answer is "no source spells X; nothing left to
verify" and the printed pass test never runs. The pass test that does exist is
the row's own gate: delete the line, run `tools/build.py <unit>`, read
`DIR32 addresses:`. That is what the commit messages above record.

To reproduce the map: delete every `dir32,` line from
`targets/game/reverse/body_guard_baseline.csv`, build candidate units, read
`<row> +0x<offset>: <name>: nothing in the ledger owns 0xVA`, restore the
baseline. `build/dir32scan.sh` in this worktree did that for the 45 units that
spell a `std::list<Drawable*>`.

| VA | name our source spells | consumer row @ offset | unit |
|----|------------------------|-----------------------|------|
| 0x00443649 | `??0?$map@GHU?$FileIDLess@$0GGFBHA@@@...` | `??0ConnectionManager@@QAE@XZ` +0x11d | ConnectionManagerConstructor.cpp |
| 0x0044454E | `??1MoveHint0043AAD0@@QAE@XZ` | `??0InGameUI@@QAE@XZ` +0x8f, `??1InGameUI@@UAE@XZ` +0x336, `?dup_00C2349F` +0x1 | InGameUIConstructor.cpp, InGameUIDestructorThunk.cpp |
| 0x00446D44 | `??1?$queue@URva006AADB0Element@@...` | `??0MilesAudioManager@@QAE@XZ` +0x352, `??1MilesAudioManager@@UAE@XZ` +0x32f, `?Rva00C484A3Cleanup` +0x1, `?Rva00C48BA4Cleanup` +0x1 | MilesAudioManagerConstructor.cpp |
| 0x00448DD3 | `??1?$list@PAVDrawable@@...` | `??0GameClient@@QAE@XZ` +0x12b, `??1GameClient@@UAE@XZ` +0x2cd, `?Rva00C21FD1Cleanup` +0x1, `?dup_00C21E12` +0x1 | GameClientConstructor00433340.cpp, GameClientDestructor00431380.cpp |
| 0x0108E9F0 | `??_7RunOffMapBehaviorModuleData@@6B@` | `??0RunOffMapBehaviorModuleData@@QAE@XZ` +0x24 | RunOffMapBehaviorModuleDataCtor.cpp |
| 0x010ADE98 | `??_7GarrisonContainModuleData@@6B@` | `??0GarrisonContainModuleData@@QAE@XZ` +0x53 | GarrisonContainModuleDataCtorThunk.cpp |
| 0x0109EE44 | `??_7Object@@6BSnapshot@@@` | `??1Object@@MAE@XZ` +0x2a | ObjectDestructor.cpp |
| 0x0109EE58 | `??_7Object@@6BThing@@@` | `??1Object@@MAE@XZ` +0x23 | ObjectDestructor.cpp |

0x004488EC (`??_F?$list@U?$pair@VAsciiString@@W4ObjectID@@@...`), 0x010AC338
(`??_7OpenContainModuleData@@6B@`), 0x010AFAC4 / 0x010AFAD4 / 0x010AFB10
(`??_7HordeGarrisonContain@@6B?$OpenContainSecondaryBase@$0N@@@`) and
0x00DF7F4E (`__RTC_Terminate`) did not reproduce in the units built here: the
`list<pair<AsciiString,ObjectID>>` closure is spelled in only one matched unit
(GameAudio.cpp) and it does not emit it, so its emitter is still unknown.

## Why each one resists (per-item, all measured)

1. **The reference is an ILT slot whose body another name already owns.**
   `tools/ilt_oracle.py` confirms each name against retail's thunk table, and
   the slot's target RVA is a matched row under a *different* identity:

   | slot VA | ILT target RVA | owner of that body |
   |---------|----------------|--------------------|
   | 0x0044454E | 0x0043AAE0 | `?noop@Rva0043AAE0Noop@@QAEXXZ` (1 B, InGameUIBoth...) |
   | 0x00443649 | 0x00668000 | `tg_00668000` (gen grid row) |
   | 0x00446D44 | 0x006A8200 | `?j_006a8200@@YAXXZ` (5 B, then a second hop) |
   | 0x004488EC | 0x00344B10 | `?invoke@Rva00344B10ByteOutForwarder@@QAEXXZ` (13 B) |
   | 0x00448DD3 | 0x000FD750 | `?j_000fd750@@YAXXZ` (5 B, then a second hop) |

   `unrecorded_dir32_problem` resolves a C++ name only through `symbol_map`
   (matched rows + `symbols.csv` pins) and `body_guard.callee_twin`, which
   follows **one** jmp. Pinning the name is the documented route for "callees
   we do not own source for yet", but `pin_consistency.py` refuses a second
   real name on a body (`one-name-one-body`), and its `route=` admission is
   machine-checked against a matched row naming *that* symbol. 0x0044454E is
   the sharpest case: the destructor's body is a **1-byte** noop, so it is
   claimed by every empty function; no second name can own it.

2. **A vtable needs a matched deleting destructor, and none exists.**
   `function_owner_problem` proves a *primary* vtable only from a matched,
   non-generated `??_G/??_E` row of the same class whose slots retail's table
   reaches. `??_GRunOffMapBehaviorModuleData`, `??_GOpenContainModuleData`
   and `??_GGarrisonContainModuleData` are absent from functions.csv. The
   Horde tables are *secondary* (`SECONDARY_VTABLE_RE`), for which the rule has
   no branch at all. A data row cannot substitute: `add_data_match.py` answers
   `??_7RunOffMapBehaviorModuleData@@6B@ cannot be named from its TU`.

3. **The class name is a real EA identity.** 0x0109EE44 / 0x0109EE58 are
   `??_7Object@@6BSnapshot@@@` and `??_7Object@@6BThing@@@`; `Snapshot` and
   `Thing` are shipped classes (game/GameEngine/Include/Common/Snapshot.h).
   Encoding their address would be a descriptive-to-placeholder regression the
   hooks refuse, so there is nothing honest to rename.

4. **0x0109EE28 must not be renamed.** `Rva00C9EE28Base` -> `Rva00C9EE28` is
   the same edit that closed 0x0109EDD0, but here the type is also the
   parameter of `PartitionManager::rva008F73C0`, and the rename changes that
   callee's decoration: `??1Object@@MAE@XZ` then fails with the call's rel32
   unmasked (`e8 00 00 00 00` against `e8 23 32 72 00`). The struct name is
   load-bearing until the callee is rowed under a new name.

5. **0x00DF7F4E is compiler-generated.** `__RTC_Terminate` is emitted by the
   `/GZ` units (DirtySock, Y4DirtySock) and is not spelled in any source, so
   `locate_source` finds nothing and `pass-test` answers "no source spells
   __RTC_Terminate; nothing left to verify". The bytes at RVA 0x009F7F4E are
   owned by the vendored row `?RunTmChk_twin_009f7f4e@@YAXXZ`
   (`object-symbol=__RTC_Terminate`), and the DIR32 rule matches a non-`?` name
   by *row name*, not by `object-symbol=`, so the vendored identity cannot back
   the C name. Restoring a `__RTC_Terminate` row is exactly what
   `deleted_rows.csv` forbids without evidence separating the RunTmChk twins.

6. **0x00951DB0 is dead but not deletable yet.** The name `?d_00551db0@@YAXXZ`
   is retired in `deleted_rows.csv` in favour of the matched 21-byte
   `?Rva00551DB0@@YAXXZ` row, and the only file that still spells it is
   `game/gen_asm/d_004844f0.asm`, as the `PROC`/`ENDP` body of those bytes with
   no reference to them. Deleting the baseline line is nevertheless refused by
   the pre-commit hook: `verify-removed` locates that dump by the retired name
   and `build.py` answers `no functions match` for it, i.e. the row's own check
   is `False` for a reason that has nothing to do with the datum. This needs
   either the stale `PROC` removed from the dump (out of lane: gen_asm is
   read-only) or `repair_queue.locate_source` taught that a gen file with no
   functions.csv row proves nothing.

## Leads for the next agent

- Batch 1: the four vtable rows close together as soon as the three
  `??_G*ModuleData` deleting destructors are matched; that is identity work in
  `modules/*ModuleData.cpp`, not data work, and it unblocks 0x0108E9F0,
  0x010AC338 and 0x010ADE98 at once.
- Batch 2: 0x00443649 and 0x00446D44 both end in a **gen** row
  (`tg_00668000`, `?j_006a8200`), so they close when those bodies get real
  identities, not by naming the reference.
- 0x004488EC has no known emitter yet. Search the units that construct a
  `std::list<std::pair<AsciiString,ObjectID>>` (`??_F` is the default-ctor
  closure), which is why building the one unit that *mentions* the type
  (GameAudio.cpp) does not show it.
