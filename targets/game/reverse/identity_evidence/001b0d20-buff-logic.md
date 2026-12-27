# BuffLogic and W3DBuffLogic, formerly rowed under other classes

0x001B0D20 stores the tables 0x0109C89C (at +0) and 0x0109C8B0 (at +4) over an
inlined Snapshot and a SubsystemInterface built at +4. Slot 2 of the first table
is the getter 0x001B0D90, which returns "BuffLogic". The derived constructor
0x006BC530 stores 0x0111CF68 and 0x0111CF3C; its getter 0x006BC550 returns
"W3DBuffLogic". GameLogic::init registers the object the factory 0x006BAE20
allocates as "TheBuffLogic".

tools/ilt_oracle.py CONFIRMS every new name below exactly and CONTRADICTS the
spellings loadPostProcess and a const GetSnapshotName. It contradicts
??_GW3DBuffLogic@@UAEPAXI@Z at 0x006BC5D0, so that body keeps its generated row.

dir32_addresses.csv records the four tables under GODupBase and Gen_006BC530, and
dir32_record.py cannot retire a record for a primary table with a named base (its
slot 0 is a weak ??_E, which data_rows.py refuses). The source therefore spells
BuffLogic as GODupBase and W3DBuffLogic as Gen_006BC530; each row names the real
function and gives the compiled symbol in object-symbol=.

| RVA | Name | Former name | Source of the name |
|---|---|---|---|
| 0x001B0D20 | ??0BuffLogic@@QAE@XZ | ??0GODupBase@@QAE@XZ | installs both tables |
| 0x001B0DB0 | ??1BuffLogic@@UAE@XZ | ??1Upgrade@@MAE@XZ, ??1ExperienceTracker@@MAE@XZ, ??1Module@@MAE@XZ, ??1RadarObject@@MAE@XZ, ??1SightingInfo@@MAE@XZ, ??1TintEnvelope@@MAE@XZ, ??1WorkOrder@@MAE@XZ | restores both tables |
| 0x001B0E60 | ??_GBuffLogic@@UAEPAXI@Z | ??_GUpgrade@@MAEPAXI@Z, ??_GExperienceTracker@@MAEPAXI@Z, ??_GRadarObject@@MAEPAXI@Z, ??_GSightingInfo@@MAEPAXI@Z, ??_GTintEnvelope@@MAEPAXI@Z, ??_GWorkOrder@@MAEPAXI@Z | slot 0 of 0x0109C89C |
| 0x001B0D10 | ?LoadPostProcess@BuffLogic@@MAEXXZ | ?m@Gen_001b0d10@@QAEXXZ | slot 1 of 0x0109C89C |
| 0x001B0D90 | ?GetSnapshotName@BuffLogic@@MAEPBDXZ | ?name@Rva001B0D90Named@@QBEPBDXZ | slot 2 of 0x0109C89C |
| 0x001B0E20 | ?DoXfer@BuffLogic@@MAEXAAVXfer@@@Z | ?bfmeTakeIA@BfmeThingIA@@QAEXPAVBfmeItemIA@@@Z | slot 3 of 0x0109C89C |
| 0x001B0C50 | ?init@BuffLogic@@UAEXXZ | ?m@Gen_001b0c50@@QAEXXZ | slot 1 of 0x0109C8B0 |
| 0x001B0C60 | ?reset@BuffLogic@@UAEXXZ | ?m@Gen_001b0c60@@QAEXXZ | slot 4 of 0x0109C8B0 |
| 0x001B0C70 | ?update@BuffLogic@@UAEXXZ | ?m@Gen_001b0c70@@QAEXXZ | slot 5 of 0x0109C8B0 |
| 0x006BC530 | ??0W3DBuffLogic@@QAE@XZ | dup_6bc530 | installs both tables |
| 0x006BC560 | ??1W3DBuffLogic@@UAE@XZ | ??1Rva006BC560MultiTailDtor@@UAE@XZ | restores both tables |
| 0x006BC5B0 | ?LoadPostProcess@W3DBuffLogic@@MAEXXZ | ?j_006bc5b0@@YAXXZ | slot 1 of 0x0111CF68 |
| 0x006BC550 | ?GetSnapshotName@W3DBuffLogic@@MAEPBDXZ | ?name@Rva006BC550Named@@QBEPBDXZ | slot 2 of 0x0111CF68 |
| 0x006BC600 | ?DoXfer@W3DBuffLogic@@MAEXAAVXfer@@@Z | ?invoke@Rva006BC600Caller@@QAEXPAVFlagPairTarget@@@Z | slot 3 of 0x0111CF68 |
| 0x006BC580 | ?init@W3DBuffLogic@@UAEXXZ | ?j_006bc580@@YAXXZ | slot 1 of 0x0111CF3C |
| 0x006BC590 | ?reset@W3DBuffLogic@@UAEXXZ | ?j_006bc590@@YAXXZ | slot 4 of 0x0111CF3C |
| 0x006BC5A0 | ?update@W3DBuffLogic@@UAEXXZ | ?j_006bc5a0@@YAXXZ | slot 5 of 0x0111CF3C |
| 0x006BAE20 | ?createBuffLogic@W3DGameLogic@@MAEPAVBuffLogic@@XZ | ?createBuffLogic@Rva006BAE20Factory@@QAEPAVGen_006BC530@@XZ | allocates the 0x006BC530 object |

Retail has no identical-code folding, and only BuffLogic's tables and
W3DBuffLogic's destructor reach 0x001B0DB0 and 0x001B0E60. No other class can own
them.

Every caller of 0x009A1A30 and 0x009A1A40 builds or destroys a
SubsystemInterface. The stand-in bases that Module.cpp, Drawable.cpp,
PartitionManager.cpp, LaserUpdate.cpp, ExperienceTracker.cpp,
ActiveShroudUpgrade.cpp, W3DPropDraw.cpp and ModuleFactory.cpp gave those
addresses (or 0x00887940) are Snapshot, whose constructor and destructor retail
inlines.
