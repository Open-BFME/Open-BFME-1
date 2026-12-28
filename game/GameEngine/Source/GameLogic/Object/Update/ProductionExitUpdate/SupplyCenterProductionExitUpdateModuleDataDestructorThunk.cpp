// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// EmotionSystem dtor, slot 0 of vtable 0x010EA8D4. Filed as
// SupplyCenterProductionExitUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

#include <vector>

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@EmotionSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@EmotionSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@EmotionSystem@@UAEXXZ")() throw(...);

class EmotionTrackerUpdateEntry
{
public:
	~EmotionTrackerUpdateEntry();
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	unsigned int m_name;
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

class EmotionSystem : public SubsystemInterface
{
public:
	virtual ~EmotionSystem();

private:
	std::vector<EmotionTrackerUpdateEntry *> m_entries;
	std::vector<unsigned int> m_values;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@EmotionSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@EmotionSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@EmotionSystem@@UAEXXZ" )
};

// ??1EmotionSystem@@UAE@XZ
EmotionSystem::~EmotionSystem()
{
	for (std::vector<EmotionTrackerUpdateEntry *>::iterator it = m_entries.begin(); it != m_entries.end(); ++it)
		delete *it;
}
