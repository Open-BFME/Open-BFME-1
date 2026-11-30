// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: Rva003BAA70ParseArmyMoveToBlock (retail 0x003BAA70 157 B; a gap claimed through its
// own exception text).  With no INI or instance it throws INIException(3
// "ParseArmyMoveToBlock::Invalid data passed in."); otherwise a 0x24-byte record built by
// the out-of-line constructor at 0x0002D3A8 is filled through
// INI::initFromINI with the table at VA 0x010ED540 handed to the
// instance's append routine (0x00020E64) and destroyed by the out-of-line
// destructor at 0x00044BB1.  Address-derived names.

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

class Rva003BAA70Record
{
public:
	Rva003BAA70Record();
	~Rva003BAA70Record();

private:
	char m_body[ 0x24 ];
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ED540: 6 FieldParse
// entries and the all-zero 16-byte terminator, 112 B.
extern const FieldParse Rva003BAA70RecordFieldParseTable[] =
{
	{ "Name",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c },
	{ "Faction",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "StartPosition",	__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "AllowInActs",	__identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "IsPlayer",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "TeamID",	__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x20 },
	{ 0, 0, 0, 0 }
};

class Rva003BAA70Owner
{
public:
	void append( Rva003BAA70Record *record );
};

// ?Rva003BAA70ParseArmyMoveToBlock@@YAXPAVINI@@PAX1PBX@Z
void Rva003BAA70ParseArmyMoveToBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003BAA70Record record;
		ini->initFromINI( &record, Rva003BAA70RecordFieldParseTable );
		((Rva003BAA70Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseArmyMoveToBlock::Invalid data passed in." );
}
