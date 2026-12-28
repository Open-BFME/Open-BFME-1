// cl: /O2

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

// The constructor at 0x0024D190 identifies this 30-byte scalar-deleting
// destructor as the HordeGarrisonContainModuleData vtable slot.
class HordeGarrisonContainModuleData
{
public:
	virtual ~HordeGarrisonContainModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeGarrisonContainModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, HordeGarrisonContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, HordeGarrisonContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeGarrisonContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, HordeGarrisonContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, HordeGarrisonContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, HordeGarrisonContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, HordeGarrisonContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, HordeGarrisonContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, HordeGarrisonContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeGarrisonContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, HordeGarrisonContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, HordeGarrisonContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, HordeGarrisonContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceHordeGarrisonContainModuleDataDeletingDestructor(const HordeGarrisonContainModuleData &that)
{
	HordeGarrisonContainModuleData value(that);
}
