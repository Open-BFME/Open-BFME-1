# Copies filed with the file and string libraries, moved to their own files

These bodies were rows of Libraries/Source/file, Libraries/Source/string or an unrelated file because
code there compiles to the same bytes. Each now compiles in the file its place in retail points to.
ea_evidence.csv names that file for the bodies on both sides (WorldBuilder and Zero Hour routes).

## TerrainRoadType's scaffold names: BridgeBehavior.cpp

BridgeBehavior::createScaffolding (0x001F3F10, matched) calls 0x001F28B0 through ILT 0x00006064 and
0x001F28E0 through ILT 0x000280BF, and names them as Zero Hour does. Zero Hour's TerrainRoads.h
defines both inline; they return the strings at +0x20 and +0x24. BridgeBehavior.cpp emits both from that
header once it uses BFME's string class.

- 0x001F28B0: old name `?dup_001f28b0@@YAXXZ`, new name `?getScaffoldObjectName@TerrainRoadType@@QAE?AVAsciiString@@XZ`
- 0x001F28E0: old name `?dup_001f28e0@@YAXXZ`, new name `?getScaffoldSupportObjectName@TerrainRoadType@@QAE?AVAsciiString@@XZ`

The unwind pieces uw_00c0ac3b and uw_00c0ac46 belong to createScaffolding. Its matched version is in
BridgeBehaviorCreateScaffoldingThunk.cpp, which emits them, so their rows follow it.

## The upgrade's effect name: ProductionUpdate.cpp

ProductionUpdate::update (0x0029E330, matched) calls 0x0029C410 on an UpgradeTemplate at 0x0029EAA3 and
0x0029EACB and gives the result to FXListStore::findFXList. Retail's field table at 0x00C88B60 names
+0x24 UpgradeFX. The field is known, the function's name is not, so it keeps its address.

- 0x0029C410: old name `?dup_0029c410@@YAXXZ`, new name `?rva0029C410@Rva0029C410@@QAE?AVAsciiString@@XZ`

## One pointer exchanged: SidesList.cpp

0x001913B0 exchanges the first pointer of two objects and has no caller. It lies between SidesList.cpp's
bodies. That file swaps a Dict, which is one pointer, inline, so Dict::swap is a lead, not a proof.

- 0x001913B0: old name `?dup_001913b0@@YAXXZ`, new name `?rva001913B0@Rva001913B0Holder@@QAEXAAV1@@Z`

## Map entries keyed by a string

pair<const AsciiString, T>'s constructor is the same 28 bytes for every four-byte T, and retail has no
call to these copies. The type is an inference from the file: which such pair its own code emits.

- InGameUI.cpp emits one, for its map of named timers, and retail's InGameUI block holds one copy.
  0x00440570: old name `?dup_00440570@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@PAVNamedTimerInfo@@@_STL@@QAE@ABVAsciiString@@ABQAVNamedTimerInfo@@@Z`
- PlayerInit.cpp, a part of Player.cpp, emits one, for a map whose value type is still named by address.
  0x000CEFF0: old name `?dup_000ceff0@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva000D6C60Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva000D6C60Mapped@@@Z`
- AudioEventInfoHash.cpp emits one, right after the pair's destructor, and holds that destructor's row
  (0x0069DEC0). Retail has the constructor 0x50 bytes after the destructor. The block is
  MilesAudioManager.cpp's, but that file is compiled without inlining here and calls AsciiString's copy
  constructor where retail calls StringBase's (0x00887B60).
  0x0069DF10: old name `?dup_0069df10@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@PAVAudioEventInfo@@@_STL@@QAE@ABVAsciiString@@ABQAVAudioEventInfo@@@Z`

## Map entries whose file is known and whose type is not

These seven are the same 28 bytes. The file follows from the named bodies on both sides in
ea_evidence.csv. No code we have in these files emits the constructor yet, so each file has a small user
of such a map, marked absent-from-retail; the real code replaces it when it is recovered. The value
types keep the address. Leads, none proven: int for 0x0034C750 (ScriptEngine's map of int),
LivingWorldSound * and an enum for 0x0060F7E0 and 0x0060F820 (pair destructors at 0x0060F780 and
0x0060F7C0).

- 0x00423530: old name `?dup_00423530@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva00423530Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva00423530Mapped@@@Z`
- 0x004737D0: old name `?dup_004737d0@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva004737D0Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva004737D0Mapped@@@Z`
- 0x005C2A40: old name `?dup_005c2a40@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva005C2A40Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva005C2A40Mapped@@@Z`
- 0x0034C750: old name `?dup_0034c750@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva0034C750Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva0034C750Mapped@@@Z`
- 0x00692030: old name `?dup_00692030@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva00692030Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva00692030Mapped@@@Z`
- 0x0060F7E0: old name `?dup_0060f7e0@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva0060F7E0Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva0060F7E0Mapped@@@Z`
- 0x0060F820: old name `?dup_0060f820@@YAXXZ`, new name `??0?$pair@$$CBVAsciiString@@W4Rva0060F820Mapped@@@_STL@@QAE@ABVAsciiString@@ABW4Rva0060F820Mapped@@@Z`
