# The shroud manager library

EA's files: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the paths
Z:\LOTR\Code\Libraries\Source\shroudmanager\shroudmanager_data.cpp, shroudmanager_impl.cpp,
shroudmanager_cell.cpp, shroudmanager_data.h, internal_cell.h and internal_coi.h. Retail keeps the
library in one block, 0x008F7320..0x008FC4B0, in this order:

| Block | File | Functions |
| --- | --- | --- |
| 0x008F7320..0x008F78AD | shroudmanager.cpp: the class ShroudManager | 34 |
| 0x008F78B0..0x008F8C14 | shroudmanager_data.cpp: ShroudManager::Data | 36 |
| 0x008F8C20..0x008FC1E3 | shroudmanager_impl.cpp: ShroudManagerImpl | 155 |
| 0x008FC1F0..0x008FC4B0 | shroudmanager_cell.cpp: ShroudManagerCell | 9 |

No string names the first file; shroudmanager.cpp is an assumption. So are shroudmanager.h, shroudmanager_impl.h
and shroudmanager_impl.inl. The interfaces of the clients and the math helpers stand in shroudmanager_data.h, the
release form of EA's Debug in internal_coi.h and the saved version pair in internal_cell.h; that they stood there in
EA's files is not known.

## What names what

- WorldBuilder's assertions give the conditions, which stand in the sources as DASSERT and DFAIL_IF, and
  through them the members m_COI, m_numTotalCOI, m_owningObj, m_ghostObj, m_prevDirty, m_firstCOI,
  m_player[].m_numLooker, m_cell, m_cellSize, m_cellCountX and m_cellCountY. BFME 1's gives line numbers
  too, and the functions stand in that order.
- BFME 2's WorldBuilder (workshop-vanilla-1.06) has __FUNCTION__ texts beside the same conditions. The
  names marked worldbuilder.exe below come from there. Each was matched by its condition, its place among
  its neighbours and its calls. That BFME 1 used the same spelling is an inference.
- Zero Hour's debug_macro.h defines DFAIL_IF( cond ) as `if( cond )` in a released build. That is the code
  retail has at each of them.
- 0x01336E5C holds EA's Debug: the export ?PreStaticInit@Debug@@CAPAV1@XZ returns a Debug *, matched
  PreStaticInit (0x00889500) stores its result there, and the table the object gets has CrashBegin,
  CrashDone and the output operators in the order of Zero Hour's debug_debug.h.
- A name with an address in it is not proven; the words after the address say what the function does.
- Each cell keeps two values per player. ScriptActions::doSkirmishAttackNearestGroupWithValue passes 0 as the
  index to 0x008F7460 where Zero Hour's version passes VOT_CashValue (1 in Zero Hour), so index 0 is taken
  as the cash value. That index 1 is the threat value is an inference from Zero Hour's enum order only.

Every function was compared with retail byte by byte, and every call in it leads to the function retail calls.
Functions with the same bytes were told apart by their calls and by their order in the compiled unit.

Donors reviewed: bfme2-rebuild d4b755ce6 (src/Code/Libraries/Source/shroudmanager, include/shroudmanager),
open-bfme-2 e2e999599. Their slot orders for the clients agree with retail's calls.

## Two array types

Retail hands the constructor and destructor of the array elements to the compiler's array helpers.
dir32_addresses.csv records those four addresses as Element's (0x008F7BC0, 0x008F7BD0) and
ShroudManagerImpl008FBA40Element's (0x008F92F0, 0x008F9330), and dir32_record.py cannot retire the name of a
constructor or destructor. So the two allocated types keep these names and derive from
ShroudManagerCOI and ShroudManagerCell, whose names BFME 2's WorldBuilder gives.

## One function left out

0x008F8FC0 is STLport's _Bit_iter copy constructor in this unit, by its place and its bytes. The ledger has
that name at 0x007E59E0 already, as an alias. It keeps its neutral name until that row is settled.

## TheShroudManager

GameLogic::init (GameLogicInit.cpp) allocates 0x10 bytes, runs 0x008F7510, stores the result in the global it
names TheShroudManager (VA 0x012ED5BC), and passes GlobalData's m_partitionCellSize to 0x008F7390 and its
m_unlookPersistDuration to 0x008F7370. The tables at VA 0x01138D18 and 0x01138D08 are ShroudManager's.
Callers reached the same global through classes of their own (PartitionManager, Gen_008f7390, Gen_008f7420,
Gen_008f7450 and others); Object calls 0x008F7B20 directly, so that function is public.

## Callers that prove the names

These rows take the place of older pins on the same bodies.

pin-identity-override: ??$_Construct@U?$pair@II@_STL@@U12@@_STL@@YAXPAU?$pair@II@0@ABU10@@Z 0x008F9C70 caller=0x008FB570 _M_push_back_aux_v in the same unit calls this body under this name
pin-identity-override: ??$__destroy@U?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@UUndoReveal@ShroudManagerImpl@@@_STL@@YAXU?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@0@0PAUUndoReveal@ShroudManagerImpl@@@Z 0x008FAD20 caller=0x008FAED0 a container helper in the same unit calls this body under this name
pin-identity-override: ??$__destroy_aux@U?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@@_STL@@YAXU?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@0@0ABU__false_type@0@@Z 0x008FA480 caller=0x008FAD80 a container helper in the same unit calls this body under this name
pin-identity-override: ??0?$_STLP_alloc_proxy@IU?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$pair@II@_STL@@@1@I@Z 0x008F9A60 caller=0x008FA9F0 ?0 in the same unit calls this body under this name
pin-identity-override: ??0?$_STLP_alloc_proxy@IUUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@UUndoReveal@ShroudManagerImpl@@@1@I@Z 0x008F9A30 caller=0x008FA9A0 ?0 in the same unit calls this body under this name
pin-identity-override: ??0?$_STLP_alloc_proxy@PAPAU?$pair@II@_STL@@PAU12@V?$allocator@PAU?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@PAU?$pair@II@_STL@@@1@PAPAU?$pair@II@1@@Z 0x008F9A50 caller=0x008FA9F0 ?0 in the same unit calls this body under this name
pin-identity-override: ??0?$_STLP_alloc_proxy@PAPAUUndoReveal@ShroudManagerImpl@@PAU12@V?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@PAUUndoReveal@ShroudManagerImpl@@@1@PAPAUUndoReveal@ShroudManagerImpl@@@Z 0x008F9A20 caller=0x008FA9A0 ?0 in the same unit calls this body under this name
pin-identity-override: ?AppendToDirtyList@ShroudManagerImpl@@QAEXPAVData@ShroudManager@@@Z 0x008F8C50 caller=0x008F7B20 maybePrepend in the same unit calls this body under this name
pin-identity-override: ?GetShroudStatusForPlayer@ShroudManagerImpl@@QBE?AW4CellShroudStatus@@HHH@Z 0x008F94E0 caller=0x008F95A0 GetPropShroudStatusForPlayer in the same unit calls this body under this name
pin-identity-override: ?GetShroudedStatus@Data@ShroudManager@@QAE?AW4ObjectShroudStatus@@H@Z 0x008F8110 caller=0x001C7B30 Object::getShroudedStatus calls this body under this name
pin-identity-override: ?RemoveFromDirtyList@Data@ShroudManager@@AAEXXZ 0x008F7AC0 caller=0x008FAFD0 drainPending in the same unit calls this body under this name
pin-identity-override: ?Rva008F7400UndoRevealMapForPlayerPermanently@ShroudManager@@QAEXH@Z 0x008F7400 caller=0x002EEE60 ScriptActions::doRevealMapEntirePermanently calls this body under this name
pin-identity-override: ?Rva008F7410ShroudMapForPlayer@ShroudManager@@QAEXH@Z 0x008F7410 caller=0x002EEF40 ScriptActions::doShroudMapEntire calls this body under this name
pin-identity-override: ?Rva008F7420Notify@ShroudManager@@QAEXXZ 0x008F7420 caller=0x000DF8A0 destroyNotify calls this body under this name
pin-identity-override: ?UpdateCellsTouched@Data@ShroudManager@@AAEXXZ 0x008F8800 caller=0x008F8BF0 ShroudManager::Data::friend_updateCellsTouched calls this body under this name
pin-identity-override: ?_M_initialize_map@?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXI@Z 0x008FA150 caller=0x008FBD00 ShroudManagerImpl::GetNearestGroupWithValue calls this body under this name
pin-identity-override: ?_M_reallocate_map@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXI_N@Z 0x008FABB0 caller=0x008FAFA0 a container helper calls this body under this name
pin-identity-override: ?_ReallocCells@ShroudManagerImpl@@AAEXURegionByValue@@M@Z 0x008FB5F0 caller=0x008FBAD0 ShroudManagerImpl::SetExtents calls this body under this name
pin-identity-override: ?doShroudReveal@ShroudManager@@QAEXPBUCoord3D@@MI@Z 0x008F7680 caller=0x002F4290 ScriptActions::doRevealMapAtWaypoint calls this body under this name
pin-identity-override: ?friend_updateCellsTouched@Data@ShroudManager@@QAEXXZ 0x008F8BF0 caller=0x001BFD70 Object::updateShroudNow calls this body under this name
pin-identity-override: ?getPropShroudStatusForPlayer@ShroudManager@@QBE?AW4ObjectShroudStatus@@HPBUCoord3D@@@Z 0x008F7440 caller=0x00702920 W3DPropBuffer::drawProps calls this body under this name
pin-identity-override: ?getShroudStatusForPlayer@ShroudManager@@QBE?AW4CellShroudStatus@@HPBUCoord3D@@@Z 0x008F7430 caller=0x000C4330 ActionManager::canOverrideSpecialPowerDestination calls this body under this name
pin-identity-override: ?makeDirty@Data@ShroudManager@@QAEXXZ 0x008F7B30 caller=0x001BDEE0 BfmeHostCL::bfmeResetCL calls this body under this name
pin-identity-override: ?revealMapForPlayerPermanently@ShroudManager@@QAEXH@Z 0x008F73E0 caller=0x002EEE60 ScriptActions::doRevealMapEntirePermanently calls this body under this name
pin-identity-override: ?undoShroudReveal@ShroudManager@@QAEXPBUCoord3D@@MI@Z 0x008F7730 caller=0x002F4290 ScriptActions::doRevealMapAtWaypoint calls this body under this name

