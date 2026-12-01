// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: ParseLivingWorldCampaignAct (retail 0x003B2BB0 286 B; a gap
// claimed through its exception texts).  With no INI or instance it throws
// INIException(3 "ParseLivingWorldCampaignAct::Invalid data passed in.") --
// written as an early throw so the two exception temporaries get their own
// frame slots; the act name is read into an AsciiString whose Int length
// (movzx of the word four bytes into the string data) must not be zero else
// INIException(3 "ParseLivingWorldCampaignAct::No act name specified.");
// a 0xDC-byte act record built by the out-of-line constructor at 0x003AA0F8
// from the name is filled through INI::initFromINI with the table at VA
// 0x010EC9B8 handed to the instance's append routine (0x00444A17) and
// destroyed by the out-of-line destructor at 0x0040817A before the name is
// released.  Address-derived names.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/FieldParse.h"

struct Rva003B2BB0StringData
{
	unsigned short m_refCount;
	unsigned short m_numCharsAllocated;
	unsigned short m_length;
	unsigned short m_pad;
};

#include "ascii_string.h"

class INIException
{
public:
	INIException( Int code, const char *msg, ... );
	INIException( const INIException &other );
	~INIException();

private:
	Int m_code;
	const char *m_msg;
};

class INI
{
public:
	const char *getNextToken( const char *seps = 0 );
	void initFromINI( void *what, const FieldParse *parseTable );
};

class Rva003B2BB0Record
{
public:
	Rva003B2BB0Record( const AsciiString &name );
	~Rva003B2BB0Record();

private:
	char m_body[ 0xDC ];
};

extern const FieldParse Rva003B2BB0FieldParseTable[];

class Rva003B2BB0Owner
{
public:
	void append( Rva003B2BB0Record *record );
};

// ?ParseLivingWorldCampaignAct@@YAXPAVINI@@PAX1PBX@Z
void ParseLivingWorldCampaignAct( INI *ini, void *instance, void *, const void * )
{
	if( !ini || !instance )
		throw INIException( 3, "ParseLivingWorldCampaignAct::Invalid data passed in." );
	AsciiString name( ini->getNextToken() );
	Int length = name.getLength();
	if( !length )
		throw INIException( 3, "ParseLivingWorldCampaignAct::No act name specified." );
	Rva003B2BB0Record record( name );
	ini->initFromINI( &record, Rva003B2BB0FieldParseTable );
	((Rva003B2BB0Owner *)instance)->append( &record );
}

// The table this TU's matched body pushes, at retail VA 0x010EC9B8: 18 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData 0, field
// offset) and closed by the all-zero 16-byte terminator, 304 B in all.

extern "C" void __identifier( "?j_0002d943@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_000139e4@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00005a4c@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0000d8fa@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0002e974@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00020fa4@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0003db4f@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00034cd4@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00029ca3@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0002c65b@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00044382@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0003d212@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0003d04b@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0004ad5e@@YAXXZ" )( INI *, void *, void *, const void * );

extern const FieldParse Rva003B2BB0FieldParseTable[] =
{
	{ "EnableRegion", __identifier( "?j_0002d943@@YAXXZ" ), 0, 0x0 },
	{ "ForceBattle", __identifier( "?j_000139e4@@YAXXZ" ), 0, 0x0 },
	{ "SpawnArmy", __identifier( "?j_00005a4c@@YAXXZ" ), 0, 0x0 },
	{ "DespawnArmy", __identifier( "?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x38 },
	{ "CallActSubroutine", __identifier( "?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x44 },
	{ "JumpToAct", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x50 },
	{ "MoveArmy", __identifier( "?j_0000d8fa@@YAXXZ" ), 0, 0x0 },
	{ "ToggleArmyControl", __identifier( "?j_0002e974@@YAXXZ" ), 0, 0x0 },
	{ "RegionReinforcements", __identifier( "?j_00020fa4@@YAXXZ" ), 0, 0x0 },
	{ "MergePlayerArmy", __identifier( "?j_0003db4f@@YAXXZ" ), 0, 0x0 },
	{ "MoveCamera", __identifier( "?j_00034cd4@@YAXXZ" ), 0, 0x0 },
	{ "SplineCamera", __identifier( "?j_00029ca3@@YAXXZ" ), 0, 0x0 },
	{ "WorldText", __identifier( "?j_0002c65b@@YAXXZ" ), 0, 0x0 },
	{ "AudioEvent", __identifier( "?j_00044382@@YAXXZ" ), 0, 0x0 },
	{ "EndAct", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0xD8 },
	{ "UpdateAnimObject", __identifier( "?j_0003d212@@YAXXZ" ), 0, 0x0 },
	{ "EyeTowerPoints", __identifier( "?j_0003d04b@@YAXXZ" ), 0, 0x0 },
	{ "ModifyArmyEntry", __identifier( "?j_0004ad5e@@YAXXZ" ), 0, 0x0 },
	{ 0, 0, 0, 0 }
};
