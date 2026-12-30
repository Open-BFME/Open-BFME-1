// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Tables consumed by Libraries/Source/VideoPlayer/SubTitle.cpp.
#include "../../Include/Common/FieldParse.h"

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseSingleBitFromINI@?$BitFlags@$0CG@@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?rva0081DE40ParseSubTitleEntry@@YAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?Rva0081D600ParseLineTable@@YAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The subtitle-line table used by parseSubtitle, at retail VA 0x0112CDA0:
// five entries and the all-zero terminator, 96 B.  SubTitleType's proc is a
// BitFlags<12/13/20> parseSingleBitFromINI instantiation: three ledger names
// share 0x00C1D410, so the reference is one alias of one address.
extern const FieldParse Rva0081D7C0FieldParseTable[] =
{
	{ "FontName",		__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "FontPitch",		__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "SubTitleType",	__identifier("?parseSingleBitFromINI@?$BitFlags@$0CG@@@SAXPAVINI@@PAX1PBX@Z"),	0, 0x20 },
	{ "SubTitle",		__identifier("?rva0081DE40ParseSubTitleEntry@@YAXPAVINI@@PAX1PBX@Z"),	0, 0x14 },
	{ "LineTable",		__identifier("?Rva0081D600ParseLineTable@@YAXPAVINI@@PAX1PBX@Z"),	0, 0x24 },
	{ 0, 0, 0, 0 }
};

// Retail keeps the adjacent style and alignment arrays in .data at
// 0x012C5190 and 0x012C51AC. The FieldParse table above belongs to .rdata.
#pragma section(".data", read, write)
__declspec(allocate(".data")) extern const char *const Rva012C5190SubtitleStyleNames[] = {
	"TRANSPARENT", "TRANSPARENT_FADE", "OUTLINED", "OUTLINED_FADE",
	"SOLID", "SOLID_FADE", 0
};

__declspec(allocate(".data")) extern const char *const Rva012C51ACSubtitleAlignNames[] = {
	"CENTER", "LEFT", "RIGHT", 0
};
