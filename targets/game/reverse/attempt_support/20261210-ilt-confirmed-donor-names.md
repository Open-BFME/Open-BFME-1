# ILT-confirmed names for open dumps, from the BFME2-Rebuild markers (2026-12-10)

Wave 53, rebuild-corps lane, claude-opus-5-5. Donor
`inputs/reference/bfme2-rebuild` @ 2d1a75fbbfef.

## Method

For every open dump row (`eligibility.open_dumps`) that is an ILT target
and has an `ea_evidence.csv` file the donor also has, every real-tier
decorated name in that donor file's `// FUNCTION:` markers (printed bodies
and stubs alike) was checked with `ilt_oracle.Oracle.check(name, rva)`
(BFME 1's own thunk order). Each check has p_false of about 1e-3, and a file
offers up to ~50 names, so a lone confirmation is a strong lead, not
proof. The table keeps rows with exactly one confirmed name and a donor
size within 0.6-1.7x of the BFME 1 size; rows with several or wildly
sized confirmations (for example 0x00273F90 vs `clearGuardTargetType`,
14 B) were dropped as chance fits.

Two rows show what the names buy:

- 0x00741360: the confirmed `moveCameraOrLocatorAlongSplinePath` plus the
  printed donor body led to an exact body (banked, see
  `20261210-00741360-spline-step-landing.md`).
- 0x00278830: the confirmed `?isMoving@AIUpdateInterface@@QBE_NXZ` and its
  printed donor body show the function is a self tail call; VC7.1's
  tail-recursion elimination produces retail's loop, which the earlier
  hand-written loops only imitated (the ESI/EDI mirror remains).

The exact signatures (parameter types, const, access) are also what a
landing needs to pass `ilt_guard`. A row whose ledger or pins already
carry another real name at the same address cannot take the confirmed
name until that pin is renamed (see the 0x00741360 handoff).

Reproduce (scratch, untracked):

```python
import csv, re, json, pathlib, sys
sys.path.insert(0, 'tools'); import ilt_oracle as O, eligibility as E
o = O.oracle(); donor = pathlib.Path('inputs/reference/bfme2-rebuild/src/Code')
files = {int(r['rva'], 16): r['value'] for r in csv.DictReader(open(
    'targets/game/reverse/ea_evidence.csv', encoding='utf-8')) if r['kind'] == 'file'}
for row in E.open_dumps():
    rva = int(row['target_rva'], 16); path = files.get(rva)
    if not o.slots_of(rva) or not path or not (donor / path).is_file():
        continue
    for name in re.findall(r'^// FUNCTION: .*? name=(\S+)', (donor / path).read_text(
            encoding='utf-8', errors='replace'), re.M):
        if O.tier(name) == 'real' and o.check(name, rva)[0] == O.CONFIRMED:
            print(row['target_rva'], row['target_size'], name)
```

## Rows

| RVA | B | attempts | ILT-confirmed decorated name | donor B | donor body | EA label |
| --- | --- | --- | --- | --- | --- | --- |
| 0x000F1430 | 412 | 10 | `?updateGenericScripts@Team@@QAEXXZ` | 533 | stub | Team::updateGenericScripts |
| 0x000FFE30 | 974 | 16 | `?isLocationLegalToBuild@BuildAssistant@@UAE?AW4LegalBuildCode@@PBVCoord3D@@PBVThingTemplate@@MIPAVObject@@PAVPlayer@@@Z` | 1319 | stub | BuildAssistant::isLocationLegalToBuild |
| 0x001458A0 | 772 | 8 | `?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z` | 713 | stub |  |
| 0x0017CAE0 | 1108 | 6 | `?update@AIAttackState@@UAE?AW4StateReturnType@@XZ` | 1055 | stub |  |
| 0x0017E480 | 800 | 10 | `?update@AIHuntState@@UAE?AW4StateReturnType@@XZ` | 828 | printed | AIHuntState::update |
| 0x00182F70 | 1107 | 4 | `?computePath@AIAttackMeleeHordeApproachTargetState@@MAE_NXZ` | 1135 | stub | AIAttackMeleeHordeApproachTargetState::computePath |
| 0x0018E660 | 1196 | 5 | `?update@TurretAIAimTurretState@@UAE?AW4StateReturnType@@XZ` | 1085 | stub | TurretAIAimTurretState::update |
| 0x0019BF40 | 1197 | 25 | `?parseSidesDataChunk@SidesList@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z` | 820 | stub | SidesList::parseSidesDataChunk |
| 0x0019D2E0 | 239 | 28 | `??0TeamsInfoRec@@QAE@ABV0@@Z` | 170 | printed | TeamsInfoRec::TeamsInfoRec |
| 0x0019F1E0 | 635 | 3 | `?parseCastleTemplateDataChunk@SidesList@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z` | 491 | stub |  |
| 0x0019F500 | 725 | 8 | `?parseCastleTemplateMaps@SidesList@@QAEXXZ` | 439 | stub |  |
| 0x001D9630 | 2725 | 3 | `?doStuffToObj@GenericObjectCreationNugget@@IBEXPAVObject@@ABVAsciiString@@PBVCoord3D@@PBVMatrix3D@@MPBV2@IH@Z` | 3075 | stub |  |
| 0x001EBA30 | 214 | 43 | `?setWeaponLock@WeaponSet@@QAE_NW4WeaponSlotType@@W4WeaponLockType@@@Z` | 237 | printed |  |
| 0x00204B50 | 628 | 8 | `?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ` | 526 | printed | ReplenishUnitsBehavior::update |
| 0x0021FDC0 | 732 | 7 | `?exitObjectViaDoor@GarrisonContain@@UAEXPAVObject@@W4ExitDoorType@@@Z` | 672 | printed |  |
| 0x0023F1A0 | 507 | 6 | `?onContaining@HordeContain@@UAEXPAVObject@@_N@Z` | 469 | stub |  |
| 0x00240B10 | 247 | 6 | `?removeMemberFromHorde@HordeContain@@UAEXPAVObject@@@Z` | 196 | stub |  |
| 0x002768A0 | 2476 | 13 | `?doLocomotor@AIUpdateInterface@@MAE?AW4UpdateSleepTime@@XZ` | 3018 | stub |  |
| 0x00278830 | 99 | 14 | `?isMoving@AIUpdateInterface@@QBE_NXZ` | 97 | printed |  |
| 0x0027E5A0 | 843 | 4 | `?update@AIUpdateInterface@@UAE?AW4UpdateSleepTime@@XZ` | 850 | stub |  |
| 0x00290E50 | 2052 | 24 | `?update@EmotionTrackerUpdate@@UAE?AW4UpdateSleepTime@@XZ` | 2200 | stub | EmotionTrackerUpdate::update |
| 0x00293990 | 961 | 10 | `?tryToIgnite@FlammableUpdate@@QAEXXZ` | 781 | stub |  |
| 0x0029E330 | 4685 | 6 | `?update@ProductionUpdate@@UAE?AW4UpdateSleepTime@@XZ` | 4969 | stub |  |
| 0x002AE950 | 944 | 12 | `?update@StructureCollapseUpdate@@UAE?AW4UpdateSleepTime@@XZ` | 1011 | printed |  |
| 0x002B32A0 | 3352 | 3 | `?update@AnimalAIUpdate@@UAE?AW4UpdateSleepTime@@XZ` | 2916 | stub |  |
| 0x002C2430 | 418 | 10 | `??0GiantBirdAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z` | 388 | stub |  |
| 0x003006B0 | 2445 | 6 | `?doCreateReinforcements@ScriptActions@@IAEXABVAsciiString@@0_N@Z` | 1839 | stub | ScriptActions::doCreateReinforcements |
| 0x00327A00 | 653 | 84 | `?evaluateBuiltByPlayer@ScriptConditions@@IAE_NPAVCondition@@PAVParameter@@1@Z` | 430 | stub |  |
| 0x00357FC0 | 748 | 17 | `?ReadParameter@Parameter@@SAPAV1@AAVDataChunkInput@@@Z` | 516 | printed | Parameter::ReadParameter |
| 0x0037C600 | 508 | 8 | `?OnDeactivation@EmotionNugget@@QAEXXZ` | 457 | stub |  |
| 0x003B8CC0 | 276 | 5 | `?Execute@SplineEffect@@QAEXXZ` | 301 | stub |  |
| 0x0041BAC0 | 695 | 5 | `?createEmbeddedPortals@Drawable@@QAEXXZ` | 513 | stub | Drawable::createEmbeddedPortals |
| 0x00426C60 | 813 | 5 | `?iniParseNewEvaEvent@Eva@@SAXPAVINI@@@Z` | 635 | stub | Eva::iniParseNewEvaEvent |
| 0x0043E700 | 1002 | 23 | `?updateMilitarySubtitle@InGameUI@@IAEXXZ` | 846 | stub | InGameUI::updateMilitarySubtitle |
| 0x004445C0 | 2194 | 8 | `?createMouseoverHint@InGameUI@@UAEXPBVGameMessage@@@Z` | 1901 | stub |  |
| 0x004469F0 | 3333 | 9 | `?postDraw@InGameUI@@UAEXXZ` | 2854 | stub | InGameUI::postDraw |
| 0x00454EF0 | 366 | 12 | `?update@WaypointMap@@QAEXXZ` | 260 | stub |  |
| 0x004550C0 | 1814 | 34 | `?writeCacheINI@MapCache@@AAEX_N@Z` | 1503 | stub | MapCache::writeCacheINI |
| 0x005B8520 | 4578 | 3 | `?translateGameMessage@SelectionTranslator@@UAE?AW4GameMessageDisposition@@PBVGameMessage@@@Z` | 4054 | stub |  |
| 0x00666300 | 578 | 17 | `?disconnectPlayer@ConnectionManager@@QAE?AW4PlayerLeaveCode@@H@Z` | 511 | printed | ConnectionManager::disconnectPlayer |
| 0x00667320 | 526 | 6 | `?processPlayerLeave@ConnectionManager@@QAE?AW4PlayerLeaveCode@@E@Z` | 378 | printed | ConnectionManager::processPlayerLeave |
| 0x0067EE40 | 940 | 63 | `?ConstructNetCommandMsgFromRawData@NetPacket@@SAPAVNetCommandRef@@PAEG@Z` | 917 | printed | NetPacket::ConstructNetCommandMsgFromRawData |
| 0x00680980 | 1380 | 25 | `?getCommandList@NetPacket@@QAEPAVNetCommandList@@XZ` | 1351 | printed | NetPacket::getCommandList |
| 0x006AC1A0 | 456 | 6 | `?isMusicAlreadyLoaded@MilesAudioManager@@UBE_NXZ` | 288 | stub |  |
| 0x006F2CC0 | 3881 | 3 | `?gatherAnimationDebuggingInfo@W3DDisplay@@IAEXXZ` | 3030 | stub | W3DDisplay::gatherAnimationDebuggingInfo |
| 0x00714810 | 2290 | 37 | `?flushOccludedObjectsIntoStencil@RTS3DScene@@IAEXAAVRenderInfoClass@@@Z` | 1855 | stub | RTS3DScene::flushOccludedObjectsIntoStencil |
| 0x00729180 | 287 | 42 | `?updateTexture@W3DTerrainBackground@@QAE_NXZ` | 319 | stub |  |
| 0x0072D210 | 1920 | 22 | `?doPartialUpdate@W3DTerrainBackground@@QAEXABUIRegion2D@@PAVWorldHeightMap@@_N2@Z` | 1869 | stub |  |
| 0x0073CB10 | 1540 | 26 | `?moveAlongWaypointPath@W3DView@@AAEXH@Z` | 1276 | stub |  |
| 0x0073E050 | 5126 | 4 | `?draw@W3DView@@UAEXXZ` | 3941 | printed |  |
| 0x00741360 | 545 | 21 | `?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` | 529 | printed | W3DView::moveCameraOrLocatorAlongSplinePath |
| 0x00773360 | 1185 | 13 | `??0W3DScriptedModelDraw@@QAE@PAVThing@@PBVModuleData@@@Z` | 1065 | stub |  |
| 0x0077E690 | 788 | 15 | `?doDrawModule@W3DTankDraw@@UAEXPBVMatrix3D@@@Z` | 771 | stub |  |
| 0x00785300 | 1264 | 4 | `?render@AptShapeContainer@@QAEXXZ` | 1471 | stub | AptShapeContainer::render |
| 0x007B23F0 | 4823 | 44 | `?queueDualDecal@W3DProjectedShadowManager@@QAEXPAVW3DDualProjectedShadow@@@Z` | 4737 | printed |  |
| 0x007BF3C0 | 824 | 6 | `?updateVolumes@W3DVolumetricShadow@@IAEXM@Z` | 736 | stub | W3DVolumetricShadow::updateVolumes |

## Addendum: neighbour-class scan (same day)

The scan above only reaches dumps with an `ea_evidence.csv` file. A second
pass took, for every open dump that is an ILT target, the classes of the
real-tier names among its ten ledger neighbours on each side (gen rows
skipped), and checked every real-tier donor marker of those classes whose
size is within 0.6-1.7x. It keeps rows with exactly one confirmation and
prints the number of names tested; `E` = tested x `Oracle.p_target(rva)`,
the expected count of chance confirmations for that row. It found the
rows above again plus these twelve:

| RVA | B | attempts | ILT-confirmed decorated name | donor B | donor body | tested | E | what it changes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0x00216690 | 139 | 10 | `?shouldFireWeapon@FireWeaponCollide@@MAE_NXZ` | 94 | printed | 3 | 0.003 | the attempts' public spelling `UAE_NXZ` is CONTRADICTED; the method is protected |
| 0x003FC380 | 430 | 15 | `?ClassifyWallCells@PathfindLayer@@QAEXXZ` | 371 | stub | 3 | 0.001 | replaces the invented `bfmeNotifyPlain@PathfindLayer@@AAEXXZ` (CONTRADICTED; pinned at ILT 0x0003A03F with a `BFMEPathfindLayerFields` alias); the donor's `PathfindLayer::setDestroyed` (pathfinder_layer.cpp) calls `ClassifyWallCells()` when no bridge is attached, the call BFME 1's `setDestroyed` (0x003FCEC0) makes through that ILT |
| 0x0022AC00 | 808 | 5 | `?onRemoving@RiderChangeContain@@UAEXPAVObject@@@Z` | 599 | stub | 2 | 0.002 | the ledger gives this name to the `__emit` row at 0x004A747F, already `identity-suspect` (interior block of 0x004A6E20, ret 12); the real body is here |
| 0x00702920 | 1057 | 25 | `?drawProps@W3DPropBuffer@@QAEXAAVRenderInfoClass@@@Z` | 976 | stub | 3 | 0.001 | the attempts found no caller, slot or literal for drawProps; the ILT window supplies it |
| 0x001FB5D0 | 652 | 11 | `??0FireWeaponWhenDamagedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z` | 586 | printed | 1 | 0.001 | the ledger's `??0MobMemberSlavedUpdate@@...` lift name is CONTRADICTED (agrees with the 2026-11-29 handoff) |
| 0x00440B40 | 1091 | 8 | `?init@InGameUI@@UAEXXZ` | 888 | stub | 8 | 0.005 | the ledger's `?createReplayControl@InGameUI@@IAEXXZ` lift name is CONTRADICTED (agrees with the vtable-slot verdicts) |
| 0x0040F260 | 508 | 14 | `??0Display@@QAE@XZ` | 509 | stub | 2 | 0.001 | agrees with the attempts |
| 0x004A9300 | 634 | 87 | `?populateMultiSelect@ControlBar@@IAEXXZ` | 439 | stub | 18 | 0.025 | agrees with the attempts |
| 0x00732130 | 672 | 6 | `?addFactionBib@W3DTerrainVisual@@UAEXPAVObject@@_NM@Z` | 717 | stub | 15 | 0.005 | agrees with the attempts |
| 0x0022A860 | 739 | 15 | `?onContaining@RiderChangeContain@@UAEXPAVObject@@_N@Z` | 507 | stub | 2 | 0.003 | agrees with the attempts |
| 0x002A5500 | 858 | 11 | `?update@SlavedUpdate@@UAE?AW4UpdateSleepTime@@XZ` | 1395 | stub | 5 | 0.001 | agrees with the ledger lift row |
| 0x00715DC0 | 1391 | 5 | `?Visibility_Check@RTS3DScene@@UAEXPAVCameraClass@@@Z` | 961 | stub | 4 | 0.002 | agrees with the attempts |

Landing under a corrected name still needs the old pins or rows retired
through their tools first (`ilt_repair.py`, `name_lane.py`, or the
maintainers), as for 0x00741360.

0x00240B10 (`removeMemberFromHorde`, first table): a real
multiple-inheritance model (primary at +0x00, contain base at +0x20,
`HordeContainInterface` at +0xE4, the body a genuine secondary-base
override) compiles with ESI = complete+0xE4 as retail does but still
hoists `lea edi,[esi-0xe4]` out of the slot-34 loop; see re_attempts.log.
