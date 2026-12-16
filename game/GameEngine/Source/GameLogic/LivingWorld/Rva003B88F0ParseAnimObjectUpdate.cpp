// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: Rva003B88F0ParseAnimObjectUpdate (retail 0x003B88F0 154 B; a gap claimed through
// its own exception text).  With no INI or instance it throws INIException(3
// "ParseAnimObjectUpdate::Invalid data passed in."); otherwise the record below is built inline filled through
// INI::initFromINI with the table at VA 0x010ED420 and handed to the
// instance's append routine (0x00000000); the out-of-line destructor at 0x003B8850 runs after the append.  Address-derived names.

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

struct Rva003B88F0Record
{
	Rva003B88F0Record() : m_00( 0 ), m_04( 0 ), m_08( 0 ) {}
	~Rva003B88F0Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004ae49@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B88F0Record@@QAE@XZ=?j_0004ae49@@YAXXZ")

	Int m_00, m_04, m_08;
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table INI::initFromINI reads here, defined at retail's own shape:
// 3 FieldParse entries plus the all-zero 16-byte terminator.
extern const FieldParse Rva003B88F0RecordFieldParseTable[] =
{
	{ "PlayerArmy",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x0 },
	{ "CurUnitTemplate",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "NewUnitTemplate",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ 0, 0, 0, 0 }
};

class Rva003B88F0Owner
{
public:
	void append( Rva003B88F0Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_000280ba@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B88F0Owner@@QAEXPAURva003B88F0Record@@@Z=?j_000280ba@@YAXXZ")
};

// ?Rva003B88F0ParseAnimObjectUpdate@@YAXPAVINI@@PAX1PBX@Z
void Rva003B88F0ParseAnimObjectUpdate( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B88F0Record record;
		ini->initFromINI( &record, Rva003B88F0RecordFieldParseTable );
		((Rva003B88F0Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseAnimObjectUpdate::Invalid data passed in." );
}
