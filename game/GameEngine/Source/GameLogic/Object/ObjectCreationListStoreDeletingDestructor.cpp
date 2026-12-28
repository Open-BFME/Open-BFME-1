// cl: /DNDEBUG /MD /EHsc
// Retail RVA 0x001DADE0: scalar-deleting destructor. The wrapper calls the class
// destructor via ILT, routing to the matched ObjectCreationListStore destructor at 0x001DA720.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@ObjectCreationListStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@ObjectCreationListStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@ObjectCreationListStore@@UAEXXZ")() throw(...);

class ObjectCreationListStore
{
	friend void forceObjectCreationListStoreDeletingDestructorCopy(const ObjectCreationListStore &that);
public:
	virtual ~ObjectCreationListStore();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ObjectCreationListStore, "?init@ObjectCreationListStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ObjectCreationListStore, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, ObjectCreationListStore, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, ObjectCreationListStore, "?reset@ObjectCreationListStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, ObjectCreationListStore, "?update@ObjectCreationListStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, ObjectCreationListStore, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, ObjectCreationListStore, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, ObjectCreationListStore, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};


void Force_ObjectCreationListStore_Deleting_Destructor(ObjectCreationListStore *p)
{
	delete p;
}

// ~ObjectCreationListStore is matched out of line (ObjectCreationListStoreDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceObjectCreationListStoreDeletingDestructorCopy(const ObjectCreationListStore &that)
{
	ObjectCreationListStore value(that);
}
