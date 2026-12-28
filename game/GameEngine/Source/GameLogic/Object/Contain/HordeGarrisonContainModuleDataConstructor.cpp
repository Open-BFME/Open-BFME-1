// cl: /DNDEBUG /MD /EHsc

// HordeGarrisonContainModuleData's constructor, retail 0x0024D190. Eighteen bytes: the
// base's constructor and then this class's own vftable pointer, nothing else.
//
// The name used to sit on 0x00852130, which is INI::initFromINIMultiProc - a
// seventy-nine byte function that clears two sixteen-entry tables and is not a
// module-data constructor at all. It was one of seven names aliased onto those
// bytes; that claim is retracted here.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GHordeGarrisonContainModuleData@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class HordeGarrisonContainModuleDataBase
{
public:
	HordeGarrisonContainModuleDataBase();

	virtual void moduleDataSlot00() = 0;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeGarrisonContainModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( HordeGarrisonContainModuleDataBase )
};

class HordeGarrisonContainModuleData : public HordeGarrisonContainModuleDataBase
{
public:
	HordeGarrisonContainModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, HordeGarrisonContainModuleDataBase, "??_GHordeGarrisonContainModuleData@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeGarrisonContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
};

HordeGarrisonContainModuleData::HordeGarrisonContainModuleData()
{
}
