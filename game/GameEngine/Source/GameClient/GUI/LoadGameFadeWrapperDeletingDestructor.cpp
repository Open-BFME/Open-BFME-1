// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: LoadGameFadeWrapper scalar-deleting destructor at retail RVA
// 0x003BE940 (30 bytes). Vtable 0x010EDB7C slot zero reaches this wrapper
// through ILT 0x000180F7, while slot one and recovered timed-operation callers
// establish the concrete callback wrapper. Its complete destructor is reached
// through ILT 0x0001EE20.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?forward@Rva003BE920Object@@QAEXHH@Z")() throw(...);

class LoadGameFadeWrapper
{
public:
	virtual ~LoadGameFadeWrapper();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, LoadGameFadeWrapper, "?forward@Rva003BE920Object@@QAEXHH@Z" )
};

void forceLoadGameFadeWrapperDeletingDestructor()
{
	LoadGameFadeWrapper value;
}
