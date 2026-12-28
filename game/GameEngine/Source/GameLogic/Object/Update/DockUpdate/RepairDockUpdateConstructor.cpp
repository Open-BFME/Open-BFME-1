// cl: /DNDEBUG /MD /EHsc
// readable body of ??0RepairDockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngine/Source/GameLogic/Object/Update/DockUpdate/RepairDockUpdate.cpp

// RepairDockUpdate's constructor, retail 0x002CED20. The name used to sit on
// its five-byte incremental-link thunk, lifted naked; a thunk is not the
// constructor.
//
// Four vftable pointers: the three every module carries at +0x00, +0x0C and
// +0x10, plus the dock interface at +0x20. The base at 0x002CD4B0 is shared
// with SupplyWarehouseDockUpdate; reloc_names carries that address as
// SupplyCenterDockUpdateBase, which is its identical-code twin.
//
// Retail zeroes the two dwords at +0x88 and +0x8C before the vftable stores.
// That is scheduling - one `xor eax,eax' feeds both - not construction order.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_001b3020@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRepairDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002CEED0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@RepairDockUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002cce70@@QAEIXZ")() throw(...);
extern "C" void __identifier("?name@Rva002CED80Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@DockUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

// The +0x0C table is the 41-slot BehaviorModuleInterface one and +0x10 the
// two-slot UpdateModuleInterface one [update, getDisabledTypesToProcess],
// as the destructor names them.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class DockUpdateInterface
{
public:
	virtual void dockUpdateInterfaceAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
private:
	// The three module bases reach +0x14; the dock interface pointer is at
	// +0x20, so this is what sits between.
	unsigned char m_unmodelled_14[ 0x0C ];
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( BehaviorModule )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GGen_dtor_001b3020@@UAEPAXI@Z" )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DockUpdate.h
class DockUpdate : public UpdateModule, public DockUpdateInterface
{
public:
	DockUpdate( Thing *thing, const ModuleData *moduleData );

private:
	unsigned char m_unmodelled_24[ 0x88 - 0x24 ];
public:
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GDockUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, BehaviorModule, "?loadPostProcess@DockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?m@Gen_002cce70@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?xfer@DockUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/RepairDockUpdate.h
class RepairDockUpdate : public DockUpdate
{
public:
	RepairDockUpdate( Thing *thing, const ModuleData *moduleData );

private:
	int m_unmodelled_88;			// +0x88
	int m_unmodelled_8C;			// +0x8C
public:
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GRepairDockUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva002CED80Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_002CEED0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@RepairDockUpdate@@CAPAVMemoryPool@@XZ" )
};

RepairDockUpdate::RepairDockUpdate( Thing *thing, const ModuleData *moduleData )
	: DockUpdate( thing, moduleData ), m_unmodelled_88( 0 ), m_unmodelled_8C( 0 )
{
}
