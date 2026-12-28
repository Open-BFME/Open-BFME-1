// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: HordeSiegeEngineContainModuleData scalar-deleting destructor at
// retail RVA 0x0022CC40 (30 bytes). The exact constructor at 0x0022CB80 and
// complete destructor at 0x0022B0E0 agree on the derived module-data layout.
// This wrapper calls the destructor through ILT 0x000471A4.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class HordeSiegeEngineContainModuleData
{
public:
	virtual ~HordeSiegeEngineContainModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeSiegeEngineContainModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, HordeSiegeEngineContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, HordeSiegeEngineContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, HordeSiegeEngineContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, HordeSiegeEngineContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, HordeSiegeEngineContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, HordeSiegeEngineContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, HordeSiegeEngineContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, HordeSiegeEngineContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeSiegeEngineContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, HordeSiegeEngineContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, HordeSiegeEngineContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, HordeSiegeEngineContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceHordeSiegeEngineContainModuleDataDeletingDestructor(const HordeSiegeEngineContainModuleData &that)
{
	HordeSiegeEngineContainModuleData value(that);
}
