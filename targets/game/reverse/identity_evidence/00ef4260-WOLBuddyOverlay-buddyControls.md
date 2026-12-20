# WOL buddy overlay buddyControls

`?buddyControls@@3VBuddyControls@@A` owns the 28-byte writable cell at retail VA 0x012F4260 (RVA 0x00EF4260). The name is already recorded in `dir32_addresses.csv` at this VA.

Extent: retail's base relocations (`tools/retail_relocs.py --csv`) list HIGHLOW sites targeting 0x012F4260, +0x04, +0x08, +0x0C, +0x10, +0x14 and +0x18 and nothing in [0x012F427C, 0x012F42A4). That is the Zero Hour `BuddyControls` layout from WOLBuddyOverlay.cpp: listboxChat, listboxChatID, listboxBuddies, listboxBuddiesID, textEntryEdit, textEntryEditID, isInit (Bool at +0x18, padded to 0x1C). The preceding cell 0x012F425C is `?buttonStatsID@@3HA` (4 bytes).

Users: every site lies in a matched row: `?InitBuddyControls@@YAXH@Z` (0x004EA9D0, WOLBuddyOverlay.cpp), `?insertChat@@YAXVBuddyMessage@@@Z` (0x004EB6B0, WOLBuddyOverlayInsertChat.cpp, reads +0x00 at 0x008EB6C8), `?updateBuddyInfo@@YAXXZ` (WOLBuddyOverlayUpdate.cpp) and `?BuddyControlSystem@@YA?AW4WindowMsgHandledType@@PAVGameWindow@@III@Z` (WOLBuddyControlSystem.cpp). The constructor `??0BuddyControls@@QAE@XZ` (0x004E9B50) is matched in WOLBuddyOverlay.cpp.

Repair: WOLBuddyOverlay.cpp's Zero Hour `static BuddyControls buddyControls;` becomes the external definition, so the existing `extern` reference in WOLBuddyOverlayInsertChat.cpp resolves (link queue #25). WOLBuddyOverlay.cpp stays 33/33 byte-identical; no other source changes.

Refutation: a site targeting [0x012F427C, 0x012F42A4), a different owner of the cell, or a non-zero initial payload.
