// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <algorithm>
#include <list>
#include <string.h>

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BFMERetailAsciiString
{
public:
	void releaseBuffer();
};

template <class T>
class BFMERetailStringBase
{
public:
	BFMERetailStringBase(const BFMERetailStringBase &source);
	~BFMERetailStringBase()
	{
		reinterpret_cast<BFMERetailAsciiString *>(this)->releaseBuffer();
	}

protected:
	T *m_data;
};

struct BFMEFindStringHeader
{
	int refCount;
	unsigned short length;
	unsigned short capacity;
	char data[1];
};

struct BFMEFindAsciiStringView : private BFMERetailStringBase<char>
{
	BFMEFindAsciiStringView(const BFMEFindAsciiStringView &source)
		: BFMERetailStringBase<char>(source)
	{
	}

	~BFMEFindAsciiStringView()
	{
	}
	bool operator==(const BFMEFindAsciiStringView &other) const
	{
		return compare(other) == 0;
	}
	const BFMEFindStringHeader *header() const { return reinterpret_cast<const BFMEFindStringHeader *>(m_data); }
	// Length-aware comparison, as in Rva0034E520.cpp: retail's find inlines it.
	int compare(const BFMEFindAsciiStringView &string) const
	{
		const BFMEFindAsciiStringView *self = this;
		const BFMEFindAsciiStringView *that = &string;
		int thatLen = that->header() ? that->header()->length : 0;
		const char *thatData = that->header() ? &that->header()->data[0] : (const char *)"";
		int thisLen = self->header() ? self->header()->length : 0;
		const char *thisData = self->header() ? &self->header()->data[0] : (const char *)"";
		int n = thisLen < thatLen ? thisLen : thatLen;
		int c = memcmp(thisData, thatData, n);
		if (c != 0)
			return c;
		return thisLen - thatLen;
	}
};

template <typename T>
class PlayerTemplateVector
{
public:
	unsigned int size() const
	{
		return static_cast<unsigned int>(m_end - m_begin);
	}

	T *begin() const
	{
		return m_begin;
	}

	T &operator[](int index) const
	{
		return *(begin() + index);
	}

private:
	T *m_begin;
	T *m_end;
};

class PlayerTemplate
{
public:
	char m_prefix[8];
	BFMEFindAsciiStringView m_side;
	char m_suffix[0x118];
};

class PlayerTemplateStore
{
public:
	const PlayerTemplate *getNthPlayerTemplate(int index) const
	{
		if (index >= 0 && index < m_playerTemplates.size())
			return &m_playerTemplates[index];
		return 0;
	}

	void getAllSideStrings(std::list<AsciiString> *outStringList);

private:
	char m_prefix[8];
	PlayerTemplateVector<PlayerTemplate> m_playerTemplates;
};

void PlayerTemplateStore::getAllSideStrings(std::list<AsciiString> *outStringList)
{
	if (!outStringList)
		return;

	std::list<BFMEFindAsciiStringView> tmpList;
	int numTemplates = m_playerTemplates.size();
	for (int i = 0; i < numTemplates; ++i)
	{
		const PlayerTemplate *pt = getNthPlayerTemplate(i);
		if (!pt)
			continue;
		if (std::find(tmpList.begin(), tmpList.end(), pt->m_side) == tmpList.end())
			tmpList.push_back(pt->m_side);
	}
	std::list<BFMEFindAsciiStringView> *outViewList =
		reinterpret_cast<std::list<BFMEFindAsciiStringView> *>(outStringList);
	outViewList->splice(outViewList->end(), tmpList);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0?$BFMERetailStringBase@D@@QAE@ABV0@@Z=??0?$StringBase@D@@AAE@ABV0@@Z")
