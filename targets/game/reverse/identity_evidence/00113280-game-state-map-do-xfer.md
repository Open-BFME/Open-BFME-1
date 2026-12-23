# 0x00113280 GameStateMap::DoXfer

- The incremental-link thunk 0x00035756 confirms `?DoXfer@GameStateMap@@UAEXAAVXfer@@@Z` (exact slot order). `ea_evidence.csv` also gives GameStateMap::DoXfer.
- It is the only caller of the file-static helpers embedPristineMap (0x00112A50, Xfer in EDI), embedInUseMap (0x00112BF0, Xfer in EBX), extractAndSaveMap (0x00112DA0, Xfer in ESI) and the .wak name helper (0x00112F30, source in ECX and destination in ESI). All five compile to retail bytes from one translation unit.
- Thunk 0x0000C9B4 confirms `??8@YAAAVXfer@@AAV0@AAW4ObjectID@@@Z` and thunk 0x00008CA1 confirms `??8@YAAAVXfer@@AAV0@AAW4DrawableID@@@Z`.
- Thunk 0x00049D14 confirms `?init@GameInfo@@QAEXXZ`; the body at 0x0061E640 is shared with GameInfo::leaveGame.
- The structure follows GameStateMap::DoXfer in Open-BFME-2 e2e9995, `Code/GameEngine/Source/Common/Rva0041AD08Read.cpp`.
