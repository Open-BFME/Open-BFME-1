# Attempt files paired with the wrong source over PRs #336-#346

`tools/name_regression.py` pairs a deleted attempt file with the added source that looks most
like it. Pull request by pull request these files pass. Over the whole range the pairs below
appear, and none is a rename: `functions.csv` records each attempt's address in another file.

- 0x0013C720 was paired with `Rva0048FC90ShowText.cpp`. It landed as
  `?dump@Rva0013C720Owner@@QAE_NPBD@Z`
  in `Rva0013C720StatisticsDump.cpp`.
- 0x001AA5B0 was paired with `MeleePosition00238D10.cpp`. It landed as
  `?invoke@Rva001AA5B0Receiver@@QAEPAVObject@@PBUCoord3D@@@Z`
  in `Rva001A4630TerrainRecordQuery.cpp`.
- 0x006A8970 was paired with `AptDisplayListMerge008BDE60.cpp`. It landed as
  `?rva006A8970@MilesAudioManager@@UAEXW4AudioAffect@@HH@Z`
  in `MilesAudioManagerResume3D.cpp`.
- 0x00765FB0 was paired with `DebugCrashDone0088BB60.cpp`. It landed as
  `?rva00765FB0@Rva0076C080@@QAEXPAUState00765FB0@@M_N11@Z`
  in `Rva0076C080AdvanceAnimation.cpp`.
