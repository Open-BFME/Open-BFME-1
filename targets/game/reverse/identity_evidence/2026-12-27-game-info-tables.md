# GameInfo tables

Each row is the function the named slot reaches through one thunk.
tools/ilt_oracle.py CONFIRMS every new name exactly.

| RVA | New name | Old name | Slot |
|---|---|---|---|
| 0x00075CC0 | ?asLANGameInfo@GameInfo@@UAEPAVLANGameInfo@@XZ | ?get@Rva00075CC0Null@@QAEPAXXZ | slot 0 of the GameInfo table 0x01102F7C |
| 0x00075CD0 | ?asGameSpyStagingRoom@GameInfo@@UAEPAVGameSpyStagingRoom@@XZ | ?get@Rva00075CD0Null@@QAEPAXXZ | slot 1 of the GameInfo table 0x01102F7C |
| 0x0061E980 | ?amIHost@GameInfo@@UBE_NXZ | ?matches@Rva0061E980Obj@@QBE_NXZ | slot 4 of the GameInfo table 0x01102F7C |
| 0x0061E920 | ?getLocalSlotNum@GameInfo@@UBEHXZ | ?bfmeFindSlot@Gen_0061E920@@QBEHXZ | slot 5 of the GameInfo table 0x01102F7C |
| 0x0061F010 | ?isSkirmish@GameInfo@@UAE_NXZ | ?isSkirmish@GameInfo@@QAE_NXZ | slot 10 of the GameInfo table 0x01102F7C |
| 0x0061EAE0 | ?isMultiPlayer@GameInfo@@UAE_NXZ | ?isMultiPlayer@GameInfo@@QAE_NXZ | slot 11 of the GameInfo table 0x01102F7C |
| 0x0061EB40 | ?isSandbox@GameInfo@@UAE_NXZ | ?allPlayersSameTeam@GameInfo@@QBE_NXZ | slot 12 of the GameInfo table 0x01102F7C |
| 0x00098F40 | ?isSinglePlayerSkirmish@GameInfo@@UAE_NXZ | ?get@Rva00098F40False@@SA_NXZ | slot 13 of the GameInfo table 0x01102F7C |
| 0x00075D00 | ?isSkirmish@SkirmishGameInfo@@UAE_NXZ | ?m@Gen_00075d00@@QAE_NXZ | slot 10 of the SkirmishGameInfo table 0x01075E90 |
| 0x00075D10 | ?isMultiPlayer@SkirmishGameInfo@@UAE_NXZ | ?get@Rva00075D10False@@QAEEXZ | slot 11 of the SkirmishGameInfo table 0x01075E90 |
| 0x00075D20 | ?isSinglePlayerSkirmish@SkirmishGameInfo@@UAE_NXZ | ?get@Rva00075D20False@@QAEEXZ | slot 13 of the SkirmishGameInfo table 0x01075E90 |
| 0x0068EA60 | ?asLANGameInfo@LANGameInfo@@UAEPAV1@XZ | ?self@Rva0068EA60Self@@QBEPAV1@XZ | slot 0 of the LANGameInfo table 0x0111B8AC |
| 0x0068D440 | ?getLocalSlotNum@LANGameInfo@@UBEHXZ | ?bfmeFindJV@BfmeOwnerJV@@QAEHXZ | slot 5 of the LANGameInfo table 0x0111B8AC |
| 0x004FA680 | ?asGameSpyStagingRoom@GameSpyStagingRoom@@UAEPAV1@XZ | ?get@Rva004FA680Self@@QBEPAXXZ | slot 1 of the GameSpyStagingRoom table 0x01102FE0 |
| 0x00637D20 | ?init@GameSpyStagingRoom@@UAEXXZ | ?reset@GameSpyStagingRoom@@UAEXXZ | slot 14 of the GameSpyStagingRoom table 0x01102FE0 |

All six GameInfo tables have fourteen slots and no destructor; GameSpyStagingRoom
adds init as slot 14. The body at 0x00637D20 was filed as
GameSpyStagingRoom::reset, which the thunk table contradicts; slot 2 of that
table reaches GameInfo::reset.

SinglePlayerSkirmishGameInfo overrides slots 10 to 13 (0x006197D0, 0x006197E0,
0x006197F0, 0x00619800) and the three Snapshot slots (0x00619810, 0x00619820,
0x0061FDA0). The slots fix the member names, but the thunk table contradicts the
class spelling, which comes from the snapshot name only. The sources define the
slots under that spelling; the rows keep other names and carry the
emitted one as object-symbol.
