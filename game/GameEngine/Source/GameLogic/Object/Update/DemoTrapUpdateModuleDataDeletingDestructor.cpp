// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DemoTrapUpdateModuleData.
// Constructor 0x0028C9E0 installs dedicated vtable 0x00CBD7D8; its slot
// zero routes through ILT 0x0000C784 to this 30-byte wrapper, whose complete
// destructor route ILT 0x0000F1C3 reaches cleanup body 0x0028CA60.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class DemoTrapUpdateModuleData
{
protected:
	virtual ~DemoTrapUpdateModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000f1c3@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1DemoTrapUpdateModuleData@@MAE@XZ=?j_0000f1c3@@YAXXZ")
private:
	friend void forceDemoTrapUpdateModuleDataDeletingDestructor(const DemoTrapUpdateModuleData &);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DemoTrapUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DemoTrapUpdateModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceDemoTrapUpdateModuleDataDeletingDestructor(const DemoTrapUpdateModuleData &that)
{
	DemoTrapUpdateModuleData value(that);
}
