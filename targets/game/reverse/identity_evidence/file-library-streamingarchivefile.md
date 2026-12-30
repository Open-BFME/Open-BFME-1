# StreamingArchiveFile, File and Win32LocalFile units

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the strings
Z:\LOTR\Code\Libraries\Source\file\StreamingArchiveFile.cpp and ...\file\File.cpp.
It names no file for Win32LocalFile, so that unit's path is an inference, not a
recovered one: retail places the class inside the file library's block, directly
before RAMFile (0x009D1980). Zero Hour had it in GameEngineDevice/Source/
Win32Device/Common.

## StreamingArchiveFile, retail block 0x009D20B0..0x009D23D7

The constructor (0x009D20B0) installs the table at VA 0x01143CA8. Its slots, in
File's and RAMFile's declaration order, name every body that had a stand-in name:

| Slot | RVA | Function | Old name |
| --- | --- | --- | --- |
| 5 | 0x009D2260 | seek | ?bfmeGo948B@BfmeClamp948B@@QAEHHH@Z |
| 7 | 0x009D20E0 | scanInt | ?dup_009d20e0@@YAXXZ |
| 8 | 0x009D20F0 | scanReal | ?dup_009d20f0@@YAXXZ |
| 9 | 0x009D2100 | scanString | ?dup_009d2100@@YAXXZ |
| 13 | 0x009D2120 | readEntireAndClose | ?value@Rva009D2120Zero@@QBEHXZ |
| 17 | 0x009D21D0 | open(File *) | ?dup_009d21d0@@YAXXZ |
| 19 | 0x009D2110 | copyDataToFile | ?dup_009d2110@@YAXXZ |

readEntireAndClose was also claimed at 0x006CF680, the shared "return 0" body of
RenderObjClass::Get_Sort_Level. Retail has no identical-code folding and slot 13
of this table holds 0x009D2120, so that claim was wrong and is retired.

## Win32LocalFile, retail block 0x009D1930..0x009D197E

0x009D1950 re-installs the table at VA 0x01143C10, which the matched constructor
0x009D1930 installs, and tail-jumps to LocalFile::~LocalFile (0x009D2400). The
matched deleting destructor 0x009D1960, slot 0 of that table, calls it. It is
Win32LocalFile::~Win32LocalFile; its old name was ??1Rva009D1950TailDtor@@UAE@XZ.

Donors reviewed: bfme2-rebuild d4b755ce6 (StreamingArchiveFile.cpp), Zero Hour
GeneralsMD StreamingArchiveFile.cpp and Win32LocalFile.cpp.
