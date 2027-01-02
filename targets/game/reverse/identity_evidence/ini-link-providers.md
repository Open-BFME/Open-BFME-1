# Library providers reached through INI file loading

The provider grouping below is inferred from class ownership and paired
accesses. WorldBuilder 1.03 shows Libraries/Source/file/FileSystem.cpp,
Libraries/Source/debug/debug_debug.cpp and Libraries/Source/string/StringBase.cpp.
It does not identify a separate source path for the callsite helper or
the string initializer. Their original compiler settings are retained.

* Debug. The 33-byte helper at retail RVA 0x008896A0 passes the return
  address and kind to slot +0x5C through the debug pointer at VA 0x01336E5C.
  The editor at 0x0012E0E0 has the same instructions with VA 0x01446508.
  In retail it lies between Debug::InstallExceptionHandler and the debug
  reporting query. StreamingArchiveFile uses the helper and pointer together.
* String. The existing [empty string proof](01336e50-ascii-empty-string.md)
  establishes the four-byte AsciiString member at VA 0x01336E50. Retail
  0x00C6DC10 calls the constructor and registers 0x00C70F00. WorldBuilder
  0x00CD2290 likewise constructs VA 0x014464FC and registers 0x00CD8150
  to destroy it. Both images place the second empty string four bytes
  later and the debug pointer twelve bytes later. The same initializer
  unit now owns the string in the library.
* FileSystem. The [byte-width evidence](seven-scalar-globals.md) and
  retail FileSystem::init store at operand RVA 0x009C8844 establish the
  single flag at VA 0x0134CB4C. Reads at 0x009C891E, 0x009C899B,
  0x009C8ABF and 0x009C8B52 choose whether to check archives before
  local files. The engine's -preferLocalFiles handler at 0x00061DE0
  writes that same byte. WorldBuilder's option table at 0x00FBB7D0
  selects 0x00557675, which sets VA 0x01473E34. The editor's file code
  references that byte at 0x007A8BE4, 0x007A8D9A and 0x007A8EB7.
  Storage belongs with the reader and initializer. The command-line
  handler stays in the engine.

BFME2-Rebuild d4b755ce6 src/Code/Libraries/Source/file/StreamingArchiveFile.cpp
calls the same debug helper, TextFile.cpp uses the empty string, and
FileSystem.cpp tests BFME2PreferLocalFiles. Open-BFME-2 e2e999599
Code/Libraries/Source/file/TextFile.cpp also calls the debug helper.
GeneralsMD GameEngine/Source/Common/System/AsciiString.cpp defines the
member used by ArchiveFileSystem.cpp. No donor addresses or class
layouts were imported.

## Shared floating-point control

Retail's two INI::load overloads and INI::loadBlock call setFPMode at
RVA 0x008FC4C0. Their call sites are 0x00853A4B, 0x00853CDB and
0x00853B5D respectively. WorldBuilder's calls at 0x00118A5E,
0x00118E0D and 0x00118C2D reach 0x001407D0. Each loader passes the
Libraries/Source/ini/INI.cpp path to its assertion. Both 38-byte
setFPMode bodies call _fpreset, _statusfp and _controlfp. They apply
the same control mask (0x30300) to select round-to-nearest and 24-bit
precision. The previous GameLogic comment described a different rounding
mode. The three CRT import slots are the only relocations.

The sys_util placement is inferred. WorldBuilder 1.03 references
Libraries/Source/sys_util/ReferenceCountedMultiThreadedObject.h at
RVA 0x0016257B. This confirms the directory. Neither BFME 1 image
names the source of setFPMode. The nearest editor path references
are to WWMath, and retail places it between ShroudManager and
SurfaceClass. Neither relationship proves ownership.

BFME 2 WorldBuilder has the equivalent routine at 0x0032B150 after
synchronization code, with references to Libraries/Source/sys_util/
Synchronization.cpp and ThreadWrapper.cpp at 0x0032AE38 and 0x0032A548.
BFME2-Rebuild d4b755ce6 src/unk/G00040EA9.cpp groups it with synchronization
methods but labels the grouping hypothetical. Its src/Code/Libraries/Source/
ini/INI.cpp calls an external provider. Open-BFME-2 e2e999599 uses a
GameLogicSetFPMode.cpp derived from BFME 1. GeneralsMD defines the
function in GameEngine/Source/GameLogic/System/GameLogic.cpp and
declares it in GameLogic/FPUControl.h, the basis for the filename.
The shared unit serves INI, AssetManager and GameLogic without linking
the engine into the libraries. This is a reconstruction choice.

The original VC7.1 scanInt probe against INI alone had 25 unresolved
externals. With the verified provider repairs and separate String, File,
Debug, STLport and WWLib archives, setFPMode was the last unresolved
external. Adding sys_util.lib resolved it. tools/tests/test_ini_native.py
checks the selected providers in the linker map and runs the scanners,
exception path and floating-point mode changes. This does not measure
the full game link.
