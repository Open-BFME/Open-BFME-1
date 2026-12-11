# Wave 10 lane C round 2: what the unowned link rows still need, measured

Base `origin/master` `fdaaece86e`, model `deepseek-v4-1-flash-1017`. Lane: the
unowned (no-family) slice of `targets/game/reverse/link_queue.csv`, 356 rows,
census `e07d34e4ab` (2026-12-10 22:26).

Round 1 of this wave already landed ten commits here, so this round started by
measuring rather than reading: every unowned `unresolved` row was judged with
`link_check.py --census-only`, which recompiles **the judged file only** and
re-judges it against the census index. That is the only verdict a cold worktree
can produce; a definer-side repair keeps printing the same `unresolved` line
until the next census publishes, even when the definer is on master.

Read this with `20261211-laneC-wave9-r4-link-exhaustion.md` (its W1..W9 are all
still standing) and `20261210-laneC-wave9-link-queue-exhaustion.md`.

## The stale rows: already repaired, the census is a day behind

Each of these printed `unresolved <name>` in the queue and **LINKS** today under
`--census-only` with no source change. Do not spend a slot on them. Counting
every file of every unowned `unresolved` row, 38 of the 109 judged units link
unchanged; the 71 that do not are tabulated in the appendix.

| rank | file | why it links now |
| --- | --- | --- |
| 17 | FlameStep00294410.cpp | `ad23cace23` bound BfmeD1081 to ILT 0x0004A327 |
| 34 | ConnectionManagerAttachPlayers.cpp | the 16-bit SeedNextCommandIDFromPlayerCount body landed (`bba98d5349`) |
| 35 | AIAttackFireWeaponState_onEnter.cpp | bfmeBusyNW binds now that its ILT is pinned |
| 39 | Rva008CE1E0StoreMember.cpp | `43082237f1` spelled Rva00899560Pool::rva008A30C0 |
| 40 | W3DDisplayDrawRemainingRectClock.cpp | ILT bind landed after the census |
| 60 | Rva007FA240Walk.cpp | `c061b4f137` (onBusy returns Int) |
| 108 | Rva007F4BB0AriesUdp.cpp | the `??1Rva00800780Addr` alternatename to `??1Rva007E8810Message` is already in the file |
| 115 | ObjectSpy.cpp | the `doProcess` alternatename is already in the file |
| 116 | Rva007FA3D0Fesl.cpp | `6c0dc01467` |
| 346/371/464/465 | Rva000E5450VectorErase, SListTagBlockIndexRemoveAllThunk, Rva00C6C620Init, Rva00C6C640Init | rowed into `MemberOffsetTailThunks.cpp` / `R1GuardedPointerTailCalls.cpp` by round 1 (`e912d8b94c`, `236eb10622`), after the census |

## Wall 1: `?handle@` stand-ins are one slot short of retail's table

Eight files fail on two names: `?handle@GenBase000426E0@@UAEXXZ`
(Rva00428830Ctor, Rva00428E10Ctor, Rva00429840Ctor, Rva00429BD0Ctor) and
`?handle@BfmeAttackNuggetBase@@UAEXXZ` (Rva0059C450Ctor, Rva0059EDC0Ctor,
Rva0059F210Ctor, Rva0059F5C0Ctor). Each stand-in declares **one** virtual,
`handle`, that nothing defines, so the only reference to the name is the emitted
vtable slot.

Measured retail tables (`tools/targets.py` `read_rva`, image base 0x00400000):

- `??_7Rva00428830@@6B@` at **0x010F33C0**: `0043EDDD 0042895C 00406D43 00422F52
  0042CA1B 00000000` -- five slots, then the null terminator.
- `??_7Rva0059C450@@6B@` at 0x0110C708, `??_7Rva0059EDC0@@6B@` at 0x0110CAB8,
  `??_7Rva0059F210@@6B@` at 0x0110CAF4, `??_7Rva0059F5C0@@6B@` at 0x0110CB30:
  each **eight** slots (every one ends `... 0044079B ... 004418CB`), i.e. the
  base class has eight virtuals.