## Changed names

- 0x008F7340: old name `?forward@Rva008F7340Forward@@QAEXXZ`, new name `?init@ShroudManager@@UAEXXZ`
- 0x008F7350: old name `?reset@FunctionLexicon@@UAEXXZ`, new name `?reset@ShroudManager@@UAEXXZ`
- 0x008F7360: old name `?invoke@Rva008F7360@@QAEXXZ`, new name `?update@ShroudManager@@UAEXXZ`
- 0x008F7370: old name `?m@Gen_008f7370@@QAEXXZ`, new name `?Rva008F7370SetUndoDelay@ShroudManager@@QAEXI@Z`
- 0x008F7380: old name `?m_008F7380@ShroudManager@@QAEXHP6AXHHH@Z@Z`, new name `?Rva008F7380SetNotify@ShroudManager@@QAEXHP6AXHHH@Z@Z`
- 0x008F7390: old name `?m@Gen_008f7390@@QAEXXZ`, new name `?Rva008F7390SetExtents@ShroudManager@@QAEXABURegion3D@@M@Z`
- 0x008F73A0: old name `?m@Gen_008f73a0@@QAEXXZ`, new name `?Rva008F73A0RegisterObject@ShroudManager@@QAEXPAVShroudObjectClient@@@Z`
- 0x008F73B0: old name `?rva008F73B0@ShroudManager@@QAEXPAVCDEProvider@@0@Z`, new name `?Rva008F73B0RegisterGhostForObject@ShroudManager@@QAEXPAVShroudObjectClient@@PAVShroudGhostClient@@@Z`
- 0x008F73C0: old name `?m@Gen_008f73c0@@QAEXXZ`, new name `?Rva008F73C0UnRegisterObject@ShroudManager@@QAEXPAVShroudObjectClient@@@Z`
- 0x008F73D0: old name `?revealMapForPlayer@PartitionManager@@QAEXH@Z`, new name `?revealMapForPlayer@ShroudManager@@QAEXH@Z`
- 0x008F73E0: old name `?revealMapForPlayerPermanently@PartitionManager@@QAEXH@Z`, new name `?revealMapForPlayerPermanently@ShroudManager@@QAEXH@Z`
- 0x008F73F0: old name `?m@Gen_008f73f0@@QAEXXZ`, new name `?Rva008F73F0SetEnabled@ShroudManager@@QAEX_N@Z`
- 0x008F7400: old name `?m@Gen_008f7400@@QAEXXZ`, new name `?Rva008F7400UndoRevealMapForPlayerPermanently@ShroudManager@@QAEXH@Z`
- 0x008F7410: old name `?m@Gen_008f7410@@QAEXXZ`, new name `?Rva008F7410ShroudMapForPlayer@ShroudManager@@QAEXH@Z`
- 0x008F7420: old name `?m@Gen_008f7420@@QAEXXZ`, new name `?Rva008F7420Notify@ShroudManager@@QAEXXZ`
- 0x008F7430: old name `?getShroudStatusForPlayer@PartitionManager@@QBE?AW4CellShroudStatus@@HPBUCoord3D@@@Z`, new name `?getShroudStatusForPlayer@ShroudManager@@QBE?AW4CellShroudStatus@@HPBUCoord3D@@@Z`
- 0x008F7440: old name `?getPropShroudStatusForPlayer@PartitionManager@@QBE?AW4ObjectShroudStatus@@HPBUCoord3D@@@Z`, new name `?getPropShroudStatusForPlayer@ShroudManager@@QBE?AW4ObjectShroudStatus@@HPBUCoord3D@@@Z`
- 0x008F7450: old name `?m@Gen_008f7450@@QAEXXZ`, new name `?Rva008F7450GetMostValuableLocation@ShroudManager@@QBEXIHPAUCoord3D@@@Z`
- 0x008F7460: old name `?m@Gen_008f7460@@QAEXXZ`, new name `?Rva008F7460GetNearestGroupWithValue@ShroudManager@@QBE_NPBUCoord3D@@IHHPAU2@@Z`
- 0x008F7470: old name `?m@Gen_008f7470@@QAEXXZ`, new name `?Rva008F7470GetValue@ShroudManager@@QBEHPBUCoord3D@@HI@Z`
- 0x008F7480: old name `?bfmeCellX@Gen_008F7CD0@@QBEHM@Z`, new name `?Rva008F7480CellX@ShroudManagerImpl@@QBEHM@Z`
- 0x008F74B0: old name `?bfmeCellY@Gen_008F7CD0@@QBEHM@Z`, new name `?Rva008F74B0CellY@ShroudManagerImpl@@QBEHM@Z`
- 0x008F74E0: old name `?bfmeCellExtent8F74E0@Gen_008F7CD0@@QBEHM@Z`, new name `?Rva008F74E0CellDist@ShroudManagerImpl@@QBEHM@Z`
- 0x008F7510: old name `??0Rva008F7510ShroudManager@@QAE@XZ`, new name `??0ShroudManager@@QAE@XZ`
- 0x008F75A0: old name `??_EOpen2Store8F75D0@@W7AEPAXI@Z`, new name `??_EShroudManager@@W7AEPAXI@Z`
- 0x008F75B0: old name `?Rva008F75B0Noop@@YAXXZ`, new name `?LoadPostProcess@ShroudManager@@UAEXXZ`
- 0x008F75C0: old name `?name@Rva008F75C0Named@@QBEPBDXZ`, new name `?GetSnapshotName@ShroudManager@@UAEPBDXZ`
- 0x008F75D0: old name `??1Open2Store8F75D0@@UAE@XZ`, new name `??1ShroudManager@@UAE@XZ`
- 0x008F7650: old name `?bfmeDescribe@Gen_008F7650@@QAEXPAVBfmeFlagTarget@@@Z`, new name `?DoXfer@ShroudManager@@UAEXAAVXfer@@@Z`
- 0x008F7680: old name `?doShroudReveal@PartitionManager@@QAEXPBUCoord3D@@MI@Z`, new name `?doShroudReveal@ShroudManager@@QAEXPBUCoord3D@@MI@Z`
- 0x008F7730: old name `?undoShroudReveal@PartitionManager@@QAEXPBUCoord3D@@MI@Z`, new name `?undoShroudReveal@ShroudManager@@QAEXPBUCoord3D@@MI@Z`
- 0x008F77E0: old name `?revealVariantFromPosition@Rva008F77E0PartitionManager@@QAEXPBUCoord3D@@MHHI@Z`, new name `?Rva008F77E0ChangeValue@ShroudManager@@QAEXPBUCoord3D@@MHHI@Z`
- 0x008F7890: old name `??_GOpen2Store8F75D0@@UAEPAXI@Z`, new name `??_GShroudManager@@UAEPAXI@Z`
- 0x008F78B0: old name `??0BfmeThingCDE@@QAE@PAX00@Z`, new name `??0Data@ShroudManager@@QAE@PAVShroudObjectClient@@PAVShroudManagerImpl@@PAPAV01@@Z` (worldbuilder.exe)
- 0x008F7990: old name `?bfmeFlushXO@BfmeHostXO@@QAEXXZ`, new name `?Rva008F7990UndoReveals@Data@ShroudManager@@AAEXXZ`
- 0x008F7A10: old name `?bfmeCheckABI@BfmeThingCDE@@QAE_NXZ`, new name `?KeepAsGhost@Data@ShroudManager@@QAE_NXZ` (worldbuilder.exe)
- 0x008F7AC0: old name `?bfmeUnlink@Gen_008F7AC0@@QAEXXZ`, new name `?RemoveFromDirtyList@Data@ShroudManager@@AAEXXZ` (worldbuilder.exe)
- 0x008F7AE0: old name `?dup_008f7ae0@@YAXXZ`, new name `??0AddToCellHelper@?A0x7fe1ba6f@@QAE@PAVShroudManagerImpl@@PAVShroudManagerCOI@@1@Z`
- 0x008F7B00: old name `?get@Rva008F7B00@@QAEDH@Z`, new name `?EverSeenByPlayer@Data@ShroudManager@@QAEDH@Z` (worldbuilder.exe)
- 0x008F7B20: old name `?maybePrepend@PartitionData@@QAEXXZ`, new name `?maybePrepend@Data@ShroudManager@@QAEXXZ`
- 0x008F7B30: old name `?makeDirty@PartitionData@@QAEXXZ`, new name `?makeDirty@Data@ShroudManager@@QAEXXZ`
- 0x008F7B50: old name `?bfmeForward@Gen_008F7B50@@QAEXPAX@Z`, new name `?Rva008F7B50SnapShot@Data@ShroudManager@@QAEXH@Z`
- 0x008F7B70: old name `?bfmeEntryStatus@Gen_008F7B70@@QBEHI@Z`, new name `?GetShroudStatusForPlayer@ShroudManagerCell@@QBEHH@Z` (worldbuilder.exe)
- 0x008F7BA0: old name `?bfmeSetIfChanged@Gen_008F7BA0@@QAE_NH@Z`, new name `?Rva008F7BA0SetMark@ShroudManagerCell@@QAE_NH@Z`
- 0x008F7BE0: old name `?bfmeLinkTo@Gen_008F7BE0@@QAEXPAV1@@Z`, new name `?AddToCell@ShroudManagerCOI@@QAEXPAVShroudManagerCell@@@Z` (worldbuilder.exe)
- 0x008F7C00: old name `?bfmeUnlink8F7C00@Gen_008F7BE0@@QAEXXZ`, new name `?RemoveFromCell@ShroudManagerCOI@@QAEXXZ` (worldbuilder.exe)
- 0x008F7C20: old name `?get@Rva008F7C20FloatField@@QBEMXZ`, new name `?Rva008F7C20GetInverseCellSize@ShroudManagerImpl@@QBEMXZ`
- 0x008F7C30: old name `?get@Rva008F7C30FloatField@@QBEMXZ`, new name `?Rva008F7C30GetCellSize@ShroudManagerImpl@@QBEMXZ`
- 0x008F7C40: old name `?bfmeAt@Gen_008F7CD0@@QBEPAVBfmeCellFD@@MM@Z`, new name `?GetCell@ShroudManagerImpl@@QBEPAVShroudManagerCell@@MM@Z`
- 0x008F7CD0: old name `?bfmeAt@Gen_008F7CD0@@QBEPAVBfmeCellFD@@HH@Z`, new name `?GetCell@ShroudManagerImpl@@QBEPAVShroudManagerCell@@HH@Z`
- 0x008F7D10: old name `?getCellRange@PartitionManager@@QAEXPAPAVPartitionCell@@0HHH@Z`, new name `?getCellRange@ShroudManagerImpl@@QBEXPAPAVShroudManagerCell@@0HHH@Z`
- 0x008F7D90: old name `?bfmeInsert@Gen_008F7D90@@QAE_NPAUBfmeLink8F7D90@@0@Z`, new name `?AddToSingleCell@Data@ShroudManager@@AAE_NPAVShroudManagerCOI@@PAVShroudManagerCell@@@Z` (worldbuilder.exe)
- 0x008F7DC0: old name `?clear@Rva008F7DC0@@QAEXH@Z`, new name `?InvalidateShroudedStatusForPlayer@Data@ShroudManager@@QAEXH@Z` (worldbuilder.exe)
- 0x008F7DD0: old name `??_ECellAndObjectIntersection@@QAEPAXI@Z`, new name `??_EElement@@QAEPAXI@Z`
- 0x008F7E20: old name `?initializeArray@BfmeThingCDE@@QAEXH@Z`, new name `?AllocCOI@Data@ShroudManager@@AAEXH@Z` (worldbuilder.exe)
- 0x008F7EC0: old name `?method@Rva008F7EC0@@QAEXXZ`, new name `?Rva008F7EC0RemoveFromAllCells@Data@ShroudManager@@AAEXXZ`
- 0x008F7F00: old name `?method@Rva008F7F00@@QAE_NMMMMM@Z`, new name `?DoRectFill@Data@ShroudManager@@AAE_NMMMMM@Z` (worldbuilder.exe)
- 0x008F80A0: old name `?method@Rva008F80A0@@QAE_NHHH@Z`, new name `?HLine@AddToCellHelper@?A0x7fe1ba6f@@QAE_NHHH@Z`
- 0x008F8110: old name `?getShroudedStatus@PartitionData@@QAE?AW4ObjectShroudStatus@@H@Z`, new name `?GetShroudedStatus@Data@ShroudManager@@QAE?AW4ObjectShroudStatus@@H@Z` (worldbuilder.exe)
- 0x008F82A0: old name `?bfmeFillSmall@@YA_NHHHVBfmeSmallFillRange@@@Z`, new name `??$FillCircle@VAddToCellHelper@?A0x7fe1ba6f@@@@YA_NHHHVAddToCellHelper@?A0x7fe1ba6f@@@Z`
- 0x008F8340: old name `?bfmeDtorCDE@BfmeThingCDE@@QAEXXZ`, new name `??1Data@ShroudManager@@QAE@XZ` (worldbuilder.exe)
- 0x008F83F0: old name `?doSmallFill@PartitionData@@AAE_NMMM@Z`, new name `?DoCircleFill@Data@ShroudManager@@AAE_NMMM@Z` (worldbuilder.exe)
- 0x008F8500: old name `??_GGen_dtor_008f8500@@UAEPAXI@Z`, new name `??_GData@ShroudManager@@QAEPAXI@Z`
- 0x008F8520: old name `?DoSmallFill@PartitionData@@AAE_NMMM@Z`, new name `?DoSmallFill@Data@ShroudManager@@AAE_NMMM@Z` (worldbuilder.exe)
- 0x008F8800: old name `?updateCellsTouched@PartitionData@@AAEXXZ`, new name `?UpdateCellsTouched@Data@ShroudManager@@AAEXXZ` (worldbuilder.exe)
- 0x008F8BC0: old name `?bfmeGoCDE@BfmeThingCDE@@QAEXXZ`, new name `?Rva008F8BC0Release@Data@ShroudManager@@QAEXXZ`
- 0x008F8BF0: old name `?friend_updateCellsTouched@PartitionData@@QAEXXZ`, new name `?friend_updateCellsTouched@Data@ShroudManager@@QAEXXZ`
- 0x008F8C20: old name `?m@Gen_008f8c20@@QAEXH@Z`, new name `?Rva008F8C20SetUndoDelay@ShroudManagerImpl@@QAEXI@Z`
- 0x008F8C30: old name `?set@Rva008F8C30@@QAEXHH@Z`, new name `?Rva008F8C30SetNotify@ShroudManagerImpl@@QAEXHP6AXHHH@Z@Z`
- 0x008F8C50: old name `?prependDirtyModule@PartitionDirtyListOwner@@QAEXPAVPartitionData@@@Z`, new name `?AppendToDirtyList@ShroudManagerImpl@@QAEXPAVData@ShroudManager@@@Z` (worldbuilder.exe)
- 0x008F8C70: old name `?rva008F8C70@ShroudManagerImpl@@QAEXPAVCDEProvider@@0@Z`, new name `?RegisterGhostForObject@ShroudManagerImpl@@QAEXPAVShroudObjectClient@@PAVShroudGhostClient@@@Z` (worldbuilder.exe)
- 0x008F8D00: old name `?bfmeReleaseABI@@YGXPAX@Z`, new name `?UnRegisterObject@ShroudManagerImpl@@QAEXPAVShroudObjectClient@@@Z` (worldbuilder.exe)
- 0x008F8D60: old name `?revealMapForPlayer@PartitionManagerImpl008F8D60@@QAEXH@Z`, new name `?RevealMapForPlayer@ShroudManagerImpl@@QAEXH@Z` (worldbuilder.exe)
- 0x008F8DB0: old name `?bfmeUpdateVNR@BfmeMgrVNR@@QAEXH@Z`, new name `?RevealMapForPlayerPermanently@ShroudManagerImpl@@QAEXH@Z` (worldbuilder.exe)
- 0x008F8DF0: old name `?m@Gen_008f8df0@@QAEXD@Z`, new name `?Rva008F8DF0SetEnabled@ShroudManagerImpl@@QAEX_N@Z`
- 0x008F8E00: old name `?dup_008f8e00@@YAXXZ`, new name `??0Rva008F96B0AddLookerHelper@?A0x91d07fba@@QAE@PAVShroudManagerImpl@@I@Z`
- 0x008F8E20: old name `?dup_008f8e20@@YAXXZ`, new name `??0Rva008F9720RemoveLookerHelper@?A0x91d07fba@@QAE@PAVShroudManagerImpl@@I@Z`
- 0x008F8E40: old name `??0Rva008F8E40Quad@@QAE@HHHH@Z`, new name `??0Rva008F9790ChangeValueHelper@?A0x91d07fba@@QAE@PAVShroudManagerImpl@@HHI@Z`
- 0x008F8E60: old name `?body@Rva008F8E60Body@@QAEPAV1@XZ`, new name `??0?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@QAE@XZ`
- 0x008F8E70: old name `?Rva008F8E70Noop@@YAXXZ`, new name `??1?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@QAE@XZ`
- 0x008F8E80: old name `?self@Rva008F8E80Self@@QAEPAV1@XZ`, new name `??0?$allocator@_N@_STL@@QAE@XZ`
- 0x008F8E90: old name `?Rva008F8E90Noop@@YAXXZ`, new name `??1?$allocator@_N@_STL@@QAE@XZ`
- 0x008F8EA0: old name `?dup_008f8ea0@@YAXXZ`, new name `??0?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABU01@@Z`
- 0x008F8ED0: old name `?get@Rva008F8ED0DwordField@@QBEHXZ`, new name `??D?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QBEAAUUndoReveal@ShroudManagerImpl@@XZ`
- 0x008F8EE0: old name `?dup_008f8ee0@@YAXXZ`, new name `??0?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@QAE@ABU01@@Z`
- 0x008F8F10: old name `?get@Rva008F8F10DwordField@@QBEHXZ`, new name `??D?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@QBEAAU?$pair@II@1@XZ`
- 0x008F8F20: old name `?Rva008F8F20Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@IUUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@XZ`
- 0x008F8F30: old name `?Rva008F8F30Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@IU?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@XZ`
- 0x008F8F40: old name `?Rva008F8F40Noop@@YAXXZ`, new name `??1?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@QAE@XZ`
- 0x008F8F50: old name `?Rva008F8F50Noop@@YAXXZ`, new name `??1?$allocator@I@_STL@@QAE@XZ`
- 0x008F8F60: old name `?self@Rva008F8F60Self@@QAEPAV1@H@Z`, new name `??0?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@QAE@ABV01@@Z`
- 0x008F8F70: old name `?dup_008f8f70@@YAXXZ`, new name `??0?$_Deque_iterator_base@UUndoReveal@ShroudManagerImpl@@@_STL@@QAE@XZ`
- 0x008F8F80: old name `?self@Rva008F8F80Self@@QAEPAV1@H@Z`, new name `??0?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@QAE@ABV01@@Z`
- 0x008F8F90: old name `?self@Rva008F8F90Self@@QAEPAV1@H@Z`, new name `??0?$allocator@I@_STL@@QAE@ABV01@@Z`
- 0x008F8FA0: old name `?dup_008f8fa0@@YAXXZ`, new name `??0?$_Deque_iterator_base@U?$pair@II@_STL@@@_STL@@QAE@XZ`
- 0x008F8FB0: old name `?self@Rva008F8FB0Self@@QAEPAV1@H@Z`, new name `??0?$allocator@PAU?$pair@II@_STL@@@_STL@@QAE@ABV01@@Z`
- 0x008F8FE0: old name `?dup_008f8fe0@@YAXXZ`, new name `??$?8UUndoReveal@ShroudManagerImpl@@@_STL@@YA_NABU?$_Deque_iterator_base@UUndoReveal@ShroudManagerImpl@@@0@0@Z`
- 0x008F9000: old name `?dup_008f9000@@YAXXZ`, new name `??$_Construct@UUndoReveal@ShroudManagerImpl@@U12@@_STL@@YAXPAUUndoReveal@ShroudManagerImpl@@ABU12@@Z`
- 0x008F9030: old name `?Rva008F9030Noop@@YAXXZ`, new name `??$_Destroy@UUndoReveal@ShroudManagerImpl@@@_STL@@YAXPAUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008F9040: old name `?dup_008f9040@@YAXXZ`, new name `??$?8U?$pair@II@_STL@@@_STL@@YA_NABU?$_Deque_iterator_base@U?$pair@II@_STL@@@0@0@Z`
- 0x008F9060: old name `?Rva008F9060Noop@@YAXXZ`, new name `??$_Destroy@U?$pair@II@_STL@@@_STL@@YAXPAU?$pair@II@0@@Z`
- 0x008F9070: old name `?self@Rva008F9070Self@@QAEPAV1@H@Z`, new name `??$?0UUndoReveal@ShroudManagerImpl@@@?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@QAE@ABV?$allocator@UUndoReveal@ShroudManagerImpl@@@1@@Z`
- 0x008F9080: old name `?self@Rva008F9080Self@@QAEPAV1@H@Z`, new name `??$?0_N@?$allocator@I@_STL@@QAE@ABV?$allocator@_N@1@@Z`
- 0x008F9090: old name `?value@Rva008F9090Constant@@QBEIXZ`, new name `?buffer_size@?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@SAIXZ`
- 0x008F90A0: old name `?dup_008f90a0@@YAXXZ`, new name `?_M_set_node@?$_Deque_iterator_base@UUndoReveal@ShroudManagerImpl@@@_STL@@QAEXPAPAUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008F90C0: old name `?value@Rva008F90C0Constant@@QBEIXZ`, new name `?buffer_size@?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@SAIXZ`
- 0x008F90D0: old name `?dup_008f90d0@@YAXXZ`, new name `?_M_set_node@?$_Deque_iterator_base@U?$pair@II@_STL@@@_STL@@QAEXPAPAU?$pair@II@2@@Z`
- 0x008F90F0: old name `?dup_008f90f0@@YAXXZ`, new name `??0?$pair@II@_STL@@QAE@ABI0@Z`
- 0x008F9110: old name `?dup_008f9110@@YAXXZ`, new name `??0?$pair@II@_STL@@QAE@ABU01@@Z`
- 0x008F9130: old name `?value@Rva008F9130False@@QBE_NXZ`, new name `?_Ret@?$_BothPtrType@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@SA?AU__true_type@2@XZ`
- 0x008F9140: old name `?value@Rva008F9140False@@QBE_NXZ`, new name `?_Ret@?$_BothPtrType@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@SA?AU__true_type@2@XZ`
- 0x008F9150: old name `?dup_008f9150@@YAXXZ`, new name `?_M_increment@?$_Deque_iterator_base@UUndoReveal@ShroudManagerImpl@@@_STL@@QAEXXZ`
- 0x008F9180: old name `?_M_increment@?$_Deque_iterator_base@URva008F9180Elem@@@_STL@@QAEXXZ`, new name `?_M_increment@?$_Deque_iterator_base@U?$pair@II@_STL@@@_STL@@QAEXXZ`
- 0x008F91B0: old name `?dup_008f91b0@@YAXXZ`, new name `??$?9UUndoReveal@ShroudManagerImpl@@@_STL@@YA_NABU?$_Deque_iterator_base@UUndoReveal@ShroudManagerImpl@@@0@0@Z`
- 0x008F91D0: old name `?dup_008f91d0@@YAXXZ`, new name `??$?9U?$pair@II@_STL@@@_STL@@YA_NABU?$_Deque_iterator_base@U?$pair@II@_STL@@@0@0@Z`
- 0x008F91F0: old name `?value@Rva008F91F0False@@QBE_NXZ`, new name `?_Ret@?$_OKToMemCpy@PAUUndoReveal@ShroudManagerImpl@@PAU12@@_STL@@SA?AU__true_type@2@XZ`
- 0x008F9200: old name `?value@Rva008F9200False@@QBE_NXZ`, new name `?_Ret@?$_OKToMemCpy@PAU?$pair@II@_STL@@PAU12@@_STL@@SA?AU__true_type@2@XZ`
- 0x008F9210: old name `?value@Rva008F9210False@@QBE_NXZ`, new name `??$_IsOKToMemCpy@PAUUndoReveal@ShroudManagerImpl@@PAU12@@_STL@@YA?AU?$_OKToMemCpy@PAUUndoReveal@ShroudManagerImpl@@PAU12@@0@PAPAUUndoReveal@ShroudManagerImpl@@0@Z`
- 0x008F9220: old name `?dup_008f9220@@YAXXZ`, new name `??$__copy_ptrs@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00ABU__true_type@0@@Z`
- 0x008F9250: old name `?dup_008f9250@@YAXXZ`, new name `??$__copy_backward_ptrs@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00ABU__true_type@0@@Z`
- 0x008F9280: old name `?value@Rva008F9280False@@QBE_NXZ`, new name `??$_IsOKToMemCpy@PAU?$pair@II@_STL@@PAU12@@_STL@@YA?AU?$_OKToMemCpy@PAU?$pair@II@_STL@@PAU12@@0@PAPAU?$pair@II@0@0@Z`
- 0x008F9290: old name `?dup_008f9290@@YAXXZ`, new name `??$__copy_ptrs@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00ABU__true_type@0@@Z`
- 0x008F92C0: old name `?dup_008f92c0@@YAXXZ`, new name `??$__copy_backward_ptrs@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00ABU__true_type@0@@Z`
- 0x008F92F0: old name `??0Rva008F92F0Table@@QAE@XZ`, new name `??0ShroudManagerImpl008FBA40Element@@QAE@XZ`
- 0x008F9330: old name `?Rva008F9330Empty@@YAXXZ`, new name `??1ShroudManagerImpl008FBA40Element@@QAE@XZ`
- 0x008F9340: old name `?get@Rva008F9340@@QBEIII@Z`, new name `?GetValue@ShroudManagerCell@@QBEIHH@Z` (worldbuilder.exe)
- 0x008F9360: old name `?bfmeGoDMC@BfmeThingDMC@@QAEPAXE@Z`, new name `??_EShroudManagerImpl008FBA40Element@@QAEPAXI@Z`
- 0x008F93B0: old name `?bfmeStepsEU@BfmeHostEU@@QAEHPBVBfmeShapeEU@@@Z`, new name `?CalcMaxCOIForGeometryNoSmall@ShroudManagerImpl@@QAEHPBVGeometryShape@@@Z` (worldbuilder.exe)
- 0x008F94E0: old name `?getShroudStatusForPlayer@ShroudManagerImpl@@QBE?AW4CellShroudStatus@@HHH@Z`, new name `?GetShroudStatusForPlayer@ShroudManagerImpl@@QBE?AW4CellShroudStatus@@HHH@Z` (worldbuilder.exe)
- 0x008F9550: old name `?bfmeCheckFD@Gen_008F7CD0@@QAEHHPBUBfmePointFD@@@Z`, new name `?GetShroudStatusForPlayer@ShroudManagerImpl@@QBE?AW4CellShroudStatus@@HPBUCoord3D@@@Z` (worldbuilder.exe)
- 0x008F96B0: old name `?bfmeUpdateVRA@BfmeShroudVRA@@QAEDHHH@Z`, new name `?HLine@Rva008F96B0AddLookerHelper@?A0x91d07fba@@QAE_NHHH@Z`
- 0x008F9720: old name `?bfmeUpdateVRB@BfmeShroudVRB@@QAEDHHH@Z`, new name `?HLine@Rva008F9720RemoveLookerHelper@?A0x91d07fba@@QAE_NHHH@Z`
- 0x008F9790: old name `?bfmeUpdateVRC@BfmeShroudVRC@@QAEDHHH@Z`, new name `?HLine@Rva008F9790ChangeValueHelper@?A0x91d07fba@@QAE_NHHH@Z`
- 0x008F9810: old name `?bfmeBestCellPoint@Rva008F9810Owner@@QBEXIHPAUBfmePointFD3@@@Z`, new name `?GetMostValuableLocation@ShroudManagerImpl@@QBEXIHPAUCoord3D@@@Z` (worldbuilder.exe)
- 0x008F9920: old name `?bfmeCellSum@Gen_008F7CD0@@QBEHPBUBfmePointFD@@HI@Z`, new name `?GetValue@ShroudManagerImpl@@QBEHPBUCoord3D@@HI@Z` (worldbuilder.exe)
- 0x008F99B0: old name `?get@Rva008F99B0DwordField@@QBEHXZ`, new name `?front@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAEAAUUndoReveal@ShroudManagerImpl@@XZ`
- 0x008F99C0: old name `?dup_008f99c0@@YAXXZ`, new name `?empty@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QBE_NXZ`
- 0x008F99D0: old name `?get@Rva008F99D0DwordField@@QBEHXZ`, new name `?front@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAEAAU?$pair@II@2@XZ`
- 0x008F99E0: old name `?dup_008f99e0@@YAXXZ`, new name `?empty@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QBE_NXZ`
- 0x008F99F0: old name `?Rva008F99F0Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@PAPAUUndoReveal@ShroudManagerImpl@@PAU12@V?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@XZ`
- 0x008F9A00: old name `?Rva008F9A00Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@PAIIV?$allocator@I@_STL@@@_STL@@QAE@XZ`
- 0x008F9A10: old name `?dup_008f9a10@@YAXXZ`, new name `??0?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@XZ`
- 0x008F9A20: old name `??0?$_STLP_alloc_proxy@PAPAPAVMapObject@@PAPAV1@V?$allocator@PAPAVMapObject@@@_STL@@@_STL@@QAE@ABV?$allocator@PAPAVMapObject@@@1@PAPAPAVMapObject@@@Z`, new name `??0?$_STLP_alloc_proxy@PAPAUUndoReveal@ShroudManagerImpl@@PAU12@V?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@PAUUndoReveal@ShroudManagerImpl@@@1@PAPAUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008F9A30: old name `??0?$_STLP_alloc_proxy@IPAVMapObject@@V?$allocator@PAVMapObject@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVMapObject@@@1@I@Z`, new name `??0?$_STLP_alloc_proxy@IUUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@UUndoReveal@ShroudManagerImpl@@@1@I@Z`
- 0x008F9A40: old name `?dup_008f9a40@@YAXXZ`, new name `??0?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@QAE@XZ`
- 0x008F9A50: old name `?m@Gen_008f9a50@@QAEPAXHH@Z`, new name `??0?$_STLP_alloc_proxy@PAPAU?$pair@II@_STL@@PAU12@V?$allocator@PAU?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@PAU?$pair@II@_STL@@@1@PAPAU?$pair@II@1@@Z`
- 0x008F9A60: old name `?m@Gen_008f9a60@@QAEPAXHH@Z`, new name `??0?$_STLP_alloc_proxy@IU?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$pair@II@_STL@@@1@I@Z`
- 0x008F9A70: old name `?processShroudRevealCircle008F9A70@@YA_NHHHPAVShroudManagerImpl@@H@Z`, new name `??$FillCircle@VRva008F96B0AddLookerHelper@?A0x91d07fba@@@@YA_NHHHVRva008F96B0AddLookerHelper@?A0x91d07fba@@@Z`
- 0x008F9B10: old name `?processShroudRevealCircle008F9B10@@YA_NHHHPAVShroudManagerImpl@@H@Z`, new name `??$FillCircle@VRva008F9720RemoveLookerHelper@?A0x91d07fba@@@@YA_NHHHVRva008F9720RemoveLookerHelper@?A0x91d07fba@@@Z`
- 0x008F9BB0: old name `?bfmeCallXO@@YA_NHHHUBfmeArgXO@@@Z`, new name `??$FillCircle@VRva008F9790ChangeValueHelper@?A0x91d07fba@@@@YA_NHHHVRva008F9790ChangeValueHelper@?A0x91d07fba@@@Z`
- 0x008F9C50: old name `?dup_008f9c50@@YAXXZ`, new name `??$make_pair@II@_STL@@YA?AU?$pair@II@0@ABI0@Z`
- 0x008F9C70: old name `tg_008f9c70`, new name `??$_Construct@U?$pair@II@_STL@@U12@@_STL@@YAXPAU?$pair@II@0@ABU10@@Z`
- 0x008F9C90: old name `?allocate@?$allocator@URva008F9C90Elem20@@@_STL@@QAEPAURva008F9C90Elem20@@IPBX@Z`, new name `?allocate@?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@QAEPAUUndoReveal@ShroudManagerImpl@@IPBX@Z`
- 0x008F9CD0: old name `?deallocate@?$allocator@URva008F9C90Elem20@@@_STL@@QAEXPAURva008F9C90Elem20@@I@Z`, new name `?deallocate@?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@QAEXPAUUndoReveal@ShroudManagerImpl@@I@Z`
- 0x008F9D10: old name `?allocate@?$allocator@URva008F9D10Element@@@_STL@@QAEPAURva008F9D10Element@@IPBX@Z`, new name `?allocate@?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@QAEPAPAUUndoReveal@ShroudManagerImpl@@IPBX@Z`
- 0x008F9D40: old name `?deallocate@?$allocator@H@_STL@@QAEXPAHI@Z`, new name `?deallocate@?$allocator@PAUUndoReveal@ShroudManagerImpl@@@_STL@@QAEXPAPAUUndoReveal@ShroudManagerImpl@@I@Z`
- 0x008F9D70: old name `?allocate@?$allocator@URva008F9D70Element@@@_STL@@QAEPAURva008F9D70Element@@IPBX@Z`, new name `?allocate@?$allocator@U?$pair@II@_STL@@@_STL@@QAEPAU?$pair@II@2@IPBX@Z`
- 0x008F9DA0: old name `?deallocate@?$allocator@N@_STL@@QAEXPANI@Z`, new name `?deallocate@?$allocator@U?$pair@II@_STL@@@_STL@@QAEXPAU?$pair@II@2@I@Z`
- 0x008F9DD0: old name `?allocate@?$allocator@URva008F9DD0Element@@@_STL@@QAEPAURva008F9DD0Element@@IPBX@Z`, new name `?allocate@?$allocator@PAU?$pair@II@_STL@@@_STL@@QAEPAPAU?$pair@II@2@IPBX@Z`
- 0x008F9E00: old name `?deallocate@?$allocator@URva008F9E00Element@@@_STL@@QAEXPAURva008F9E00Element@@I@Z`, new name `?deallocate@?$allocator@PAU?$pair@II@_STL@@@_STL@@QAEXPAPAU?$pair@II@2@I@Z`
- 0x008F9E30: old name `?_M_create_nodes@?$_Deque_base@PAVMapObject@@V?$allocator@PAVMapObject@@@_STL@@@_STL@@IAEXPAPAPAVMapObject@@0@Z`, new name `?_M_create_nodes@?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXPAPAUUndoReveal@ShroudManagerImpl@@0@Z`
- 0x008F9E60: old name `tg_008f9e60`, new name `?_M_destroy_nodes@?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXPAPAUUndoReveal@ShroudManagerImpl@@0@Z`
- 0x008F9E90: old name `?create@Rva008F9E90DequeNodes@@QAEXPAPAX0@Z`, new name `?_M_create_nodes@?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXPAPAU?$pair@II@2@0@Z`
- 0x008F9EC0: old name `tg_008f9ec0`, new name `?_M_destroy_nodes@?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXPAPAU?$pair@II@2@0@Z`
- 0x008F9EF0: old name `?dup_008f9ef0@@YAXXZ`, new name `??E?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAEAAU01@XZ`
- 0x008F9F20: old name `?advance@Rva008F9F20DequeCursor@@QAEAAV1@XZ`, new name `??E?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@QAEAAU01@XZ`
- 0x008F9F50: old name `?dup_008f9f50@@YAXXZ`, new name `??$__copy_aux@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00ABU__true_type@0@@Z`
- 0x008F9F80: old name `?dup_008f9f80@@YAXXZ`, new name `??$__copy_backward_aux@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00ABU__true_type@0@@Z`
- 0x008F9FB0: old name `?dup_008f9fb0@@YAXXZ`, new name `??$__copy_aux@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00ABU__true_type@0@@Z`
- 0x008F9FE0: old name `?dup_008f9fe0@@YAXXZ`, new name `??$__copy_backward_aux@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00ABU__true_type@0@@Z`
- 0x008FA010: old name `?doShroudReveal@ShroudManagerImpl@@QAEXHHHI@Z`, new name `?DoShroudReveal@ShroudManagerImpl@@QAEXHHHI@Z` (worldbuilder.exe)
- 0x008FA040: old name `?undoShroudReveal@ShroudManagerImpl@@QAEXHHHI@Z`, new name `?UndoShroudReveal@ShroudManagerImpl@@QAEXHHHI@Z` (worldbuilder.exe)
- 0x008FA070: old name `?bfmeSendXO@BfmeOwnerXO@@QAEXPAX0HH0I@Z`, new name `?ChangeValue@ShroudManagerImpl@@QAEXHHHHHI@Z` (worldbuilder.exe)
- 0x008FA0D0: old name `tg_008fa0d0`, new name `?_M_pop_front_aux@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXXZ`
- 0x008FA100: old name `??1?$_Deque_base@UGen_t_008fa100_p12cd@@V?$allocator@UGen_t_008fa100_p12cd@@@_STL@@@_STL@@QAE@XZ`, new name `??1?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@XZ`
- 0x008FA150: old name `?initialize@Rva008FA150Owner@@QAEXI@Z`, new name `?_M_initialize_map@?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXI@Z`
- 0x008FA220: old name `tg_008fa220`, new name `?_M_pop_front_aux@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXXZ`
- 0x008FA260: old name `??1?$_Deque_base@UGen_t_008fa260_p12cd@@V?$allocator@UGen_t_008fa260_p12cd@@@_STL@@@_STL@@QAE@XZ`, new name `??1?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@XZ`
- 0x008FA2B0: old name `?_M_initialize_map@?$_Deque_base@URva008FA2B0Element@@V?$allocator@URva008FA2B0Element@@@_STL@@@_STL@@IAEXI@Z`, new name `?_M_initialize_map@?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXI@Z`
- 0x008FA390: old name `?dup_008fa390@@YAXXZ`, new name `??$copy@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00@Z`
- 0x008FA3C0: old name `?dup_008fa3c0@@YAXXZ`, new name `??$copy_backward@PAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@@_STL@@YAPAPAUUndoReveal@ShroudManagerImpl@@PAPAU12@00@Z`
- 0x008FA3F0: old name `?dup_008fa3f0@@YAXXZ`, new name `??$copy@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00@Z`
- 0x008FA420: old name `?dup_008fa420@@YAXXZ`, new name `??$copy_backward@PAPAU?$pair@II@_STL@@PAPAU12@@_STL@@YAPAPAU?$pair@II@0@PAPAU10@00@Z`
- 0x008FA450: old name `??$__destroy_aux@U?$_Deque_iterator@URva008FA450Elem@@U?$_Nonconst_traits@URva008FA450Elem@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@URva008FA450Elem@@U?$_Nonconst_traits@URva008FA450Elem@@@_STL@@@0@0ABU__false_type@0@@Z`, new name `??$__destroy_aux@U?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@0@0ABU__false_type@0@@Z`
- 0x008FA480: old name `tg_008fa480`, new name `??$__destroy_aux@U?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@@_STL@@YAXU?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@0@0ABU__false_type@0@@Z`
- 0x008FA4B0: old name `?getCDECount@BfmeOwnerCDE@@QAEHPAX@Z`, new name `?Rva008FA4B0CalcMaxCOIForGeometry@ShroudManagerImpl@@QAEHPAVShroudObjectClient@@@Z`
- 0x008FA850: old name `?rva008fa850@BfmeOwnerCDE@@QAEXPAX@Z`, new name `?RegisterObject@ShroudManagerImpl@@QAEXPAVShroudObjectClient@@@Z` (worldbuilder.exe)
- 0x008FA900: old name `?bfmeAdvance@Gen_008FA900@@QAEXXZ`, new name `?pop_front@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAEXXZ`
- 0x008FA950: old name `tg_008fa950`, new name `?pop_front@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAEXXZ`
- 0x008FA9A0: old name `??0?$_Deque_base@URva008FA2B0Element@@V?$allocator@URva008FA2B0Element@@@_STL@@@_STL@@QAE@ABV?$allocator@URva008FA2B0Element@@@1@I@Z`, new name `??0?$_Deque_base@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@UUndoReveal@ShroudManagerImpl@@@1@I@Z`
- 0x008FA9F0: old name `??0?$_Deque_base@PAVPartitionCell@@V?$allocator@PAVPartitionCell@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVPartitionCell@@@1@I@Z`, new name `??0?$_Deque_base@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$pair@II@_STL@@@1@I@Z`
- 0x008FAA40: old name `?_M_reallocate_map@?$deque@VPingRequest@@V?$allocator@VPingRequest@@@_STL@@@_STL@@IAEXI_N@Z`, new name `?_M_reallocate_map@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXI_N@Z`
- 0x008FABB0: old name `?dup_008fabb0@@YAXXZ`, new name `?_M_reallocate_map@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXI_N@Z`
- 0x008FAD20: old name `??$__destroy@U?$_Deque_iterator@UGen_t_008fb350_p12pod@@U?$_Nonconst_traits@UGen_t_008fb350_p12pod@@@_STL@@@_STL@@UGen_t_008fb350_p12pod@@@_STL@@YAXU?$_Deque_iterator@UGen_t_008fb350_p12pod@@U?$_Nonconst_traits@UGen_t_008fb350_p12pod@@@_STL@@@0@0PAUGen_t_008fb350_p12pod@@@Z`, new name `??$__destroy@U?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@UUndoReveal@ShroudManagerImpl@@@_STL@@YAXU?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@0@0PAUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008FAD80: old name `?rva008fad80@@YAXPAUGen_t_008fb410_p16pod@@00PAPAU1@0001@Z`, new name `??$__destroy@U?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@U?$pair@II@2@@_STL@@YAXU?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@0@0PAU?$pair@II@0@@Z`
- 0x008FAE70: old name `??0?$deque@URva008FA2B0Element@@V?$allocator@URva008FA2B0Element@@@_STL@@@_STL@@QAE@ABV?$allocator@URva008FA2B0Element@@@1@@Z`, new name `??0?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@ABV?$allocator@UUndoReveal@ShroudManagerImpl@@@1@@Z`
- 0x008FAEA0: old name `??0?$deque@PAVPartitionCell@@V?$allocator@PAVPartitionCell@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVPartitionCell@@@1@@Z`, new name `??0?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$pair@II@_STL@@@1@@Z`
- 0x008FAED0: old name `?Rva008FAED0@@YAXU?$_Deque_iterator@UGen_t_008fb350_p12pod@@U?$_Nonconst_traits@UGen_t_008fb350_p12pod@@@_STL@@@_STL@@0@Z`, new name `??$_Destroy@U?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@UUndoReveal@ShroudManagerImpl@@U?$_Nonconst_traits@UUndoReveal@ShroudManagerImpl@@@_STL@@@0@0@Z`
- 0x008FAF20: old name `?Rva008FAF20@@YAXU?$_Deque_iterator@UGen_t_008fb410_p16pod@@U?$_Nonconst_traits@UGen_t_008fb410_p16pod@@@_STL@@@_STL@@0@Z`, new name `??$_Destroy@U?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@_STL@@@_STL@@YAXU?$_Deque_iterator@U?$pair@II@_STL@@U?$_Nonconst_traits@U?$pair@II@_STL@@@2@@0@0@Z`
- 0x008FAF70: old name `?_M_reserve_map_at_back@?$deque@VPingRequest@@V?$allocator@VPingRequest@@@_STL@@@_STL@@IAEXI@Z`, new name `?_M_reserve_map_at_back@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXI@Z`
- 0x008FAFA0: old name `?_M_reserve_map_at_back@?$deque@VPSRequest@@V?$allocator@VPSRequest@@@_STL@@@_STL@@IAEXI@Z`, new name `?_M_reserve_map_at_back@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXI@Z`
- 0x008FB010: old name `?updatePlayerCells008FB010@ShroudManagerImpl@@QAEXH@Z`, new name `?UndoRevealMapForPlayerPermanently@ShroudManagerImpl@@QAEXH@Z` (worldbuilder.exe)
- 0x008FB060: old name `?updatePlayerCells008FB060@ShroudManagerImpl@@QAEXH@Z`, new name `?ShroudMapForPlayer@ShroudManagerImpl@@QAEXH@Z` (worldbuilder.exe)
- 0x008FB0B0: old name `?bfmeAccept@BfmeSinkB@@QAEXPAVBfmeFlagTarget@@@Z`, new name `?Rva008FB0B0DoXfer@ShroudManagerImpl@@QAEXAAVXfer@@@Z`
- 0x008FB350: old name `??1?$deque@UGen_t_008fb350_p12pod@@V?$allocator@UGen_t_008fb350_p12pod@@@_STL@@@_STL@@QAE@XZ`, new name `??1?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAE@XZ`
- 0x008FB410: old name `??1?$deque@UGen_t_008fb410_p16pod@@V?$allocator@UGen_t_008fb410_p16pod@@@_STL@@@_STL@@QAE@XZ`, new name `??1?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAE@XZ`
- 0x008FB4D0: old name `?_M_push_back_aux_v@?$deque@UGen_t_008fb4d0_p20pod@@V?$allocator@UGen_t_008fb4d0_p20pod@@@_STL@@@_STL@@IAEXABUGen_t_008fb4d0_p20pod@@@Z`, new name `?_M_push_back_aux_v@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@IAEXABUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008FB570: old name `?_M_push_back_aux_v@?$deque@UGen_t_008fb570_p8pod@@V?$allocator@UGen_t_008fb570_p8pod@@@_STL@@@_STL@@IAEXABUGen_t_008fb570_p8pod@@@Z`, new name `?_M_push_back_aux_v@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@IAEXABU?$pair@II@2@@Z`
- 0x008FB5F0: old name `?configure@ShroudManagerImpl@@QAEXURegion3D@@M@Z`, new name `?_ReallocCells@ShroudManagerImpl@@AAEXURegionByValue@@M@Z` (worldbuilder.exe)
- 0x008FBAD0: old name `?setRegion@ShroudManagerImpl@@QAEXPBURegion3D@@M@Z`, new name `?SetExtents@ShroudManagerImpl@@QAEXABURegion3D@@M@Z` (worldbuilder.exe)
- 0x008FBB50: old name `?reset@ShroudManagerImpl@@QAEXXZ`, new name `?Reset@ShroudManagerImpl@@QAEXXZ` (worldbuilder.exe)
- 0x008FBC30: old name `?push_back@?$deque@UGen_t_008fb4d0_p20pod@@V?$allocator@UGen_t_008fb4d0_p20pod@@@_STL@@@_STL@@QAEXABUGen_t_008fb4d0_p20pod@@@Z`, new name `?push_back@?$deque@UUndoReveal@ShroudManagerImpl@@V?$allocator@UUndoReveal@ShroudManagerImpl@@@_STL@@@_STL@@QAEXABUUndoReveal@ShroudManagerImpl@@@Z`
- 0x008FBC70: old name `?push_back@?$deque@UGen_t_008fbc70_p8cd@@V?$allocator@UGen_t_008fbc70_p8cd@@@_STL@@@_STL@@QAEXABUGen_t_008fbc70_p8cd@@@Z`, new name `?push_back@?$deque@U?$pair@II@_STL@@V?$allocator@U?$pair@II@_STL@@@2@@_STL@@QAEXABU?$pair@II@2@@Z`
- 0x008FBCB0: old name `?append@Rva008FBCB0P20Queue@@QAEXHHHH@Z`, new name `?QueueUndoShroudReveal@ShroudManagerImpl@@QAEXHHHI@Z` (worldbuilder.exe)
- 0x008FBD00: old name `?rva008FBD00@ShroudManagerImpl008FBA40@@QAE_NPBUCoord3D@@IW4ValueOrThreat@@HPAU2@@Z`, new name `?GetNearestGroupWithValue@ShroudManagerImpl@@QBE_NPBUCoord3D@@IHHPAU2@@Z` (worldbuilder.exe)
- 0x008FC1F0: old name `?adjustPlayerCounter008FC1F0@ShroudManagerImpl008FBA40Element@@QAEXHHH@Z`, new name `?ChangeValue@ShroudManagerCell@@QAEXHHH@Z` (worldbuilder.exe)
- 0x008FC230: old name `?get@Rva008FC230DwordField@@QBEHXZ`, new name `?GetNext@ShroudManagerCOI@@QBEPAV1@XZ`
- 0x008FC240: old name `?get@Rva008FC240DwordField@@QBEHXZ`, new name `?GetObject@ShroudManagerCOI@@QBEPAVData@ShroudManager@@XZ`
- 0x008FC250: old name `?dispatch@Rva008FC250CellDispatch@@QAEXIIH@Z`, new name `?Rva008FC250NotifyCell@ShroudManagerImpl@@QAEXHHPAVShroudManagerCell@@@Z`
- 0x008FC290: old name `?bfmeGoHL@BfmeThingHL@@QAEXPAVBfmeTargetHL@@@Z`, new name `?Rva008FC290DoXfer@ShroudManagerCell@@QAEXAAVXfer@@@Z`
- 0x008FC2D0: old name `?clear@Rva008FC2D0CellReset@@QAEXI@Z`, new name `?InvalidateShroudedStatusForAllCOIs@ShroudManagerCell@@QAEXH@Z` (worldbuilder.exe)
- 0x008FC300: old name `?updatePlayerCells008FC300@ShroudManagerImpl008FBA40Element@@QAEXPAVShroudManagerImpl@@H@Z`, new name `?AddLooker@ShroudManagerCell@@QAEXPAVShroudManagerImpl@@H@Z` (worldbuilder.exe)
- 0x008FC3B0: old name `?updatePlayerCells008FC3B0@ShroudManagerImpl008FBA40Element@@QAEXPAVShroudManagerImpl@@H@Z`, new name `?RemoveLooker@ShroudManagerCell@@QAEXPAVShroudManagerImpl@@H@Z` (worldbuilder.exe)
- 0x008FC450: old name `?updatePlayerCells008FC450@ShroudManagerImpl008FBA40Element@@QAEXPAVShroudManagerImpl@@H@Z`, new name `?ShroudIfFogged@ShroudManagerCell@@QAEXPAVShroudManagerImpl@@H@Z` (worldbuilder.exe)
