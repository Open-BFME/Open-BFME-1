// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: ParseEnableRegion (retail 0x003B7BA0 162 B; a gap claimed through
// its own exception text).  With no INI or instance it throws INIException(3
// "ParseEnableRegion::Invalid data passed in."); otherwise the record below is built inline filled through
// INI::initFromINI with the table at VA 0x010ECE14 and handed to the
// instance's append routine (0x0043847E); the inline virtual destructor restores the vtable (VA 0x010EC76C) and releases the name.  Address-derived names.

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

#include "ascii_string.h"

class Rva003B7BA0Record
{
public:
	virtual ~Rva003B7BA0Record() {}

private:
	AsciiString m_name;
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table INI::initFromINI reads here, defined at retail's own shape:
// 1 FieldParse entries plus the all-zero 16-byte terminator.
extern const FieldParse Rva003B7BA0RecordFieldParseTable[] =
{
	{ "Region",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ 0, 0, 0, 0 }
};

class Rva003B7BA0Owner
{
public:
	void append( Rva003B7BA0Record *record );
// Nothing defines this name; the body sits at 0x003B1850, and the REL32 this
// caller reaches is the five-byte ILT ?j_0003847e@@YAXXZ (gen_small/gthunks_062,
// matched gen-thunk, target 0x003B1850) that symbols.csv pins at 0x0003847E, so
// bind the name there.
#pragma comment(linker, "/alternatename:?append@Rva003B7BA0Owner@@QAEXPAVRva003B7BA0Record@@@Z=?j_0003847e@@YAXXZ")
};

// ?ParseEnableRegion@@YAXPAVINI@@PAX1PBX@Z
void ParseEnableRegion( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B7BA0Record record;
		ini->initFromINI( &record, Rva003B7BA0RecordFieldParseTable );
		((Rva003B7BA0Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseEnableRegion::Invalid data passed in." );
}
