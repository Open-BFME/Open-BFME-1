// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: SlaughterHordeContainModuleData scalar-deleting destructor at
// retail RVA 0x0022B1F0 (30 bytes). The exact constructor at 0x0022B160 and
// complete destructor at 0x0022B220 agree on the derived module-data layout.
// This wrapper calls the destructor through ILT 0x0000EF75.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class SlaughterHordeContainModuleData
{
public:
	virtual ~SlaughterHordeContainModuleData();

private:
	friend void forceSlaughterHordeContainModuleDataDeletingDestructor(const SlaughterHordeContainModuleData &that);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SlaughterHordeContainModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, SlaughterHordeContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, SlaughterHordeContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, SlaughterHordeContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, SlaughterHordeContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, SlaughterHordeContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, SlaughterHordeContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, SlaughterHordeContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, SlaughterHordeContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, SlaughterHordeContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, SlaughterHordeContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, SlaughterHordeContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, SlaughterHordeContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, SlaughterHordeContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceSlaughterHordeContainModuleDataDeletingDestructor(const SlaughterHordeContainModuleData &that)
{
	SlaughterHordeContainModuleData value(that);
}
