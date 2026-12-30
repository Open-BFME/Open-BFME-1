# Win32LocalFileSystem and Win32BIGFile units

Path: inferred. BFME 1's WorldBuilder names no file for either class. Retail keeps both
inside the file library's block (0x009C85B0..0x009D2AA6), next to units WorldBuilder does
place in Libraries/Source/file: Win32LocalFileSystem 0x009CDD70..0x009CE55E directly after
Win32BIGFileSystem, Win32BIGFile 0x009D1490..0x009D1922 before RAMFile (0x009D1980). The
bfme2-rebuild donor (d4b755ce6) keeps Win32LocalFileSystem.cpp in that folder too. Zero
Hour had both in GameEngineDevice/Source/Win32Device/Common.

## Win32LocalFileSystem's constructor

0x009CDE10 (old name ??0Rva009CDE10@@QAE@XZ) stores the table at VA 0x01143B98 and returns.
Slot 0 of that table is the matched ??_GWin32LocalFileSystem (0x009CDE30); slots 4, 6 and 7
are the matched Win32LocalFileSystem doesFileExist, getFileInfo and createDirectory.
FileSystem::init (0x009C87A0) runs it on the object it stores in TheLocalFileSystem.
