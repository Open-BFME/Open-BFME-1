// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseMoveCameraBlock (retail 0x003B7650 161 B; a gap claimed
// through its own exception text).  With no INI or instance it throws
// INIException(3 "ParseMoveCameraBlock::Invalid data passed in."); otherwise a
// 0x20-byte polymorphic record (vtable at VA 0x010EC764 six zeroed dwords and
// a zeroed flag byte) is filled through INI::initFromINI with the table at VA
// 0x010ECD18 and handed to the instance's add routine (thunk 0x00401564).
// Address-derived names.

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

class Rva003B7650Record
{
public:
	Rva003B7650Record() : m_04( 0 ), m_08( 0 ), m_0C( 0 ), m_10( 0 ), m_14( 0 ), m_18( 0 ), m_flag1C( false ) {}
	virtual ~Rva003B7650Record() {}

private:
	Int m_04, m_08, m_0C, m_10, m_14, m_18;
	bool m_flag1C;
};

extern "C" void __identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ECD18: 5 FieldParse
// entries and the all-zero 16-byte terminator, 96 B.
extern const FieldParse Rva003B7650FieldParseTable[] =
{
	{ "DelayFromActStart",	__identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "Position",	__identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "ViewAngle",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x14 },
	{ "ScrollTime",	__identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "SummaryEvent",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c },
	{ 0, 0, 0, 0 }
};

class Rva003B7650Owner
{
public:
	void addMoveCamera( Rva003B7650Record *record );
// Nothing defines this name; the body sits at 0x003B1A30, and the REL32 this
// caller reaches is the five-byte ILT ?j_00001564@@YAXXZ (gen_small/gthunks_000,
// matched gen-thunk, target 0x003B1A30) that symbols.csv pins at 0x00001564, so
// bind the name there.
#pragma comment(linker, "/alternatename:?addMoveCamera@Rva003B7650Owner@@QAEXPAVRva003B7650Record@@@Z=?j_00001564@@YAXXZ")
};

// ?ParseMoveCameraBlock@@YAXPAVINI@@PAX1PBX@Z
void ParseMoveCameraBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B7650Record record;
		ini->initFromINI( &record, Rva003B7650FieldParseTable );
		((Rva003B7650Owner *)instance)->addMoveCamera( &record );
	}
	else
		throw INIException( 3, "ParseMoveCameraBlock::Invalid data passed in." );
}
