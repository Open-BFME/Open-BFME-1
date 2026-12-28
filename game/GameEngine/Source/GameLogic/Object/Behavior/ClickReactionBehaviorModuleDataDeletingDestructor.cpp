// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ClickReactionBehaviorModuleData.
// Constructor 0x002001A0 installs dedicated vtable 0x00CA4A10; its slot
// zero routes through ILT 0x000259F5 to this 30-byte wrapper, whose complete
// destructor route ILT 0x00011162 reaches cleanup body 0x00200410.


// ??1ClickReactionBehaviorModuleData@@MAE@XZ is pinned at 0x00011162, the ILT row ?j_00011162@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1ClickReactionBehaviorModuleData@@MAE@XZ=?j_00011162@@YAXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class ClickReactionBehaviorModuleData
{
protected:
	virtual ~ClickReactionBehaviorModuleData();
private:
	friend void forceClickReactionBehaviorModuleDataDeletingDestructor(const ClickReactionBehaviorModuleData &);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ClickReactionBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ClickReactionBehaviorModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceClickReactionBehaviorModuleDataDeletingDestructor(const ClickReactionBehaviorModuleData &that)
{
	ClickReactionBehaviorModuleData value(that);
}
