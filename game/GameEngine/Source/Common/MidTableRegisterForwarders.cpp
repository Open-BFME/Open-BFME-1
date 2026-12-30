// cl: /DNDEBUG /MD /EHsc -D_OPERATOR_NEW_DEFINED_ -D_STLP_USE_STATIC_LIB -D_STLP_NO_EXCEPTIONS -Iinputs/reference/shims/ini_bfme -Iinputs/reference/shims/sweep -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/GameEngine/Include -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/Libraries/Include
// stlport
// 102 identical 17-byte __cdecl forwarders:
//
//     mov ecx,[esp+4] / push 0 / push <DIR32> / call 0x00850920 / ret
//
// WHAT THE BYTES SHOW.  The receiver arrives as an ordinary STACK argument and
// is moved into ecx for the call, so this function is __cdecl and the callee is
// __thiscall.  Nothing is popped here and the frame is untouched, so the callee
// clears its own two stack arguments (its body at 0x00850920 ends in `ret 8`).
// Pushes go right-to-left, so the DIR32 is argument one and the literal 0 is
// argument two.  0x00850920 appends the pair to two parallel 16-entry arrays
// held at +0x00 and +0x40 of the receiver, counted by the dword at +0x80.
//
// ONE AXIS: the DIR32 operand.  All 102 are distinct addresses in .rdata, each
// the head of a 16-byte-record table; the callee address and the literal 0 are
// the same in every member.  Each table therefore gets its own extern here, so
// the gate's DIR32 consistency check sees one symbol per address.
//
// The module-data builders defined below by name are proven; the remaining names are address-derived.
//
// The appender is MultiIniFieldParse::add, declared in Common/INI.h.
// The remaining address-derived forwarders keep the receiver spelled Gen00850920,
// because respelling it would rename and unmatch every one of them.

#include "Common/INI.h"

class Gen00850920
{
};

#define BFME_TABLE_REGISTER( NAME, TABLE )                                \
	extern int TABLE;                                                     \
	void NAME( Gen00850920 *receiver )                                    \
	{                                                                     \
		reinterpret_cast<MultiIniFieldParse *>( receiver )->add(           \
			reinterpret_cast<const FieldParse *>( &TABLE ), 0 );           \
	}

BFME_TABLE_REGISTER( Rva00123810, g_table_00123810 )
BFME_TABLE_REGISTER( Rva00124330, g_table_00124330 )
BFME_TABLE_REGISTER( Rva00124590, g_table_00124590 )
BFME_TABLE_REGISTER( Rva001FABE0, g_table_001FABE0 )
BFME_TABLE_REGISTER( Rva002029D0, g_table_002029D0 )
BFME_TABLE_REGISTER( Rva00205F80, g_table_00205F80 )
extern int g_table_0020D260;

extern "C" void __cdecl SpawnUnitBehaviorFieldParse( MultiIniFieldParse &parse )
{
	parse.add( reinterpret_cast<const FieldParse *>( &g_table_0020D260 ), 0 );
}
BFME_TABLE_REGISTER( Rva00211A30, g_table_00211A30 )
extern int g_table_00217AB0;

class CrateCollideModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &parse );
};

void CrateCollideModuleData::buildFieldParse( MultiIniFieldParse &parse )
{
	parse.add( reinterpret_cast<const FieldParse *>( &g_table_00217AB0 ), 0 );
}

