# Cleanup funclets blocked on an unconverted parent: sweep of 2026-12-25

All 235 open `gen_asm` rows that are C++ unwind actions now have a matched parent, although their
log entries say `eh/missing-parent-emission` or similar. 183 landed (3,178 bytes) as
`uw_<rva>` rows bound to the parent object's label. `tools/eh_state_pins.py` proves all 183.

How it works: retail FuncInfo -> handler stub -> `push handler` in the parent, then the object's
unwind map at the same state gives the `$L` label. `find_funclet_parents.py.txt` and
`bind_funclet_labels.py.txt` do both steps; `tools/add_match_batch.py` lands them. Rerun them after
more parents match.

## Left (52 rows, 868 bytes)

One (0x00C0C07E, SlowDeathBehaviorModuleData) has unwind tables that differ from the parent.
The rest bind to a label, but its call goes to a name with no address. Retail's callee already has a
matched row under another name, so a second pin would be refused. Make the parent's class use that
owner instead (for `operator delete`, inherit it rather than forward to it), then rerun.

| Funclet | Size | Parent file | Call in our object | Retail callee and its row |
|---|---|---|---|---|
| 0x00BF9CF0 | 25 | `AsciiStringFloatMapSubscript.cpp` | `??1Rva000D97B0Pair@@QAE@XZ` | 0x000CEB20 `?j_000ceb20@@YAXXZ` |
| 0x00BFC306 | 11 | `UnitRevivalTrackerRevive000FAB10.cpp` | `??1Rva000F9C60WideText@@QAE@XZ` | 0x0005EEA0 `??1UnicodeString@@QAE@XZ` |
| 0x00C06B13 | 11 | `TurretAI_ctor_Thunk.cpp` | `??3TurretStateMachine@@SAXPAX@Z` | 0x00881EB0 `??3@YAXPAX@Z` |
| 0x00C09620 | 8 | `ObjectConstructor.cpp` | `??1ModuleInterface@@UAE@XZ` | 0x00256C60 `?dup_00256c60@@YAXXZ` |
| 0x00C09C79 | 11 | `Rva001D88C0NuggetReallyCreate.cpp` | `??1?$allocator@PAVObject@@@_STL@@QAE@XZ` | 0x000C9DA0 `?m@Gen_000c9da0@@QAEXXZ` |
| 0x00C0BBE0 | 31 | `ReplenishUnitsBehavior_update.cpp` | `??1Rva001DCBB0Filter@@UAE@XZ` | 0x00149F10 `?m@Gen_00149f10@@QAEXXZ` |
| 0x00C0BBFF | 34 | `ReplenishUnitsBehavior_update.cpp` | `??1Rva0025ED50ObjectFilter@@UAE@XZ` | 0x000EC7D0 `?m@Gen_000ec7d0@@QAEXXZ` |
| 0x00C0BC21 | 31 | `ReplenishUnitsBehavior_update.cpp` | `??1Rva0025ED50RootFilter@@UAE@XZ` | 0x000C3E80 `?m@Gen_000c3e80@@QAEXXZ` |
| 0x00C0BC40 | 31 | `ReplenishUnitsBehavior_update.cpp` | `??1PartitionFilterRelationship@@UAE@XZ` | 0x000EC7A0 `?m@Gen_000ec7a0@@QAEXXZ` |
| 0x00C25300 | 25 | `WindowManager_setAptText.cpp` | `??1AptTextRecord@@QAE@XZ` | 0x004671F0 `??1Rva004671F0MultiTailDtor@@UAE@XZ` |
| 0x00C486C8 | 25 | `AudioManagerNewAudioEventInfo.cpp` | `??1AudioEventInfoRef@@QAE@XZ` | 0x000AFAC0 `?dup_000afac0@@YAXXZ` |
| 0x00C4A800 | 25 | `HeightMapRender.cpp` | `??1TextureHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C4A819 | 25 | `HeightMapRender.cpp` | `??1TextureHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C4D2B0 | 11 | `W3DTerrainBackgroundDoPartialUpdate.cpp` | `??1BfmeDX8ScopedLock@@QAE@XZ` | 0x0007BCE0 `?j_0007bce0@@YAXXZ` |
| 0x00C56F60 | 15 | `Apt.cpp` | `??3Gen_008A3070@@SAXPAXI@Z` | 0x008917F0 `?ji_008917f0@@YAXXZ` |
| 0x00C56F6F | 15 | `Apt.cpp` | `??3Gen_008A3070@@SAXPAXI@Z` | 0x008917F0 `?ji_008917f0@@YAXXZ` |
| 0x00C56F7E | 15 | `Apt.cpp` | `??3Rva008947A0Owner@@SAXPAXI@Z` | 0x00891700 `?ji_00891700@@YAXXZ` |
| 0x00C56F8D | 15 | `Apt.cpp` | `??3Gen_uw_00893e70@@SAXPAXI@Z` | 0x00891750 `?ji_00891750@@YAXXZ` |
| 0x00C56F9C | 18 | `Apt.cpp` | `??3BfmeThingUEW@@SAXPAXI@Z` | 0x00891690 `?ji_00891690@@YAXXZ` |
| 0x00C57317 | 15 | `AptLinkerLoad00896AF0.cpp` | `??3Gen_00895670@@SAXPAXI@Z` | 0x00894D50 `?ji_00894d50@@YAXXZ` |
| 0x00C5732E | 15 | `AptLinkerLoad00896AF0.cpp` | `??3Gen_00895670@@SAXPAXI@Z` | 0x00894D50 `?ji_00894d50@@YAXXZ` |
| 0x00C58780 | 15 | `BfmeNodeDXAssociateClass.cpp` | `??3Rva89ACB0Holder@@SAXPAXI@Z` | 0x00897590 `??3Rva00897590HeaderedDelete@@SAXPAXI@Z` |
| 0x00C587DB | 15 | `Rva008B0B00CopyRecord.cpp` | `??3Rva008B0170@@SAXPAXI@Z` | 0x008AB870 `??3Rva008AB870HeaderedDelete@@SAXPAXI@Z` |
| 0x00C5881B | 15 | `Rva008B0B00CopyRecord.cpp` | `??3Rva008B0170@@SAXPAXI@Z` | 0x008AB870 `??3Rva008AB870HeaderedDelete@@SAXPAXI@Z` |
| 0x00C58AAF | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008D5750Object@@SAXPAXI@Z` | 0x008B2B70 `?Rva008B2B70@@YAXPAD0@Z` |
| 0x00C58AD5 | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B9C90HeaderedDeleting@@SAXPAXI@Z` | 0x008A9120 `??3Rva008A9120HeaderedDelete@@SAXPAXI@Z` |
| 0x00C58AE4 | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C58B02 | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C58B2F | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C58B3E | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C58B6B | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C58B7A | 15 | `Rva008B2F50PropertyLookup.cpp` | `??3Rva008B2EF0@@SAXPAXI@Z` | 0x008B2B10 `?Rva008B2B10@@YAXPAD0@Z` |
| 0x00C5A270 | 15 | `Rva008CDE50MemberLookup.cpp` | `??3Rva008A9B00@@SAXPAX@Z` | 0x00891A80 `?ji_00891a80@@YAXXZ` |
| 0x00C5A520 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva008B5880@@SAXPAXI@Z` | 0x008C4680 `?Rva008C4680@@YAXPAD0@Z` |
| 0x00C5A52F | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva008B9C90HeaderedDeleting@@SAXPAXI@Z` | 0x008A9120 `??3Rva008A9120HeaderedDelete@@SAXPAXI@Z` |
| 0x00C5A555 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva8CB6D0Derived@@SAXPAXI@Z` | 0x008A3160 `??3Rva008A3160HeaderedDelete@@SAXPAXI@Z` |
| 0x00C5A564 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva8CB8C0Bounds@@SAXPAXI@Z` | 0x008C4620 `?Rva008C4620@@YAXPAD0@Z` |
| 0x00C5A582 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva008B4630@@SAXPAXI@Z` | 0x008C46E0 `?Rva008C46E0@@YAXPAD0@Z` |
| 0x00C5A591 | 15 | `Rva008D0080CreateObject.cpp` | `??3BfmeThingTB@@SAXPAXI@Z` | 0x008C4740 `?Rva008C4740@@YAXPAD0@Z` |
| 0x00C5A5A0 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva008B38D0@@SAXPAXI@Z` | 0x008C47A0 `?Rva008C47A0@@YAXPAD0@Z` |
| 0x00C5A5AF | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva008B38D0@@SAXPAXI@Z` | 0x008C47A0 `?Rva008C47A0@@YAXPAD0@Z` |
| 0x00C5A5BE | 15 | `Rva008D0080CreateObject.cpp` | `??3BfmeThingTG@@SAXPAXI@Z` | 0x008C4800 `?Rva008C4800@@YAXPAD0@Z` |
| 0x00C5A5D5 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva8CBB80Derived@@SAXPAXI@Z` | 0x008C4860 `?Rva008C4860@@YAXPAD0@Z` |
| 0x00C5A5E4 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva8CBB80Derived@@SAXPAXI@Z` | 0x008C4860 `?Rva008C4860@@YAXPAD0@Z` |
| 0x00C5A5F3 | 15 | `Rva008D0080CreateObject.cpp` | `??3Rva00899F00Base@@SAXPAXI@Z` | 0x008A3160 `??3Rva008A3160HeaderedDelete@@SAXPAXI@Z` |
| 0x00C5A70F | 15 | `Rva008D1CA0LinkHolders.cpp` | `??3@YAXPAX@Z` | 0x00897590 `??3Rva00897590HeaderedDelete@@SAXPAXI@Z` |
| 0x00C5FDFE | 8 | `part_buf.cpp` | `??1RefCountedHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C5FE11 | 8 | `part_buf.cpp` | `??1RefCountedHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C5FE2F | 8 | `part_buf.cpp` | `??1RefCountedHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C5FE55 | 8 | `part_buf.cpp` | `??1RefCountedHandle@@QAE@XZ` | 0x0005CC00 `??1BfmeHandleCX@@QAE@XZ` |
| 0x00C61F28 | 25 | `BfmeResultSourceA.cpp` | `??1BfmeResultA@@QAE@XZ` | 0x000C5FC0 `?bfmeGoCAD@BfmeThingCAD@@QAEXXZ` |

## 0x0015AB50 AIGroup::prepFollow

`0015ab50-shape-0942.cpp.txt` raises instruction shape from 0.923 to 0.942 (2409 of 2425 bytes, frame
0x1538 against 0x1540). What helped: `pos.x` assigned before `pos.y`, the locomotor kind and the
template's +0x440 value read into locals first, and the final position added in place. Still open:
`inc [mem]` for the unread counter, the record's count read through the frame, the projection's x87
order, and the pairwise-swap cost expression (120 orders and 4 groupings tried without effect).
