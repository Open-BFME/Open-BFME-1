# 0x00C9C004 BuildListInfo's four-slot Snapshot table

Corrected names, all now emitted by
game/GameEngine/Source/GameLogic/Map/BuildListInfoDestructors.cpp:

| RVA | was | now |
|---|---|---|
| 0x00192A90 | `?xfer@BuildListInfo@@MAEXPAVXfer@@@Z` | `?DoXfer@BuildListInfo@@MAEXAAVXfer@@@Z` |
| 0x00193EC0 | `?loadPostProcess@BuildListInfo@@MAEXXZ` | `?LoadPostProcess@BuildListInfo@@MAEXXZ` |
| 0x00193ED0 | `?name@Rva00193ED0Named@@QBEPBDXZ` | `?GetSnapshotName@BuildListInfo@@MAEPBDXZ` |

BFME 1 target evidence:
- The matched constructor 0x00194210 installs the table at 0x00C9C004. Its four
  slots go through ILTs 0x0000C540, 0x0003E4A0, 0x0003FEB8 and 0x00023A83 to
  0x00195550 (scalar deleting destructor), 0x00193EC0, 0x00193ED0 and 0x00192A90.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for each of the three new
  names and for `??_GBuildListInfo@@UAEPAXI@Z`. It returns CONTRADICTED for the two
  Zero Hour spellings that the rows carried.
- 0x00193ED0 returns the literal "BuildListInfo".
- 0x00192A90 dispatches through retail's Xfer slots (0x28 version, 0x68 string,
  0x60 Coord3D, 0x50 Coord2D, 0x6C real, 0x74/0x78 integers, 0x8C bool) over the
  class's own members at +0x04 to +0x88.

`Common/System/snapshot.h` already declares the base with these three names in
this slot order. Zero Hour's BuildListInfo (GameLogic/SidesList.h) supplies the
member names; the constructor's stores fix their offsets.
