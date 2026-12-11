# Lane A, wave 10: the 59 open dir32 "already recorded as" rows, their retail sites, and why the record's name cannot be referenced

Lane A of dispatch wave 10, model `deepseek-v4-1-flash-1017`, base `origin/master`
`c685f6c5ea`. Queue: `build/dispatch100/wave10/laneA-dir32-recorded.txt`, 93 rows.
**59 were still open** when this round started (34 had already lost their line or
their name in rounds 1-3), and this note measures all 59.

Read with `20261211-laneE-wave10-dir32-unowned.md` (the unowned half of the same
169-row debt) and `20261210-laneF-wave9-dir32-datarows.md`.

**Result: 0 rows closed, 59 measured.** The rows are not a spelling problem in our
source that a rename fixes; each one needs a *ledger owner* for the address first,
and the two sanctioned routes to that owner are closed:

1. `dir32_record.py retire OLD --for NEW` is refused for every row whose recorded
   name is a placeholder class, because the placeholder is spelled by a real,
   matched TU that must keep it (measured below on the three rows that pass every
   other condition).
2. Naming the record's name directly only passes `build.unrecorded_dir32_problem`
   when that name is itself ledger-owned at the address (a matched `data_rows.csv`
   row or a primary vtable with a matched `??_G`/`??_E` of its class). For these
   rows the recorded name is exactly the one whose owner is missing: it is a name
   a *previous full gate proposed* from a reference this tree has since stopped
   emitting (`dir32_record.py record` requires the owner first, so it cannot
   bootstrap one either).

## The measurement that unlocks the queue: which retail row holds each site

`verify_dir32_addresses` reports the pair (base, symbol) but not the row whose body
emits it, so the queue could only be worked by guessing the TU. The fastest
reliable route is to strip the lane's lines from `body_guard_baseline.csv` and
build candidate TUs: with the line gone the scoped check prints

```
    ??0TurretStateMachine@@QAE@PAVTurretAI@@PAVObject@@VAsciiString@@@Z +0x58: ??_7TurretStateMachine@@6B@: retail 0x0109B828 is already recorded as ??_7Rva0018C2D0TailDtor@@6B@
```

i.e. the emitting row, the site offset inside it, and the record's name in one
line. A COFF scan of the parent checkout's cached objects
(`build/match/*.obj`, DIR32 relocations) narrows the candidate TU list first; the
strip-and-build pass then confirms it (35 of the 59 rows below are located that
way, and `repair_queue.py pass-test` agrees when it can find the source itself,
but it takes minutes per row because it rebuilds the whole repair item list).

The table is the whole lane. `retail` is the base the check computes
(`retail dword - compiled addend`), i.e. the address the datum really has.

