# ArchiveFile and ArchiveFileSystem units

Path: inferred. BFME 1's WorldBuilder names no file for either class. Retail keeps both
inside the file library's block (0x009C85B0..0x009D2AA6): ArchiveFileSystem
0x009C9510..0x009CB071 between FileSystem and file_memoryfile, ArchiveFile
0x009CE560..0x009D129E between Win32LocalFileSystem and Win32BIGFile. Zero Hour had both in
GameEngine/Source/Common/System.

## ArchivedFileInfo is a class

Zero Hour's Common/ArchiveFileSystem.h declares `class ArchivedFileInfo`, and the matched
map rows already spell VArchivedFileInfo. Two rows spelled it as a struct, which only
changes the decorated name:

| RVA | Name | Old name |
| --- | --- | --- |
| 0x009D0900 | ?getArchivedFileInfo@ArchiveFile@@IBEPBVArchivedFileInfo@@ABVAsciiString@@@Z | ...IBEPBUArchivedFileInfo... |
| 0x009D1110 | ?addFile@ArchiveFile@@QAEXABVAsciiString@@PBVArchivedFileInfo@@@Z | ...PBUArchivedFileInfo... |

## SearchStringMatches

0x009CEDB0 takes two AsciiStrings by value, as Zero Hour's function of that name in
ArchiveFile.cpp does; ArchiveFile::getFileListInDirectory (0x009D0310) calls it. The old
row spelled the parameters with a private stand-in class, BFMERetailAsciiString.

Donors reviewed: Zero Hour GeneralsMD ArchiveFile.cpp, ArchiveFileSystem.cpp and
ArchiveFileSystem.h.

## Callers that prove the names

These names replace older pins on the same bodies; each caller's object spells the new one.

pin-identity-override: ?SearchStringMatches@@YA_NVAsciiString@@0@Z 0x009CEDB0 caller=0x009D0310 ArchiveFile::getFileListInDirectory calls it for each file
pin-identity-override: ?addFile@ArchiveFile@@QAEXABVAsciiString@@PBVArchivedFileInfo@@@Z 0x009D1110 caller=0x009CC710 Win32BIGFileSystem::openArchiveFile calls it for each entry
pin-identity-override: ?getArchivedFileInfo@ArchiveFile@@IBEPBVArchivedFileInfo@@ABVAsciiString@@@Z 0x009D0900 caller=0x009D1560 Win32BIGFile::openFile looks the entry up with it
