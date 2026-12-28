// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ProneUpdateModuleData.
// Constructor 0x0029FE30 installs dedicated vtable 0x00CC1290; its slot
// zero routes through ILT 0x00028E43 to this 30-byte wrapper, whose complete
// destructor route ILT 0x0004A615 reaches cleanup body 0x002A0020.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ProneUpdateModuleData
{
public:
	virtual ~ProneUpdateModuleData();
private:
	friend void forceProneUpdateModuleDataDeletingDestructor();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ProneUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ProneUpdateModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProneUpdateModuleDataDeletingDestructor(const ProneUpdateModuleData &that)
{
	ProneUpdateModuleData value(that);
}
