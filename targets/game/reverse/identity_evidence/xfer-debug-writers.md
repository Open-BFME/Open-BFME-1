# XferSaveAsText writer placement

## BFME 1

WorldBuilder identifies `XferSaveAsText::XferRawBytes` at game RVA
`009D9220` and places it in `Libraries/Source/xfer/xfer_debug.cpp`.
That method occupies slot 9 of the retail table at VA `01144538`.
Following the table entries and their jump thunks gives the following
game RVAs for the other writers, in slot order.

| Slots | Game RVAs in order |
| --- | --- |
| 10 through 11 | 009D9360, 009D93A0 |
| 13 through 16 | 009D9950, 009D9900, 009D98B0, 009D9870 |
| 17 through 20 | 009D9830, 009D97E0, 009D97A0, 009D9760 |
| 21 through 24 | 009D9710, 009D96B0, 009D9670, 009D9620 |
| 25 through 28 | 009D9A80, 009D9A30, 009D95E0, 009D94E0 |
| 29 through 32 | 009D9520, 009D94A0, 009D95A0, 009D9560 |
| 33 through 36 | 009D9420, 009D93E0, 009D9460, 009D9990 |

All 26 access the pending-label byte at +4 and call the same variadic
writer at `009D9180` as slot 9. The writer reads the sink at +8, divides
the span at +12 and +16 into 12-byte entries for indentation and calls
the sink's +16 write slot. These relationships support grouping the
writers even where the file evidence is interpolated. The private base
is a shared view of this prefix. It makes no claim about EA inheritance
or the complete object size.

The two file-static helpers at `009D9110` and `009D9160` stay with their
respective writer units during consolidation. Their existing retention
callers preserve VC7.1 register conventions. Neither helper has a direct
retail caller proving an original spelling. The existing external symbols
and signatures are preserved, including the provisional Gen owners.

## Reference comparison

BFME2-Rebuild `d4b755ce` places the raw writer, Print and typed operators
together in `src/Code/Libraries/Source/xfer/xfer_debug.cpp`.
Its `include/Common/XferSaveAsText.h` corroborates the prefix and has an
additional pooled-string overload. Open-BFME-2 `e2e99959` groups writer
methods in `Code/GameEngine/Source/Common/System/XferSaveAsText.cpp`.
Its linker alias for `_bfmeAppend` is inapplicable here because the
BFME 1 unit defines the actual writer directly.
The BFME 1 WorldBuilder path and retail slot order take precedence.
Zero Hour's GeneralsMD Xfer headers provide no corresponding text writer.

All 27 original units use `/DNDEBUG /MD /O2`. A private VC7.1 comparison
preserved all 62 distinct external definitions and matched the 30 game
bodies (2,285 bytes) without unresolved calls or masked rows. Only the
duplicate newline and double-space string definitions pooled. The other
table entries with different compiler contexts are outside this group.
