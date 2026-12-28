// cl: /DNDEBUG /MD /EHsc
// TerrainTypeCollection dtor, slot 0 of vtable 0x01080EE0. Filed as
// AnimationSteeringUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Retail SEH dtor walking the linked list at this+0x08 (m_next at +0x20),
// deleting each node via its scalar deleting destructor and storing the
// advanced head back each iteration, then calling the base class dtor
// at 0x009A1A40.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@TerrainTypeCollection@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@TerrainTypeCollection@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@TerrainTypeCollection@@UAEXXZ")() throw(...);

class TerrainType
{
public:
	virtual ~TerrainType();
	char m_pad[0x1c];
	TerrainType *m_next;	// +0x20
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();	// out-of-line; pinned at 0x009A1A40
	unsigned int m_name;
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

class TerrainTypeCollection : public SubsystemInterface
{
public:
	virtual ~TerrainTypeCollection();

private:
	TerrainType *m_head;	// +0x08
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@TerrainTypeCollection@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@TerrainTypeCollection@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@TerrainTypeCollection@@UAEXXZ" )
};

// ??1TerrainTypeCollection@@UAE@XZ
TerrainTypeCollection::~TerrainTypeCollection()
{
	while (m_head)
	{
		TerrainType *next = m_head->m_next;
		delete m_head;
		m_head = next;
	}
}
