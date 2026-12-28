// cl: /DNDEBUG /MD /EHsc
// readable body of ??0SupplyWarehouseDockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngine/Source/GameLogic/Object/Update/DockUpdate/SupplyWarehouseDockUpdate.cpp

// SupplyWarehouseDockUpdate's constructor, retail 0x002CF800. The name used to sit on
// its five-byte incremental-link thunk, lifted naked; a thunk is not the
// constructor.
//
// Four vftable pointers: the three every module carries at +0x00, +0x0C and
// +0x10, plus the dock interface at +0x20. The base at 0x002CD4B0 is shared
// with SupplyWarehouseDockUpdate; reloc_names carries that address as
// SupplyCenterDockUpdateBase, which is its identical-code twin.
//
// The single member at +0x88 is not a constant: it is copied out of the module
// data, which the base left at this+0x04. Retail loads that pointer before the
// vftable stores and dereferences it after - scheduling around the four
// independent stores, not two separate statements.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_001b3020@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSupplyWarehouseDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002CF710@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SupplyWarehouseDockUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@SupplyWarehouseDockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002cce70@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002cf6f0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva002CF6E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onObjectCreated@SupplyWarehouseDockUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@DockUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void moduleSlot00() = 0;

protected:
	const ModuleData *getModuleData() const { return m_moduleData; }

private:
	const ModuleData *m_moduleData;		// +0x04
	unsigned char m_unmodelled_08[4];
public:
	BFME_MODULE_SLOTS
};

// Only the one field this constructor reads.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyWarehouseDockUpdate.h
struct SupplyWarehouseDockUpdateModuleData
{
	unsigned char m_unmodelled_00[0x10];
	int m_startingBoxes;				// +0x10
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyWarehouseDockUpdate.h
class SupplyWarehouseDockUpdate : public DockUpdate
{
public:
	SupplyWarehouseDockUpdate( Thing *thing, const ModuleData *moduleData );

private:
	int m_boxesRemaining;			// +0x88
public:
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?m@Gen_002cf6f0@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GSupplyWarehouseDockUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, BehaviorModule, "?loadPostProcess@SupplyWarehouseDockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva002CF6E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_002CF710@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@SupplyWarehouseDockUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, BehaviorModule, "?onObjectCreated@SupplyWarehouseDockUpdate@@UAEXXZ" )
};

SupplyWarehouseDockUpdate::SupplyWarehouseDockUpdate( Thing *thing, const ModuleData *moduleData )
	: DockUpdate( thing, moduleData ),
	  m_boxesRemaining( ((const SupplyWarehouseDockUpdateModuleData *)getModuleData())->m_startingBoxes )
{
}
