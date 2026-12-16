// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: Rva003B7F90ParseArmyMoveToBlock (retail 0x003B7F90 202 B; a gap claimed through
// its own exception text).  With no INI or instance it throws INIException(3
// "ParseArmyMoveToBlock::Invalid data passed in."); otherwise the record below is built inline filled through
// INI::initFromINI with the table at VA 0x010ECFF0 and handed to the
// instance's append routine (0x00000000); the out-of-line destructor (the BfmeOwnVUO dtor row) runs after the append.  Address-derived names.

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

class Rva003B7F90Record
{
public:
	Rva003B7F90Record() : m_04( 0 ), m_08( 0 ), m_0C( 0 ), m_10( 0 ), m_14( 0 ), m_flag18( false ), m_flag19( false ), m_1C( 0 ), m_20( 0 ), m_24( 0 ), m_28( 0 ), m_flag2C( false ) {}
	virtual ~Rva003B7F90Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00006253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva003B7F90Record@@UAE@XZ=?j_00006253@@YAXXZ")

private:
	Int m_04, m_08, m_0C, m_10, m_14;
	bool m_flag18, m_flag19;
	Int m_1C, m_20, m_24, m_28;
	bool m_flag2C;
};

extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010ECFF0: 11 FieldParse
// entries and the all-zero 16-byte terminator, 192 B.
extern const FieldParse Rva003B7F90RecordFieldParseTable[] =
{
	{ "Name",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x4 },
	{ "Icon",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x8 },
	{ "Banner",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "Position",	__identifier("?parseCoord2D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "PlayerControlled",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "PlayerOwned",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x19 },
	{ "PlayerArmy",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x1c },
	{ "PalantirMovie",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x20 },
	{ "IconSize",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x24 },
	{ "Faction",	__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x28 },
	{ "IsCity",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x2c },
	{ 0, 0, 0, 0 }
};

class Rva003B7F90Owner
{
public:
	void append( Rva003B7F90Record *record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d1d3@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?append@Rva003B7F90Owner@@QAEXPAVRva003B7F90Record@@@Z=?j_0001d1d3@@YAXXZ")
};

// ?Rva003B7F90ParseArmyMoveToBlock@@YAXPAVINI@@PAX1PBX@Z
void Rva003B7F90ParseArmyMoveToBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B7F90Record record;
		ini->initFromINI( &record, Rva003B7F90RecordFieldParseTable );
		((Rva003B7F90Owner *)instance)->append( &record );
	}
	else
		throw INIException( 3, "ParseArmyMoveToBlock::Invalid data passed in." );
}
