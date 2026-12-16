// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: Rva00365B40 (retail 0x00365B40 178 B; a gap claimed through its
// own exception text -- the target-table estimate 0x00365BAC/70 landed
// mid-body, the real start is the byte after the previous 0xCC run at
// 0x00365B40).  The name "ParseEnableRegion" from the exception literal is
// already claimed by a distinct landed body at 0x003B7BA0 (same message text,
// different function), so this one keeps its address-derived name.  With no
// INI or instance it throws INIException(3
// "ParseEnableRegion::Invalid data passed in."); otherwise a 0xB4-byte record
// built by the out-of-line constructor is filled through INI::initFromINI
// with the table at VA 0x010E8FE8, handed to the instance's append routine,
// and destroyed by the out-of-line destructor.  Address-derived names.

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

class Rva00365B40Record
{
public:
	Rva00365B40Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000b30c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0Rva00365B40Record@@QAE@XZ=?j_0000b30c@@YAXXZ")
	~Rva00365B40Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000257ed@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva00365B40Record@@QAE@XZ=?j_000257ed@@YAXXZ")

private:
	char m_body[ 0xB4 ];
};

extern const FieldParse Rva00365B40RecordFieldParseTable[];

class Rva00365B40Owner
{
public:
	void append( Rva00365B40Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000c405@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva00365B40Owner@@QAEXPAVRva00365B40Record@@@Z=?j_0000c405@@YAXXZ")
};

// ?Rva00365B40@@YAXPAVINI@@PAX1PBX@Z
void Rva00365B40( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva00365B40Record record;
		ini->initFromINI( &record, Rva00365B40RecordFieldParseTable );
		((Rva00365B40Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseEnableRegion::Invalid data passed in." );
}

// The table this TU's matched body pushes, at retail VA 0x010E8FE8: 3 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData 0, field
// offset) and closed by the all-zero 16-byte terminator, 64 B in all.

extern "C" void __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );

extern const FieldParse Rva00365B40RecordFieldParseTable[] =
{
	{ "ThingTemplate", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x4 },
	{ "Quantity", __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x34 },
	{ "Default", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x38 },
	{ 0, 0, 0, 0 }
};
