# GetSnapshotName: slot 2 of 102 Snapshot tables

Each body is `mov eax,<literal>; ret`. It was held as a generated `ret-imm` shim
(`?m@Gen_XXXXXXXX@@QAEIXZ`), which returned the literal's address as an integer.

## Established from BFME 1 retail

Four witnesses agree for every row below:

1. The literal the body returns is the class name itself.
2. `ilt_oracle.py` CONFIRMS the full decorated name at the body and CONTRADICTS
   the same name with the other access (`MAE` against `UAE`), so the table also
   gives the access level.
3. The body is slot 2 of the table named below: slot 0 is a deleting destructor
   or its adjustor thunk, slot 3 the class's transfer method.
4. The slot order (destructor, load, name, transfer) is the one already proven in
   `20261121-snapshot-virtual-order/`.

`tools/ilt_oracle.py check` accepts an RVA or a VA and can mistake one for the
other; the verdicts here come from `Oracle.check` with the RVA.

## Left out

- The oracle contradicts both accesses: AIBusyState (0x00170FA0; its name is already
  placed at 0x00171040), AIGiantBirdFollowThruState, and seven
  FXParticleSystem module classes whose literal omits the namespace.
- Confirmed, but the class has no established home in `game/`: LuaEventParameters,
  ArmySummary, DelayedSplineCameraEventModule, BuffInstance, Palantir.

## Inferred

- Files are named after the class, or its Zero Hour unit where that unit holds
  several of them (AIStates, AIGuard, AIPlayer, TurretAI).
- Existing rows for slots 0 and 3 are not vouched for here; several still carry
  placeholder names.