| # | retail | symbol the tree spells | recorded name(s) at that address | emitting row (TU) |
| --- | --- | --- | --- | --- |
| 1 | 0x004128FA | `??1BfmeGdElem36@@QAE@XZ` | `??1GdElemSlot@@QAE@XZ` | `??0GlobalData@@QAE@XZ` (GlobalDataConstructor.cpp)<br>`??0GlobalData@@QAE@XZ` (GlobalDataConstructor.cpp)<br>+4 more |
| 2 | 0x0042A8E2 | `??1Rva00386070@@QAE@XZ` | `??1Rva00386080AsciiStringElement@@QAE@XZ` | `??0GameLogic@@QAE@XZ` (GameLogicConstructor.cpp)<br>`?dup_00C1C488@@YAXXZ` (GameLogicConstructor.cpp) |
| 3 | 0x004392AC | `??1?$vector@PAVUpdateModule@@V?$allocator@PAVUpdateModule@@@_STL@@@_STL@@QAE@XZ` | `??1Rva00387FB0IntVector@@QAE@XZ` | `??0GameLogic@@QAE@XZ` (GameLogicConstructor.cpp)<br>`?Rva00C1C42ACleanup@@YAXXZ` (GameLogicConstructor.cpp) |
| 4 | 0x0107388B | `?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB` | `?Rva006A16B0Empty@@3PADA`<br>`?Rva006A16B0Empty@@3QBDB`<br>`?TheNullChr@?1??str@AsciiString@@QBEPBDXZ@4DB`<br>+22 more | not located (multi-emitter family) |
| 5 | 0x0107F984 | `??_7NameKeyGenerator@@6B@` | `??_7Rva0008FE00Owner@@6B@` | not located (multi-emitter family) |
| 6 | 0x01083CFC | `??_7Rva000CBA50@@6B@` | `?R2Data01083CFC@@3HA` | `??0Player@@QAE@H@Z` (PlayerConstructor.cpp) |
| 7 | 0x01083D34 | `??_7Rva000CBAF0@@6B@` | `?Gen01083D34@@3HA` | `??0Player@@QAE@H@Z` (PlayerConstructor.cpp) |
| 8 | 0x010860C4 | `??_7Rva000FC2E0Filter@@6B@` | `??_7DecalMeshClass@@6B@` | not located (multi-emitter family) |
| 9 | 0x01089644 | `??_7Rva001129B0@@6BSubsystemInterface@@@` | `??_7BfmeOwnCE@@6BSubsystemInterface@@@`<br>`??_7Rva001129B0@@6BGenBase009A1A30@@@` | `??0Rva001129B0@@QAE@XZ` (S2DualVptrDerivedCtors.cpp) |
| 10 | 0x01095704 | `??_7PartitionFilterRepulsor@@6B@` | `??_7ParticleEmitterPrototypeClass@@6B@` | `?findClosestRepulsor@AI@@QAEPAVObject@@PBV2@M@Z` (AIFindClosestRepulsor.cpp) |
| 11 | 0x01096650 | `_bfmeVftAIHarvestMachine` | (none) | `??0AIHarvestMachine@@QAE@PAVObject@@@Z` (AIHarvestMachine.cpp) |
| 12 | 0x01097238 | `??_7Rva001812B0AIHordeMachine@@6B@` | `??_7Rva0016ABA0TailDtor@@6B@` | `??0Rva001812B0AIHordeMachine@@QAE@PAVObject@@PAVAIAttackState@@VAsciiString@@@Z` (Rva001812B0AIHordeMachineCtor.cpp) |
| 13 | 0x0109B828 | `??_7TurretStateMachine@@6B@` | `??_7Rva0018C2D0TailDtor@@6B@` | `??0TurretStateMachine@@QAE@PAVTurretAI@@PAVObject@@VAsciiString@@@Z` (TurretAI.cpp) |
| 14 | 0x0109D860 | `?TheFieldParse@?1??getFieldParse@LocomotorTemplate@@QBEPBUFieldParse@@XZ@4QBU3@B` | `?g_0109D860@@3PADA` | `?parseLocomotorTemplateDefinition@LocomotorStore@@SAXPAVINI@@@Z` (Locomotor.cpp) |
| 15 | 0x0109DEF0 | `??_7Locomotor@@6B@` | `_bfmeVftTH` | `??0Locomotor@@IAE@PBVLocomotorTemplate@@@Z` (LocomotorConstructor.cpp) |
| 16 | 0x010A1DE4 | `??_7?$BezierProjectileBehaviorSecondaryBase@$01@@6B@` | `??_7?$BfmeBasePB@$00@@6B@`<br>`??_7CivilianSpawnCollideIface2@@6B@`<br>`??_7CollideModuleInterface@@6B@`<br>+5 more | `??0BezierProjectileBehavior@@QAE@PAVThing@@PBVModuleData@@@Z` (BezierProjectileBehaviorConstructor.cpp) |
| 17 | 0x010A4210 | `??_7GateOpenAndCloseBehaviorModuleData@@6B@` | `??_7GateProxyBehaviorModuleData@@6B@` | `??0GateOpenAndCloseBehaviorModuleData@@QAE@XZ` (GateOpenAndCloseBehaviorModuleDataCtorThunk.cpp) |
| 18 | 0x010A7718 | `??_7ActiveBody@@6BBodyModuleInterface@@@` | `??_7Rva0020F8E0Owner@@6B@` | not located (multi-emitter family) |
| 19 | 0x010A77E8 | `??_7ActiveBody@@6BBehaviorModuleInterface@@@` | `??_7Rva0020F8E0Owner@@6BRva0020F8E0_Iface1@@@` | not located (multi-emitter family) |
| 20 | 0x010A78B0 | `??_7ActiveBody@@6BObjectModule@@@` | `??_7Rva0020F8E0Owner@@6BRva0020F8E0_DeepBase@@@` | not located (multi-emitter family) |
| 21 | 0x010A8E18 | `??_7PorcupineFormationBodyModule@@6B@` | `??_7PorcupineFormationBodyModule@@6BBodyModuleInterface@@@` | not located (multi-emitter family) |
| 22 | 0x010BAD08 | `??_7AttributeModifierAuraUpdate@@6B@` | `??_7AttributeModifierAuraUpdate@@6BAttributeModifierAuraUpdateInterface@@@` | `??0AttributeModifierAuraUpdate@@QAE@PAVThing@@PBVModuleData@@@Z` (AttributeModifierAuraUpdateCtorThunk.cpp) |
| 23 | 0x010BBE90 | `??_7BattlePlanUpdate@@6BSpecialPowerUpdateInterface@@@` | `??_7BattlePlanUpdate@@6BBattlePlanUpdateSecondaryBase@@@` | `??0BattlePlanUpdate@@QAE@PAVThing@@PBVModuleData@@@Z` (BattlePlanUpdateCtorThunk.cpp) |
| 24 | 0x010C8E90 | `??_7SupplyTruckAIUpdate@@6BRva010C8E90Base@@@` | `??_7SupplyTruckAIUpdate@@6B@` | not located (multi-emitter family) |
| 25 | 0x010C9280 | `??_7SupplyTruckStateMachine@@6B@` | `??_7Rva002C59E0TailDtor@@6B@` | `??0SupplyTruckStateMachine@@QAE@PAVObject@@@Z` (SupplyTruckStateMachineConstructor.cpp) |
| 26 | 0x010EA21C | `??_7Gen_00378650@@6BSnapshot@@@` | `??_7Gen_00378650@@6BBfmeBaseQ@@@`<br>`_bfmeVftARCc` | `??1Gen_00378650@@UAE@XZ` (Bfme5VectorMemberDtors.cpp) |
| 27 | 0x010EA230 | `??_7Gen_00378650@@6BSubsystemInterface@@@` | `??_7Gen_00378650@@6BBfmeBaseP@@@`<br>`_bfmeVftARCb` | `??1Gen_00378650@@UAE@XZ` (Bfme5VectorMemberDtors.cpp) |
| 28 | 0x010F0AE0 | `??_9@$BBI@AE` | `??_7BfmeA1134@@6B@`<br>`_g_bfmeV1134` | `??0BfmeA1134@@QAE@XZ` (BfmeConv1134.cpp) |
| 29 | 0x010F7118 | `??_7_bfme_AptGameWindow@@6BS4Owner@@@` | `??_7_bfme_AptGameWindow@@6BGen_dtor_004654c0Base@@@`<br>`_bfmeVft_bfme_AptGameWindowGen_dtor_004654c0Base` | not located (multi-emitter family) |
| 30 | 0x010FB888 | `??_7ControlBar@@6B@` | `??_7Rva0049DA40Object@@6B@` | `??0ControlBar@@QAE@XZ` (ControlBarConstructor.cpp) |
| 31 | 0x01111F04 | `??_7GenY005E5D90@@6BBfmeA1189@@@` | `??_7T1Derived_005E9540@@6BT1P2_005E9570@@@`<br>`??_7TailY005E5D90@@6B@` | `?create@HostY005E5D90@@QAEPAVGenY005E5D90@@XZ` (Q4NewInlineCtorAdjusted.cpp) |
| 32 | 0x01111F18 | `??_7GenY005E5D90@@6BPolymorphicVptrBase01073760@@@` | `??_7MidY005E5D90@@6B@`<br>`??_7T1Derived_005E9540@@6BT1P1_005E9570@@@` | `?create@HostY005E5D90@@QAEPAVGenY005E5D90@@XZ` (Q4NewInlineCtorAdjusted.cpp) |
| 33 | 0x01111F1C | `??_7GenY005E5D90@@6BBaseY005E5D90Primary@@@` | `??_7GenY005E5D90@@6B@`<br>`??_7T1Derived_005E9540@@6BT1P0_005E9570@@@` | `?create@HostY005E5D90@@QAEPAVGenY005E5D90@@XZ` (Q4NewInlineCtorAdjusted.cpp) |
| 34 | 0x0111EDD0 | `??_7Gen006EF850@@6B@` | `??_7W3DDisplay@@6B@` | `??0Gen006EF850@@QAE@XZ` (Gen006EF850Constructor.cpp) |
| 35 | 0x011217A0 | `??_7Rva00745B10Owner@@6BView@@@` | `??_7Rva00745B10Owner@@6BRva0045C1B0Base@@@` | `??0Rva00745B10Owner@@QAE@XZ` (Rva00745B10OwnerConstructor.cpp) |
| 36 | 0x01121AE8 | `??_7GDIFileStream@@6B@` | `??_7Gen_00749740@@6B@` | not located (multi-emitter family) |
| 37 | 0x01126CCC | `??_7Rva00789900Init@@6B@` | `?g_Rva00789900Table@@3PAPAXA` | `??1Rva00789900Init@@UAE@XZ` (Rva00789900Destructor.cpp) |
| 38 | 0x01126D84 | `??_7Rva0078CFB0SentenceHolderBase@@6B@` | `??_7Gen0078D1C0Base@@6B@`<br>`??_7Rva0078CFA0@@6B@` | `??1Rva0078CFB0SentenceHolder@@UAE@XZ` (Rva0078CFB0SentenceHolder.cpp) |
| 39 | 0x01126DA0 | `??_7Rva0078CFB0SentenceHolder@@6B@` | `??_7Gen0078D1C0@@6B@`<br>`??_7User@@6B@` | `??1Rva0078CFB0SentenceHolder@@UAE@XZ` (Rva0078CFB0SentenceHolder.cpp) |
| 40 | 0x01127A48 | `??_7AptPalantir@@6BSubsystemInterface@@@` | `??_7Rva0079D1D0AptPalantir@@6BSubsystemInterface@@@` | `??0AptPalantir@@QAE@XZ` (AptPalantirConstructor.cpp) |
| 41 | 0x011283AC | `??_7ProjectedShadowManager@@6B@` | `??_7Rva007AE380Deleting@@6B@`<br>`??_7Rva007AE880@@6B@` | not located (multi-emitter family) |
| 42 | 0x0112EB34 | `??_7_Locale_impl@_STL@@6B@` | `_bfmeVft1030B` | not located (multi-emitter family) |
| 43 | 0x012F0054 | `?$S198@?1??getClassMemoryPool@SpecialAbilityUpdate@@CAPAVMemoryPool@@XZ@4IA` | `?$S281@?1??getClassMemoryPool@SpecialAbilityUpdate@@CAPAVMemoryPool@@XZ@4IA` | not located (multi-emitter family) |
| 44 | 0x012F0770 | `?g_rva012F0770@@3VShellGameLoadScreen@@A` | `?TheBfmeObject_00C6FE50@@3VGen_00C6FE50Target@@A` | `?Rva00C6B140Init@@YAXXZ` (Rva012F0770Global.cpp) |
| 45 | 0x012F0898 | `?g00251530Va012F0898@@3PAVRoute00251530@@A` | `?Clock00200420@@3PAUFrame00200420@@A`<br>`?Rva012F0898TheGameLogic@@3PAURva012F0898GameLogic@@A`<br>`?TheBfmeGameLogic@@3PAUGameLogic@@A`<br>+51 more | `?run@WeaponEvacuate00251530@@QAEXPAUDamage00251530@@@Z` (WeaponEvacuate00251530.cpp) |
| 46 | 0x012F7020 | `?nk@?1??getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ@4W43@A` | `?TheBeaconClientUpdatePool@?1??getClassMemoryPool@BeaconClientUpdate@@CAPAVMemoryPool@@XZ@4PAV3@A` | `?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ` (BeaconClientUpdateModuleNameKey.cpp)<br>`?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ` (BeaconClientUpdateModuleNameKey.cpp) |
| 47 | 0x012F7024 | `??_B?1??getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ@51` | `?$S288@?1??getClassMemoryPool@BeaconClientUpdate@@CAPAVMemoryPool@@XZ@4IA` | `?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ` (BeaconClientUpdateModuleNameKey.cpp)<br>`?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ` (BeaconClientUpdateModuleNameKey.cpp)<br>+2 more |
| 48 | 0x01337A30 | `?g_pool01337A30@@3PAUStringPool008B3AA0@@A` | `?Rva00892ED0ReleaseTable@@3PAP6AXPAX@ZA`<br>`?Rva01337A30ReleaseTable@@3PAP6AXPAX@ZA`<br>`?g_bfme5FreeTable@@3PAUBfme5FreeTable@@A`<br>+27 more | not located (multi-emitter family) |
| 49 | 0x0133F49C | `?render_state_changed@DX8Wrapper@@2IA` | `?Rva0133F49CChanged@@3IA`<br>`?TheBoxTextureDirtyMask@@3IA`<br>`?render_state_changed@DX8Wrapper@@0IA`<br>+1 more | not located (multi-emitter family) |
| 50 | 0x01340100 | `?RenderStates@DX8Wrapper@@0PAIA` | `?RenderStates@DX8Wrapper@@1PAIA`<br>`?RenderStates@DX8Wrapper@@2PAIA`<br>`?ScreenRenderStates@@3PAIA`<br>+1 more | not located (multi-emitter family) |
| 51 | 0x01340534 | `?D3DDevice@DX8Wrapper@@0PAVShadowDecalDevice007B14A0@@A` | `?D3DDevice@DX8Wrapper@@0PAUBfmeDevice@@A`<br>`?D3DDevice@DX8Wrapper@@0PAUIDirect3DDevice8@@A`<br>`?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A`<br>+26 more | not located (multi-emitter family) |
| 52 | 0x01340564 | `?render_state_changes@DX8Wrapper@@0IA` | `?ScreenRenderStateChanges@@3IA`<br>`?ScreenStateChanges@@3IA`<br>`?render_state_changes@DX8Wrapper@@1IA`<br>+1 more | not located (multi-emitter family) |
| 53 | 0x01340578 | `?g_bfmeCaps1340578@@3PAUBfmeVertexMaterialCaps@@A` | `?BfmeCurrentCaps@@3PAEA`<br>`?BfmeCurrentCaps@@3PAVBfmeCaps@@A`<br>`?CurrentCaps@DX8Wrapper@@0PAUBfmeApplyCapsView@@A`<br>+5 more | not located (multi-emitter family) |
| 54 | 0x01340600 | `?Vertex_Shader_Constants@DX8Wrapper@@2PAVVector4@@A` | `?Vertex_Shader_Constants@DX8Wrapper@@0PAVVector4@@A`<br>`?Vertex_Shader_Constants@DX8Wrapper@@1PAVVector4@@A` | not located (multi-emitter family) |
| 55 | 0x01340EC0 | `?render_state@DX8Wrapper@@2URenderStateStruct@@A` | `?Rva01340EC0Shader@@3IA`<br>`?ScreenCurrentShader@@3IA`<br>`?TheBfmeObject_00C71000@@3VGen_00C71000Target@@A`<br>+2 more | not located (multi-emitter family) |
| 56 | 0x01341150 | `?Pixel_Shader_Constants@DX8Wrapper@@2PAVVector4@@A` | `?HighlightPixelConstants@@3PAUColor@@A`<br>`?Pixel_Shader_Constants@DX8Wrapper@@0PAVVector4@@A`<br>`?Pixel_Shader_Constants@DX8Wrapper@@1PAVVector4@@A` | not located (multi-emitter family) |
| 57 | 0x013436B8 | `?_QuadVertexLocationOrientationTable@PointGroupClass@@0PAY03VVector3@@A` | `?_QuadVertexLocationOrientationTable@PointGroupClass@@2PAY03VVector3@@A` | not located (multi-emitter family) |
| 58 | 0x0134B0E8 | `?TheDX8MeshRenderer@@3VDX8MeshRendererClass@@A` | `?TheDX8MeshRenderer@@3PAVDX8MeshRendererClass@@A` | not located (multi-emitter family) |
| 59 | 0x0134FB18 | `?g_bfmeRva0134FB18Static@@3VRva009F67EDCriticalSection@@A` | `?TheBfmeObject_0005C450@@3VGen_0005C450Target@@A`<br>`?g_token0134FB18@@3KA`<br>`?s_initGDIPlus@CImage@ATL@@0VCInitGDIPlus@12@A` | `?bfmeRva00C6E2F2InitializeCriticalSection@@YAXXZ` (Rva00C6E2F2CriticalSectionInit.cpp)<br>`?rva00C715AARelease@@YAXXZ` (Rva00C715A0StaticCleanups.cpp)<br>+1 more |


