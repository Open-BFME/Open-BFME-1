// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseArmyMoveToBlock (retail 0x003B8190 157 B; a gap claimed through its
// own exception text).  With no INI or instance it throws INIException(3
// "ParseArmyMoveToBlock::Invalid data passed in."); otherwise a 0x20-byte record built by
// the out-of-line constructor at 0x00044823 is filled through
// INI::initFromINI with the table at VA 0x010ED108 handed to the
// instance's append routine (0x00003ADA) and destroyed by the out-of-line
// destructor at 0x00023AFB.  Address-derived names.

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

class Rva003B8190Record
{
public:
	Rva003B8190Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00044823@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0Rva003B8190Record@@QAE@XZ=?j_00044823@@YAXXZ")
	~Rva003B8190Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00023afb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B8190Record@@QAE@XZ=?j_00023afb@@YAXXZ")

private:
	char m_body[ 0x20 ];
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ED108: 6 FieldParse
// entries and the all-zero 16-byte terminator, 112 B.
extern const FieldParse Rva003B8190RecordFieldParseTable[] =
{
	{ "Name",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "MoveTo",	__identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "PlayNextActAfterMove",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "PalantirMovie",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x14 },
	{ "IconSize",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "MoveSpeed",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c },
	{ 0, 0, 0, 0 }
};

class Rva003B8190Owner
{
public:
	void append( Rva003B8190Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00003ada@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B8190Owner@@QAEXPAVRva003B8190Record@@@Z=?j_00003ada@@YAXXZ")
};

// ?ParseArmyMoveToBlock@@YAXPAVINI@@PAX1PBX@Z
void ParseArmyMoveToBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B8190Record record;
		ini->initFromINI( &record, Rva003B8190RecordFieldParseTable );
		((Rva003B8190Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseArmyMoveToBlock::Invalid data passed in." );
}