None of the slot targets is a ledger row (`functions.csv` has no row at
0x0043EDDD, 0x0042895C, 0x00406D43, 0x00422F52, 0x0042CA1B, nor at the eight
BfmeAttackNuggetBase slots), so the tables cannot be emitted byte-true today.

Tested and ruled out: declaring `virtual void handle() = 0;` in
`Rva00428830Ctor.cpp` **does** remove the `unresolved` fault (the slot becomes
`_purecall`) and its own body still matches (46 B, `./build.sh` Functions OK
1/1, DIR32 OK), but the census then judges the derived table and reports it
`comdat ... (retail: not retail's body)` + `selected` -- four slots short. So the
unresolved symbol is a *symptom*: the prerequisite is the class's real slot list
and five (resp. eight) rowed bodies. Reverted; nothing non-matching was left in
the tree.

## Wall 2: the `XferException` DIR32 finding blocks every xfer unit it touches

`./build.sh` refuses these units at HEAD, before any linking change:

    ?<body> +0xa1: __TI1?AVXferException@@: retail 0x011DFE5C is already
    recorded as ?g_guardTargetTypeThrowInfo@@3HA (+3 more); reference that name,
    not a new one

Affected here: `Rva0076AEA0ParticleSystemIdSetXfer.cpp` (rank 124) and
`BuffTransfer0040A260.cpp` (rank 41); round 3/4 already recorded the same wall
for `StealthUpdate_xfer.cpp` and `Weapon.cpp` (its W5).

The consequence for the lane: **a unit whose gate is red at HEAD cannot land any
linking repair**, because the pre-commit byte-verify refuses it. Measured on rank
124: adding the `?BfmeParticleSystemXferHandle` -> `?j_00008ca1` alternatename
flips `link_check.py --census-only` from *does not link* to **LINKS (0 -> 240
B)**, and the commit is then refused on the pre-existing DIR32 finding. Reverted.

The lever is the idiom four sibling TUs use
(`BoneFXUpdateXfer.cpp:80,203`, `SequentialScript_xfer.cpp`, `TeamInQueueXfer.cpp`,
`PlayerListXfer.cpp`): `extern int g_guardTargetTypeThrowInfo;` plus
`_CxxThrowException(&obj, (_ThrowInfo *)&g_guardTargetTypeThrowInfo)`. Adopting
it changes the emitted EH shape, so the body has to be re-proven -- that is the
work, not the link repair. Whoever does it unblocks ranks 12, 41 and 124 plus
the W5 set.

## Wall 3: a file-static helper cannot be referenced from a split TU

Two rows are this shape and neither is fixable from the caller:

- rank 74 `?getListboxBottomEntry@@YAHPAU_ListboxData@@@Z`.
  `GadgetListBoxDisplay.cpp:93` defines it `static int getListboxBottomEntry(...)`
  and its own comment explains why the static is load-bearing: MSVC 7.1 picks
  the **register** convention from the TU-local callers (`movsx eax, word ptr
  [ecx+0x2c]`, call site `mov ecx,eax` / `call`). The split TU
  `GadgetListBoxAddEntryText_Thunk.cpp:136` declares it `int __cdecl` and calls
  it through a cast. `symbols.csv` already carries both spellings at the same
  address (`...@@YAH...` 0x004B6BA0 and the `__fastcall` `...@@YIH...` 0x004B6BA0,
  note: "call site 0x004B8586 is mov ecx,eax + call"), but a static COFF symbol
  has no external definition to bind to. Exporting it changes the convention the
  compiler picks, i.e. breaks the 63-byte body; that is the impasse.
- rank 42 `?parseSystemCallback@@YA_NPADPAVWinInstanceData@@0PAX@Z`.
  Same shape: `GameWindowManagerScript.cpp:761` defines it `static Bool
  parseSystemCallback(...)` (111 B matched row, 0x004877E0) while
  `GameWindowManagerScriptParseLayoutBlockThunk.cpp` calls it. Dropping `static`
  is the only lever and it risks the definer's inline decisions; additionally
  that judged file carries a second fault from the `strings` family
  (`?releaseBuffer@AsciiString@@AAEXXZ`), so it is not this lane's row either.