## What was tried on the three rows that pass every owner condition

`dir32_record_guard.function_owner_problem(NEW, base)` is the only proof that a
primary vtable may be recorded at an address: a slot of retail's table reaches a
matched, non-generated `??_G`/`??_E` deleting destructor of NEW's class. Only
three rows of the 59 satisfy it, and all three are refused by the *second*
condition -- the retired placeholder is still spelled in a real TU:

| row | retire target | `dir32_record.py retire` refusal |
| --- | --- | --- |
| 0x0109B828 `??_7TurretStateMachine@@6B@` | `??_7Rva0018C2D0TailDtor@@6B@` | `still appears in game/GameEngine/Source/Common/VptrTailJumpDestructors.cpp` |
| 0x0112EB34 `??_7_Locale_impl@_STL@@6B@` | `_bfmeVft1030B` | `still appears in game/GameEngine/Source/Common/BfmeConv1030.cpp, game/GameEngine/Source/Common/BfmeConv1843.cpp` |
| 0x01126DA0 `??_7Rva0078CFB0SentenceHolder@@6B@` | `??_7Gen0078D1C0@@6B@`, `??_7User@@6B@` | `Gen0078D1C0` is spelled in Q4NewNiladicFactories.cpp, Gen0078D1C0Ctor.cpp, Rva0078D270GameWindowHostDtor.cpp, Rva0078D310HostCtor.cpp; `User` in five more |

