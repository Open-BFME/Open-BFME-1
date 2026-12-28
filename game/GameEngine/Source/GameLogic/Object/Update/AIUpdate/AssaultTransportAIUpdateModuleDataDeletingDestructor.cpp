// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

// Retail @0x00123A40: AssaultTransportAIUpdateModuleData
// scalar-deleting destructor.  The named complete destructor is matched at
// 0x0027E4E0 (the shared ModuleData body); this declaration gives MSVC the
// authentic class name while emitting the retail wrapper shape.
//
// The 0x00118870 friend_newModuleData factory allocates this exact type, and
// its companion TU installs the dedicated vtable at 0x01089CC0.  Its slot-zero
// ILT 0x000218AF routes to this wrapper.  The wrapper's complete-destructor
// call is the ILT at 0x000235A1, which jumps through 0x00123A70 and the shared
// 0x00029D02 thunk to the matched body at 0x0027E4E0.
class AssaultTransportAIUpdateModuleData
{
public:
	virtual ~AssaultTransportAIUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( AssaultTransportAIUpdateModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, AssaultTransportAIUpdateModuleData, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, AssaultTransportAIUpdateModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, AssaultTransportAIUpdateModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, AssaultTransportAIUpdateModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, AssaultTransportAIUpdateModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, AssaultTransportAIUpdateModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, AssaultTransportAIUpdateModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, AssaultTransportAIUpdateModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, AssaultTransportAIUpdateModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, AssaultTransportAIUpdateModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, AssaultTransportAIUpdateModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, AssaultTransportAIUpdateModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, AssaultTransportAIUpdateModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceAssaultTransportAIUpdateModuleDataDeletingDestructor(const AssaultTransportAIUpdateModuleData &that)
{
	AssaultTransportAIUpdateModuleData value(that);
}
