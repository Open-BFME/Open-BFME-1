// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DelayedLuaEventUpdateModuleData.
// Constructor 0x0028BBF0 installs dedicated vtable 0x00CBD278; its slot
// zero routes through ILT 0x0000DECC to this 30-byte wrapper, whose complete
// destructor route ILT 0x00049B4D reaches cleanup body 0x0028BCA0.

#include "../../../Include/Common/bfme_module_data_slots.h"

class DelayedLuaEventUpdateModuleData
{
public:
	__declspec(dllimport) __forceinline DelayedLuaEventUpdateModuleData() {}
	virtual ~DelayedLuaEventUpdateModuleData();
private:
	friend void forceDelayedLuaEventUpdateModuleDataDeletingDestructor();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DelayedLuaEventUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DelayedLuaEventUpdateModuleData )
};

void forceDelayedLuaEventUpdateModuleDataDeletingDestructor()
{
	DelayedLuaEventUpdateModuleData value;
}
