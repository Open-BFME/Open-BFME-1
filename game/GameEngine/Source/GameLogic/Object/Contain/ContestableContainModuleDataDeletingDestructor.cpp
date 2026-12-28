// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for ContestableContainModuleData.
// The exact constructor at 0x00249B50 installs dedicated vtable 0x010AFE60;
// slot zero routes through ILT 0x000028E7 to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x0001871E.


// ??1ContestableContainModuleData@@UAE@XZ is pinned at ILT 0x0001871E, the 5-byte row ?j_0001871e@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??1ContestableContainModuleData@@UAE@XZ=?j_0001871e@@YAXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class ContestableContainModuleData
{
public:
	virtual ~ContestableContainModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ContestableContainModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ContestableContainModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceContestableContainModuleDataDeletingDestructor(const ContestableContainModuleData &that)
{
	ContestableContainModuleData value(that);
}
