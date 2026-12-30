// cl: /DNDEBUG /MD /EHsc -D_OPERATOR_NEW_DEFINED_ -D_STLP_USE_STATIC_LIB -D_STLP_NO_EXCEPTIONS -Iinputs/reference/shims/ini_bfme -Iinputs/reference/shims/sweep -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/GameEngine/Include -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/Libraries/Include
// stlport
// Seventy-six 30-byte __cdecl statics of the shape
//
//     push esi / mov esi,[esp+8] / push esi / call REL32 / add esp,4
//     push 0 / push offset TABLE / mov ecx,esi / call REL32 / pop esi / ret
//
// WHAT THE BYTES SHOW.  The single stack argument is passed straight on to a
// __cdecl callee (one push, `add esp,4` by us), then handed to a __thiscall
// two-argument member of a SECOND callee whose `this` is that same argument,
// with a fixed .rdata address as the first argument and a literal 0 as the
// second.  The second callee is the SAME function for all seventy-six members:
// 0x00850920, which reads a count at [this+0x80], bails at 16, stores the two
// arguments into two parallel 16-entry arrays at [this] and [this+0x40],
// bumps the count and `ret 8`.  That is a bounded pair-of-arrays appender.
//
// The .rdata block each member pushes is a table of 16-byte records
// {const char *token, void (*proc)(), const void *userData, unsigned offset}
// terminated by an all-zero record -- e.g. 0x00C899C8 is
// {"TimeForFullHeal", 0x0043D9B0, 0, 0x168}, {0,0,0,0}.  This is the
// engine's INI field-parse table, and the shape is the well-known
//
//     static void X::buildFieldParse( MultiIniFieldParse &p )
//     { Base::buildFieldParse( p ); p.add( theFieldParseTable, 0 ); }
//
// The receiver stays spelled WideMulti because every address-derived body here
// is matched under a name carrying it (?buildFieldParse@Rva00115A80@@SAXAAVWideMulti@@@Z
// and its siblings); respelling the parameter type would rename and unmatch them.
// The appender they call is retail's MultiIniFieldParse::add at 0x00850920, so
// the call goes through the defining class. The identified RousingSpeech
// builder takes MultiIniFieldParse directly.
//
// THE VARYING AXIS IS THE FIRST REL32 -- the base class's buildFieldParse.
// Seventy-six members over seventeen distinct base callees.  The table address
// also varies, but it is a DIR32 site: it is read from retail, not asserted.
//
// Apart from the RousingSpeech builder, every name here is derived from an
// address, and the table contents are not modelled at all -- each table is an
// undefined extern whose only role is to make the compiler emit `push offset`.

class WideFieldParse
{
public:
	const char *m_token;
	void (*m_parse)();
	const void *m_userData;
	unsigned int m_offset;
};

// MultiIniFieldParse comes from the real Common/INI.h; WideMulti stays an
// empty stand-in so the enclosing bodies keep their matched names.
#include "Common/INI.h"

class WideMulti
{
};

#define WIDE_FIELD_PARSE_BASE( ADDR )                                     	class Gen##ADDR                                                       	{                                                                     	public:                                                               		static void buildFieldParse( WideMulti &p );                      	};

#define WIDE_FIELD_PARSE( NAME, BASE )                                    	extern const WideFieldParse WideTbl##NAME[];                          	class Rva##NAME                                                       	{                                                                     	public:                                                               		static void buildFieldParse( WideMulti &p );                      	};                                                                    	void Rva##NAME::buildFieldParse( WideMulti &p )                       	{                                                                     		Gen##BASE::buildFieldParse( p );                                  		reinterpret_cast<MultiIniFieldParse &>( p ).add(                   		reinterpret_cast<const FieldParse *>( WideTbl##NAME ), 0 );      	}

WIDE_FIELD_PARSE_BASE( 00004052 )
WIDE_FIELD_PARSE_BASE( 00005245 )
WIDE_FIELD_PARSE_BASE( 00005B46 )
WIDE_FIELD_PARSE_BASE( 0000629E )
WIDE_FIELD_PARSE_BASE( 00012355 )
WIDE_FIELD_PARSE_BASE( 00012742 )
WIDE_FIELD_PARSE_BASE( 00015654 )
WIDE_FIELD_PARSE_BASE( 00019772 )
WIDE_FIELD_PARSE_BASE( 00022584 )
WIDE_FIELD_PARSE_BASE( 0002AF8B )
WIDE_FIELD_PARSE_BASE( 00031A20 )
WIDE_FIELD_PARSE_BASE( 000334F6 )
WIDE_FIELD_PARSE_BASE( 0003572E )
extern "C" void __identifier( "?Rva007594E0@@YAXPAVGen00850920@@@Z" )() throw( ... );
class Gen0003B7F0
{
public:
	static __declspec( noinline ) void buildFieldParse( WideMulti &p )
	{
		// The matched body this call reaches, still filed under its address.
		union { void ( *symbol )(); void ( *function )( WideMulti & ); } call;
		call.symbol = &__identifier( "?Rva007594E0@@YAXPAVGen00850920@@@Z" );
		call.function( p );
	}
};
WIDE_FIELD_PARSE_BASE( 0003BD86 )
WIDE_FIELD_PARSE_BASE( 0004B650 )

