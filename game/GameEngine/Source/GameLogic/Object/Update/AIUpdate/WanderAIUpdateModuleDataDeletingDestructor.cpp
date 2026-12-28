// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

// Retail @0x001244A0: WanderAIUpdateModuleData scalar-deleting destructor.
// The named complete destructor is matched at 0x0027E4E0; this declaration
// gives MSVC the authentic class name while emitting the small retail wrapper.
//
// The 0x0011BEE0 friend_newModuleData factory allocates this exact type, and
// its companion TU installs the dedicated vtable at 0x0108A5A8.  Slot zero's
// ILT 0x00022E76 routes to this wrapper.  The complete-destructor call is ILT
// 0x0004A2B9, which jumps through 0x001244D0 and 0x00029D02 to 0x0027E4E0.
class WanderAIUpdateModuleData
{
public:
	virtual ~WanderAIUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( WanderAIUpdateModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, WanderAIUpdateModuleData, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, WanderAIUpdateModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, WanderAIUpdateModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, WanderAIUpdateModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, WanderAIUpdateModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, WanderAIUpdateModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, WanderAIUpdateModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, WanderAIUpdateModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, WanderAIUpdateModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, WanderAIUpdateModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, WanderAIUpdateModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, WanderAIUpdateModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, WanderAIUpdateModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceWanderAIUpdateModuleDataDeletingDestructor(const WanderAIUpdateModuleData &that)
{
	WanderAIUpdateModuleData value(that);
}
