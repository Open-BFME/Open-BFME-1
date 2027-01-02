# StringComparer, StringNoCaseComparer and Compare

Eight small bodies had address-derived names in six sources. They are the string library's two ways to compare.

| RVA | Size | Name | Retired name |
|---|---|---|---|
| 0x0005C480 | 30 | `??RStringComparer@@QBEHPBD0H@Z` | `?Rva0005C480Compare@@YGHPBD0H@Z` |
| 0x0005C4B0 | 54 | `??RStringComparer@@QBEHPBG0H@Z` | `?compare@Rva0005C4B0WideTraits@@QAEHPBG0H@Z` |
| 0x0006B150 | 27 | `??RStringNoCaseComparer@@QBEHPBD0H@Z` | `?Rva0006B150Compare@@YGHPBX0I@Z` |
| 0x0009ECA0 | 89 | `??RStringNoCaseComparer@@QBEHPBG0H@Z` | `?compareNoCaseRaw@?$StringBase@G@@ABEHPBG0H@Z` |
| 0x0005DC30 | 50 | `??$Compare@DUStringComparer@@@@YAHPBDH0HUStringComparer@@@Z` | `?Rva0005DC30Compare@@YAHPBDH0H@Z` |
| 0x0005DC70 | 77 | `??$Compare@GUStringComparer@@@@YAHPBGH0HUStringComparer@@@Z` | `?Rva0005DC70CompareWideLengths@@YAHPBGH0H@Z` |
| 0x0006DF50 | 49 | `??$Compare@DUStringNoCaseComparer@@@@YAHPBDH0HUStringNoCaseComparer@@@Z` | `?Rva0006DF50CompareNoCase@@YAHPBDH0H@Z` |
| 0x0009EE20 | 49 | `??$Compare@GUStringNoCaseComparer@@@@YAHPBGH0HUStringNoCaseComparer@@@Z` | `?bfmeClampZG@@YAHPAXH0HUBfmeSmallZG@@@Z` |

Established from BFME 1:

- Names: retail's thunk table (tools/ilt_oracle.py) confirms all eight. The chance of a wrong name passing at one address
  is between 0.0003 and 0.0010. `StringComparer` came out of two separate searches, one over the operators and one over
  the functions with lengths; `StringNoCaseComparer` was the only one of 178 spellings to fit both wide addresses. None of
  40000 random class names fits even the first two. The table contradicts compareNoCaseRaw as a StringBase member.
- Shape: one source with these types compiles to retail's bytes for all eight, and StringBase.cpp's 176 rows keep theirs
  when they call it.
- Callers: only StringBase's comparisons and prefix tests call the wide ones, and functions that retail expands
  compareNoCase in.
- WorldBuilder, which expands less, has the same calls: StringBase<wchar_t>::compare 0x00055BCF and compareNoCase
  0x0001F1C0 clear a one-byte object and pass it as the fifth argument.

Home, proven: a header.

- Eight functions outside the library have compareNoCase expanded in them and call 0x0009ECA0: 0x0009F090, 0x0044D370,
  0x0044D4C0, 0x0044D960, 0x004EBE30 (updateBuddyInfo), 0x005506F0, 0x0057CAC0 and 0x00686FD0 (LANAPI::addPlayer). The
  compiler expands only what it sees in the source it compiles.
- Link-time code generation is ruled out: retail has the incremental linker's thunk table, and /INCREMENTAL does not work
  with /LTCG. The Rich header stamps 1266 objects (96, 3077), which is what cl 7.1 without /GL writes.
- The copies lie in four areas at the front of .text (0x0005C480, 0x0005DC30, 0x0006B150 and 0x0009ECA0 onwards) between
  other sources' functions, far from StringBase.cpp's block at 0x00886FC0.

Home, NOT proven: which header. It is StringBase.h or a header that it includes, as StringBase's own inline functions call
these. WorldBuilder names z:\lotr\code\libraries\source\string\StringBase.h and no other header of this library, but it
names only files with assertions, and these functions have none. They are in StringBase.cpp until that is settled. A trial
in StringBase.h with <string.h> and <wchar.h> broke the compilation of BfmeConv1353.cpp, BfmeConv1494.cpp and
WOLBuddyOverlayUpdate.cpp and the match of Rva0051BA90RankOrUnavailableText.cpp, among the first of its 543 direct users.

Donor: BFME2-Rebuild d4b755ce6, include/Common/PooledString.h, found the same shape in BFME 2 (one-byte trait objects,
compareRange 0x00005816). Its names CharCompare, WideCharCompare and compareRange do not fit BFME 1's thunk table. Zero
Hour has no counterpart; its AsciiString and UnicodeString call the C library.

Globals: StringBase.cpp reads no variable of the game outside itself. Its own two locks, 0x01336E10 (char) and 0x01336E30
(wchar_t), are addressed in retail only by StringBase.cpp's rows. Its other externals are C runtime and Windows imports.

The narrow operator() of both classes and three of the Compare instances have no caller left in the source; the last
lines of StringBase.cpp emit them.
