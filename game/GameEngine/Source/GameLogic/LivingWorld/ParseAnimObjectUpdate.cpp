// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseAnimObjectUpdate (retail 0x003B8770 158 B; a gap claimed through
// its own exception text).  With no INI or instance it throws INIException(3
// "ParseAnimObjectUpdate::Invalid data passed in."); otherwise the record below is built inline filled through
// INI::initFromINI with the table at VA 0x010ED3B8 and handed to the
// instance's append routine (0x00000000); the out-of-line destructor at 0x003B8710 runs after the append.  Address-derived names.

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

struct Rva003B8770Record
{
	Rva003B8770Record() : m_00( 0 ), m_04( 0 ), m_08( 0 ), m_0C( 0 ) {}
	~Rva003B8770Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00034ae0@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B8770Record@@QAE@XZ=?j_00034ae0@@YAXXZ")

	Int m_00, m_04, m_08, m_0C;
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table INI::initFromINI reads here, defined at retail's own shape:
// 2 FieldParse entries plus the all-zero 16-byte terminator.
extern const FieldParse Rva003B8770RecordFieldParseTable[] =
{
	{ "AnimObjectName",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x0 },
	{ "WorldPos",	__identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ 0, 0, 0, 0 }
};

class Rva003B8770Owner
{
public:
	void append( Rva003B8770Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000ffb5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B8770Owner@@QAEXPAURva003B8770Record@@@Z=?j_0000ffb5@@YAXXZ")
};

// ?ParseAnimObjectUpdate@@YAXPAVINI@@PAX1PBX@Z
void ParseAnimObjectUpdate( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B8770Record record;
		ini->initFromINI( &record, Rva003B8770RecordFieldParseTable );
		((Rva003B8770Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseAnimObjectUpdate::Invalid data passed in." );
}
