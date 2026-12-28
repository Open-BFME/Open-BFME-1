// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// readable body of ??1SpecialPowerStore@@: game/GameEngine/Source/Common/RTS/SpecialPower.cpp

// Delete every element, clear the vector, zero one field, then let the member
// and the base tear themselves down.
//
// size() is recomputed on each iteration rather than hoisted, which is what
// `i < v.size()` compiles to, and the comparisons are jb and jbe -- unsigned, so
// the index is unsigned too. A signed loop counter would give jl.
//
// The clear() is the degenerate erase(begin(), end()): the compare of finish
// against itself and the branch that can never be taken are what is left of the
// range copy once both ends are the same pointer.
#include <vector>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva000EBA00Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva000EBA10NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@SpecialPowerStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SpecialPower.h
class SpecialPowerTemplate
{
public:
	virtual ~SpecialPowerTemplate();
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SpecialPower.h
class SpecialPowerStore : public SubsystemInterface
{
public:
	virtual ~SpecialPowerStore();

private:
	std::vector<SpecialPowerTemplate *> m_templates;
	int m_14;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?Rva000EBA00Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@SpecialPowerStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?Rva000EBA10NoOp@@YAXXZ" )
};

// ??1SpecialPowerStore@@UAE@XZ
SpecialPowerStore::~SpecialPowerStore()
{
	for (unsigned int i = 0; i < m_templates.size(); i++) {
		delete m_templates[i];
	}

	m_templates.clear();
	m_14 = 0;
}
