# Attempt files paired with the wrong source over PRs #317, #335 and #336-#354

`tools/name_regression.py` pairs a deleted attempt file with the added source that looks most
like it. Pull request by pull request these files pass. Over the whole range the pairs below
appear, and none is a rename: `functions.csv` records each attempt's address in another file.

- 0x0013C720 was paired with `AptCIHQueueClipEvents.cpp`. It landed as
  `?dump@Rva0013C720Owner@@QAE_NPBD@Z`
  in `Rva0013C720StatisticsDump.cpp`.
- 0x0014D120 was paired with `W3DFlatTerrainShaderPixelShaderSet.cpp`. It landed as
  `?findClosestEnemy@AI@@QAEPAVObject@@PBV2@MIPBVAttackPriorityInfo@@PAVPartitionFilter@@@Z`
  in `AIFindClosestEnemy.cpp`.
- 0x001BBC50 was paired with `AIAttackMeleeHordeApproachTargetState_computePath.cpp`. It landed as
  `?locoQuery@Rva002C12E0Locomotor@@QAEEPAXM00@Z`
  in `LocomotorGiantBirdStep.cpp`.
- 0x0022AC00 was paired with `HordeContainRva00245BF0.cpp`. It landed as
  `?onRemovingRva0022AC00@RiderChangeContain@@UAEXPAVObject@@@Z`
  in `RiderChangeContainRiderSwitch.cpp`.
- 0x00373530 was paired with `PolygonTriggerParse00190700.cpp`. It landed as
  `?teleportStragglersFromWallToGround@CastleBehavior@@AAEX_N@Z`
  in `CastleBehaviorTeleportStragglersFromWallToGround.cpp`.
- 0x0069F5D0 was paired with `LocomotorMovementSteps.cpp`. It landed as
  `?rva0069F5D0@MilesAudioManager@@QAEXHH@Z`
  in `MilesAudioManagerStopChain.cpp`.
- 0x006A20D0 was paired with `W3DTerrainBackgroundRva0072B580.cpp`. It landed as
  `?rva006A20D0@MilesAudioManager@@QAE_NIPAX0@Z`
  in `MilesAudioManagerRva006A20D0.cpp`.
- 0x006A8970 was paired with `MilesAudioManagerRva006A20D0.cpp`. It landed as
  `?rva006A8970@MilesAudioManager@@UAEXW4AudioAffect@@HH@Z`
  in `MilesAudioManagerResume3D.cpp`.
- 0x00765FB0 was paired with `DebugCrashDone0088BB60.cpp`. It landed as
  `?rva00765FB0@Rva0076C080@@QAEXPAUState00765FB0@@M_N11@Z`
  in `Rva0076C080AdvanceAnimation.cpp`.