WIDE_FIELD_PARSE( 00115A80, 00019772 )
WIDE_FIELD_PARSE( 00116500, 00019772 )
WIDE_FIELD_PARSE( 00116960, 0003572E )
WIDE_FIELD_PARSE( 00118640, 0003572E )
WIDE_FIELD_PARSE( 001187C0, 0003572E )
WIDE_FIELD_PARSE( 00118E80, 0000629E )
extern const WideFieldParse WideTbl00118FC0[];
class ModelConditionSpecialAbilityUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The ModelConditionSpecialAbilityUpdate factory (friend_newModuleData 0x00119070, see
// ModelConditionSpecialAbilityUpdateFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x000492B0 reaches this 30-byte body at RVA 0x00118FC0.
void ModelConditionSpecialAbilityUpdateModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0000629E::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl00118FC0), 0);
}
WIDE_FIELD_PARSE( 00119100, 0000629E )
extern const WideFieldParse WideTbl00119240[];
class WeaponSetSpecialAbilityUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The WeaponSetSpecialAbilityUpdate factory (friend_newModuleData 0x001192F0, see
// WeaponSetSpecialAbilityUpdateFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x00033DC0 reaches this 30-byte body at RVA 0x00119240.
void WeaponSetSpecialAbilityUpdateModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0000629E::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl00119240), 0);
}
WIDE_FIELD_PARSE( 00119380, 0000629E )
WIDE_FIELD_PARSE( 0011B900, 0003572E )
WIDE_FIELD_PARSE( 0011BE30, 0003572E )
WIDE_FIELD_PARSE( 0011C030, 0003572E )
WIDE_FIELD_PARSE( 0011C860, 0000629E )
WIDE_FIELD_PARSE( 0011C9B0, 0000629E )
WIDE_FIELD_PARSE( 0011CD10, 0000629E )
WIDE_FIELD_PARSE( 0011EED0, 00012742 )
WIDE_FIELD_PARSE( 0011F000, 00012742 )
WIDE_FIELD_PARSE( 0011F0B0, 00012742 )
WIDE_FIELD_PARSE( 0011F160, 00012742 )
WIDE_FIELD_PARSE( 0011F5B0, 00012355 )
WIDE_FIELD_PARSE( 0011F660, 00012355 )
extern const WideFieldParse WideTbl001210A0[];
class FellBeastSwoopPowerModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The FellBeastSwoopPower factory (friend_newModuleData 0x00121150, see
// FellBeastSwoopPowerFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x0003C4A7 reaches this 30-byte body at RVA 0x001210A0.
void FellBeastSwoopPowerModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0000629E::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl001210A0), 0);
}
WIDE_FIELD_PARSE( 001F6EA0, 0003BD86 )
WIDE_FIELD_PARSE( 001FFB10, 0003BD86 )
WIDE_FIELD_PARSE( 002127E0, 0004B650 )
WIDE_FIELD_PARSE( 00213280, 0004B650 )
WIDE_FIELD_PARSE( 00214140, 00012355 )
WIDE_FIELD_PARSE( 00214620, 00012355 )
WIDE_FIELD_PARSE( 0021A280, 00015654 )
WIDE_FIELD_PARSE( 00220160, 00019772 )
WIDE_FIELD_PARSE( 0022B3B0, 00031A20 )
WIDE_FIELD_PARSE( 0022DB70, 00019772 )
WIDE_FIELD_PARSE( 0022F8A0, 000334F6 )
WIDE_FIELD_PARSE( 002469A0, 00031A20 )
WIDE_FIELD_PARSE( 00249D20, 00005245 )
WIDE_FIELD_PARSE( 0024E6C0, 00015654 )
WIDE_FIELD_PARSE( 00258FB0, 0002AF8B )
WIDE_FIELD_PARSE( 00258FE0, 0002AF8B )
WIDE_FIELD_PARSE( 002596C0, 0002AF8B )
WIDE_FIELD_PARSE( 00259B50, 0002AF8B )
WIDE_FIELD_PARSE( 00259F20, 0002AF8B )
WIDE_FIELD_PARSE( 0025A180, 00005B46 )
WIDE_FIELD_PARSE( 0025ACC0, 0000629E )
WIDE_FIELD_PARSE( 0025CED0, 0002AF8B )
WIDE_FIELD_PARSE( 0025D560, 0002AF8B )
WIDE_FIELD_PARSE( 0025D970, 0000629E )
extern const WideFieldParse WideTbl0025E7F0[];
class GloriousChargeUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The GloriousChargeUpdate factory (friend_newModuleData 0x0011C7D0, see
// GloriousChargeUpdateFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x00018D5E reaches this 30-byte body at RVA 0x0025E7F0.
void GloriousChargeUpdateModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0000629E::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl0025E7F0), 0);
}
WIDE_FIELD_PARSE( 0025F0B0, 0002AF8B )
WIDE_FIELD_PARSE( 0025FCF0, 0000629E )
WIDE_FIELD_PARSE( 00263970, 0002AF8B )
extern const WideFieldParse WideTbl002639A0[];
class PlayerHealSpecialPowerModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The PlayerHealSpecialPower factory (friend_newModuleData 0x00121480, see
// PlayerHealSpecialPowerFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x0003023D reaches this 30-byte body at RVA 0x002639A0.
void PlayerHealSpecialPowerModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0002AF8B::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl002639A0), 0);
}
WIDE_FIELD_PARSE( 002643F0, 0002AF8B )
WIDE_FIELD_PARSE( 00264420, 0002AF8B )
WIDE_FIELD_PARSE( 002647C0, 0002AF8B )
extern const WideFieldParse WideTbl00264AC0[];
class RousingSpeechUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The RousingSpeechUpdate factory passes this module-data builder.
// Retail ILT 0x0002009A reaches this 30-byte body at RVA 0x00264AC0.
void RousingSpeechUpdateModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen0000629E::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl00264AC0), 0);
}
WIDE_FIELD_PARSE( 00265880, 0002AF8B )
WIDE_FIELD_PARSE( 00265AF0, 00005B46 )
WIDE_FIELD_PARSE( 00266210, 00005B46 )
WIDE_FIELD_PARSE( 0026B310, 0002AF8B )
WIDE_FIELD_PARSE( 0026B620, 0002AF8B )
WIDE_FIELD_PARSE( 0026CC50, 0002AF8B )
WIDE_FIELD_PARSE( 0026DF80, 0000629E )
WIDE_FIELD_PARSE( 002B2A80, 00005B46 )
WIDE_FIELD_PARSE( 002B65E0, 0003572E )
WIDE_FIELD_PARSE( 002BC1E0, 0003572E )
WIDE_FIELD_PARSE( 002C5300, 0003572E )
WIDE_FIELD_PARSE( 00751690, 0003B7F0 )
WIDE_FIELD_PARSE( 00759700, 00022584 )
extern const WideFieldParse WideTbl0077DB40[];
class W3DSupplyDrawModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &p);
};

