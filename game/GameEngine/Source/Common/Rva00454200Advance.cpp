// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
// stlport

#include "ascii_string.h"
#include <functional>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include <set>

bool operator<(const AsciiString &left, const AsciiString &right);

class DataChunkInput
{
public:
	char readByte();
	int readInt();
	AsciiString readAsciiString();
};

struct DataChunkInfo
{
	char m_label[8];
	unsigned short m_version;
};

extern "C" void __identifier("?refresh@Rva00454200Element@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")() throw(...);
struct Rva00454200Element
{
	__forceinline void refresh()
	{
		union { void (*symbol)(); void (Rva00454200Element::*member)(); } call;
		call.symbol = &__identifier("?refresh@Rva00454200Element@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z");
		(this->*call.member)();
	}
	bool refresh(DataChunkInput &file, DataChunkInfo *info);

private:
	unsigned char m_firstFlag;
	unsigned char m_secondFlag;
	unsigned char m_thirdFlag;
	char m_padding;
	int m_value;
	std::set<AsciiString> m_strings;
};

class Rva00454200Cursor
{
public:
	void advance();

private:
	char m_padding[0x0C];
	Rva00454200Element *m_elements;
	unsigned int m_index;
};

void Rva00454200Cursor::advance()
{
	Rva00454200Element *element = m_elements + m_index++;
	element->refresh();
}

bool Rva00454200Element::refresh(DataChunkInput &file, DataChunkInfo *info)
{
	m_firstFlag = file.readByte() ? true : false;
	m_secondFlag = file.readByte() ? true : false;
	if (info->m_version >= 1)
	{
		m_thirdFlag = file.readByte() ? true : false;
		m_value = file.readInt();
	}
	else
	{
		m_thirdFlag = true;
		m_value = -1;
	}

	std::set<AsciiString> strings;
	int count = file.readInt();
	while (count > 0)
	{
		strings.insert(file.readAsciiString());
		--count;
	}
	m_strings.swap(strings);
	return true;
}
