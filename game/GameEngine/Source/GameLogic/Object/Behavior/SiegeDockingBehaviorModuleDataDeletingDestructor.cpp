// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for SiegeDockingBehaviorModuleData.
// Constructor 0x00205F60 installs dedicated vtable 0x00CA61F0; its slot
// zero routes through ILT 0x00012125 to this 30-byte wrapper, whose complete
// destructor route ILT 0x00006451 reaches cleanup body 0x002060A0.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SiegeDockingBehaviorModuleData
{
public:
	virtual ~SiegeDockingBehaviorModuleData();
private:
	friend void forceSiegeDockingBehaviorModuleDataDeletingDestructor(const SiegeDockingBehaviorModuleData &);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SiegeDockingBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SiegeDockingBehaviorModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceSiegeDockingBehaviorModuleDataDeletingDestructor(const SiegeDockingBehaviorModuleData &that)
{
	SiegeDockingBehaviorModuleData value(that);
}
