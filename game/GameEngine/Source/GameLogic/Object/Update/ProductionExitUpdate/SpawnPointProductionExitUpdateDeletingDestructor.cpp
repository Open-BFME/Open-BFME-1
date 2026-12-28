// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: SpawnPointProductionExitUpdate scalar-deleting destructor at
// retail RVA 0x002D18C0 (30 bytes). Its exact constructor at 0x002D1480,
// complete destructor at 0x002D17A0, factories, pool, and landed exit methods
// establish the class. The destructor ILT is 0x0003FF58.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reserveDoorForExit@SpawnPointProductionExitUpdate@@UAE?AW4ExitDoorType@@PBVThingTemplate@@PAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?exitObjectViaDoor@SpawnPointProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D16F0@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D1450@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00220650Value@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00220660@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?discard@Rva002D16D0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getValue@Rva002D16E0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getNaturalRallyPoint@ExitInterface@@UBE_NAAUCoord3D@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00219310Noop@@YAXXZ" )() throw( ... );

class SpawnPointProductionExitUpdate
{
public:
	virtual ~SpawnPointProductionExitUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot01, SpawnPointProductionExitUpdate, "?reserveDoorForExit@SpawnPointProductionExitUpdate@@UAE?AW4ExitDoorType@@PBVThingTemplate@@PAVObject@@@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot02, SpawnPointProductionExitUpdate, "?exitObjectViaDoor@SpawnPointProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot03, SpawnPointProductionExitUpdate, "?slot@Rva002D16F0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot04, SpawnPointProductionExitUpdate, "?slot@Rva002D1450@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot05, SpawnPointProductionExitUpdate, "?Rva00220650Value@@YGXH@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot06, SpawnPointProductionExitUpdate, "?m@Gen_00220660@@QAE_NXZ" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot07, SpawnPointProductionExitUpdate, "?discard@Rva002D16D0@@QAEXH@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot08, SpawnPointProductionExitUpdate, "?getValue@Rva002D16E0@@QBEHXZ" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot09, SpawnPointProductionExitUpdate, "?getNaturalRallyPoint@ExitInterface@@UBE_NAAUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot10, SpawnPointProductionExitUpdate, "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )
	BFME_TABLE_SLOT( spawnPointProductionExitUpdateSlot11, SpawnPointProductionExitUpdate, "?Rva00219310Noop@@YAXXZ" )
};

void forceSpawnPointProductionExitUpdateDeletingDestructor()
{
	SpawnPointProductionExitUpdate value;
}
