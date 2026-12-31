extern "C" __declspec(dllimport) char *__cdecl strncpy(char *destination, const char *source,
	unsigned int count);
extern const char g_Rva0107301CEmptyString[];

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

struct BfmeSubBSD
{
	unsigned char m_bfmeHead[4];
};

AsciiString bfmeDoBSD(void *what)
{
	char buffer[0x8000];
	const char *source = (const char *)what;

	if (source == 0)
		source = g_Rva0107301CEmptyString;
	else if (*source == '.')
		++source;

	strncpy(buffer, source, 0x7fff);
	char *cursor = buffer;
	if (buffer[0] != 0)
	{
		do
		{
			if (*cursor == '.')
				*cursor = '/';
			++cursor;
		}
		while (*cursor != 0);
	}

	AsciiString text(buffer);
	return AsciiString(text);
}

// The owning API is not identified; retain the body address in this
// address-derived name.  The operation is the slash-to-dot counterpart of
// bfmeDoBSD above.
AsciiString Rva0046F6F0SlashToDot(void *what)
{
	char buffer[0x8000];
	const char *source = (const char *)what;

	if (source == 0)
		source = g_Rva0107301CEmptyString;
	else if (*source == '/')
		++source;

	strncpy(buffer, source, 0x7fff);
	char *cursor = buffer;
	if (buffer[0] != 0)
	{
		do
		{
			if (*cursor == '/')
				*cursor = '.';
			++cursor;
		}
		while (*cursor != 0);
	}

	AsciiString text(buffer);
	return AsciiString(text);
}

void bfmeDoBSD(BfmeSubBSD *sub, void *what);

class BfmeThingBSD
{
public:
	BfmeThingBSD *bfmeGoBSD(char kind, void *what);
	char m_bfmeKind;
	unsigned char m_bfmePad[3];
	BfmeSubBSD m_bfmeSub;
};

BfmeThingBSD *BfmeThingBSD::bfmeGoBSD(char kind, void *what)
{
	m_bfmeKind = kind;
	bfmeDoBSD(&m_bfmeSub, what);
	return this;
}

// 0x00888BC0: StringBase<char> text constructor.

// 0x00041AFB (ILT, body 0x0046F800): the normalizer defined above.
#pragma comment(linker, "/alternatename:?bfmeDoBSD@@YAXPAUBfmeSubBSD@@PAX@Z=?bfmeDoBSD@@YA?AVAsciiString@@PAX@Z")
