// cl: /DNDEBUG /MD /EHs-c- /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#include <vector>

#include "../../Include/Common/ScalarTypes.h"


extern "C" int __cdecl memcmp(const void *buf1, const void *buf2, unsigned int count);
#pragma intrinsic(memcmp)

struct BfmeStringData
{
	UnsignedShort m_refCount;
	UnsignedShort m_numCharsAllocated;
	UnsignedShort m_len;
	UnsignedShort m_pad;
};

class AsciiString
{
public:
	BfmeStringData *m_data;
};

// Free function, not a member, so no ?compare@AsciiString COMDAT is emitted
// (retail inlines the compare here; its out-of-line body is the ILT thunk).
// @ai-edited
static int bfmeCompareInline(const AsciiString &self, const AsciiString &that)
{
	Int thatLen = that.m_data ? that.m_data->m_len : 0;
	const char *thatData = that.m_data ? (const char *)(that.m_data + 1) : "";
	Int thisLen = self.m_data ? self.m_data->m_len : 0;
	const char *thisData = self.m_data ? (const char *)(self.m_data + 1) : "";
	Int n = thisLen < thatLen ? thisLen : thatLen;
	Int c = memcmp(thisData, thatData, n);
	if (c != 0)
		return c;
	return thisLen - thatLen;
}

static bool operator==(const AsciiString &a, const AsciiString &b)
{
	return bfmeCompareInline(a, b) == 0;
}

class Gen_003BEA30
{
public:
	char m_pad[0x10];
	AsciiString m_second;
};

class Gen_003BEBA0
{
public:
	Gen_003BEA30 *find(const AsciiString &name) const;

private:
	char m_head[0x38];
	_STL::vector<Gen_003BEA30 *> m_vec;
};

Gen_003BEA30 *Gen_003BEBA0::find(const AsciiString &name) const
{
	for (unsigned int i = 0; i < m_vec.size(); ++i)
		if (m_vec[i]->m_second == name)
			return m_vec[i];
	return 0;
}
