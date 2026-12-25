// cl: /O2 /DNDEBUG /MD /EHsc

#pragma intrinsic(memcpy)
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)
class BfmeStrVKI { public: void bfmeSetVKI(const char *); };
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
	EAStringC(const EAStringC &other) : m_pData(other.m_pData) { ++m_pData->m_uRefCount; }
	~EAStringC()
	{
		StringDataC *data = m_pData;
		if (--data->m_uRefCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	EAStringC rva0089E0C0(const EAStringC &other) const;
	EAStringC rva0089E930(const char *other) const;
	EAStringC(StringDataC *data) : m_pData(data) { ++m_pData->m_uRefCount; }
	friend EAStringC rva0089EB30(const char *prefix, const EAStringC &text);
	EAStringC(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
	char *GetInternalBuffer() const { return reinterpret_cast<char *>(m_pData) + sizeof(StringDataC); }
};

// The shared empty string block at 0x012D5298, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.
extern EAStringC::StringDataC g_rva012D5298Empty;

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in EAStringCReplaceAll.cpp.
inline __declspec(noinline) EAStringC::EAStringC(unsigned int nSize)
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

EAStringC EAStringC::rva0089E0C0(const EAStringC &other) const
{
	unsigned int thisSize = m_pData->m_uSize;
	if (thisSize == 0)
		return other;

	unsigned int otherSize = other.m_pData->m_uSize;
	if (otherSize == 0)
		return *this;

	EAStringC result(thisSize + otherSize);
	EAStringC::StringDataC *resultData = result.m_pData;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, GetInternalBuffer(), thisSize);
	memcpy(dst + thisSize, other.GetInternalBuffer(), otherSize);
	(dst + otherSize)[thisSize] = 0;
	resultData->m_uSize = thisSize + otherSize;
	m_pData->m_uHash = 0;
	return result;
}

EAStringC EAStringC::rva0089E930(const char *other) const
{
	unsigned int thisSize = m_pData->m_uSize;
	if (thisSize == 0)
		return EAStringC(other);

	unsigned int otherSize = strlen(other);
	if (otherSize == 0)
		return *this;

	EAStringC result(thisSize + otherSize);
	const char *source = GetInternalBuffer();
	StringDataC *resultData = result.m_pData;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, source, thisSize);
	memcpy(dst + thisSize, other, otherSize);
	(dst + otherSize)[thisSize] = 0;
	resultData->m_uSize = thisSize + otherSize;
	m_pData->m_uHash = 0;
	return EAStringC(resultData);
}

// Retail 0x0089EB30: the C-string prefix followed by text, returned by value.
EAStringC rva0089EB30(const char *prefix, const EAStringC &text)
{
	unsigned int textSize = text.m_pData->m_uSize;
	if (textSize == 0)
		return EAStringC(prefix);
	unsigned int prefixSize = strlen(prefix);
	if (prefixSize == 0)
		return text;
	EAStringC result(prefixSize + textSize);
	EAStringC::StringDataC *resultData = result.m_pData;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, prefix, prefixSize);
	char *tail = dst + prefixSize;
	memcpy(tail, text.GetInternalBuffer(), textSize);
	tail[textSize] = 0;
	resultData->m_uSize = textSize + prefixSize;
	resultData->m_uHash = 0;
	return result;
}

struct ForceEAStringCEAStringCTag {};
inline void *operator new(unsigned int, void *memory, ForceEAStringCEAStringCTag *)
{
	return memory;
}

// ?forceEAStringCEAStringC@@YAXPAXI@Z absent-from-retail
void forceEAStringCEAStringC(void *memory, unsigned int nSize)
{
	new (memory, (ForceEAStringCEAStringCTag *)0) EAStringC(nSize);
}
