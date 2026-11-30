# Duplicate COMDAT families, half B: what landed and what is left (squad19, 2026-12-02)

Everything below was measured against the census of 2026-11-29 14:56 at
`bae96e9c26` (`build/link_census/link_index.pkl`) and verified per TU with
`./build.sh`; a "retired" family is one whose `wrong` copy either became
digest-identical to the retail-proven copy or disappeared from the object, i.e.
the family drops from N distinct bodies to 1.

## Landed (18 families, 6 commits)

Destructor-spelling family (`??1X` / `??_GX`), where the two TUs disagree about
how the destructor is spelled -- see `docs/shape_levers.md` for the table:

    ??1BackAwayAndCowerStateMachine  ??1AttackMeleeStateMachine
    ??1AttackFireWhileMovingMachine  ??1AttackFireWhileChargingMachine
    ??1OptionPreferences             ??1AITNGuardMachine
    ??1Rva00490A30 (deleted, not matched)   ??1GameTextInterface (deleted)
    ??_GDecalMeshClass               ??_GObjectCreationNugget

`??1Mapping@@MAE@XZ`, the whole `??1<X>ModuleData` cluster (retail digest
c88b6d4dab56: ProneUpdate, RadarUpdate, FloatUpdate, PoisonedBehavior,
PhysicsBehavior, LockWeaponCreate, RepairDock, SupplyWarehouseDock, QueueProductionExit),
`??1EnragedBehavior` and `??1RespawnUpdate` were **ruled out**: their retail
bodies restore two or three base vptrs (25 B), which a spelling change in the
caller's TU cannot produce without also changing that TU's constructor, and the
`ModuleData` cluster's difference comes from the Zero Hour reference header
(Snapshot/ModuleData virtuals), not from the unit.

Also landed: `?writeCacheINI@MapCache@@AAEX_N@Z` (deleted MapUtil.cpp's
`present-unmatched` second definition; 77/77 rows kept) and the
`?dup_000e2e50` alternatename bind.

## The biggest untapped vein: 320 candidates

For every duplicate family with one `retail` and one `wrong` copy, the wrong
emitter TU can be mapped back to its source with
`build.obj_path()` over `game/**/*.cpp`. **320 of those wrong emitters carry a
`// ?<mangled-name> present-unmatched` marker** -- an out-of-line definition the
ledger does not row, sitting next to a dedicated `*Thunk.cpp`/`*Destructor.cpp`
TU that reproduces the retail body. That is exactly the MapUtil shape:

    MapUtil          ?writeCacheINI@MapCache@@AAEX_N@Z          done
    FXList           ?doFxAtBones@FXListAtBonePosFXNugget...    left (inline, delicate)
    BuddyThread      ?errorCallback@BuddyThreadClass@@...       left (2 per TU)
    DisconnectManager?countVotesForPlayer@DisconnectManager@@...left
    TerrainLogic     ?isPointOnBridge@Bridge@@QAE_NPBUCoord3D@@@Z left
    distlod          ?Free@DistLODClass@@AAEXXZ                 left
    W3DShaderManager ?startRenderToTexture@W3DShaderManager@@SAXXZ left
    GameAudio        ??0AudioEventInfo@@QAE@XZ                  left
    ini.cpp          ?parseSoundsList@INI@@SAXPAV1@PAX1PBX@Z     left
    INI_stl          ?parseScience@INI@@SAXPAV1@PAX1PBX@Z       left
    Player           ?onStructureConstructionComplete, ?processAddTeamGameMessage,
                     ?applyBattlePlanBonusesForPlayerObjects, ?setTeamRelationship,
                     ?becomingTeamMember                          left (one TU, 5)
    ... and 300 more; regenerate the list with the snippet in this note's git
    history (squad19 commit af1456afd3) or by re-running the census scan.

Procedure that worked: check the TU for rowed funclets anchored on the body
(`rg -F "<source>.cpp" functions.csv | grep <method>`), delete the definition,
keep a comment naming the retail body that replaces it, run `./build.sh <TU>`,
and require the row count to be unchanged before committing.

## Ruled out for `/alternatename`

`?dup_007eff40@@YAXXZ` / `?dup_007eff50@@YAXXZ` (retail 0x0112A5C4 table in
Rva007F00B0AllocatorInit.cpp) cannot be bound: the only definitions are the
gen_asm dumps' `?d_007eff40` / `?d_007eff50`, which have no ledger row or pin, so
the pre-commit alias gate refuses ("an alias binds a call to another body"), and
binding the C++ member names would move the table slot to a different address.
Unblocking them needs one of: a row for the gen_asm name, or the dump re-emitted
under the `?dup_` spelling.
