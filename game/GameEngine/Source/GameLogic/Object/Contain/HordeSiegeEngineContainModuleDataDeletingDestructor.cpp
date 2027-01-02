// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: HordeSiegeEngineContainModuleData scalar-deleting destructor at
// retail RVA 0x0022CC40 (30 bytes). The exact constructor at 0x0022CB80 and
// complete destructor at 0x0022B0E0 agree on the derived module-data layout.
// This wrapper calls the destructor through ILT 0x000471A4.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class __declspec(novtable) HordeSiegeEngineContainModuleDataBase
{
public:
	virtual ~HordeSiegeEngineContainModuleDataBase();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeSiegeEngineContainModuleDataBase )
	BFME_TABLE_SLOT( moduleDataSlot04, HordeSiegeEngineContainModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, HordeSiegeEngineContainModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, HordeSiegeEngineContainModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, HordeSiegeEngineContainModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, HordeSiegeEngineContainModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeSiegeEngineContainModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, HordeSiegeEngineContainModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, HordeSiegeEngineContainModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, HordeSiegeEngineContainModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

class HordeSiegeEngineContainModuleData : public HordeSiegeEngineContainModuleDataBase
{
public:
	virtual ~HordeSiegeEngineContainModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceHordeSiegeEngineContainModuleDataDeletingDestructor(const HordeSiegeEngineContainModuleData &that)
{
	HordeSiegeEngineContainModuleData value(that);
}