Both spellings come from a *matched* body, so neither can be dropped without
moving that body:

- `VptrTailJumpDestructors.cpp:284` is `BFME_VPTR_TAIL_JUMP_DTOR( Rva0018C2D0TailDtor, StateMachine )`,
  one of 85 eleven-byte `mov [ecx],<vftable>; jmp <dtor>` members. The vtable it
  emits is retail's table at 0x0109B828, which the ledger proves is
  `TurretStateMachine`'s: the class is a *second private view* of a class
  `TurretAI.cpp` already spells. The two views cannot both live: the macro view
  has one slot, the real class has more, so renaming the macro class to
  `TurretStateMachine` gives a second COMDAT with a different slot list, and
  `__declspec(novtable)` would remove the `mov [ecx],<vftable>` store the body
  is *made of*.
- `_bfmeVft1030B` is a hand-written `extern "C"` table name the conversion TUs
  (`BfmeConv1030.cpp`, `BfmeConv1843.cpp`) store; the same reasoning applies.
- `Gen0078D1C0`/`User` are shared class names in five TUs (the `0x0078D1C0`
  window-host family); the row is a secondary-table spelling of the same family,
  which `function_owner_problem` cannot prove at all.

## The three rows whose recorded name *is* referenceable, and why each is still wrong

- 0x0107388B: `?g_bfmeEmptyAscii@@3QBDB` is data-owned there, so a reference to
  it passes -- but the row's symbol is a **function-local static**
  (`?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB`) emitted by 309 TUs, so one
  TU can never clear the row. This is lane E's StringBase wall
  (`3dd52cb20e`), now measured from the other side.
