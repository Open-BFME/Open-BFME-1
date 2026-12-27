# Storage cells that matched code used but no unit defined

Each cell below is zero (or the stated value) in retail .data and is read or
written as exactly the stated type by byte-matched code. The unit named in its
data row now defines it. Names are the ones the code already used; retail does
not give EA's names.

- 0x012F0238: 1 byte. AnimalAIUpdate::update and CastleBehavior test it before a log call.
- 0x012F8530, 0x012F85F8, 0x012F86C0: `void *[50]`, one entry per mouse cursor;
  the W3DMouse constructor clears all 50 and the arrays are exactly adjacent.
- 0x01303808: 4096 bytes. `WorldHeightMap::readTiles` refuses rows wider than
  0x400 pixels or deeper than 4 bytes and reads one row here.
- 0x01306914, 0x0130692C: six floats each, 24 bytes apart.
- 0x0130C650: 2048 bytes. The INIException constructor passes 2047 to `_vsnprintf`.
- 0x013563A0: `unsigned long [2][20]`, 160 bytes. Zero Hour's
  Benchmark/AllocateMemory.cpp indexes both rows.
- 0x012B6BB0 = 1, 0x012B6BB4 = 1, 0x012B9810 = 2: initialised in retail.
- 0x01356B40, 0x01356E8C, 0x01356E98: function pointers the VP6 filter calls.
- The remaining cells are single dwords or bools at their own address.