BFME_TABLE_REGISTER( Rva00250CA0, g_table_00250CA0 )
BFME_TABLE_REGISTER( Rva0026A8F0, g_table_0026A8F0 )
BFME_TABLE_REGISTER( Rva00270150, g_table_00270150 )
BFME_TABLE_REGISTER( Rva00282E20, g_table_00282E20 )
BFME_TABLE_REGISTER( Rva00286AB0, g_table_00286AB0 )
BFME_TABLE_REGISTER( Rva00286F60, g_table_00286F60 )
BFME_TABLE_REGISTER( Rva0028C2B0, g_table_0028C2B0 )
BFME_TABLE_REGISTER( Rva0028CD50, g_table_0028CD50 )
BFME_TABLE_REGISTER( Rva002919E0, g_table_002919E0 )
BFME_TABLE_REGISTER( Rva00297620, g_table_00297620 )
BFME_TABLE_REGISTER( Rva00298DF0, g_table_00298DF0 )
BFME_TABLE_REGISTER( Rva002A3520, g_table_002A3520 )
BFME_TABLE_REGISTER( Rva002A6240, g_table_002A6240 )
BFME_TABLE_REGISTER( Rva002AC020, g_table_002AC020 )
BFME_TABLE_REGISTER( Rva002CAB10, g_table_002CAB10 )
BFME_TABLE_REGISTER( Rva00607930, g_table_00607930 )
BFME_TABLE_REGISTER( Rva00756C50, g_table_00756C50 )
BFME_TABLE_REGISTER( Rva007594E0, g_table_007594E0 )
// The repair field and complete terminator are verified in identity_evidence/0108aef4-RepairFieldParse.md.
extern "C" void __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern const FieldParse g_table_00122E10[] =
{
    { "RepairHealthPercentPerSecond", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 8 },
    { 0, 0, 0, 0 }
};
void Rva00122E10(Gen00850920 *receiver)
{
    reinterpret_cast<MultiIniFieldParse *>(receiver)->add(g_table_00122E10, 0);
}
BFME_TABLE_REGISTER( Rva001238F0, g_table_001238F0 )
BFME_TABLE_REGISTER( Rva00123990, g_table_00123990 )
BFME_TABLE_REGISTER( Rva00123A90, g_table_00123A90 )
BFME_TABLE_REGISTER( Rva00123D70, g_table_00123D70 )
BFME_TABLE_REGISTER( Rva00123E30, g_table_00123E30 )
BFME_TABLE_REGISTER( Rva00123F00, g_table_00123F00 )
BFME_TABLE_REGISTER( Rva00124190, g_table_00124190 )
BFME_TABLE_REGISTER( Rva00124220, g_table_00124220 )
BFME_TABLE_REGISTER( Rva001242D0, g_table_001242D0 )
BFME_TABLE_REGISTER( Rva001242F0, g_table_001242F0 )
BFME_TABLE_REGISTER( Rva00124310, g_table_00124310 )
BFME_TABLE_REGISTER( Rva00124380, g_table_00124380 )
BFME_TABLE_REGISTER( Rva0018C460, g_table_0018C460 )
BFME_TABLE_REGISTER( Rva001ECF20, g_table_001ECF20 )
BFME_TABLE_REGISTER( Rva001ED6C0, g_table_001ED6C0 )
BFME_TABLE_REGISTER( Rva001EF5C0, g_table_001EF5C0 )
BFME_TABLE_REGISTER( Rva001F5830, g_table_001F5830 )
BFME_TABLE_REGISTER( Rva001F6E80, g_table_001F6E80 )
BFME_TABLE_REGISTER( Rva001F7840, g_table_001F7840 )
BFME_TABLE_REGISTER( Rva001F7E40, g_table_001F7E40 )
BFME_TABLE_REGISTER( Rva001FE360, g_table_001FE360 )
BFME_TABLE_REGISTER( Rva002001E0, g_table_002001E0 )
BFME_TABLE_REGISTER( Rva00201B90, g_table_00201B90 )
BFME_TABLE_REGISTER( Rva00201FB0, g_table_00201FB0 )
BFME_TABLE_REGISTER( Rva00202F20, g_table_00202F20 )
BFME_TABLE_REGISTER( Rva00203C00, g_table_00203C00 )
BFME_TABLE_REGISTER( Rva00205040, g_table_00205040 )
BFME_TABLE_REGISTER( Rva00205720, g_table_00205720 )
extern int g_table_002072E0;

