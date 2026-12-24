# 0x003E86A0: names in the banked attempt and in the landed file

The banked attempt `targets/game/reverse/attempts/0x003e86a0.cpp` wrapped each
call in a file-local helper around the thunk (`call.raw = j_XXXXXXXX`). The
helpers were called by descriptive names that no ledger row carries. The landed
file calls the functions by the names of their matched rows and existing pins:

| Attempt-local helper | ILT | Name in the ledger |
|---|---|---|
| `examineNeighbors` | 0x000127A6 | `?rva003E6EE0@Pathfinder@@...` (pin) |
| `expandLayers` | 0x0001264D | `?rva003DAE40@Pathfinder@@QAEXPAVPathfindCell@@PAVObject@@@Z` (pin) |
| `resetLists` | 0x00032B5F | `?rva003D5FC0@Pathfinder@@QAEXXZ` (pin) |
| `setAllPassable` | 0x00010FA5 | `?bfmeFillAL@BfmeGridAL@@QAEXXZ` (matched, 0x00403140) |
| `stepCell` | 0x0004A980 | `?bfmeStepE05B0@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@@Z` (pin) |
| open-list pop, written out in the attempt | - | `rva003D6490`, inlined body of the matched 0x003D6490. The attempt's `getCell` only lines up with it; the landed file still calls `Pathfinder::getCell`. |

The function itself is Zero Hour's `Pathfinder::getMoveAwayFromPath` by structure.
`tools/ilt_oracle.py check '?getMoveAwayFromPath@Pathfinder@@QAEPAVPath@@PAVObject@@0PAV2@01@Z' 0x003E86A0`
answers CONTRADICTED (p_false 5.87e-04, outside every window of the target's
slots 33312:20668-20676). So the row keeps the address-derived name
`rva003E86A0`, and the Zero Hour name stays in the file's header comment.
