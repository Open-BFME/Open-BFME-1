// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
//
// An eight-byte record's vector, instantiated for the rows its helpers claim. INI's
// line array itself is TextFile, Libraries/Source/file/TextFile.cpp.

#include <vector>

typedef char Char;
typedef int Int;
typedef int Bool;

struct INILine
{
	const char *m_text;		// +0x00 -- what getText returns
	Int m_unknown4;			// +0x04 -- neither body reads it
};

template class std::vector<INILine>;

// ?Rva001F9140NoOp@@YAXXZ
void Rva001F9140NoOp()
{
}
