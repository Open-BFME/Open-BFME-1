// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// The BFME store owns a vector of WeaponTemplate pointers. Its complete
// destructor deletes those pointers, clears the vector, and destroys the base.

#include <vector>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001E52C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?notifyAll@Rva001E4350@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@WeaponStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@WeaponStore@@UAEXXZ")() throw(...);

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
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

class WeaponTemplate
{
public:
	virtual ~WeaponTemplate();
};

class WeaponStore : public SubsystemInterface
{
public:
	virtual ~WeaponStore();

private:
	std::vector<WeaponTemplate *> m_weaponTemplateVector;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?Rva001E52C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?notifyAll@Rva001E4350@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@WeaponStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@WeaponStore@@UAEXXZ" )
};

// ??1WeaponStore@@UAE@XZ
WeaponStore::~WeaponStore()
{
	for (unsigned int i = 0; i < m_weaponTemplateVector.size(); ++i)
	{
		WeaponTemplate *wt = m_weaponTemplateVector[i];
		if (wt)
			delete wt;
	}
	m_weaponTemplateVector.clear();
}
