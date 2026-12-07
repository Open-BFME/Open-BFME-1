# 0x003EDF90: exact C++, blocked by a pin-delta / ILT-guard deadlock (2026-12-07)

**State.** The bank `targets/game/reverse/attempts/0x003edf90.cpp` is byte-exact:
631/631 B, 22 relocations, `tools/probe.py` EXACT (modulo relocation slots). The scoped
`add_match` verify passed under the address-derived symbol
`?rva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z`, home unit
`game/GameEngine/Source/GameLogic/AI/PathfinderRva003EDF90.cpp` (relative includes as in
PathfinderAdjustToPossibleDestination.cpp). Not landed.

**Why not landed.**
- Under `?slowDoesPathExist@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z`, the
  pre-commit ilt_guard refuses: retail's ILT window (slot 59962, buckets 37174-37192)
  contradicts it. 384 nearby decorations were tested with `ilt_oracle` and none fits:
  slowDoesPathExist, clientSafeQuickDoesPathExist, quickDoesPathExist and
  quickDoesPathExistForUI, each crossed with QAE/QBE/IAE/AAE access, PAV/PBV Object,
  PBU/PBV Coord3D, and a fourth argument of ObjectID/H/I/PBVLocomotorSet/PAVLocomotorSet/PBX.
- Under the address-derived name, pin delta refuses `row-on-other-identity`. The body
  already carries pins `?slowDoesPathExist@...` and
  `?clientSafeQuickDoesPathExist@Pathfinder@@QAE_NPAVObject@@PBVCoord3D@@1H@Z`.
- Resolving it needs a decision on those pins: retire them as ILT-contradicted, or find the
  real decoration. That is outside one body's repair.

**What made it exact** (all measured on this host, VC7.1):
- **Donor.** The body is Zero Hour's `clientSafeQuickDoesPathExist` zone/locomotor test
  (GeneralsMD AIPathfind.cpp), not ZH's findPath-based `slowDoesPathExist`. BFME 2 at
  e2e99959950e has no body for it.
- **Types and profile build.** These come from the matched sibling
  PathfinderAdjustToPossibleDestination.cpp (0x003EAC80). `profile.crusher` is
  `(template+0x4CC)==0` and `profile.terrainOnly` is `bfmeIsComputerControlled()`; the old
  bank had the two swapped.
- **Frame.** `worldToCell` is defined in the TU as `inline __declspec(noinline)` with the
  sibling's body. This took the frame from 0x24/0x2C to retail's 0x20: the goal zone shares
  the dead `cell.x` slot. Trials: bank 462 → sibling rewrite 40 → EXACT.

**Retail layout facts.**
- Pathfinder: `m_extent` at +0x14, zone manager at +0xC9C.
- Object: template at +4, AI at +0x204.
- AI default LocomotorSet at +0x1A8; its surfaces at +0x10.
- Template: max layer at +0x444, flag byte at +0x4CC.
- PathfindCell: zone at +8, type bits `&7` at +0xC.
- The fourth argument is read as a nullable `const LocomotorSet*` and passed on to the
  final query through ILT 0x0002F798.

All callees bind to existing ledger names and pins; no new pins or data rows are needed.
Zero Hour's `slowDoesPathExist` in AIPathfind.cpp is `present-unmatched`. If this body
lands under the ZH name, that definition must go, or it duplicates the symbol.
