// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DHordeModelDrawModuleData scalar-deleting destructor at retail
// RVA 0x00752DD0 (30 bytes). The exact constructor at 0x00751C30 installs
// vtable 0x01122348, whose slot zero routes through ILT 0x000444AE to this
// wrapper. The named module-data factory at 0x006BFC60 corroborates identity;
// the wrapper calls the complete destructor through ILT 0x00026B6B.

#include "../../../../../../GameEngine/Include/Common/bfme_module_data_slots.h"

class W3DHordeModelDrawModuleData
{
public:
	virtual ~W3DHordeModelDrawModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026b6b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1W3DHordeModelDrawModuleData@@UAE@XZ=?j_00026b6b@@YAXXZ")

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( W3DHordeModelDrawModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( W3DHordeModelDrawModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceW3DHordeModelDrawModuleDataDeletingDestructor(const W3DHordeModelDrawModuleData &that)
{
	W3DHordeModelDrawModuleData value(that);
}
