// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for SquishCollideModuleData.
// Constructor 0x00216B90 installs dedicated vtable 0x00CA9F40; its slot
// zero routes through ILT 0x000470EB to this 30-byte wrapper, whose complete
// destructor route ILT 0x0001922C reaches cleanup body 0x00216D80.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SquishCollideModuleData
{
public:
	virtual ~SquishCollideModuleData();
private:
	friend void forceSquishCollideModuleDataDeletingDestructor(const SquishCollideModuleData &that);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SquishCollideModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SquishCollideModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceSquishCollideModuleDataDeletingDestructor(const SquishCollideModuleData &that)
{
	SquishCollideModuleData value(that);
}