extern "C" void __cdecl SlaveWatcherBehaviorFieldParse( MultiIniFieldParse &parse )
{
	parse.add( reinterpret_cast<const FieldParse *>( &g_table_002072E0 ), 0 );
}
BFME_TABLE_REGISTER( Rva0020CDA0, g_table_0020CDA0 )
BFME_TABLE_REGISTER( Rva0020D5A0, g_table_0020D5A0 )
BFME_TABLE_REGISTER( Rva0020D960, g_table_0020D960 )
BFME_TABLE_REGISTER( Rva00215C30, g_table_00215C30 )
BFME_TABLE_REGISTER( Rva00216740, g_table_00216740 )
BFME_TABLE_REGISTER( Rva002173C0, g_table_002173C0 )
BFME_TABLE_REGISTER( Rva0024F6D0, g_table_0024F6D0 )
BFME_TABLE_REGISTER( Rva0024F980, g_table_0024F980 )
BFME_TABLE_REGISTER( Rva0024FD50, g_table_0024FD50 )
BFME_TABLE_REGISTER( Rva00251670, g_table_00251670 )
BFME_TABLE_REGISTER( Rva0027FB40, g_table_0027FB40 )
BFME_TABLE_REGISTER( Rva00281460, g_table_00281460 )
BFME_TABLE_REGISTER( Rva002854C0, g_table_002854C0 )
BFME_TABLE_REGISTER( Rva0028A2D0, g_table_0028A2D0 )
BFME_TABLE_REGISTER( Rva0028AB00, g_table_0028AB00 )
BFME_TABLE_REGISTER( Rva0028BBA0, g_table_0028BBA0 )
BFME_TABLE_REGISTER( Rva0028BC00, g_table_0028BC00 )
BFME_TABLE_REGISTER( Rva0028CCB0, g_table_0028CCB0 )
BFME_TABLE_REGISTER( Rva0028E380, g_table_0028E380 )
BFME_TABLE_REGISTER( Rva0028E3F0, g_table_0028E3F0 )
BFME_TABLE_REGISTER( Rva00290E30, g_table_00290E30 )
BFME_TABLE_REGISTER( Rva002926A0, g_table_002926A0 )
BFME_TABLE_REGISTER( Rva00292CD0, g_table_00292CD0 )
BFME_TABLE_REGISTER( Rva00294E70, g_table_00294E70 )
BFME_TABLE_REGISTER( Rva00295530, g_table_00295530 )
BFME_TABLE_REGISTER( Rva00296230, g_table_00296230 )
BFME_TABLE_REGISTER( Rva00297E70, g_table_00297E70 )
BFME_TABLE_REGISTER( Rva00298940, g_table_00298940 )
BFME_TABLE_REGISTER( Rva002999B0, g_table_002999B0 )
BFME_TABLE_REGISTER( Rva0029A130, g_table_0029A130 )
BFME_TABLE_REGISTER( Rva0029FDD0, g_table_0029FDD0 )
BFME_TABLE_REGISTER( Rva0029FE50, g_table_0029FE50 )
BFME_TABLE_REGISTER( Rva002A0900, g_table_002A0900 )
BFME_TABLE_REGISTER( Rva002AC120, g_table_002AC120 )
BFME_TABLE_REGISTER( Rva002B0AB0, g_table_002B0AB0 )
BFME_TABLE_REGISTER( Rva002B1040, g_table_002B1040 )
BFME_TABLE_REGISTER( Rva0036CDB0, g_table_0036CDB0 )
BFME_TABLE_REGISTER( Rva006031F0, g_table_006031F0 )
BFME_TABLE_REGISTER( Rva006039B0, g_table_006039B0 )
extern int g_table_00606870;

class AnimationSoundClientBehaviorModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &parse );
};

void AnimationSoundClientBehaviorModuleData::buildFieldParse( MultiIniFieldParse &parse )
{
	parse.add( reinterpret_cast<const FieldParse *>( &g_table_00606870 ), 0 );
}
BFME_TABLE_REGISTER( Rva00609130, g_table_00609130 )
BFME_TABLE_REGISTER( Rva007504A0, g_table_007504A0 )
BFME_TABLE_REGISTER( Rva00758840, g_table_00758840 )
BFME_TABLE_REGISTER( Rva0077D4F0, g_table_0077D4F0 )
BFME_TABLE_REGISTER( Rva0077F4F0, g_table_0077F4F0 )

// retail 0x01121E64, read from the retail image.
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?g_table_007504A0@@3HA")[12] =
{
	(void *)"ModelName", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x8,
	(void *)"PreDraw", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xC,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x01122D18, read from the retail image.
extern "C" void __identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?g_table_00758840@@3HA")[44] =
{
	(void *)"Ambient", (void *)&__identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x8,
	(void *)"Diffuse", (void *)&__identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)"Specular", (void *)&__identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x20,
	(void *)"Radius", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x2C,
	(void *)"Intensity", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x30,
	(void *)"FlickerAmplitude", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x34,
	(void *)"FlickerFrequency", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x38,
	(void *)"PulseAmplitude", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x3C,
	(void *)"PulseFrequency", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x40,
	(void *)"AttachToBoneInAnotherModule", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x44,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x01125430, read from the retail image.
extern "C" void __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?g_table_0077D4F0@@3HA")[24] =
{
	(void *)"Length", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x8,
	(void *)"Width", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xC,
	(void *)"Color", (void *)&__identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"Texture", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x20,
	(void *)"NumSegments", (void *)&__identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x1C,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x011231DC, read from the retail image.
extern "C" void * const __identifier("?g_table_007594E0@@3HA")[8] =
{
	(void *)"ModelName", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x8,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
