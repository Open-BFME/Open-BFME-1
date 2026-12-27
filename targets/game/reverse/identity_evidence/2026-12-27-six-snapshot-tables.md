# Snapshot tables of six startup classes

GameState, GeometryInfo, VictorySystem, Pathfinder, SkirmishGameInfo and
TeamFactory carried Zero Hour's crc / xfer / loadPostProcess in their Snapshot
tables. Retail's order is destructor, LoadPostProcess, GetSnapshotName, DoXfer.
Each row below is what the named slot reaches, directly or through one thunk.
tools/ilt_oracle.py CONFIRMS every new name exactly except rva003F4190, which
stays address-derived: it only becomes a private virtual, as its slot requires.

| RVA | New name | Old name | Slot |
|---|---|---|---|
| 0x00111080 | ?LoadPostProcess@GameState@@MAEXXZ | ?Rva00111080NoOp@@YAXXZ | slot 1 of the GameState Snapshot table 0x010893CC |
| 0x00111090 | ?GetSnapshotName@GameState@@MAEPBDXZ | ?name@Rva00111090Named@@QBEPBDXZ | slot 2 of the GameState Snapshot table 0x010893CC |
| 0x0010D090 | ?DoXfer@GameState@@MAEXAAVXfer@@@Z | ?xfer@Rva0010D090Obj@@QAEXPAVXfer@@@Z | slot 3 of the GameState Snapshot table 0x010893CC |
| 0x000FFE10 | ?LoadPostProcess@GeometryInfo@@MAEXXZ | ?dup_000ffe10@@YAXXZ | slot 1 of the GeometryInfo Snapshot table 0x01086138 |
| 0x000FFE20 | ?GetSnapshotName@GeometryInfo@@MAEPBDXZ | ?name@Rva000FFE20Named@@QBEPBDXZ | slot 2 of the GeometryInfo Snapshot table 0x01086138 |
| 0x001DE410 | ?LoadPostProcess@VictorySystem@@UAEXXZ | ?Rva001DE410Noop@@YAXXZ | slot 1 of the VictorySystem Snapshot table 0x0109FD78 |
| 0x001DFFC0 | ?GetSnapshotName@VictorySystem@@UAEPBDXZ | ?name@Rva001DFFC0Named@@QBEPBDXZ | slot 2 of the VictorySystem Snapshot table 0x0109FD78 |
| 0x001E05F0 | ?DoXfer@VictorySystem@@MAEXAAVXfer@@@Z | ?xfer@VictorySystem@@UAEXPAVXfer@@@Z | slot 3 of the VictorySystem Snapshot table 0x0109FD78 |
| 0x003DC160 | ?LoadPostProcess@Pathfinder@@UAEXXZ | ?Rva003DC160NoOp@@YAXXZ | slot 1 of the Pathfinder Snapshot table 0x010EE5B4 |
| 0x003DC170 | ?GetSnapshotName@Pathfinder@@UAEPBDXZ | ?name@Rva003DC170Named@@QBEPBDXZ | slot 2 of the Pathfinder Snapshot table 0x010EE5B4 |
| 0x003E38F0 | ?DoXfer@Pathfinder@@UAEXAAVXfer@@@Z | ?xfer@Pathfinder@@UAEXPAVXfer@@@Z | slot 3 of the Pathfinder Snapshot table 0x010EE5B4 |
| 0x00075CE0 | ?LoadPostProcess@SkirmishGameInfo@@MAEXXZ | ?Rva00075CE0@@YAXXZ | slot 1 of the SkirmishGameInfo Snapshot table 0x01075E7C |
| 0x00075CF0 | ?GetSnapshotName@SkirmishGameInfo@@MAEPBDXZ | ?get_00075cf0@@YAPBDXZ | slot 2 of the SkirmishGameInfo Snapshot table 0x01075E7C |
| 0x0061F930 | ?DoXfer@SkirmishGameInfo@@MAEXAAVXfer@@@Z | ?xfer@SkirmishGameInfo@@MAEXPAVXfer@@@Z | slot 3 of the SkirmishGameInfo Snapshot table 0x01075E7C |
| 0x000EF290 | ?LoadPostProcess@TeamFactory@@MAEXXZ | ?loadPostProcess@BfmeV1110@@QAEXXZ | slot 1 of the TeamFactory Snapshot table 0x01085F08 |
| 0x000F2300 | ?GetSnapshotName@TeamFactory@@MAEPBDXZ | ?name@Rva000F2300Named@@QBEPBDXZ | slot 2 of the TeamFactory Snapshot table 0x01085F08 |
| 0x000EC800 | ?update@TeamFactory@@UAEXXZ | ?Rva000EC800Noop@@YAXXZ | slot 5 of the TeamFactory table 0x01085F1C |
| 0x0010EEE0 | ?reset@GameState@@UAEXXZ | ?reset@Rva0010EEE0GameState@@QAEXXZ | slot 4 of the GameState table 0x010893E0 |
| 0x003F4190 | ?rva003F4190@Pathfinder@@EAEPAVPath@@PAVObject@@ABVLocomotorSet@@PBUCoord3D@@02PBVWeapon@@_N@Z | ?rva003F4190@Pathfinder@@QAEPAVPath@@PAVObject@@ABVLocomotorSet@@PBUCoord3D@@02PBVWeapon@@_N@Z | slot 2 of the Pathfinder path services table 0x010EE5C8 |

The GetSnapshotName bodies return the class name itself. The DoXfer and
LoadPostProcess bodies of GameState, TeamFactory and Pathfinder are entered with
the Snapshot base, 8, 8 and 4 bytes into the object; that accounts for the
offset difference the old views left open.
