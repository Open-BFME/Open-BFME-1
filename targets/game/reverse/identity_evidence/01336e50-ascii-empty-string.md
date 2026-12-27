# 0x01336E50 is AsciiString::TheEmptyString; statics under their recorded names

Zero Hour's AsciiString.cpp defines `AsciiString AsciiString::TheEmptyString;`.
Retail 0x00C6DC10 default-constructs a 4-byte AsciiString at 0x01336E50 and
registers its destructor at 0x00C70F00. The sibling at 0x01336E54 is
UnicodeString::TheEmptyString. Matched code that uses the Zero Hour name
(AudioEventRTS, GameAudio, GameSounds and others) reads 0x01336E50.
Rva00C6DC10StaticInit.cpp therefore defines the member, and the copies that
NameKeyGenerator.cpp and BoneFXUpdate_initTimes.cpp defined are removed.
System/AsciiString.cpp no longer defines it either; its default constructor
COMDAT (0x00062030) is emitted beside the initializer that calls it.

File-scope objects below are now visible to the at-exit bodies that destroy
them, under the names dir32_addresses.csv records. Sizes come from the class
layout and the built objects, and fit the distance to the next object.

| VA | Object | Size |
|---|---|---|
| 0x012F15A4 | MapUtil worldDict | 4 |
| 0x012F15A8 | MapUtil m_supplyPositions | 4 |
| 0x012F15AC | MapUtil m_techPositions | 4 |
| 0x013411D0 | dxwrapper _RenderDeviceShortNameTable | 24 |
| 0x01346DB0 | SimpleDynVecClass<VertexMaterialClass *> | 16 |
| 0x01346DC0 | mesh _TempVertexBuffer | 24 |
| 0x01346E78 | texture_statistics | 24 |
| 0x0134B158 | meshmdl _TempNormalBuffer | 24 |
| 0x0134B170 | meshmdl _TempVertexBuffer | 24 |
| 0x0134B1A0 | meshmdl _TempClipFlagBuffer | 24 |
| 0x0134B1B8 | segline _LineRenderer | 80 |

resetMap (0x00454300) clears m_techPositions (0x012F15AC) and then
m_supplyPositions (0x012F15A8), in Zero Hour's order. The initializer at
0x00C6B770 is therefore m_supplyPositions' and 0x00C6B7A0 is m_techPositions'.
