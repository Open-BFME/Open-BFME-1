// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for SupplyCenterProductionExitUpdate.
// Vtable 0x00CCB9F4 slots name this class (?getClassMemoryPool@SupplyCenterProductionExitUpdate@@CAPAVMemoryPool@@XZ); its slot zero routes
// through ILT 0x000388C5 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0001CA3A reaches cleanup body 0x002D2210.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?exitObjectViaDoor@SupplyCenterProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D2270@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D2260@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00220650Value@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00220660@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?setRallyPoint@DefaultProductionExitUpdate@@UAEXPBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getRallyPoint@DefaultProductionExitUpdate@@UBEPBUCoord3D@@XZ" )() throw( ... );
extern "C" void __identifier( "?getNaturalRallyPoint@SupplyCenterProductionExitUpdate@@UBE_NAAUCoord3D@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00219310Noop@@YAXXZ" )() throw( ... );

class SupplyCenterProductionExitUpdate
{
protected:
	virtual ~SupplyCenterProductionExitUpdate();
private:
	friend void forceSupplyCenterProductionExitUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot01, SupplyCenterProductionExitUpdate, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot02, SupplyCenterProductionExitUpdate, "?exitObjectViaDoor@SupplyCenterProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot03, SupplyCenterProductionExitUpdate, "?slot@Rva002D2270@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot04, SupplyCenterProductionExitUpdate, "?slot@Rva002D2260@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot05, SupplyCenterProductionExitUpdate, "?Rva00220650Value@@YGXH@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot06, SupplyCenterProductionExitUpdate, "?m@Gen_00220660@@QAE_NXZ" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot07, SupplyCenterProductionExitUpdate, "?setRallyPoint@DefaultProductionExitUpdate@@UAEXPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot08, SupplyCenterProductionExitUpdate, "?getRallyPoint@DefaultProductionExitUpdate@@UBEPBUCoord3D@@XZ" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot09, SupplyCenterProductionExitUpdate, "?getNaturalRallyPoint@SupplyCenterProductionExitUpdate@@UBE_NAAUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot10, SupplyCenterProductionExitUpdate, "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )
	BFME_TABLE_SLOT( supplyCenterProductionExitUpdateSlot11, SupplyCenterProductionExitUpdate, "?Rva00219310Noop@@YAXXZ" )
};

void forceSupplyCenterProductionExitUpdateDeletingDestructor()
{
	SupplyCenterProductionExitUpdate value;
}