| RVA | Name | Table VA | p_false |
| --- | --- | --- | ---: |
| `0x000DFA60` | `?GetSnapshotName@PlayerList@@MAEPBDXZ` | `0x01084168` | 2.6e-04 |
| `0x00112A20` | `?GetSnapshotName@GameStateMap@@UAEPBDXZ` | `0x01089630` | 4.6e-04 |
| `0x00113B90` | `?GetSnapshotName@Module@@MAEPBDXZ` | `0x0108971C` | 2.6e-04 |
| `0x0011A260` | `?GetSnapshotName@GateProxyBehavior@@MAEPBDXZ` | `0x0108A214` | 7.8e-04 |
| `0x0015CFB0` | `?GetSnapshotName@AIGuardReturnState@@MAEPBDXZ` | `0x010962C8` | 3.9e-04 |
| `0x0015D100` | `?GetSnapshotName@AIGuardAttackAggressorState@@MAEPBDXZ` | `0x010963A0` | 5.2e-04 |
| `0x0015EC90` | `?GetSnapshotName@AIGuardRetaliateReturnState@@MAEPBDXZ` | `0x01096520` | 3.3e-04 |
| `0x0015FE80` | `?GetSnapshotName@AIHarvestWorkSiteState@@MAEPBDXZ` | `0x010967E8` | 2.6e-04 |
| `0x00160E40` | `?GetSnapshotName@AIPlayer@@MAEPBDXZ` | `0x010968B0` | 9.1e-04 |
| `0x00160F70` | `?GetSnapshotName@TeamInQueue@@MAEPBDXZ` | `0x01096940` | 3.9e-04 |
| `0x0016AC50` | `?GetSnapshotName@AttackContesterStateMachine@@MAEPBDXZ` | `0x01097310` | 2.0e-04 |
| `0x00171110` | `?GetSnapshotName@AIAttackMeleeHordeWaitState@@MAEPBDXZ` | `0x01097B68` | 6.5e-04 |
| `0x001712A0` | `?GetSnapshotName@AIWaitUntilFinishedFiringState@@MAEPBDXZ` | `0x01097D40` | 7.8e-04 |
| `0x00171310` | `?GetSnapshotName@AIAttackFireWeaponState@@MAEPBDXZ` | `0x01097DC0` | 6.5e-04 |
| `0x001715F0` | `?GetSnapshotName@AIMeleeReAcquireState@@MAEPBDXZ` | `0x010980B0` | 9.8e-04 |
| `0x00171660` | `?GetSnapshotName@AIExitState@@MAEPBDXZ` | `0x01098120` | 1.7e-03 |
| `0x00171740` | `?GetSnapshotName@AIGuardState@@MAEPBDXZ` | `0x010981E0` | 1.0e-03 |
| `0x00171890` | `?GetSnapshotName@AIHuntState@@MAEPBDXZ` | `0x01098330` | 8.5e-04 |
| `0x00171DA0` | `?GetSnapshotName@AIMoveOntoWallState@@MAEPBDXZ` | `0x01098540` | 8.5e-04 |
| `0x00172140` | `?GetSnapshotName@AIIdleState@@MAEPBDXZ` | `0x010985B0` | 1.0e-03 |
| `0x00173670` | `?GetSnapshotName@AIMoveToStateSA@@MAEPBDXZ` | `0x01098FA8` | 7.2e-04 |
| `0x00174500` | `?GetSnapshotName@AIUncontrollableCower@@MAEPBDXZ` | `0x010991D0` | 6.5e-04 |
| `0x001795E0` | `?GetSnapshotName@AIFollowPathAsTeamState@@MAEPBDXZ` | `0x01099C08` | 3.3e-04 |
| `0x0017F670` | `?GetSnapshotName@AIAttackMeleeHordeApproachTargetState@@MAEPBDXZ` | `0x0109A540` | 6.5e-04 |
| `0x0017F850` | `?GetSnapshotName@AIAttackMeleeApproachState@@MAEPBDXZ` | `0x0109A6C0` | 3.9e-04 |
| `0x0017F9F0` | `?GetSnapshotName@AIFollowWaypointPathState@@MAEPBDXZ` | `0x0109A7B0` | 3.3e-04 |
| `0x0017FAF0` | `?GetSnapshotName@AIFollowWaypointPathExactState@@MAEPBDXZ` | `0x0109A828` | 9.1e-04 |
| `0x0017FB70` | `?GetSnapshotName@AIWanderState@@MAEPBDXZ` | `0x0109A8A8` | 3.9e-04 |
| `0x0017FBD0` | `?GetSnapshotName@AIWanderInPlaceState@@MAEPBDXZ` | `0x0109A910` | 5.2e-04 |
| `0x0017FC50` | `?GetSnapshotName@AIPanicState@@MAEPBDXZ` | `0x0109A988` | 5.2e-04 |
| `0x001804A0` | `?GetSnapshotName@AIMoveAwayAndCowerState@@MAEPBDXZ` | `0x0109AD88` | 9.8e-04 |
| `0x00180500` | `?GetSnapshotName@AIBackAwayState@@MAEPBDXZ` | `0x0109AE00` | 4.6e-04 |
| `0x0018C2F0` | `?GetSnapshotName@TurretStateMachine@@MAEPBDXZ` | `0x0109B828` | 3.3e-04 |
| `0x0018D6E0` | `?GetSnapshotName@TurretAI@@MAEPBDXZ` | `0x0109BBF4` | 2.6e-04 |
| `0x001B2370` | `?GetSnapshotName@ExperienceTracker@@UAEPBDXZ` | `0x0109C990` | 8.5e-04 |
| `0x001C55C0` | `?GetSnapshotName@ObjectSMCHelper@@MAEPBDXZ` | `0x0109EBBC` | 2.6e-04 |
| `0x001ECFF0` | `?GetSnapshotName@AimWeaponBehavior@@MAEPBDXZ` | `0x010A1A24` | 7.8e-04 |
| `0x002002B0` | `?GetSnapshotName@HitReactionBehavior@@MAEPBDXZ` | `0x010A4CB4` | 7.8e-04 |
| `0x002050B0` | `?GetSnapshotName@RunOffMapBehavior@@MAEPBDXZ` | `0x010A5F8C` | 7.2e-04 |
| `0x0020B010` | `?GetSnapshotName@SpawnBehavior@@MAEPBDXZ` | `0x010A6CCC` | 3.9e-04 |
| `0x0020D170` | `?GetSnapshotName@SpawnUnitBehavior@@MAEPBDXZ` | `0x010A6F94` | 2.6e-04 |
| `0x00217430` | `?GetSnapshotName@CivilianSpawnCollide@@MAEPBDXZ` | `0x010AA21C` | 1.3e-04 |
| `0x00217B10` | `?GetSnapshotName@HealCrateCollide@@MAEPBDXZ` | `0x010AA67C` | 4.6e-04 |
| `0x00217D50` | `?GetSnapshotName@MoneyCrateCollide@@MAEPBDXZ` | `0x010AA79C` | 9.8e-04 |
| `0x0021D9B0` | `?GetSnapshotName@GarrisonContain@@MAEPBDXZ` | `0x010AB818` | 2.0e-04 |
| `0x00226440` | `?GetSnapshotName@OpenContain@@MAEPBDXZ` | `0x010AC2B8` | 7.2e-04 |
| `0x00249070` | `?GetSnapshotName@HordeGarrisonContain@@MAEPBDXZ` | `0x010AFDC0` | 2.6e-04 |
| `0x0024F5A0` | `?GetSnapshotName@ExperienceLevelCreate@@MAEPBDXZ` | `0x010B151C` | 4.6e-04 |
| `0x0024FEB0` | `?GetSnapshotName@PreorderCreate@@MAEPBDXZ` | `0x010B1A7C` | 9.8e-04 |
| `0x002500B0` | `?GetSnapshotName@SpecialPowerCreate@@MAEPBDXZ` | `0x010B1B84` | 3.3e-04 |
| `0x002504A0` | `?GetSnapshotName@SupplyWarehouseCreate@@MAEPBDXZ` | `0x010B1D94` | 2.0e-04 |
| `0x00253EC0` | `?GetSnapshotName@CreateCrateDie@@MAEPBDXZ` | `0x010B29CC` | 3.9e-04 |
| `0x002546D0` | `?GetSnapshotName@CreateObjectDie@@MAEPBDXZ` | `0x010B2B2C` | 9.8e-04 |
| `0x002556C0` | `?GetSnapshotName@HeroDie@@MAEPBDXZ` | `0x010B312C` | 3.9e-04 |
| `0x002558C0` | `?GetSnapshotName@KeepObjectDie@@MAEPBDXZ` | `0x010B3224` | 1.4e-03 |
| `0x002567D0` | `?GetSnapshotName@ObjectGuardingHelper@@MAEPBDXZ` | `0x010B3614` | 4.6e-04 |
| `0x002582F0` | `?GetSnapshotName@CashHackSpecialPower@@MAEPBDXZ` | `0x010B39C4` | 5.2e-04 |
| `0x00259F90` | `?GetSnapshotName@DefectorSpecialPower@@MAEPBDXZ` | `0x010B42BC` | 3.3e-04 |
| `0x00263F90` | `?GetSnapshotName@PlayerUpgradeSpecialPower@@MAEPBDXZ` | `0x010B6694` | 1.3e-03 |
| `0x00264490` | `?GetSnapshotName@ProductionSpeedBonus@@MAEPBDXZ` | `0x010B68FC` | 5.9e-04 |
| `0x002662D0` | `?GetSnapshotName@SiegeDeploySpecialPower@@MAEPBDXZ` | `0x010B7564` | 3.3e-04 |
| `0x0026B690` | `?GetSnapshotName@TaintSpecialPower@@MAEPBDXZ` | `0x010B851C` | 6.5e-05 |
| `0x0026C590` | `?GetSnapshotName@ToggleMountedSpecialAbilityUpdate@@MAEPBDXZ` | `0x010B88E8` | 3.3e-04 |
| `0x0026E000` | `?GetSnapshotName@WoundArrowUpdate@@MAEPBDXZ` | `0x010B9158` | 3.9e-04 |
| `0x0027EEC0` | `?GetSnapshotName@LuaSpyData@@UAEPBDXZ` | `0x010BA790` | 3.3e-04 |
| `0x002801E0` | `?GetSnapshotName@AttributeModifierAuraUpdate@@MAEPBDXZ` | `0x010BB074` | 6.5e-04 |
| `0x0028C340` | `?GetSnapshotName@DelayedWeaponSetUpgradeUpdate@@MAEPBDXZ` | `0x010BD53C` | 1.1e-03 |
| `0x0028C860` | `?GetSnapshotName@DemoTrapUpdate@@MAEPBDXZ` | `0x010BD7A4` | 3.9e-04 |
| `0x0028D630` | `?GetSnapshotName@DetachableRiderUpdate@@MAEPBDXZ` | `0x010BDC8C` | 1.5e-03 |
| `0x00292770` | `?GetSnapshotName@FireSpreadUpdate@@MAEPBDXZ` | `0x010BEBD4` | 5.9e-04 |
| `0x002989D0` | `?GetSnapshotName@OCLUpdate@@MAEPBDXZ` | `0x010C0374` | 3.3e-04 |
| `0x002A42F0` | `?GetSnapshotName@SlavedUpdate@@MAEPBDXZ` | `0x010C2CA4` | 9.1e-04 |
| `0x002B2350` | `?GetSnapshotName@WallUpgradeUpdate@@MAEPBDXZ` | `0x010C529C` | 1.6e-03 |
| `0x002B7440` | `?GetSnapshotName@DozerActionDoActionState@@MAEPBDXZ` | `0x010C6E20` | 3.9e-04 |
| `0x002BBAD0` | `?GetSnapshotName@AIAttackSwoopThenIdleStateMachine@@MAEPBDXZ` | `0x010C7460` | 5.2e-04 |
| `0x002C04C0` | `?GetSnapshotName@GiantBirdGuardIdleState@@MAEPBDXZ` | `0x010C7BB8` | 1.6e-03 |
| `0x002C41D0` | `?GetSnapshotName@HordeAIUpdate@@MAEPBDXZ` | `0x010C8398` | 9.8e-04 |
| `0x002C5640` | `?GetSnapshotName@SupplyTruckAIUpdate@@MAEPBDXZ` | `0x010C8FE8` | 2.0e-04 |
| `0x002C6240` | `?GetSnapshotName@DockingState@@MAEPBDXZ` | `0x010C93F8` | 3.9e-04 |
| `0x002CCE70` | `?GetSnapshotName@DockUpdate@@MAEPBDXZ` | `0x010CA934` | 5.2e-04 |
| `0x002CDA90` | `?GetSnapshotName@MonsterDockUpdate@@MAEPBDXZ` | `0x010CAB24` | 1.2e-03 |
| `0x002D3E80` | `?GetSnapshotName@CastleUpgrade@@MAEPBDXZ` | `0x010CC2C4` | 3.3e-04 |
| `0x002D5830` | `?GetSnapshotName@GeometryUpgrade@@MAEPBDXZ` | `0x010CCD5C` | 1.3e-03 |
| `0x002D5F60` | `?GetSnapshotName@LevelUpUpgrade@@MAEPBDXZ` | `0x010CCF64` | 6.5e-04 |
| `0x002D61B0` | `?GetSnapshotName@LocomotorSetUpgrade@@MAEPBDXZ` | `0x010CD0BC` | 1.3e-04 |
| `0x002D6BD0` | `?GetSnapshotName@ObjectCreationUpgrade@@MAEPBDXZ` | `0x010CD518` | 2.6e-04 |
| `0x002D7E20` | `?GetSnapshotName@StatusBitsUpgrade@@MAEPBDXZ` | `0x010CDD14` | 7.8e-04 |
| `0x002D8050` | `?GetSnapshotName@StealthUpgrade@@MAEPBDXZ` | `0x010CDE6C` | 7.8e-04 |
| `0x002D8400` | `?GetSnapshotName@SubObjectsUpgrade@@MAEPBDXZ` | `0x010CDFC4` | 2.6e-04 |
| `0x00352940` | `?GetSnapshotName@ScriptGroup@@MAEPBDXZ` | `0x010E855C` | 6.5e-04 |
| `0x00369D90` | `?GetSnapshotName@AttributeModifierPoolUpdate@@MAEPBDXZ` | `0x010E92DC` | 6.5e-04 |
| `0x0039B510` | `?GetSnapshotName@GlobalWeatherSystem@@MAEPBDXZ` | `0x010EBCFC` | 3.3e-04 |
| `0x003A54E0` | `?GetSnapshotName@LivingWorldArmy@@UAEPBDXZ` | `0x010EC738` | 9.8e-04 |
| `0x003B5150` | `?GetSnapshotName@LivingWorldCampaignManager@@UAEPBDXZ` | `0x010ECB64` | 9.1e-04 |
| `0x00603100` | `?GetSnapshotName@BeaconClientUpdate@@MAEPBDXZ` | `0x01115248` | 1.3e-03 |
| `0x00604540` | `?GetSnapshotName@SwayClientUpdate@@MAEPBDXZ` | `0x011154F0` | 5.9e-04 |
| `0x00604BC0` | `?GetSnapshotName@AnimationSoundClientBehavior@@MAEPBDXZ` | `0x011155A0` | 5.9e-04 |
| `0x006BCE00` | `?GetSnapshotName@W3DRenderObjectSnapshot@@MAEPBDXZ` | `0x0111D024` | 5.2e-04 |
| `0x006CFA40` | `?GetSnapshotName@BaseHeightMapRenderObjClass@@MAEPBDXZ` | `0x0111D890` | 2.6e-04 |
| `0x00750640` | `?GetSnapshotName@W3DDebrisDraw@@MAEPBDXZ` | `0x01121EC0` | 8.5e-04 |
| `0x0077D5C0` | `?GetSnapshotName@W3DStreakDraw@@MAEPBDXZ` | `0x011254A8` | 2.0e-04 |
| `0x0077EFF0` | `?GetSnapshotName@W3DTankDraw@@MAEPBDXZ` | `0x01125AB0` | 4.6e-04 |
