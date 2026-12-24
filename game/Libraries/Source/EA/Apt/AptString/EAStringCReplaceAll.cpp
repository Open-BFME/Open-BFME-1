// cl: /O2 /DNDEBUG /MD /EHsc
// The Apt string's replace-all, retail 0x0089E2B0, 503 bytes.
// The reserve constructor it calls (EAStringCReserveCtor.cpp) is repeated here:
// with that body visible the compiler knows the new string's address is not kept,
// and the registers follow.

#pragma intrinsic(memcpy)
extern "C" unsigned int __cdecl strlen(const char *);
extern "C" char *__cdecl strstr(const char *, const char *);
#pragma intrinsic(strlen)
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);

struct BfmeStringPool3AF0
{
	void *m_unused;
	void (__cdecl *free)(void *storage);
};

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

struct BfmeAllocVKJ
{
	void *(__cdecl *allocate)(unsigned int);
	void (__cdecl *free)(void *);
};

class EAStringC
{
public:
	class StringDataC
	{
	public:
		unsigned short m_uRefCount;
		unsigned short m_uSize;
		unsigned short m_uMaxSize;
		unsigned short m_uHash;
	};

private:
	StringDataC *m_pData;

public:
	__declspec(noinline) EAStringC(unsigned int nSize);
	~EAStringC()
	{
		StringDataC *data = m_pData;
		if (--data->m_uRefCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	int rva0089E2B0(const char *find, const char *replacement);
	__forceinline EAStringC &operator=(const EAStringC &other)
	{
		++other.m_pData->m_uRefCount;
		StringDataC *old = m_pData;
		if (--old->m_uRefCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_pData = other.m_pData;
		return *this;
	}
	char *GetInternalBuffer() const { return reinterpret_cast<char *>(m_pData) + sizeof(StringDataC); }
};

// The shared empty string block at 0x012D5298, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.
extern EAStringC::StringDataC g_rva012D5298Empty;

inline EAStringC::EAStringC(unsigned int nSize)
{
	if (nSize)
	{
		unsigned int alloc = (nSize + 12) & ~3u;
		m_pData = (StringDataC *)reinterpret_cast<BfmeAllocVKJ *>(g_rva01337A30AllocPair)->allocate(alloc);
		m_pData->m_uRefCount = 1;
		m_pData->m_uMaxSize = (unsigned short)(alloc - 9);
		m_pData->m_uSize = 0;
		m_pData->m_uHash = 0;
		reinterpret_cast<char *>(m_pData)[sizeof(StringDataC)] = 0;
	}
	else
	{
		m_pData = &g_rva012D5298Empty;
		++g_rva012D5298Empty.m_uRefCount;
	}
}

// Replaces every "find" in the string and returns how many there were.
int EAStringC::rva0089E2B0(const char *find, const char *replacement)
{
	int findLength = strlen(find);
	if (findLength == 0)
		return 0;

	int replacementLength = strlen(replacement);

	int count = 0;
	const char *next = GetInternalBuffer();
	while ((next = strstr(next, find)) != 0)
	{
		++count;
		next += findLength;
	}
	if (count == 0)
		return 0;

	int newLength = m_pData->m_uSize;
	newLength += (replacementLength - findLength) * count;
	EAStringC result(newLength);
	const char *source = GetInternalBuffer();
	char *destinationStart = result.GetInternalBuffer();
	char *destination = destinationStart;

	for (int i = 0; i < count; ++i)
	{
		const char *match = strstr(source, find);
		int prefixLength = static_cast<int>(match - source);
		if (prefixLength != 0)
		{
			memcpy(destination, source, prefixLength);
			destination += prefixLength;
		}
		source = match + findLength;
		memcpy(destination, replacement, replacementLength);
		destination += replacementLength;
	}

	int tailLength = newLength - static_cast<int>(destination - destinationStart);
	if (tailLength != 0)
	{
		memcpy(destination, source, tailLength);
		destination += tailLength;
	}
	*destination = 0;
	result.m_pData->m_uSize = static_cast<unsigned short>(newLength);
	result.m_pData->m_uHash = 0;

	*this = result;
	return count;
}
