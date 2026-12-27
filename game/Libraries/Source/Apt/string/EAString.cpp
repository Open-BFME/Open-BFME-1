// cl: /O2 /DNDEBUG /MD /EHsc

// Retail 0x0089F730 compares a suffix with an EAStringC buffer and replaces
// the object with Left(size - suffixSize) when the suffix matches. The address
// derived method name keeps the original Apt string identity unresolved.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

extern "C" unsigned int strlen(const char *);
extern "C" int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(strlen,memcmp)

struct EAStringData
{
	unsigned short refCount;
	unsigned short size;
	unsigned short maxSize;
	unsigned short hash;
};

struct BfmeStringPool3AF0
{
	void *unused;
	void (__cdecl *free)(void *);
};

extern "C" EAStringData __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A");
#define g_emptyStringData __identifier("?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A")
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

template <typename T>
class EAStringViewBase
{
protected:
	EAStringData *data;

	EAStringViewBase() {}
	EAStringViewBase(const EAStringViewBase &other) : data(other.data) { ++data->refCount; }
	EAStringViewBase(EAStringData *value) : data(value) { ++data->refCount; }
	~EAStringViewBase()
	{
		EAStringData *old = data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}

	friend class EAStringC;
};

class EAStringC : private EAStringViewBase<char>
{
	EAStringC() : EAStringViewBase<char>()
	{
		data = &g_emptyStringData;
		++data->refCount;
	}

	EAStringC(const EAStringC &other) : EAStringViewBase<char>(other) {}

public:
	EAStringC &operator=(const EAStringC &other)
	{
		++other.data->refCount;
		EAStringData *old = data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		data = other.data;
		return *this;
	}

	EAStringC Left(int count) const;
	char *buffer() const { return reinterpret_cast<char *>(data) + 8; }
	Bool rva0089F730(const char *suffix);
	int rva0089E2B0(const char *find, const char *replacement);
};

Bool EAStringC::rva0089F730(const char *suffix)
{
	unsigned int size = data->size;
	unsigned int suffixSize = strlen(suffix);
	if (size < suffixSize)
		return false;
	if (memcmp(buffer() + size - suffixSize, suffix, suffixSize) == 0)
	{
		*this = Left(size - suffixSize);
		return true;
	}
	return false;
}

// Address-derived emission view. Original class and member identities unknown.
// Native wrapper: entry ECX, one stack byte, RET4; forwards callee EAX.
class Rva0089EFE0
{
public:
    int method(char value);
};

int Rva0089EFE0::method(char value)
{
    char text[2] = "*";
    text[0] = value;
    return reinterpret_cast<EAStringC *>(this)->rva0089E2B0(text, "");
}
