// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// readable body of ??1RankInfo@@MAE@XZ: game/GameEngine/Source/GameLogic/System/RankInfo.cpp
// readable body of ??1RankInfoStore@@UAE@XZ: game/GameEngine/Source/GameLogic/System/RankInfo.cpp

// The store's destructor and the element's destructor are one pair: the store
// deletes every RankInfo it owns, so the two bodies only agree if they agree on
// what a RankInfo is. They sat in two files, one carrying the real layout and
// the other a bare stand-in with a public destructor, and nothing checked that
// the stand-in matched.
//
// RankInfo has a POD science vector, a UnicodeString, and an Overridable base.
// Keeping the BFME fields in their retail order lets the compiler emit the
// complete SEH destructor, including the inline STLport vector teardown.
//
// RankInfoStore::~RankInfoStore deletes every element, clears the vector, then
// lets the member and the base tear themselves down.
//
// The same shape as SpecialPowerStore with one difference visible in a single
// instruction: the comparisons here are jle and jl rather than jbe and jb, so
// the loop is signed and the size is compared as an int. The first test is the
// compiler's signed form of dividing the byte span by four -- test against
// 0xFFFFFFFC masks the low two bits off before checking the sign.
//
// The clear() is the degenerate erase(begin(), end()) again: comparing finish
// with itself, and a branch that can never be taken.
#include <vector>

#include "unicode_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@RankInfoStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@RankInfoStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@RankInfoStore@@UAEXXZ")() throw(...);

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
protected:
	__forceinline virtual ~Overridable()
	{
		if (m_nextOverride)
			m_nextOverride->deleteInstance();
		m_nextOverride = 0;
	}

	void deleteInstance()
	{
		delete this;
	}

	Overridable *m_nextOverride;
	bool m_isOverride;
};

class RankInfoStore;

class __declspec(novtable) RankInfo : public Overridable
{
	// The M in ??1RankInfo@@MAE@XZ is protected-virtual, so the store cannot
	// reach this destructor by name -- yet its retail body deletes RankInfo
	// instances through it. Upstream reaches it through MemoryPoolObject's
	// public deleteInstance(); the shim grants the one access that call needs.
	friend class RankInfoStore;

protected:
	virtual ~RankInfo();

private:
	UnicodeString m_rankName;
	int m_skillPointsNeededDefault;
	int m_skillPointsNeededCampaign;
	int m_skillPointsNeededGondor;
	int m_skillPointsNeededRohan;
	int m_skillPointsNeededMordor;
	int m_skillPointsNeededIsengard;
	int m_sciencePurchasePointsGranted;
	std::vector<int> m_sciencesGranted;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	int m_name;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/RankInfo.h
class RankInfoStore : public SubsystemInterface
{
public:
	virtual ~RankInfoStore();

private:
	std::vector<RankInfo *> m_ranks;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@RankInfoStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@RankInfoStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@RankInfoStore@@UAEXXZ" )
};

// ??1RankInfo@@MAE@XZ
RankInfo::~RankInfo()
{
}

// ??1RankInfoStore@@UAE@XZ
RankInfoStore::~RankInfoStore()
{
	for (int i = 0; i < (int)m_ranks.size(); i++) {
		delete m_ranks[i];
	}

	m_ranks.clear();
}