- 0x01083CFC `?R2Data01083CFC@@3HA` and 0x01095704
  `??_7ParticleEmitterPrototypeClass@@6B@` pass on paper but *misidentify* the
  datum: retail 0x01083CFC is the vtable `PlayerConstructor.cpp` stores in
  `??0Player` (a table, recorded as an `int` array), and 0x01095704 is the table
  `AIFindClosestRepulsor.cpp` stores for a `PartitionFilter` repulsor, recorded
  after an unrelated particle class. Adopting either name is a naming
  regression the gate would then bless; both need an operator correction, not a
  source edit.
- 0x0134B0E8 `?TheDX8MeshRenderer@@3PAVDX8MeshRendererClass@@A` is the record's
  *pointer* spelling of a datum our TU declares as an object
  (`@@3VDX8MeshRendererClass@@A`, also recorded): the two spellings are the two
  sides of one over-claim, and the object spelling is the one that byte-matches
  (`dxwrapper.cpp` dereferences members, not a loaded pointer). Retiring the
  pointer spelling needs `function_owner_problem` on a non-vtable datum, which
  the guard does not offer.

## 3 remaining structural walls, measured again

- **Multi-name addresses**: 24 of the 59 bases carry more than one recorded name
  (up to 31 at 0x012D5298-class addresses; 0x0107388B has 25). A reference can be
  the record's *only* name at an address only after every other name there is
  retired, and each retirement needs its own owner proof. `one_identity.py`
  reports 2079 surplus real names beyond one per body, so this is the same debt
  one level down.
