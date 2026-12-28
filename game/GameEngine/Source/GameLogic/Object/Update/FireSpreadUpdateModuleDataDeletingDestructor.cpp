// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for FireSpreadUpdateModuleData.
// Constructor 0x00292680 installs dedicated vtable 0x00CBEA00; its slot
// zero routes through ILT 0x00038235 to this 30-byte wrapper, whose complete
// destructor route ILT 0x0002EEDD reaches cleanup body 0x002928F0.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class FireSpreadUpdateModuleData
{
public:
	virtual ~FireSpreadUpdateModuleData();
private:
	friend void forceFireSpreadUpdateModuleDataDeletingDestructor(const FireSpreadUpdateModuleData &);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FireSpreadUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( FireSpreadUpdateModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceFireSpreadUpdateModuleDataDeletingDestructor(const FireSpreadUpdateModuleData &that)
{
	FireSpreadUpdateModuleData value(that);
}
