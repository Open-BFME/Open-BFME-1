// ?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME: retail 0x00767FB0 (639 bytes, ret 8), a W3DModelDraw virtual:
// primary-vtable slot 53 of the seven W3DModelDraw-family tables (ILT
// 0x0003116A). It writes the two 24-byte permission lists at +0x58 and +0x4C
// into `out` as "+Perm:%s"/"-Perm:%s" and then "+%s"/"-%s" entries, separated
// by ", " with a newline every `perLine` entries. The method keeps the
// address. Structure from BFME 2's body at 0x000BB4CE; each branch formats and
// appends on its own, as there.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include "ascii_string.h"

typedef int Int;
typedef bool Bool;

// 24-byte list entry: a name and a flag that selects the "-" form.
struct Rva00767FB0Entry
{
	AsciiString m_name;
	Bool m_removed;
	char m_pad005[0x18 - 5];
};

// Retail inlines StringBase<char>::concat(const char *) and
// concat(const StringBase<char> &) here as explicit-length calls.
static inline void inlineConcat(AsciiString *s, const char *text, int len)
{
	static_cast<StringBase<char> *>(s)->concat(text, len);
}

static inline void inlineConcat(AsciiString *s, const AsciiString &t)
{
	const char *data = *reinterpret_cast<const char *const *>(&t);
	static_cast<StringBase<char> *>(s)->concat(data ? data + 8 : "",
		data ? *reinterpret_cast<const unsigned short *>(data + 4) : 0);
}

class W3DModelDraw
{
public:
	virtual void rva00767FB0(AsciiString *out, Int perLine);

private:
	unsigned char m_unmodelled04[0x4C - 4];
	_STL::vector<Rva00767FB0Entry> m_list4C;	///< +0x4C
	_STL::vector<Rva00767FB0Entry> m_list58;	///< +0x58
};

void W3DModelDraw::rva00767FB0(AsciiString *out, Int perLine)
{
	Int i;
	Bool first;
	AsciiString entry;
	Int n;
	Int count;
	if (!out)
		return;

	out->StringBase<char>::clear();
	count = 0;
	first = true;
	n = m_list58.size();
	for (i = 0; i < n; i++)
	{
		const Rva00767FB0Entry &e = m_list58[i];
		if (!first)
			inlineConcat(out, ", ", 2);
		if (count >= perLine)
		{
			count = 0;
			inlineConcat(out, "\n", 1);
		}
		if (e.m_removed)
		{
			entry.format("-Perm:%s", e.m_name.str());
			inlineConcat(out, entry);
		}
		else
		{
			entry.format("+Perm:%s", e.m_name.str());
			inlineConcat(out, entry);
		}
		first = false;
		count++;
	}

	n = m_list4C.size();
	for (i = 0; i < n; i++)
	{
		const Rva00767FB0Entry &e = m_list4C[i];
		if (!first)
			inlineConcat(out, ", ", 2);
		if (count >= perLine)
		{
			count = 0;
			inlineConcat(out, "\n", 1);
		}
		if (e.m_removed)
		{
			entry.format("-%s", e.m_name.str());
			inlineConcat(out, entry);
		}
		else
		{
			entry.format("+%s", e.m_name.str());
			inlineConcat(out, entry);
		}
		first = false;
		count++;
	}
}
