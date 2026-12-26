// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: CrateTemplate::operator=, retail 0x0037A1A0, 109 bytes. The body
// carried only a machine byte-dump row; the symbols.csv pin names it.
//
// Memberwise, and every member is readable from how it is copied. The base
// assignment first -- the same one CommandSet::operator= at 0x0049CDA0 calls.
// Then the name at +0x0C through AsciiString's own assignment, two words at
// +0x10 and +0x14 copied straight, twenty-four bytes at +0x18 copied six words
// at a time through a base pointer at each end, one more word at +0x30, the
// entry list at +0x34 through its out-of-line operator=, and a byte at +0x38.
//
// The twenty-four bytes are a nested struct rather than six members of this
// class: written as members the compiler folds the offsets onto this and drops
// the two leas.

#include "ascii_string.h"

class ScienceInfoBase
{
public:
	ScienceInfoBase &operator=(const ScienceInfoBase &other); // ILT 0x00048725

private:
	char m_bfmeHead[0x0C];
};



namespace _STL
{

template <class _Tp> class allocator
{
};

template <class _Tp, class _Alloc = allocator<_Tp> > class list
{
public:
	list<_Tp, _Alloc> &operator=(const list<_Tp, _Alloc> &other); // retail 0x0037A0D0

private:
	void *m_bfmeNode;
};

}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/CrateSystem.h
struct crateCreationEntry
{
	char m_bfmeBody[0x0C];
};

struct BfmeCrateChances
{
	int m_bfmeA, m_bfmeB, m_bfmeC, m_bfmeD, m_bfmeE, m_bfmeF;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/CrateSystem.h
class CrateTemplate : public ScienceInfoBase
{
public:
	CrateTemplate &operator=(const CrateTemplate &other);

private:
	AsciiString m_bfmeName;					// +0x0C
	int m_creationChance;					// +0x10
	int m_veterancyLevel;					// +0x14
	BfmeCrateChances m_killedByTypeKindof;				// +0x18
	int m_killerScience;					// +0x30
	_STL::list<crateCreationEntry> m_bfmeEntries;		// +0x34
	bool m_isOwnedByMaker;					// +0x38
};

// ??4CrateTemplate@@QAEAAV0@ABV0@@Z
CrateTemplate &CrateTemplate::operator=(const CrateTemplate &other)
{
	ScienceInfoBase::operator=(other);

	m_bfmeName = other.m_bfmeName;
	m_creationChance = other.m_creationChance;
	m_veterancyLevel = other.m_veterancyLevel;
	m_killedByTypeKindof = other.m_killedByTypeKindof;
	m_killerScience = other.m_killerScience;
	m_bfmeEntries = other.m_bfmeEntries;
	m_isOwnedByMaker = other.m_isOwnedByMaker;

	return *this;
}

// Link-Census: the name below has a byte-matched retail definition under another name.
#pragma comment(linker, "/alternatename:??4ScienceInfoBase@@QAEAAV0@ABV0@@Z=?m@Gen_00094900@@QAEPAXH@Z")
