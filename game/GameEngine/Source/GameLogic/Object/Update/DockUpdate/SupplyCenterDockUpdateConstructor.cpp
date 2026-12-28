// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SupplyCenterDockUpdate module ctor.
// Out-of-line base MI, then four most-derived vtbls at +0/+0xC/+0x10/+0x20.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSupplyCenterDockUpdate@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?apply@Rva002CF610@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SupplyCenterDockUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002CF1A0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002cce70@@QAEIXZ")() throw(...);
extern "C" void __identifier("?name@Rva002CF140Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@DockUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToEnter@DockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?onApproachReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onDockReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onExitReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?action@SupplyCenterDockUpdate@@QAE_NPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002cce80@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?setDockOpen@DockUpdate@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?setDockCrippled@DockUpdate@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002ccea0@@QAE_NXZ" )() throw( ... );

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

class SupplyCenterDockUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SupplyCenterDockUpdateIface1 BehaviorModuleInterface;

typedef class SupplyCenterDockUpdateIface2 UpdateModuleInterface;
class SupplyCenterDockUpdateIface2
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned char m_pad[0xC];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class SupplyCenterDockUpdateIface3
{
public:
	virtual void supplyCenterDockUpdateIface3Anchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void supplyCenterDockUpdateIface3Slot01() = 0;
	virtual void supplyCenterDockUpdateIface3Slot02() = 0;
	virtual void supplyCenterDockUpdateIface3Slot03() = 0;
	virtual void supplyCenterDockUpdateIface3Slot04() = 0;
	virtual void supplyCenterDockUpdateIface3Slot05() = 0;
	virtual void supplyCenterDockUpdateIface3Slot06() = 0;
	virtual void supplyCenterDockUpdateIface3Slot07() = 0;
	virtual void supplyCenterDockUpdateIface3Slot08() = 0;
	virtual void supplyCenterDockUpdateIface3Slot09() = 0;
	virtual void supplyCenterDockUpdateIface3Slot10() = 0;
	virtual void supplyCenterDockUpdateIface3Slot11() = 0;
	virtual void supplyCenterDockUpdateIface3Slot12() = 0;
	virtual void supplyCenterDockUpdateIface3Slot13() = 0;
	virtual void supplyCenterDockUpdateIface3Slot14() = 0;
	virtual void supplyCenterDockUpdateIface3Slot15() = 0;
	virtual void supplyCenterDockUpdateIface3Slot16() = 0;
	virtual void supplyCenterDockUpdateIface3Slot17() = 0;
	virtual void supplyCenterDockUpdateIface3Slot18() = 0;
	virtual void supplyCenterDockUpdateIface3Slot19() = 0;
};

// The base call leaves through ILT 0x00048EA5, whose jmp target is
// 0x006CD4B0 = the body the ledger owns as
// ??0DockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z (0x002CD4B0, matched in
// DockUpdateConstructorBfme.cpp).  Upstream, SupplyCenterDockUpdate derives
// from DockUpdate, so that is also the real spelling of this base.
class DockUpdate : public BehaviorModule,
	public SupplyCenterDockUpdateIface1,
	public SupplyCenterDockUpdateIface2,
	public SupplyCenterDockUpdateIface3
{
public:
	DockUpdate(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GDockUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, BehaviorModule, "?loadPostProcess@DockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?m@Gen_002cce70@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?xfer@DockUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( moduleSlot10, BehaviorModule, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyCenterDockUpdate.h
class SupplyCenterDockUpdate : public DockUpdate
{
public:
	SupplyCenterDockUpdate(Thing *thing, const ModuleData *moduleData);
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GSupplyCenterDockUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva002CF140Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva002CF1A0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@SupplyCenterDockUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?apply@Rva002CF610@@QAEHXZ" )
public:
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Anchor, SupplyCenterDockUpdateIface3, "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot01, SupplyCenterDockUpdateIface3, "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot02, SupplyCenterDockUpdateIface3, "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot03, SupplyCenterDockUpdateIface3, "?isClearToEnter@DockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot04, SupplyCenterDockUpdateIface3, "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot05, SupplyCenterDockUpdateIface3, "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot06, SupplyCenterDockUpdateIface3, "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot07, SupplyCenterDockUpdateIface3, "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot08, SupplyCenterDockUpdateIface3, "?onApproachReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot09, SupplyCenterDockUpdateIface3, "?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot10, SupplyCenterDockUpdateIface3, "?onDockReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot11, SupplyCenterDockUpdateIface3, "?onExitReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot12, SupplyCenterDockUpdateIface3, "?action@SupplyCenterDockUpdate@@QAE_NPAVObject@@0@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot13, SupplyCenterDockUpdateIface3, "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot14, SupplyCenterDockUpdateIface3, "?m@Gen_002cce80@@QAEDXZ" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot15, SupplyCenterDockUpdateIface3, "?setDockOpen@DockUpdate@@UAEX_N@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot16, SupplyCenterDockUpdateIface3, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot17, SupplyCenterDockUpdateIface3, "?setDockCrippled@DockUpdate@@UAEX_N@Z" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot18, SupplyCenterDockUpdateIface3, "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )
	BFME_TABLE_SLOT( supplyCenterDockUpdateIface3Slot19, SupplyCenterDockUpdateIface3, "?m@Gen_002ccea0@@QAE_NXZ" )
};

// ??0SupplyCenterDockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SupplyCenterDockUpdate::SupplyCenterDockUpdate(Thing *thing, const ModuleData *moduleData)
	: DockUpdate(thing, moduleData)
{
}
