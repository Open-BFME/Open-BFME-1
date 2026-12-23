# Pathfinder::patchPath at 0x003EC120

`?rva003EC120@Pathfinder@@EAEPAVPath@@PBVObject@@ABVLocomotorSet@@PAV2@_N@Z`, 1,553 bytes, `[0x003EC120, 0x003EC731)`, INT3 after it.

**Boundary.** The EH prologue is at 0x003EC120 and the body ends with a jump back into the shared epilogue. The generated dump row `?d_003ec141@@YAXXZ` (0x003EC141, 1,520 bytes) started 0x21 bytes inside this body, so it is retired with this landing. Its text stays in `game/gen_asm/d_003e5ca0.asm`, which is not edited by hand.

**Identity.** Slot 3 of the Pathfinder `PathfindServicesInterface` vtable (0x010EE5C8) reaches ILT 0x000374F2 and then this body. Zero Hour declares `patchPath(const Object *, const LocomotorSet &, Path *, Bool)` in that slot, retail returns with `ret 10h`, and the body is Zero Hour's patchPath. Slot 4 is the matched `findSafePath` (0x003EC8C0).
`tools/ilt_oracle.py check` contradicts the decorated name `?patchPath@Pathfinder@@EAEPAVPath@@PBVObject@@ABVLocomotorSet@@PAV2@_N@Z`, and also the already matched `findSafePath` name. The role is proven and the exact original decoration is not, so the symbol is address-derived.

**Donor.** Zero Hour `AIPathfind.cpp`; Open-BFME-2 `e2e99959950e`, `Code/GameEngine/Source/GameLogic/Pathfinder/pathfinder.cpp`, `PatchPath` (0x002FB558), for the search loop. BFME 1 keeps the open-list buckets, the 2,000 cell limit and its own adjusted start cell.

**Frame.** `attempt_support/0x003ec120-patchpath-frame-slots.md` records about 1,400 scope variants that never gave retail's 0x78 frame. The missing input was helper visibility: with the authentic `worldToCell` (0x003D7EC0) and `bfmeAcquirePathfindCellInfo` (0x003D7DB0) bodies visible and not inlined, the cell temporaries share slots with later spills and the frame is 0x78.

**Movement info.** Retail clears byte +0x2D, +0x2E, then +0x2C, so the constructor assigns them in that order.
