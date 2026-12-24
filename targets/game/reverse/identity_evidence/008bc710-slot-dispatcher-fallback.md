# 0x008BC710: BfmeSlotDispatcher1281::bfmeFallback1281

symbols.csv has long carried `?bfmeFallback1281@BfmeSlotDispatcher1281@@QAEXPAXHH@Z` at
0x008BC710 for the call in `BfmeSlotDispatcher1281::bfmeRouteEncoded1281` (0x008BCCC0,
call at 0x008BCD60), the only caller in retail. The three arguments there are the
result found so far, the key group and the slot.

The banked attempt for the same body had no name for it and called it `method` on a class
named after the address. `method` was a filler word, not a recovered name, so the landed
source uses the pinned one.
