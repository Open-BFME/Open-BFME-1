// ?parseFontFileName@GlobalLanguage@@SAXPAVINI@@PAX1PBX@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x0043A3B0, 203 bytes: the LocalFontFile field parser. As in Zero Hour,
// the new entry goes to the FRONT of a list embedded in GlobalLanguage (+0x134).
#include "../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
#include <list>

class INI
{
public:
	AsciiString getNextAsciiString();
};

// Copy constructor: retail 0x00439370 (Open2Records.cpp).
class Open2Rec439370
{
public:
	Open2Rec439370() {}
	Open2Rec439370( const Open2Rec439370 &other );

	AsciiString m_at00;
	AsciiString m_at04;
};

class GlobalLanguage
{
public:
	static void parseFontFileName( INI *ini, void *instance, void *store, const void *userData );

	unsigned char m_unmodelled[ 0x134 ];
	_STL::list<Open2Rec439370, _STL::allocator<Open2Rec439370> > m_localFonts;
};

void GlobalLanguage::parseFontFileName( INI *ini, void *instance, void *store, const void *userData )
{
	GlobalLanguage *self = (GlobalLanguage *)instance;
	AsciiString token = ini->getNextAsciiString();
	Open2Rec439370 entry;
	((StringBase<char> &)entry.m_at00).set( (const StringBase<char> &)token );
	self->m_localFonts.push_front( entry );
}
