// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseForceBattle (retail 0x003B7DC0 157 B; a gap claimed through its
// own exception text).  With no INI or instance it throws INIException(3
// "ParseForceBattle::Invalid data passed in."); otherwise a 0x28-byte record built by
// the out-of-line constructor at 0x003B7C70 is filled through
// INI::initFromINI with the table at VA 0x010ECEC8 handed to the
// instance's append routine (0x003B18A0) and destroyed by the out-of-line
// destructor at 0x003B7D30.  Address-derived names.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/FieldParse.h"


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
	void initFromINI( void *what, const FieldParse *parseTable );
};

class Rva003B7DC0Record
{
public:
	Rva003B7DC0Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003d361@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0Rva003B7DC0Record@@QAE@XZ=?j_0003d361@@YAXXZ")
	~Rva003B7DC0Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00045e26@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B7DC0Record@@QAE@XZ=?j_00045e26@@YAXXZ")

private:
	char m_body[ 0x28 ];
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ECEC8: 8 FieldParse
// entries and the all-zero 16-byte terminator, 144 B.
extern const FieldParse Rva003B7DC0RecordFieldParseTable[] =
{
	{ "Region",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "EventName",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "Position",	__identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "Movie",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "PlayNextActAfterMovie",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c },
	{ "RemoveEvent",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1d },
	{ "UseArmy",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "ArmyAttackDirection",	__identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x20 },
	{ 0, 0, 0, 0 }
};

class Rva003B7DC0Owner
{
public:
	void append( Rva003B7DC0Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002375e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B7DC0Owner@@QAEXPAVRva003B7DC0Record@@@Z=?j_0002375e@@YAXXZ")
};

// ?ParseForceBattle@@YAXPAVINI@@PAX1PBX@Z
void ParseForceBattle( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B7DC0Record record;
		ini->initFromINI( &record, Rva003B7DC0RecordFieldParseTable );
		((Rva003B7DC0Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseForceBattle::Invalid data passed in." );
}
