// Ten 96-byte __cdecl INI parse callbacks, each of which builds a
// MultiIniFieldParse on the stack from two field tables and hands it to
// INI::initFromINIMulti:
//
//     MultiIniFieldParse fields;                 (0x84 bytes, zeroed inline)
//     fields.add( <shared base table>() );
//     fields.add( <this callback's table> );
//     ini->initFromINIMulti( instance, fields );
//
// WHAT THE BYTES SHOW, AND WHY THE IDENTITY IS REAL HERE.  Two of the three
// callees are already named in the ledger and their signatures fit the call
// sites exactly: 0x00850920 is
// ?add@MultiIniFieldParse@@QAEXPBUFieldParse@@I@Z (__thiscall, two stack
// arguments, both call sites push a table and a zero) and 0x00851910 is
// ?initFromINIMulti@INI@@QAEXPAXABVMultiIniFieldParse@@@Z (__thiscall on the
// FIRST stack argument, taking the second argument and the address of the
// local).  The 0x84-byte local is MultiIniFieldParse to the byte: sixteen
// pointers, sixteen unsigned offsets, one count.  The zero-fill proves the
// field order as well as the size -- `mov [esp+0x84],esi` before the loop is
// `Count = 0` written FIRST, and the loop body stores [esp+i*4+0x44] before
// [esp+i*4+4], i.e. `Offsets[i] = 0;` before `Fields[i] = 0;`.  Reordering
// either pair changes the bytes.
//
// THE RECEIVER IS A STACK ARGUMENT, NOT ecx.  `mov ecx,[esp+0x94]` reloads the
// first argument into ecx immediately before the call, so these functions are
// __cdecl free functions that call a member on their first parameter -- not
// members themselves.
//
// ARITY IS NOT DECIDED.  A __cdecl `ret` pops nothing, so nothing here
// distinguishes the two arguments the body reads from the four-argument INI
// parse-callback signature these normally have.  Two is spelled because it
// asserts less; if the surrounding family turns out to be
// (INI*, void*, void*, const void*) the body is unchanged.
//
// THE VARYING AXIS IS ONE FIELD AND IT IS NOT EVIDENCE: the address of the
// second field table.  It is a DIR32 operand build.py copies from retail, so
// the ten rows differ in nothing that the comparison can see -- what makes
// them ten rows is that they are ten separate bodies, each naming a different
// table.  The first table comes from a shared niladic getter at 0x002DEEB0
// whose entire body is `mov eax,<table>; ret`, and all ten call it.
//
// IDENTITY IS NOT RECOVERED for the ten callbacks themselves, for their field
// tables, or for the getter; those names are address-derived.  MultiIniFieldParse
// and INI carry their recovered names because the ledger already pins those two
// members at these addresses.

class INI;
typedef void (*INIFieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

#include "../../Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	MultiIniFieldParse()
	{
		Count = 0;
		for( int i = 0; i < 16; ++i )
		{
			Offsets[ i ] = 0;
			Fields[ i ] = 0;
		}
	}
	void add( const FieldParse *, unsigned int = 0 );

private:
	const FieldParse *Fields[ 16 ];
	unsigned int Offsets[ 16 ];
	unsigned int Count;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMulti( void *, const MultiIniFieldParse & );

	static void parseReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseAngleReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseBool( INI *ini, void *instance, void *store, const void *userData );
	static void parseVelocityReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseDurationUnsignedInt( INI *ini, void *instance, void *store, const void *userData );
	static void parseAsciiString( INI *ini, void *instance, void *store, const void *userData );
	static void parseAsciiStringVector( INI *ini, void *instance, void *store, const void *userData );
	static void parseCoord3D( INI *ini, void *instance, void *store, const void *userData );
};

// Upstream object-filter parser: a free __cdecl callback with the same four
// arguments, already in the ledger as ?iniParseObjectFilter@@YAXPAVINI@@PAX1PBX@Z
// at 0x00439865 (retail's own spelling of the name, taken from the ledger), so
// it is declared by its decorated name rather than re-derived here.
extern "C" void __identifier( "?iniParseObjectFilter@@YAXPAVINI@@PAX1PBX@Z" )
	( INI *, void *, void *, const void * );

// Two FieldParse slots store ILT stubs rather than bodies: 0x000324DE forwards
// to ?parseDurationUnsignedInt@INI and 0x00004B47 to the ParalyzeFX parser. The
// resolver follows an E9 stub to its named target, so the stub spelling is the
// one the tables below use.
extern "C" void __identifier( "?j_000324de@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00004b47@@YAXXZ" )( INI *, void *, void *, const void * );

const FieldParse *q4BaseFields002DEEB0();

#define Q4_INI_MULTI_PARSE( T )                                           	extern const FieldParse q4Fields##T[];                                	void Rva##T( INI *ini, void *instance )                               	{                                                                     		MultiIniFieldParse fields;                                        		fields.add( q4BaseFields002DEEB0() );                             		fields.add( q4Fields##T );                                        		ini->initFromINIMulti( instance, fields );                        	}

Q4_INI_MULTI_PARSE( 002DA6F0 )
Q4_INI_MULTI_PARSE( 002DAD80 )
Q4_INI_MULTI_PARSE( 002DC7B0 )
Q4_INI_MULTI_PARSE( 002DC830 )
Q4_INI_MULTI_PARSE( 002DCC80 )
Q4_INI_MULTI_PARSE( 002DD2B0 )
Q4_INI_MULTI_PARSE( 002DDCE0 )
Q4_INI_MULTI_PARSE( 002DE280 )
Q4_INI_MULTI_PARSE( 002DE890 )
Q4_INI_MULTI_PARSE( 002DEC40 )
Q4_INI_MULTI_PARSE( 002DF520 )