## Wall 4: the pin names an asm dump, not a C++ body

rank 29 `?updateGoal@Pathfinder@@...` pins to 0x003E9720, which the ledger owns as
`?d_003e9720@@YAXXZ` (1,305 B, `d_003e5ca0.asm`). Respelling the call to a
`__cdecl void(void)` dump name cannot keep the five-argument `__thiscall` call
shape, and a matching C++ spelling would need a *different* mangled name, so the
call cannot bind. Same class of blocker as the round-3 note's UpdateModule.xfer
impasse (0x002B2080) -- the row needs the body, not the caller.

## Recipe that still works, in one place

1. `python3 tools/link_check.py fetch-index` first (matches the queue's census).
2. For an `unresolved` row, look the name up in `symbols.csv`; if it is pinned,
   find what the ledger owns at that address:

       grep -n '<name>' targets/game/reverse/symbols.csv
       grep -n ',0x00ADDR,' targets/game/reverse/functions.csv

   Three answers: a matched C++ body (respell the stand-in to that name), a
   `?j_` ILT (one `/alternatename` line to the thunk), or a `?d_` dump (blocked).
3. If it is *not* pinned but a `data_rows.csv` row owns an address the name
   claims, definer-side: `add_data_match.py` refuses a second owner ("one owner
   per address"), so respell to the rowed name instead.
4. Verify with `--census-only` (in-unit repairs only) and `./build.sh <file>`.
   A unit whose gate is red at HEAD (wall 2) cannot land anything.

## Appendix: the measured verdict of all 109 judged files

`python3 tools/link_check.py --census-only <file>` at census `e07d34e4ab`,
38 of the 109 judged files LINK with no source change (census-stale, listed
above); the rest print the fault in the second column. Sorted by fault shape:
a `?X@@UAEXXZ`/`Anchor`/`slot` virtual that only a vtable references is wall 1,
a `?d_`/`?dup_` owner is wall 4, and an `Xfer` unit is wall 2.

| judged file | fault(s) |
| --- | --- |
| `BfmeVolumetricShadowBufferOwnerConstructor.cpp` | ??1Rva007B12F0Base@@QAE@XZ |
| `AIAttackMeleeEngageState_onEnter.cpp` | ?updateGoal@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z |
| `BuffTransfer0040A260.cpp` | ?Effects0040A260@@3PAUEffectFactory0040A260@@A |
| `GameWindowManagerScriptParseLayoutBlockThunk.cpp` | ?parseSystemCallback@@YA_NPADPAVWinInstanceData@@0PAX@Z; ?releaseBuffer@AsciiString@@AAEXXZ |
| `SkirmishScreenTooltipCurrentLevel.cpp` | ?g_Va012B7FF0@@3PAPBDA |
| `Rva008CCED0BytecodeRunner.cpp` | ?g_Va012D5A68@@3PAP6AXPAVRva008CCED0BytecodeRunner@@PAURva008CCED0BytecodeRunnerExecContext@@@ZA |
| `GadgetListBoxAddEntryText_Thunk.cpp` | ?getListboxBottomEntry@@YAHPAU_ListboxData@@@Z |
| `Rva005EF4B0Predicate.cpp` | ?Rva00064680NegativeScale@@3MB |
| `W3DViewUpdateCameraMovementsBfme.cpp` | ?moveAlongWaypointPath@W3DView@@AAEXH_N@Z |
| `BezierProjectileBehavior.cpp` | ?bfmeAdd1054@BfmeD1054@@QAEXPAVBfmeSubC1054@@@Z |
| `Rva0076AEA0ParticleSystemIdSetXfer.cpp` | ?BfmeParticleSystemXferHandle@@YAXAAVXfer@@PAX@Z |
| `Rva00428830Ctor.cpp` | ?handle@GenBase000426E0@@UAEXXZ |
| `Rva00428E10Ctor.cpp` | ?handle@GenBase000426E0@@UAEXXZ |
| `Rva00429840Ctor.cpp` | ?handle@GenBase000426E0@@UAEXXZ |
| `Rva00429BD0Ctor.cpp` | ?handle@GenBase000426E0@@UAEXXZ |
| `BFMENetworkBackendDestructor.cpp` | ?Thread_Function@BFMENetworkBackend@@UAEXXZ |
| `Y2FeslDemanglerConnectReply.cpp` | ?vftable_011296B0@@3HA |
| `Rva00470360Constructor.cpp` | ??1BfmeQuickMatchScreenBase@@UAE@XZ |
| `BfmeEntVTAVectorCopyConstructor.cpp` | ?bfmeSlot0VTA@BfmeEntVTA@@UAEXXZ |
| `Rva0059C450Ctor.cpp` | ?handle@BfmeAttackNuggetBase@@UAEXXZ |
| `Rva0059EDC0Ctor.cpp` | ?handle@BfmeAttackNuggetBase@@UAEXXZ |
| `Rva0059F210Ctor.cpp` | ?handle@BfmeAttackNuggetBase@@UAEXXZ |
| `Rva0059F5C0Ctor.cpp` | ?handle@BfmeAttackNuggetBase@@UAEXXZ |
| `SpecialPowerModuleDoSpecialPower.cpp` | ?initiateIntentToDoSpecialPower@SpecialPowerModule@@QAE_NPBVObject@@PBVCoord3D@@PBVWaypoint@@I@Z |
| `SpecialPowerModuleDoSpecialPowerAtLocation.cpp` | ?initiateIntentToDoSpecialPower@SpecialPowerModule@@QAE_NPBVObject@@PBVCoord3D@@PBVWaypoint@@I@Z |
| `decalsys.cpp` | ?Set_Texture_Transform@MatrixMapperClass@@QAEXABVMatrix4@@M@Z |
| `BfmeConv1028.cpp` | _bfmeVft1028A |
| `Gen009D7AF0.cpp` | ?gen009D73D0@@YAXPAX0@Z |
| `Gen_ctor_004b02a0.cpp` | ??1Gen_ctor_004b02a0@@UAE@XZ |
| `CylindricalEmissionVelocityConcreteModuleClassGetInstance.cpp` | ?cylindricalEmissionVelocityVtable@FXParticleSystem@@3PAPAXA |
| `HemisphericalEmissionVelocityConcreteModuleClassGetInstance.cpp` | ?hemisphericalEmissionVelocityVtable@FXParticleSystem@@3PAPAXA |
| `CritterEmitterModuleDataFactory.cpp` | ?buildFieldParse@Rva0028BB10ModuleData@@SAXAAVMultiIniFieldParse@@@Z |
| `Rva00801FB0FeslElemCtor.cpp` | ?slot@Rva00801FB0Elem@@UAEXXZ |
| `S2ModuleDataDerivedCtors.cpp` | ?keep@GenBase000426E0@@UAEXXZ |
| `AIAttackApproachTargetStateCtor.cpp` | ?g_0109A4C0@@3QBIB |
| `BfmeConv1966.cpp` | ?g_bfmeDefaultESA@@3VBfmeStrESA@@A |
| `Mem002DAB10Destructor.cpp` | ?anchor@Mem002DAB10@@UAEXXZ |
| `W3DQuadrupedDrawDestructor.cpp` | ?w3dModelDrawInterfaceAnchor@W3DModelDrawInterface@@UAEXXZ |
| `W3DSupplyDrawDestructor.cpp` | ?w3dModelDrawInterfaceAnchor@W3DModelDrawInterface@@UAEXXZ |
| `BfmeDerived1283Constructor.cpp` | ??1BfmeBase1283@@UAE@XZ |
| `UpgradeModuleModuleDataCtorThunk.cpp` | ??1UpgradeModuleModuleData@@UAE@XZ |
| `Rva007B12F0Ctor.cpp` | ?handle@Rva007B12F0Base@@UAEXXZ |
| `Rva007B1380Ctor.cpp` | ?handle@Rva007B12F0Base@@UAEXXZ |
| `Rva007B3B80Ctor.cpp` | ?handle@Rva007B12F0Base@@UAEXXZ |
| `BfmeStateBA.cpp` | ?bfmeBaseInitBA@BfmeStateBA@@QAEXPAXVAsciiStringBA@@@Z |
| `Rva003BB1E0Ctor.cpp` | ?handle@GenBase003BB1E0@@UAEXXZ |
| `PAVectorEraseRange.cpp` | ??4Elem00147180@@QAEAAU0@ABU0@@Z |
| `Rva000E5450VectorErase.cpp` | ??1Rva000E5450Record@@QAE@XZ |
| `xsurface.cpp` | ?Bit_Blit@@YA_NAAVSurface@@ABV?$TRect@H@@ABV1@1ABVBlitter@@@Z |
| `SListTagBlockIndexRemoveAllThunk.cpp` | ??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ |
| `AnimationSoundModuleManager.cpp` | ?g_bfmeVft963@@3PADA |
| `Rva000C8480TwoArrayCtor.cpp` | ??1Rva000C8480Owner@@UAE@XZ |
| `VptrZeroPrefixMixedCtor.cpp` | ?vptrZeroMixedAnchor@VptrZeroMixedHead@@UAEXXZ |
| `Rva0017F4F0StateCtor.cpp` | ?stateBaseAnchor@AIInternalMoveToState@@UAEXXZ |
| `Rva003A6F70Ctor.cpp` | ?dummy@Rva003A6F70@@UAEXXZ |
| `Rva008B5880Constructor.cpp` | ?dup_00891890@@YAXXZ |
| `Rva00C6E2F2CriticalSectionInit.cpp` | ?g_bfmeRva0134FB18Static@@3VRva009F67EDCriticalSection@@A |
| `BfmeTwoHundredFiftyFour.cpp` | ?bfmeDoOS@BfmeThingOS@@QAEXPAXPAH@Z |
| `Rva00126460HashBaseCtor.cpp` | ??0Rva00124F60AllocatorProxy@@QAE@PBXI@Z |
| `Rva0090E830OwnerInitialization.cpp` | ??0Rva0090E390Subobject@@QAE@ABURva0090E830Argument@@I@Z |
| `Small03fAudioInit.cpp` | ?Rva009A1990Target@@YAXXZ |
| `Rva008FF500AllocatorInitialization.cpp` | ??0Rva008FEE70Proxy@@QAE@ABURva008FF500Allocator@@I@Z |
| `Rva0093E140AllocatorInitialization.cpp` | ??0Rva0093D500Proxy@@QAE@ABURva0093E140Allocator@@I@Z |
| `Rva009A3880AllocatorInitialization.cpp` | ??0Rva009A3440Proxy@@QAE@ABURva009A3880Allocator@@I@Z |
| `Rva009EDA70AllocatorInitialization.cpp` | ??0Rva009ED490Proxy@@QAE@ABURva009EDA70Allocator@@I@Z |
| `Rva00C6DAA0StaticInit.cpp` | ??1Rva00C6DAA0Init@@QAE@XZ |
| `Rva00C6DB30StaticInit.cpp` | ??1Rva00C6DB30Init@@QAE@XZ |
| `BfmeConv761.cpp` | ?bfmeCallDQF@BfmeSubDQF@@QAEXPAVBfmeOtherDQF@@@Z |
| `Rva00C6C620Init.cpp` | ??1Rva007D2360@@QAE@XZ |
| `Rva00C6C640Init.cpp` | ??1Rva007D3580@@QAE@XZ |
| `BfmeTwoHundredSeventyFour.cpp` | ?bfmeDoPO@BfmeThingPO@@QAEXPAH@Z |