- **`$S`/`??_B` function-local statics** (0x012F0054, 0x012F7020, 0x012F7024):
  the compiler numbers the guard from the TU's start, so the recorded number is
  the *retail* TU's, and no source edit can move ours onto it.
- **`?TheFieldParse@?1??getFieldParse@LocomotorTemplate`** (0x0109D860): a
  function-local static table; `add_data_match.py` refuses it (`cannot be named
  from its TU`) and the class's own spelling is `@@0` (private), so only the
  defining TU's own static could ever name it -- and its name carries `?1?`, the
  function-local marker, which no declaration can produce.

## Leads for the next agent

1. **Work the owner, not the reference.** For every row here the close is
   `dir32_record.py record` after the address gets a ledger owner: row the
   `??_G`/`??_E` deleting destructor of the class whose table retail stores
   (27 of the 59 are vtable rows and 20 of those classes have no deleting-dtor
   row at all). Lane E reached the same conclusion from the unowned side.
2. **`VptrTailJumpDestructors.cpp` is the single largest blocker in this lane.**
   85 invented classes, each storing a table retail owns under another name; the
   TurretStateMachine/LocaleGen/SentenceHolder rows all die on it. A wave that
   recovers those 85 identities one by one (they are 11-byte tail-jump dtors, so
   the class name is all that is missing) unlocks this lane *and* the
   corresponding `??_7` half of lane E's queue.
3. **Two rows are operator corrections, not source edits**: 0x01083CFC
   (`?R2Data01083CFC@@3HA` is a vtable) and 0x01095704
   (`??_7ParticleEmitterPrototypeClass@@6B@` is a PartitionFilter table). Both
   need the `dir32_operator_corrections.txt` route; do not "fix" them by
   adopting the wrong name.
4. **Do not re-run `pass-test` per row to find the emitter**: `repair_items()`
   rebuilds the entire item list on every invocation (minutes per row, 59 rows).
   Strip the lines, build the candidate TUs, read the FAIL lines, restore.
