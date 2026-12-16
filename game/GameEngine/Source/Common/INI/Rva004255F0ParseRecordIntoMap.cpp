// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: INI block parser at 0x004255F0 (105 B): a zeroed (AsciiString
// name + 4-byte value) record local is filled through INI::initFromINI with
// the field table at VA 0x010F1B34 then inserted into the map the store
// argument points at (the red-black tree insert_unique at 0x00424BA0 whose
// pair result comes back through the hidden pointer) and destroyed by the
// record destructor at 0x00423280.  Address-derived names.

#include "../../../Include/Common/FieldParse.h"

#include "ascii_string.h"

struct Rva004255F0Record
{
	Rva004255F0Record() : m_value( 0 ) {}
	~Rva004255F0Record();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004010b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva004255F0Record@@QAE@XZ=?j_0004010b@@YAXXZ")

	AsciiString m_name;
	int m_value;
};

struct Rva004255F0InsertResult
{
	void *m_where;
	bool m_inserted;
};

class Rva004255F0Map
{
public:
	Rva004255F0InsertResult insert_unique( const Rva004255F0Record &record );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002a6b2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?insert_unique@Rva004255F0Map@@QAE?AURva004255F0InsertResult@@ABURva004255F0Record@@@Z=?j_0002a6b2@@YAXXZ")
};

class INI
{
public:
	void initFromINI( void *what, const FieldParse *parseTable );
};

extern const FieldParse Rva004255F0FieldParseTable[];

class Rva004255F0
{
public:
	static void parseRecordIntoMap( INI *ini, void *instance, void *store, const void *userData );
};

// ?parseRecordIntoMap@Rva004255F0@@SAXPAVINI@@PAX1PBX@Z
void Rva004255F0::parseRecordIntoMap( INI *ini, void *, void *store, const void * )
{
	Rva004255F0Record record;
	ini->initFromINI( &record, Rva004255F0FieldParseTable );
	((Rva004255F0Map *)store)->insert_unique( record );
}

// The table this TU's matched body pushes, at retail VA 0x010F1B34: 2 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData, field
// offset) and closed by the all-zero 16-byte terminator, 48 B in all.

extern "C" void __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00018e7b@@YAXXZ" )( INI *, void *, void *, const void * );

extern const FieldParse Rva004255F0FieldParseTable[] =
{
	{ "Side", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x0 },
	{ "Sound", __identifier( "?j_00018e7b@@YAXXZ" ), 0, 0x4 },
	{ 0, 0, 0, 0 }
};
