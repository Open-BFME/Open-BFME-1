# RAMFile and LocalFile are units of the file library

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the strings
Z:\LOTR\Code\Libraries\Source\file\RAMFile.cpp and ...\file\LocalFile.cpp, next to
File.cpp, FileSystem.cpp and StreamingArchiveFile.cpp. The Common/System path was
Zero Hour's.

Extent: retail keeps each class in one block, RAMFile 0x009D1980..0x009D20A2 and
LocalFile 0x009D23E0..0x009D2AA6.

RAMFile identities: the constructor (0x009D1980) installs the table at VA
0x01143C58. Its slots, in File's declaration order, name every body that had a
stand-in name:

| Slot | RVA | Function | Old name |
| --- | --- | --- | --- |
| 2 | 0x009D1A40 | close | ?bfmeReset@Gen009D1A40@@QAEXXZ |
| 3 | 0x009D1A70 | read | ?bfmeReadVKD@BfmeBufVKD@@QAEHPAXH@Z |
| 4 | 0x009D1AD0 | write | ?dup_009d1ad0@@YAXXZ |
| 5 | 0x009D1AE0 | seek | ?bfmeGo948A@BfmeClamp948A@@QAEHHH@Z |
| 9 | 0x009D1C50 | scanString | ?bfmeNextToken@Gen009D1C50@@QAEDPAVBfmeLayoutVHH@@@Z |
| 13 | 0x009D1BF0 | readEntireAndClose | ?readEntireAndClose@RAMFile@@QAEPAXXZ |
| 14 | 0x009D1BE0 | convertToRAMFile | ?self@Rva009D1BE0Self@@QAEPAV1@XZ |
| 19 | 0x009D1BB0 | copyDataToFile | ?bfmeAskDO@BfmeThingDO@@QAEEPAVBfmeTargetDO@@@Z |

Each body is also Zero Hour's RAMFile method of that name. seek takes
File::seekMode, as LocalFile's matched override does. Donors reviewed:
bfme2-rebuild d4b755ce6 (RAMFile.cpp, LocalFile.cpp), open-bfme-2 e2e999599.
