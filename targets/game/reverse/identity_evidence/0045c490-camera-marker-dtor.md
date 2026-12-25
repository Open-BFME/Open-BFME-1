# Camera marker destructor at 0x0045C490

The existing 0045c9e0.md evidence places the marker list in View at
offset 0x80. Its entries start with a next pointer and an AsciiString
at offset 4. The clear and unlink paths at 0x0045C8A0 and 0x0045CA80
call the same ILT entry as the scalar deleting destructor at 0x0045C870.
All three calls precede the deallocation of a marker.

ILT 0x00028984 jumps to 0x0045C490. The entire eight-byte body adds
4 to ECX and tail-jumps to 0x00887940, the narrow StringBase release
implemented in StringBase.cpp. This identifies the existing opaque
`??1Rva0045C9E0CameraMarker@@QAE@XZ` pin as the owner of the body
previously attributed to `?invoke@Rva0045C490@@QAEXXZ`. No other
matched source calls the offset-based name.

Compiling the marker prefix with WWLib/ascii_string.h reproduces the
eight bytes with a single REL32 to `?releaseBuffer@?$StringBase@D@@AAEXXZ`.
The deleting destructor retains its 30 bytes and its two original
relocations. The two list operations can now use the same definition
directly.

Open-BFME-2 e2e99959 Code/GameEngine/Source/GameClient/CameraMarkerListFind.cpp
also destroys a marker with a next pointer followed by an AsciiString.
BFME2-Rebuild 79181872 include/GameClient/CameraMarker.h and
src/Code/GameEngine/Source/GameClient/View.cpp corroborate that prefix.
The donor name CameraMarker does not fit BFME 1's ILT slot. This repair
retains the established address-derived name and makes no assertion
about fields beyond the prefix or the size of the full node.
