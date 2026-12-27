// cl: /O2 /Ob0

#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

// The two string members are retail's StringBase<T>::set bodies, reached through
// their shared narrow/wide addresses 0x00887C90 / 0x00888530 (the same calls
// Rva000F96A0Assign.cpp makes), so they are spelled with the real STLport names
// StringBase.cpp defines rather than with a private class of our own.
//
// ScienceInfoBase::operator= and Rva0039C830Mid::operator= call, through
// the five-byte ILT thunks 0x00048725 and 0x000163BA, the matched bodies named
// below.

// Retail 0x00048725 and 0x000163BA are matched as ?j_00048725@@YAXXZ and ?j_000163ba@@YAXXZ.
extern "C" void __identifier("?m@Gen_00094900@@QAEPAXH@Z")();
extern "C" void __identifier("??4?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();

class ScienceInfoBase
{
public:
	__forceinline ScienceInfoBase &operator=(const ScienceInfoBase &other)
	{
		typedef ScienceInfoBase &(ScienceInfoBase::*Fn)(const ScienceInfoBase &);
		union { void (*raw)(void); Fn fn; } u;
		u.raw = __identifier("?m@Gen_00094900@@QAEPAXH@Z");
		return (this->*u.fn)(other);
	}

private:
	char m_head[0x0C];
};

class Rva0039C830Mid
{
public:
	__forceinline Rva0039C830Mid &operator=(const Rva0039C830Mid &other)
	{
		typedef Rva0039C830Mid &(Rva0039C830Mid::*Fn)(const Rva0039C830Mid &);
		union { void (*raw)(void); Fn fn; } u;
		u.raw = __identifier("??4?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEAAV01@ABV01@@Z");
		return (this->*u.fn)(other);
	}

private:
	int m_00;
};

class Rva0039C830 : public ScienceInfoBase
{
	StringBase<char> m_0C;
	StringBase<unsigned short> m_10;
	Rva0039C830Mid m_14;

public:
	Rva0039C830 &operator=(const Rva0039C830 &other);
};

Rva0039C830 &Rva0039C830::operator=(const Rva0039C830 &other)
{
	ScienceInfoBase::operator=(other);
	((StringBase<char> *)&m_0C)->set(*(const StringBase<char> *)&other.m_0C);
	((StringBase<unsigned short> *)&m_10)->set(
		*(const StringBase<unsigned short> *)&other.m_10);
	m_14 = other.m_14;
	return *this;
}