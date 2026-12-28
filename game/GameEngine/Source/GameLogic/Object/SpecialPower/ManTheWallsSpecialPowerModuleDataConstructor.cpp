// cl: /DNDEBUG /MD /EHsc

// ManTheWallsSpecialPowerModuleData's constructor, retail 0x00261260. Eighteen bytes: the
// base's constructor and then this class's own vftable pointer, nothing else.
//
// The name used to sit on 0x00852130, which is INI::initFromINIMultiProc - a
// seventy-nine byte function that clears two sixteen-entry tables and is not a
// module-data constructor at all. It was one of seven names aliased onto those
// bytes; that claim is retracted here.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GManTheWallsSpecialPowerModuleData@@UAEPAXI@Z" )() throw( ... );

class BfmeSpecialPowerModuleDataBase
{
public:
	BfmeSpecialPowerModuleDataBase();

	virtual void moduleDataSlot00() = 0;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( BfmeSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( BfmeSpecialPowerModuleDataBase )
};

class ManTheWallsSpecialPowerModuleData : public BfmeSpecialPowerModuleDataBase
{
public:
	ManTheWallsSpecialPowerModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, BfmeSpecialPowerModuleDataBase, "??_GManTheWallsSpecialPowerModuleData@@UAEPAXI@Z" )
};

ManTheWallsSpecialPowerModuleData::ManTheWallsSpecialPowerModuleData()
{
}
