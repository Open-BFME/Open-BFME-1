# Pathfinder cell lookup copies

BFME 1 has two paths through the same bounds check. A caller's relative
call identifies which path it takes, even though the last two bodies
match byte for byte.

| Entry ILT | Pathfinder wrapper | Call at wrapper +0x3B | PathfindLayer lookup |
| --- | --- | --- | --- |
| 0x00020671 | 0x003D4E80 | 0x000105CD | 0x003FBAB0 |
| 0x00042249 | 0x003D4F00 | 0x00009A89 | 0x003FBB20 |

The replacement for `?dup_003d4f00@@YAXXZ` uses the existing pin
`?bfmeGetCellByIndicesTwin@Pathfinder@@QAEPAVPathfindCell@@W4PathfindLayerEnum@@HH@Z`.
The object-cell callers at 0x003DEFB0 and 0x003DF0C0 select 0x00042249.
Each wrapper takes a layer and two coordinates, bounds-checks them,
tries the layer at Pathfinder + 0x85C with stride 0x44, then falls
back to the ground map. The two wrappers have 95-byte extents ending
in RET 12. The two inline copies emitted by the attack-view scans
at 0x003E4330 and 0x003E49F0 both resolve their only call through
0x00009A89. Their instruction bytes and relocation targets are preserved.

The replacement for `?dup_003fbb20@@YAXXZ` uses the existing pin
`?rva003FBB20@PathfindLayer@@QAEPAVPathfindCell@@HH@Z`.
The matched scans also use 0x00009A89 directly. The layer methods
at 0x003FBAB0 and 0x003FBB20 each have 85 bytes, no calls, and a final
RET 8. Both read the columns at +4, dimensions at +8/+0xC and origins
at +0x10/+0x14, then test type 5 in the 16-byte cell. All four extents
are bounded by INT3 padding. See also
[the attack-view evidence](003e49f0-radius-lifetime.md).

The BFME 2 references agree on the bounds check and impassable cell
test in `Code/GameEngine/Source/GameLogic/AI/PathfindLayer_getCell.cpp`
at e2e99959 and on the lookup fields in Rebuild's
`include/GameLogic/PathfindLayer.h` at 79181872. Rebuild's layer
stride is 0x40. BFME 1 uses its own layout, existing implementation,
and independently witnessed call paths. Neither pin claims an EA name.
