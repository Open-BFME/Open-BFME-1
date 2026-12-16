// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseEyeTowerPointData (retail 0x003BAE20 157 B; a gap claimed through its
// own exception text).  With no INI or instance it throws INIException(3
// "ParseEyeTowerPointData::Invalid data passed in."); otherwise a 0xc-byte record built by
// the out-of-line constructor at 0x00033488 is filled through
// INI::initFromINI with the table at VA 0x010ED784 handed to the
// instance's append routine (0x0004A354) and destroyed by the out-of-line
// destructor at 0x000195FB.  Address-derived names.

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

class Rva003BAE20Record
{
public:
	Rva003BAE20Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033488@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0Rva003BAE20Record@@QAE@XZ=?j_00033488@@YAXXZ")
	~Rva003BAE20Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000195fb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003BAE20Record@@QAE@XZ=?j_000195fb@@YAXXZ")

private:
	char m_body[ 0xc ];
};

extern const FieldParse Rva003BAE20RecordFieldParseTable[];

class Rva003BAE20Owner
{
public:
	void append( Rva003BAE20Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004a354@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003BAE20Owner@@QAEXPAVRva003BAE20Record@@@Z=?j_0004a354@@YAXXZ")
};

// ?ParseEyeTowerPointData@@YAXPAVINI@@PAX1PBX@Z
void ParseEyeTowerPointData( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003BAE20Record record;
		ini->initFromINI( &record, Rva003BAE20RecordFieldParseTable );
		((Rva003BAE20Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseEyeTowerPointData::Invalid data passed in." );
}

// The table this TU's matched body pushes, at retail VA 0x010ED784: 1 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData 0, field
// offset) and closed by the all-zero 16-byte terminator, 32 B in all.

extern "C" void __identifier( "?j_0000b960@@YAXXZ" )( INI *, void *, void *, const void * );

extern const FieldParse Rva003BAE20RecordFieldParseTable[] =
{
	{ "LookPoint", __identifier( "?j_0000b960@@YAXXZ" ), 0, 0x0 },
	{ 0, 0, 0, 0 }
};