// Retail .rdata VA 0x010CEE68 (176 B), the table Rva002DD2B0 adds: ten
// entries plus a zero terminator. ShockWaveAmount/ShockWaveSpeed go through the
// parseVelocityReal ILT 0x00038708 (body 0x000B9D20) and DelayTime through the
// parseDurationUnsignedInt ILT 0x000324DE (body 0x000B9C60).
const FieldParse q4Fields002DD2B0[] =
{
	{ "ShockWaveAmount", INI::parseVelocityReal, 0, 0x58 },
	{ "ShockWaveRadius", INI::parseReal, 0, 0x5C },
	{ "ShockWaveArc", INI::parseAngleReal, 0, 0x60 },
	{ "ShockWaveTaperOff", INI::parseReal, 0, 0x64 },
	{ "ShockWaveSpeed", INI::parseVelocityReal, 0, 0x68 },
	{ "ShockWaveZMult", INI::parseReal, 0, 0x6C },
	{ "DelayTime", INI::parseDurationUnsignedInt, 0, 0x70 },
	{ "InvertShockWave", INI::parseBool, 0, 0x74 },
	{ "FlipDirection", INI::parseBool, 0, 0x75 },
	{ "HeroResist", INI::parseReal, 0, 0x78 },
	{ 0, 0, 0, 0 }
};

// The four tables below are the ones the four callbacks above only
// forward-declared. Each is retail's own entry list read out of .rdata: token
// VA, decorated parser, userData 0, field offset, closed by the all-zero
// 16-byte FieldParse. The parser spellings are the ledger's, and every slot
// offset is the one retail stores. Their literals are each unique in the image
// (one standalone occurrence), and each one sits at the exact VA the slot holds
// -- see targets/game/reverse/identity_evidence/010CEC08-q4Fields-tables.md.

// Retail .rdata VA 0x010CEC08 (128 B), the table Rva002DC830 adds: seven
// entries plus a zero terminator. The two OnEffect switches are adjacent bool
// bytes (0x58, 0x59) after the shared base block the callback prepends, and
// the five ShockWave fields run 0x5C..0x6C as reals -- note that this table
// parses them all through ?parseReal@INI@@SAXPAV1@PAX1PBX@Z (ILT 0x00C52B20),
// not through the parseVelocityReal ILT the sibling 0x010CEE68 table uses.
const FieldParse q4Fields002DC830[] =
{
	{ "ContainTargetOnEffect", INI::parseBool, 0, 0x58 },
	{ "ImpactTargetOnEffect", INI::parseBool, 0, 0x59 },
	{ "ShockWaveAmount", INI::parseReal, 0, 0x5C },
	{ "ShockWaveRadius", INI::parseReal, 0, 0x60 },
	{ "ShockWaveTaperOff", INI::parseReal, 0, 0x64 },
	{ "ShockWaveSpeed", INI::parseReal, 0, 0x68 },
	{ "ShockWaveZMult", INI::parseReal, 0, 0x6C },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CF0C8 (48 B), the table Rva002DE280 adds: two
// AsciiString template names at 0x60 and 0x64, plus the zero terminator.
const FieldParse q4Fields002DE280[] =
{
	{ "WarheadTemplateName", INI::parseAsciiString, 0, 0x60 },
	{ "ProjectileTemplateName", INI::parseAsciiString, 0, 0x64 },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CF178 (64 B), the table Rva002DE890 adds: an object
// filter through the free iniParseObjectFilter callback (0x00439865), the
// spawned object's name and its Coord3D spawn offset, plus the zero terminator.
const FieldParse q4Fields002DE890[] =
{
	{ "ObjectTargetFilter", __identifier( "?iniParseObjectFilter@@YAXPAVINI@@PAX1PBX@Z" ), 0, 0x58 },
	{ "SpawnedObjectName", INI::parseAsciiString, 0, 0x5C },
	{ "SpawnOffset", INI::parseCoord3D, 0, 0x60 },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CF35C (32 B), the table Rva002DF520 adds: a single
// AsciiString key at 0x5C plus the zero terminator.
const FieldParse q4Fields002DF520[] =
{
	{ "WeaponOCLName", INI::parseAsciiString, 0, 0x5C },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CECE0 (16 B), the table Rva002DCC80 adds: the zero
// terminator and nothing else -- the callback contributes no keyword of its own.
const FieldParse q4Fields002DCC80[] =
{
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CE954 (48 B), the table Rva002DAD80 adds: the spawned
// weapon template's name and its duration, parsed by the
// parseDurationUnsignedInt body through its ILT stub.
const FieldParse q4Fields002DAD80[] =
{
	{ "WeaponTemplateName", INI::parseAsciiString, 0, 0x60 },
	{ "Duration", __identifier( "?j_000324de@@YAXXZ" ), 0, 0x5C },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CEFF8 (80 B), the table Rva002DDCE0 adds: a radius, a
// duration through the same stub, the damage arc and the paralyze FX name.
const FieldParse q4Fields002DDCE0[] =
{
	{ "Radius", INI::parseReal, 0, 0x58 },
	{ "Duration", __identifier( "?j_000324de@@YAXXZ" ), 0, 0x5C },
	{ "DamageArc", INI::parseAngleReal, 0, 0x60 },
	{ "ParalyzeFX", __identifier( "?j_00004b47@@YAXXZ" ), 0, 0x64 },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CF234 (48 B), the table Rva002DEC40 adds: the model
// condition name vector and the duration it is held for.
const FieldParse q4Fields002DEC40[] =
{
	{ "ModelConditionNames", INI::parseAsciiStringVector, 0, 0x58 },
	{ "ModelConditionDuration", __identifier( "?j_000324de@@YAXXZ" ), 0, 0x64 },
	{ 0, 0, 0, 0 }
};
