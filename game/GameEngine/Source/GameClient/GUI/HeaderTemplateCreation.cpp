// cl: /DNDEBUG /MD /EHsc
// stlport
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>

extern "C" unsigned int __cdecl strlen( const char *text );
#pragma intrinsic(strlen)

template <typename T> class StringBase
{
	friend class AsciiString;

private:
	StringBase( void ) : m_data( 0 ) {}
	StringBase( const StringBase<T> &other );
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();
public:
	void set( const StringBase<T> &other );
private:
public:
	void set( const T *text, int length );
private:

	struct Header;
	Header *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString( void ) : StringBase<char>() {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	using StringBase<char>::set;
	AsciiString &operator=( const AsciiString &other )
	{
		StringBase<char>::set( other );
		return *this;
	}
};

typedef char AsciiStringSizeCheck[(sizeof(AsciiString) == 4) ? 1 : -1];

class INI;
typedef void (__cdecl *INIFieldParseProc)(INI *, void *, void *, const void *);
struct FieldParse
{
	const char *token;
	INIFieldParseProc parse;
	const void *userData;
	int offset;
};

class GameFont;
// Retail 0x010F9830 (64 bytes): the header template field table. The dir32
// record's older spelling of it is ?g_010F9830@@3QBEB.
extern "C" void __identifier("?parseQuotedAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern const FieldParse g_010F9830[] =
{
	{ "Font", __identifier("?parseQuotedAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x08 },
	{ "Point", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x0C },
	{ "Bold", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
	{ 0, 0, 0, 0 }
};

class HeaderTemplate
{
public:
	HeaderTemplate( void );
	GameFont *m_font;
	AsciiString m_name;
	AsciiString m_fontName;
	int m_point;
	unsigned char m_bold;
};

typedef char HeaderTemplateSizeCheck[(sizeof(HeaderTemplate) == 20) ? 1 : -1];

class HeaderTemplateManager
{
public:
	HeaderTemplate *findHeaderTemplate( AsciiString name );
	HeaderTemplate *newHeaderTemplate( AsciiString name );

	// The owning table uses BFME's Font/Point/Bold offsets at +8/+C/+10.
	const FieldParse *getFieldParse( void ) const
	{
		return g_010F9830;
	}

private:
	typedef std::list<HeaderTemplate *> HeaderTemplateList;
	HeaderTemplateList m_headerTemplateList;
};

extern HeaderTemplateManager *TheHeaderTemplateManager;

class INI
{
public:
	const char *getNextToken( const char *separators = 0 );
	void initFromINI( void *instance, const FieldParse *fieldParse );
	static void parseHeaderTemplateDefinition( INI *ini );
};

// ?newHeaderTemplate@HeaderTemplateManager@@QAEPAVHeaderTemplate@@VAsciiString@@@Z
HeaderTemplate *HeaderTemplateManager::newHeaderTemplate( AsciiString name )
{
	HeaderTemplate *headerTemplate = new HeaderTemplate;
	if( !headerTemplate )
		return 0;

	headerTemplate->m_name = name;
	m_headerTemplateList.push_front( headerTemplate );
	return headerTemplate;
}

// ?parseHeaderTemplateDefinition@INI@@SAXPAV1@@Z
void INI::parseHeaderTemplateDefinition( INI *ini )
{
	AsciiString name;
	HeaderTemplate *headerTemplate = 0;
	const char *token = ini->getNextToken();
	name.set( token, token ? (int)strlen( token ) : 0 );
	headerTemplate = TheHeaderTemplateManager->findHeaderTemplate( name );
	if( headerTemplate == 0 )
		headerTemplate = TheHeaderTemplateManager->newHeaderTemplate( name );
	ini->initFromINI( headerTemplate, TheHeaderTemplateManager->getFieldParse() );
}

// Retail reaches these callees at the addresses below, where the matched bodies
// carry the names on the right.
// 0x00887D20
#pragma comment(linker, "/alternatename:?set@?$StringBase@D@@AAEXPBDH@Z=?set@?$StringBase@D@@QAEXPBDH@Z")
