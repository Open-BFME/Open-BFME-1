# Matched-caller naming proposals: 18 oracle-grade bodies (squad26, 2026-12-01)

Lane: squad26's assigned `route=` vein closed (see
`20261130-route-pin-vein-dry.md`), so this is the next lane down: naming bodies
whose only ledger row still carries a placeholder spelling. **Nothing in this
file has been landed** -- the tool is a dry run by construction, and the rows
below are proposals for whoever takes the naming lane next.

`python3 tools/matched_caller.py --workers 2 --out build/mc26` over the
2026-11-29 census index (bae96e9c26) on origin/master 396001439f.

Result: **18 oracle-grade proposals**, 16 single-caller singles (never landable
alone), 8 conflicts, and 337 refusals. The oracle grade means
`tools/ilt_oracle.py` CONFIRMS the proposed spelling at the body: retail's own
incremental-link table spells that name at that address, and no access,
calling-convention or trailing-type variant fits. Nothing here is a guess.

Landing route: `python3 tools/add_match.py --correct-identity <body> --name <n>`
(proposals never rename themselves), then `./build.sh <owning source>` plus
`tools/pin_consistency.py --check --delta`, `tools/one_identity.py`.

| body | current row name | proposed name | distinct callers |
|---|---|---|---|
| `0x953e0` | `tg_000953e0` | `??$_Construct@U?$pair@W4ObjectID@@I@_STL@@U12@@_STL@@YAXPAU?$pair@W4ObjectID@@I@0@ABU10@@Z` | 2 |
| `0xb32c0` | `?dup_000b32c0@@YAXXZ` | `?getAttackFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ` | 1 |
| `0xcc700` | `?m@Gen_000cc700@@QAEHH@Z` | `?get_allocator@?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QBE?AV?$allocator@W4ObjectID@@@2@XZ` | 1 |
| `0xcc740` | `??0?$_Vector_base@UGen_t_000cc740_p4cd@@V?$allocator@UGen_t_000cc740_p4cd@@@_STL@@@_STL@@QAE@IABV?$allocator@UGen_t_000cc740_p4cd@@@1@@Z` | `??0?$_Vector_base@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAE@IABV?$allocator@W4ObjectID@@@1@@Z` | 1 |
| `0xccf50` | `?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUGen_t_000ccf50_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000ccf50_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000ccf50_p4pod@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUGen_t_000ccf50_p4pod@@@_STL@@@2@@Z` | `?_M_erase@?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@2@@Z` | 2 |
| `0xd0270` | `tg_000d0270` | `?find@?$hash_map@IW4Relationship@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@3@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIW4Relationship@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIW4Relationship@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIW4Relationship@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIW4Relationship@@@_STL@@@2@@2@ABI@Z` | 1 |
| `0xd0550` | `tg_000d0550` | `?find@?$hash_map@HW4Relationship@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHW4Relationship@@@_STL@@@3@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBHW4Relationship@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHW4Relationship@@@_STL@@@2@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHW4Relationship@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHW4Relationship@@@_STL@@@2@@2@ABH@Z` | 1 |
| `0xd6340` | `Gen_hashraw_000d6340` | `??A?$hash_map@HW4Relationship@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHW4Relationship@@@_STL@@@3@@_STL@@QAEAAW4Relationship@@ABH@Z` | 2 |
| `0xd6970` | `??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_000d6970_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000d6970_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000d6970_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z` | `??4?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@W4VeterancyLevel@@@_STL@@@3@@_STL@@QAEAAV01@ABV01@@Z` | 1 |
| `0xfd720` | `tg_000fd720` | `??0?$list@PAVDrawable@@V?$allocator@PAVDrawable@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVDrawable@@@1@@Z` | 1 |
| `0x1265d0` | `dup_1265d0` | `??$find@W4NameKeyType@@@?$_Rb_tree@W4NameKeyType@@U?$pair@$$CBW4NameKeyType@@VModuleTemplate@ModuleFactory@@@_STL@@U?$_Select1st@U?$pair@$$CBW4NameKeyType@@VModuleTemplate@ModuleFactory@@@_STL@@@3@U?$less@W4NameKeyType@@@3@V?$allocator@U?$pair@$$CBW4NameKeyType@@VModuleTemplate@ModuleFactory@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4NameKeyType@@VModuleTemplate@ModuleFactory@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBW4NameKeyType@@VModuleTemplate@ModuleFactory@@@_STL@@@2@@1@ABW4NameKeyType@@@Z` | 5 |
| `0x128060` | `Gen_f265_b7a8aa_00128060` | `?_M_insert_overflow@?$vector@PBVModuleData@@V?$allocator@PBVModuleData@@@_STL@@@_STL@@IAEXPAPBVModuleData@@ABQBV3@ABU__true_type@2@I_N@Z` | 2 |
| `0x160ec0` | `?m@Gen_00160ec0@@QAEHXZ` | `?getAIDifficulty@AIPlayer@@QBE?AW4GameDifficulty@@XZ` | 1 |
| `0x2f19e0` | `?m@Gen_002f19e0@@QAEHH@Z` | `?get_allocator@?$vector@U?$pair@W4ObjectID@@W41@@_STL@@V?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@@_STL@@QBE?AV?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@XZ` | 1 |
| `0x2f19f0` | `??0?$_Vector_base@UGen_t_002f19f0_p8cd@@V?$allocator@UGen_t_002f19f0_p8cd@@@_STL@@@_STL@@QAE@IABV?$allocator@UGen_t_002f19f0_p8cd@@@1@@Z` | `??0?$_Vector_base@U?$pair@W4ObjectID@@W41@@_STL@@V?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@2@@_STL@@QAE@IABV?$allocator@U?$pair@W4ObjectID@@W41@@_STL@@@1@@Z` | 1 |
| `0x5124a0` | `?BfmeUnguardedPartition005124A0@@YAPAHPAH0H@Z` | `??$__unguarded_partition@PAHHU?$less@H@_STL@@@_STL@@YAPAHPAH0HU?$less@H@0@@Z` | 1 |
| `0x5125c0` | `?Rva005125C0@@YAXPAPAH0UQ3HeapCompare@@@Z` | `??$__make_heap@PAHU?$less@H@_STL@@HH@_STL@@YAXPAH0U?$less@H@0@00@Z` | 1 |
| `0x773360` | `?d_00773360@@YAXXZ` | `??0W3DScriptedModelDraw@@QAE@PAVThing@@PBVModuleData@@@Z` | 1 |

