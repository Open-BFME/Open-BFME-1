// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseMergeArmyBlock (retail 0x003B8500 157 B; a gap claimed through its
// own exception text).  With no INI or instance it throws INIException(3
// "ParseMergeArmyBlock::Invalid data passed in."); otherwise a 0x14-byte record built by
// the out-of-line constructor at 0x003B83C0 is filled through
// INI::initFromINI with the table at VA 0x010ED258 handed to the
// instance's append routine (0x003B19E0) and destroyed by the out-of-line
// destructor at 0x003B8450.  Address-derived names.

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

class Rva003B8500Record
{
public:
	Rva003B8500Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033942@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0Rva003B8500Record@@QAE@XZ=?j_00033942@@YAXXZ")
	~Rva003B8500Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00013228@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B8500Record@@QAE@XZ=?j_00013228@@YAXXZ")

private:
	char m_body[ 0x14 ];
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ED258: 4 FieldParse
// entries and the all-zero 16-byte terminator, 80 B.
extern const FieldParse Rva003B8500RecordFieldParseTable[] =
{
	{ "SourceArmy",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "DestArmy",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "SplitArmyTemplate",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "SplitArmy",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ 0, 0, 0, 0 }
};

class Rva003B8500Owner
{
public:
	void append( Rva003B8500Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00016cf2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B8500Owner@@QAEXPAVRva003B8500Record@@@Z=?j_00016cf2@@YAXXZ")
};

// ?ParseMergeArmyBlock@@YAXPAVINI@@PAX1PBX@Z
void ParseMergeArmyBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B8500Record record;
		ini->initFromINI( &record, Rva003B8500RecordFieldParseTable );
		((Rva003B8500Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseMergeArmyBlock::Invalid data passed in." );
}
