// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: SupplyTruckAIUpdate scalar-deleting destructor at retail RVA
// 0x002C5E30 (30 bytes). Its exact constructor at 0x002C6AE0, complete
// destructor at 0x002C5580, typed factories, module name, and state-machine
// implementation establish the class. The destructor ILT is 0x00042F2D.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?get@Rva002C5DA0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?loseOneBox@Rva002C5E60@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?gainOneBox@Rva002C5EB0@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c57d0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isCurrentlyFerryingSupplies@SupplyTruckAIUpdate@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002C6090@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002C60A0@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002C60B0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c60c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002C6050@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Sort_Level@MeshGeometryClass@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getInteractsWithBridge@ZoneBlock@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?setPassable@ZoneBlock@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c56d0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva002C56E0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?copy@Rva002C56F0@@QBEDPAURva002C56F0Vec@@@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C5720@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C5730@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getActionDelayForDock@SupplyTruckAIUpdate@@UAEIPAVObject@@@Z" )() throw( ... );

class SupplyTruckAIUpdate
{
public:
	virtual ~SupplyTruckAIUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot01, SupplyTruckAIUpdate, "?get@Rva002C5DA0@@QBEHXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot02, SupplyTruckAIUpdate, "?loseOneBox@Rva002C5E60@@QAE_NXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot03, SupplyTruckAIUpdate, "?gainOneBox@Rva002C5EB0@@QAE_NH@Z" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot04, SupplyTruckAIUpdate, "?m@Gen_002c57d0@@QAE_NXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot05, SupplyTruckAIUpdate, "?isCurrentlyFerryingSupplies@SupplyTruckAIUpdate@@UBE_NXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot06, SupplyTruckAIUpdate, "?get@Rva002C6090@@QBEEXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot07, SupplyTruckAIUpdate, "?get@Rva002C60A0@@QBEMXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot08, SupplyTruckAIUpdate, "?get@Rva002C60B0@@QBEHXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot09, SupplyTruckAIUpdate, "?m@Gen_002c60c0@@QAEHXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot10, SupplyTruckAIUpdate, "?get@Rva002C6050@@QBEMXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot11, SupplyTruckAIUpdate, "?Set_Sort_Level@MeshGeometryClass@@QAEXH@Z" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot12, SupplyTruckAIUpdate, "?getInteractsWithBridge@ZoneBlock@@QBE_NXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot13, SupplyTruckAIUpdate, "?setPassable@ZoneBlock@@QAEX_N@Z" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot14, SupplyTruckAIUpdate, "?m@Gen_002c56d0@@QAEDXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot15, SupplyTruckAIUpdate, "?field@Rva002C56E0@@QBEHXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot16, SupplyTruckAIUpdate, "?copy@Rva002C56F0@@QBEDPAURva002C56F0Vec@@@Z" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot17, SupplyTruckAIUpdate, "?method@Rva002C5720@@QAEXH@Z" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot18, SupplyTruckAIUpdate, "?method@Rva002C5730@@QBEHXZ" )
	BFME_TABLE_SLOT( supplyTruckAIUpdateSlot19, SupplyTruckAIUpdate, "?getActionDelayForDock@SupplyTruckAIUpdate@@UAEIPAVObject@@@Z" )
};

void forceSupplyTruckAIUpdateDeletingDestructor()
{
	SupplyTruckAIUpdate value;
}
