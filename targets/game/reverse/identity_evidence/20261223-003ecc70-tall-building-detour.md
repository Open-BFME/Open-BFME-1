# 0x003ECC70: the detour around a tall building

Row: `?rva003ECC70@Pathfinder@@QAE_NPBVPathNode@@PAV2@HPAUCoord3D@@22@Z`, 640
bytes, in place of the byte dump.

- The body is Zero Hour's `Pathfinder::segmentIntersectsTallBuilding`: the same
  two passes, the constants 20.0, 0.98 and 0.1, and three radial offsets in the
  same order. BFME 2 has it at 0x002F3392.
- `tools/ilt_oracle.py check` contradicts Zero Hour's name for every spelling of
  the node, id and Coord3D types that was tried, so the member keeps an address.
- The static helper at 0x003D60E0 moved from Rva003D60E0RadialOffset.cpp into
  this unit, beside its only caller. That file's private Object view, with the
  pad `m_beforeGeometryInfo`, gave way to the shared object.h layout.
