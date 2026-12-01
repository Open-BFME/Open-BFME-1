// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: ParseWorldTextBlock (retail 0x003B8610 174 B; a gap claimed through
// its own exception text).  With no INI or instance it throws INIException(3
// "ParseWorldTextBlock::Invalid data passed in."); otherwise the record below is built inline filled through
// INI::initFromINI with the table at VA 0x010ED300 and handed to the
// instance's append routine (0x00443167); the inline virtual destructor restores the vtable (VA 0x010EC784) and releases the string at +0xC.  Address-derived names.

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

class Rva003B8610Record
{
public:
	Rva003B8610Record() : m_04( 0 ), m_08( 0 ), m_flag10( false ) {}
	virtual ~Rva003B8610Record() {}

private:
	Int m_04;
	Int m_08;
	AsciiString m_text;
	bool m_flag10;
};

extern "C" void __identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ED300: 4 FieldParse
// entries and the all-zero 16-byte terminator, 80 B.
extern const FieldParse Rva003B8610RecordFieldParseTable[] =
{
	{ "DelayFromActStart",	__identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "Duration",	__identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "StringTag",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "SummaryEvent",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ 0, 0, 0, 0 }
};

class Rva003B8610Owner
{
public:
	void append( Rva003B8610Record *record );
// Nothing defines this name; the body sits at 0x003B1AE0, and the REL32 this
// caller reaches is the five-byte ILT ?j_00043167@@YAXXZ (gen_small/gthunks_075,
// matched gen-thunk, target 0x003B1AE0) that symbols.csv pins at 0x00043167, so
// bind the name there.
#pragma comment(linker, "/alternatename:?append@Rva003B8610Owner@@QAEXPAVRva003B8610Record@@@Z=?j_00043167@@YAXXZ")
};

// ?ParseWorldTextBlock@@YAXPAVINI@@PAX1PBX@Z
void ParseWorldTextBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B8610Record record;
		ini->initFromINI( &record, Rva003B8610RecordFieldParseTable );
		((Rva003B8610Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseWorldTextBlock::Invalid data passed in." );
}
