// ?parseFontDefaultSettings@@YAXPAVINI@@@Z
// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/asciistring_downloadmanager

// The block registry names 0x00477320 as FontDefaultSettings. The FieldParse
// table at 0x010F76AC names its Antialiased field at offset 0x08.

#include "ascii_string.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/FieldParse.h"

extern const FieldParse g_010F76AC[];

class INIException
{
public:
	INIException( int code, const char *format, ... );
	INIException( const INIException &other );
	~INIException();

private:
	char *m_failureMessage;
	int m_argCount;
};

class INI
{
public:
	AsciiString getNextQuotedAsciiString();
	const char *getNextTokenOrNull( const char *separators = 0 );
	void initFromINI( void *instance, const FieldParse *parseTable );

	static void parseBool( INI *ini, void *instance, void *store, const void *userData );
};

extern "C" __declspec( dllimport ) double __cdecl atof( const char *text );

class FontLibrary;
extern FontLibrary *TheFontLibrary;

// The two comparisons read the readonly 0.0f at VA 0x01075350,
// independently verified by data_rows.csv's ?g_rva01075350@@3MB row.

extern int g_target_00472DD0;

class RefCounted
{
public:
	virtual void release( unsigned int count );

	int m_references;
};

class __declspec( novtable ) FontDefaultSettings : public RefCounted
{
	public:
	FontDefaultSettings()
	{
		m_references = 0;
		*(unsigned int *)this = (unsigned int)&g_target_00472DD0;
	}

	unsigned char m_antialiased;
};


extern void j_0001ab6d();
extern void j_0002e622();

static __forceinline void releaseSettings( RefCounted *settings )
{
	if ( --settings->m_references <= 0 )
	{
		settings->release( 1 );
	}
}

class FontDefaultSettingsRef
{
public:
	FontDefaultSettingsRef( FontDefaultSettings *value ) : m_value( value )
	{
		if ( m_value != 0 )
			++m_value->m_references;
	}

	FontDefaultSettingsRef &operator=( const FontDefaultSettingsRef &other )
	{
		if ( this != &other )
		{
			FontDefaultSettings *value = other.m_value;
			if ( value != 0 )
				++value->m_references;
			if ( m_value != 0 )
				releaseSettings( m_value );
			m_value = 0;
			m_value = value;
		}
		return *this;
	}

	~FontDefaultSettingsRef()
	{
		if ( m_value != 0 )
			releaseSettings( m_value );
	}

	FontDefaultSettings *m_value;
};

// The retail destructor at 0x00476440 releases a ref-counted pointer at +0x08
// and an out-of-line member at +0x0C; operator new here asks for 0x18 bytes.
class Rva00476440 : public RefCounted
{
public:
	Rva00476440();

	FontDefaultSettingsRef m_ref08;
	char m_data[ 0x0C ];
};

class Rva00476440Ref
{
public:
	Rva00476440Ref( Rva00476440 *value ) : m_value( value )
	{
		if ( m_value != 0 )
			++m_value->m_references;
	}

	Rva00476440Ref &operator=( Rva00476440 *value )
	{
		if ( value != m_value )
		{
			if ( m_value != 0 )
			{
				releaseSettings( m_value );
				m_value = 0;
			}
			m_value = value;
			if ( m_value != 0 )
				++m_value->m_references;
		}
		return *this;
	}

	Rva00476440 *m_value;
};

class FontNameMapRoute
{
public:
	typedef Rva00476440Ref * (FontNameMapRoute::*Call)( const AsciiString & );
};

class FontSizeMapRoute
{
public:
	typedef FontDefaultSettingsRef * (FontSizeMapRoute::*Call)( const int & );
};

// ?parseFontDefaultSettings@@YAXPAVINI@@@Z
void __cdecl parseFontDefaultSettings( INI *ini )
{
	union { Real value; int slot; } pointSize;
	AsciiString name = ini->getNextQuotedAsciiString();
	pointSize.value = -1.0f;
	const char *token = ini->getNextTokenOrNull();
	if ( token != 0 )
	{
		pointSize.value = (Real)atof( token );
		if ( pointSize.value <= 0.0f )
			throw INIException( 3, "Invalid font point size specified: %f.  Must be greater than or equal to 1", pointSize.value );
	}

	FontDefaultSettingsRef settings( new FontDefaultSettings );
	settings.m_value->m_antialiased = 1;
	ini->initFromINI( settings.m_value, g_010F76AC );

	union { void (*address)(); FontNameMapRoute::Call member; } findName =
		{ j_0002e622 };
	Rva00476440Ref *nameSlot =
		( ( (FontNameMapRoute *)((char *)TheFontLibrary + 0x10) )->*findName.member )( name );
	if ( nameSlot->m_value == 0 )
	{
		*nameSlot = new Rva00476440;
	}

	if ( pointSize.value >= 0.0f )
	{
		int size = (int)pointSize.value;
		Rva00476440 *table = nameSlot->m_value;
		union { void (*address)(); FontSizeMapRoute::Call member; } findSize =
			{ j_0001ab6d };
		FontDefaultSettingsRef *sizeSlot =
			( ( (FontSizeMapRoute *)((char *)table + 0x0C) )->*findSize.member )( size );
		*sizeSlot = settings;
	}
	else
	{
		nameSlot->m_value->m_ref08 = settings;
	}
}

// Retail .rdata VA 0x010F76AC (32 B), the table this handler hands to
// INI::initFromINI right after it allocates the FontDefaultSettings block: one
// `Antialiased` bool at +0x08, closed by the all-zero 16-byte FieldParse. The
// keyword literal sits at 0x010F769C and occurs exactly once as a standalone
// string in the image, and the parser slot is ?parseBool@INI's ILT
// 0x00C52E00 -- both read from retail, see
// targets/game/reverse/identity_evidence/010F76AC-g_010F76AC.md.
const FieldParse g_010F76AC[] =
{
	{ "Antialiased", INI::parseBool, 0, 0x8 },
	{ 0, 0, 0, 0 }
};
