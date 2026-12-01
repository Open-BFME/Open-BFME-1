// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// LibraryMap constructor parsed by PlayerAITypeSet::parseBlock at 0x000DEEC0.

#include <string.h>
#include <vector>

#include "ascii_string.h"

#include "../../Include/Common/FieldParse.h"
extern const FieldParse g_01084130[];

class INI
{
public:
	const char *getNextToken(const char *separators = 0);
	void initFromINI(void *instance, const FieldParse *parseTable);
};

class LibraryMap
{
public:
	LibraryMap(INI *ini);

private:
	AsciiString m_name;
	std::vector<AsciiString> m_libraryMaps;
};

LibraryMap::LibraryMap(INI *ini)
{
	INI *source = ini;
	const char *name = source->getNextToken();
	int length = name != 0 ? (int)strlen(name) : 0;
	((StringBase<char> *)this)->set(name, length);
	source->initFromINI(this, g_01084130);
}

// The table this TU's matched body pushes, at retail VA 0x01084130: 1 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData, field
// offset) and closed by the all-zero 16-byte terminator, 32 B in all.  The single keyword is a LibraryMap name the parse
// callback appends to the vector at +0x4 through the stub 0x0003D834.

extern "C" void __identifier( "?j_0003d834@@YAXXZ" )( INI *, void *, void *, const void * );

const FieldParse g_01084130[] =
{
	{ "LibraryMap", __identifier( "?j_0003d834@@YAXXZ" ), 0, 0x0 },
	{ 0, 0, 0, 0 }
};