// The W3DSupplyDraw factory (friend_newModuleData 0x006BF3E0, see
// W3DSupplyDrawFriendNewModuleDataThunk.cpp) passes this module-data
// builder: retail ILT 0x000100CD reaches this 30-byte body at RVA 0x0077DB40.
void W3DSupplyDrawModuleData::buildFieldParse(MultiIniFieldParse &p)
{
	Gen00022584::buildFieldParse(reinterpret_cast<WideMulti &>(p));
	p.add(reinterpret_cast<const FieldParse *>(WideTbl0077DB40), 0);
}
WIDE_FIELD_PARSE( 0077E070, 00022584 )

// retail 0x01122168, read from the retail image.
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern const WideFieldParse WideTbl00751690[5];
extern "C" void * const __identifier("?WideTbl00751690@@3QBVWideFieldParse@@B")[20] =
{
	(void *)"StaticModelLODMode", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xC,
	(void *)"ForceToBack", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xD,
	(void *)"StartHidden", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0xE,
	(void *)"FloorFadeRateOnObjectDeath", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x01123260, read from the retail image.
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")();
extern const WideFieldParse WideTbl00759700[5];
extern "C" void * const __identifier("?WideTbl00759700@@3QBVWideFieldParse@@B")[20] =
{
	(void *)"LeftFrontFootBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x15C,
	(void *)"RightFrontFootBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x160,
	(void *)"LeftRearFootBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x164,
	(void *)"RightRearFootBone", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x168,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x011255D8, read from the retail image.
extern const WideFieldParse WideTbl0077DB40[2];
extern "C" void * const __identifier("?WideTbl0077DB40@@3QBVWideFieldParse@@B")[8] =
{
	(void *)"SupplyBonePrefix", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x15C,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x011258D8, read from the retail image.
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?WideTbl0077E070@@3QBVWideFieldParse@@B")[24] =
{
	(void *)"TreadDebrisLeft", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x15C,
	(void *)"TreadDebrisRight", (void *)&__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x160,
	(void *)"TreadAnimationRate", (void *)&__identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x164,
	(void *)"TreadPivotSpeedFraction", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x168,
	(void *)"TreadDriveSpeedFraction", (void *)&__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x16C,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