## Why these are safe

- Each body is a *matched* row already; only the name changes, so no byte
  evidence moves. The gate re-derives every affected row from the image.
- The oracle is retail's own ILT spelling table, not a caller's guess:
  `ilt_oracle.oracle(name, body)` returns CONFIRM, i.e. the incremental-link
  thunk table at that address carries that decoration
  (`@@QBE?AW4GameDifficulty@@XZ` etc.), which a caller-written name cannot
  produce by accident.
- 175 proposals were refused because the body already carries a real name;
  those are two-real-names disputes, not naming opportunities.

## Single-caller candidates (not landable alone)

| body | candidate | current row |
|---|---|---|
| `0xfd1d0` | `??1?$_List_base@PAVDrawable@@V?$allocator@PAVDrawable@@@_STL@@@_STL@@QAE@XZ` | `tg_000fd1d0` |
| `0x17d7a0` | `??1AIDockState@@MAE@XZ` | `??1Rva0017D7A0@@UAE@XZ` |
| `0x17e160` | `??1AIGuardRetaliateState@@MAE@XZ` | `??1Rva0017E160@@UAE@XZ` |
| `0x9ed790` | `??$_Construct@U?$pair@$$CBIW4Relationship@@@_STL@@U12@@_STL@@YAXPAU?$pair@$$CBIW4Relationship@@@0@ABU10@@Z` | `tg_009ed790` |
| `0x2029f0` | `??0PoisonedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z` | `dup_2029f0` |
| `0x8f73e0` | `?revealMapForPlayerPermanently@PartitionManager@@QAEXH@Z` | `?m@Gen_008f73e0@@QAEXXZ` |
| `0x8f7400` | `?undoRevealMapForPlayerPermanently@PartitionManager@@QAEXH@Z` | `?m@Gen_008f7400@@QAEXXZ` |
| `0x8f7410` | `?shroudMapForPlayer@PartitionManager@@QAEXH@Z` | `?m@Gen_008f7410@@QAEXXZ` |
| `0x26ee60` | `?clearWaypointQueue@AIUpdateInterface@@QAEXXZ` | `?clear@Rva0026EE60@@QAEXXZ` |
| `0x7c150` | `??1GameLODManager@@QAE@XZ` | `?m@Gen_0007c150@@QAEXXZ` |
| `0x86320` | `??1LANPreferences@@UAE@XZ` | `??1Rva00086320TailDtor@@UAE@XZ` |
| `0x9f4b40` | `??$__copy_ptrs@PBUICoord2D@@PAU1@@_STL@@YAPAUICoord2D@@PBU1@0PAU1@ABU__false_type@0@@Z` | `?dup_009f4b40@@YAXXZ` |
| `0x9f4b80` | `??$__uninitialized_copy@PBUICoord2D@@PAU1@@_STL@@YAPAUICoord2D@@PBU1@0PAU1@ABU__false_type@0@@Z` | `tg_009f4b80` |
| `0xb32f0` | `?getDecayFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ` | `?dup_000b32f0@@YAXXZ` |
| `0x7502d0` | `??1W3DBuffDraw@@MAE@XZ` | `??1Rva007502D0TailDtor@@UAE@XZ` |
| `0x9cf9a0` | `??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@U?$pair@$$CBVAsciiString@@VDetailedArchivedDirectoryInfo@@@_STL@@U?$_Select1st@U?$pair@$$CBVAsciiString@@VDetailedArchivedDirectoryInfo@@@_STL@@@3@U?$less@VAsciiString@@@3@V?$allocator@U?$pair@$$CBVAsciiString@@VDetailedArchivedDirectoryInfo@@@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVAsciiString@@VDetailedArchivedDirectoryInfo@@@_STL@@@1@ABVAsciiString@@@Z` | `??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva009CF9A0Value@@URva009CF9A0KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva009CF9A0Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva009CF9A0Value@@@1@ABVAsciiString@@@Z` |

## Refusal histogram

- 175x rows at the body include a non-placeholder name
- 68x callee name is placeholder
- 26x ILT oracle contradicts the callee at the body
- 24x callee name is invented
- 10x callee already has a ledger row
- 9x import thunk (?ji_)
- 9x no ledger row at the body
- 6x callee only repeats the row's own object-symbol= (circular)
- 1x callee name is a stand-in (Dummy/Shim/Surrogate/...)
- 1x callee name reaches several bodies
