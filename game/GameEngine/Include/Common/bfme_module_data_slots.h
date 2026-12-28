#ifndef BFME_MODULE_DATA_SLOTS_H
#define BFME_MODULE_DATA_SLOTS_H

// The 17 virtual slots of BFME's ModuleData, read from retail's tables (for example
// ??_7FloatUpdateModuleData@@6B@ at 0x010BF308). Slot 0 is the deleting destructor
// and 1 to 3 are Snapshot's loadPostProcess, name and DoXfer; the thirteen after
// them belong to ModuleData. Zero Hour's ModuleData has four in their place.
//
//   BFME_MODULE_DATA_SNAPSHOT_SLOTS( BASE )  bodies of slots 1 to 3
//   BFME_MODULE_DATA_OWN_SLOTS( BASE )       bodies of slots 4 to 16
//
// BASE is the class that has BFME_TABLE_BASE.

#include "bfme_table_slot.h"

extern "C" void __identifier( "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AD0@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001139F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A00@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A10@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a20@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a40@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A50@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A60@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A70@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A80@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A90@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AA0@@YA_NXZ" )() throw( ... );

// Bodies some heirs put in place of ModuleData's own.
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

#define BFME_MODULE_DATA_SNAPSHOT_SLOTS( BASE ) \
	BFME_TABLE_SLOT( moduleDataSlot01, BASE, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot02, BASE, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot03, BASE, "?Rva00113AD0@@YGXH@Z" )

#define BFME_MODULE_DATA_OWN_SLOTS( BASE ) \
	BFME_TABLE_SLOT( moduleDataSlot04, BASE, "?Rva001139F0@@YA_NXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot05, BASE, "?Rva00113A00@@YA_NXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot06, BASE, "?Rva00113A10@@YA_NXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot07, BASE, "?m@Gen_00113a20@@QAE_NXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot08, BASE, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" ) \
	BFME_TABLE_SLOT( moduleDataSlot09, BASE, "?m@Gen_00113a30@@QAEHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot10, BASE, "?m@Gen_00113a40@@QAEHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot11, BASE, "?Rva00113A50@@YAHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot12, BASE, "?Rva00113A60@@YAHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot13, BASE, "?Rva00113A70@@YAHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot14, BASE, "?Rva00113A80@@YAHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot15, BASE, "?Rva00113A90@@YAHXZ" ) \
	BFME_TABLE_SLOT( moduleDataSlot16, BASE, "?Rva00113AA0@@YA_NXZ" )

// slot 4 of the update, damage and collide heirs (??_7RetailDamageModuleData@@6B@, 0x0108A350)
#define BFME_MODULE_DATA_SLOT_04_AI( BASE ) \
	BFME_TABLE_SLOT( moduleDataSlot04, BASE, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )

#endif
