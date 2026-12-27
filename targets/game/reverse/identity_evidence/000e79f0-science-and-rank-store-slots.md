# ScienceStore and RankInfoStore slots

GameEngine::init (0x00079060) builds both objects in place and registers them as
"TheScienceStore" and "TheRankInfoStore". It stores table 0x01075F14 for the
first and 0x01075F40 for the second, the tables their matched destructors use.
Slots 1, 4 and 5 are init, reset and update:

| table | class | slot 0 | init | reset | update |
|---|---|---|---|---|---|
| 0x01075F14 | ScienceStore | 0x00076E90 | 0x000E79F0 | 0x000E7170 | 0x00076E80 |
| 0x01075F40 | RankInfoStore | 0x00076F00 | 0x003A0CB0 | 0x003A06B0 | 0x00076EF0 |

Slot 0 and slot 4 were already matched under these classes. The init bodies were
not: four copies of the same 43 bytes exist, all clearing a vector at +0x08, and
the byte match could not tell them apart. 0x000E79F0 was filed as
RankInfoStore::init and 0x003A0CB0 as a duplicate of ScienceStore::init.

Each address, or the thunk that jumps to it, is stored in the image once:
0x000E79F0 at 0x01075F18 and 0x003A0CB0 at 0x01075F44. 0x000D3F50, filed as
ScienceStore::init, is in no table and has no caller, so it goes back to an
address name. 0x0039C7F0 is slot 1 of 0x010EBDD4, LightPointSystem's table, and
keeps its address name here.
