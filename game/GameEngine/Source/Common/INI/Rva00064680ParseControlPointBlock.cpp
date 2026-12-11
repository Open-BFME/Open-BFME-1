// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: the ControlPoint INI block parser at 0x00064680 (140 B).  Both
// the INI and the instance must be present (else INIException(3
// "ControlPoint::ParseINIBlock::Invalid data passed in.")); a record built by
// the constructor at 0x00064390 (R3ScalarFieldConstructors2.cpp layout) is
// filled through INI::initFromINI with the table at VA 0x010753D0 the
// unsigned +0x18 count is rescaled by the 0.03f constant at VA 0x01075354
// (the fild / sign test / add 2^32 sequence is the unsigned-to-float
// conversion) and the
// record is handed with the instance to the callback the userData argument
// carries.  Address-derived names.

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

class Rva00064390
{
public:
	Rva00064390();
	int m_00, m_04, m_08, m_0C;
	float m_10, m_14;
	unsigned int m_18;
};

extern "C" void __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The table this TU's matched body pushes, at retail VA 0x010753D0: 5 FieldParse
// entries and the all-zero 16-byte terminator, 96 B.
extern const FieldParse Rva00064680FieldParseTable[] =
{
	{ "Position",	__identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x0 },
	{ "Angle",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0xc },
	{ "Time",	__identifier("?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x18 },
	{ "EaseIn",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "EaseOut",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x14 },
	{ 0, 0, 0, 0 }
};
// Retail VA 0x01075354 holds the 0.03f the rescale multiplies by (bytes
// 8f c2 f5 3c). The name is address-derived and shared with the two other TUs
// that read the same constant, so it is defined once here, next to the table
// this TU already owns, and rowed in data_rows.csv.
extern const Real Rva00064680NegativeScale = 0.03f;

// Retail 0x00064020 (31 bytes): the rescale as its own file static; the parser
// inlines it, but VC7.1 still emits a copy that takes the value in EAX.
static unsigned int rva00064020Rescale( unsigned int value )
{
	return (unsigned int)( value * Rva00064680NegativeScale );
}

typedef void ( *Rva00064680Callback )( void *instance, Rva00064390 *record );

class Rva00064680
{
public:
	static void parseControlPointBlock( INI *ini, void *instance, void *store, const void *userData );
};

// ?parseControlPointBlock@Rva00064680@@SAXPAVINI@@PAX1PBX@Z
void Rva00064680::parseControlPointBlock( INI *ini, void *instance, void *, const void *userData )
{
	if( ini && instance )
	{
		Rva00064390 record;
		ini->initFromINI( &record, Rva00064680FieldParseTable );
		record.m_18 = rva00064020Rescale( record.m_18 );
		Rva00064680Callback callback = (Rva00064680Callback)userData;
		if( callback )
			callback( instance, &record );
	}
	else
		throw INIException( 3, "ControlPoint::ParseINIBlock::Invalid data passed in." );
}
