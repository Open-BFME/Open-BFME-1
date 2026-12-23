# RVA 0x001F9180: DynamicPortalBehaviour::IsEndPortalAboveWall

`?IsEndPortalAboveWall@DynamicPortalBehaviour@@QBE_NPAVCoord3D@@@Z`, 342 bytes, thiscall, `ret 4`. Replaces the MASM dump `?Rva001F9180@@YAXXZ`, whose name was a placeholder.

## BFME 1 evidence

- Owner: both decoded callers (`0x00176A50` at +0x341 and `0x00266F40` at +0x198) reach the body through ILT `0x0003BFF7`. Their receiver comes from the helper `0x001F8AB0`, which scans the module list for the name key of the literal `DynamicPortalBehaviour` (see `001f9180-coordinate-lifetime.md`).
- Name: retail's thunk table places ILT slot `0x0003BFF7` in a bucket window that this exact decorated name fits. Of 64 spellings tried (two class spellings, two capitalisations, eight access and const forms, struct or class `Coord3D`), only this one is confirmed; the chance that one wrong name fits is 5.2e-4, so about 3.3 percent over the 64.
- Behaviour: it returns AL from the Pathfinder predicate `0x003D8BC0` for the bone position of the selected waypoint, and writes that position through the pointer argument. This is the question the name asks.
- Layout: bone count +0x70, bone prefix +0xA4 and the waypoint vector +0xA8 agree with the field table that `DynamicPortalBehaviour.cpp` documents for `0x001FA0B0`, and with the matched `createWaypoints` (`0x001F96E0`).

## Donor evidence

Open BFME 2 `e2e99959950e`, `Code/GameEngine/Source/GameLogic/Object/Behavior/DynamicPortalBehaviour.cpp`, matches the twin at BFME 2 RVA `0x00460DF6` and supplies the method name and the statement order. The donor name alone would be a lead; the thunk window above is the independent BFME 1 check.
