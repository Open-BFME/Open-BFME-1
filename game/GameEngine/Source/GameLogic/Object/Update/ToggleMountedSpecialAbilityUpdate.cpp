// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva0026C5A0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;

// Each vtable slot holds a real body address in retail, reached through an ILT
// thunk; the slots are declared pure so the emitted vftable entries resolve to
// __purecall instead of five undefined names that stop this object from
// linking. The constructor only stores the vtable pointers, so the emitted
// bytes are unchanged. Same convention as
// game/GameEngine/Source/GameClient/System/FXParticleSystem/ParticleModuleStateCtor005FC800.cpp.

// The base constructor is reached through the five-byte incremental-link thunk
// at 0x00013462 (ledger ?j_00013462@@YAXXZ, target 0x006A6360), and the body
// there is already matched as SpecialAbilityUpdate_ctor_Thunk.cpp's
// ??0SpecialAbilityUpdate@@QAE@PAVThing@@PBVModuleData@@@Z, so the mem-initializer
// below resolves to that file and needs no definition here.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

private:
	unsigned char m_data[8];
};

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

private:
	unsigned char m_data[12];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;

private:
	unsigned char m_data[196];
};

class SpecialAbilityUpdate : public BehaviorModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public ModuleInterface
{
public:
	SpecialAbilityUpdate( Thing *thing, const ModuleData *moduleData );
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ" )
	BFME_UPDATE_MODULE_SLOT_01
};

class ToggleMountedInterface
{
public:
	virtual void toggleMountedInterfaceAnchor() = 0;
};

class ToggleMountedSpecialAbilityUpdate : public SpecialAbilityUpdate,
	public ToggleMountedInterface
{
public:
	ToggleMountedSpecialAbilityUpdate( Thing *, const ModuleData * );
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?get@Rva0026C5A0@@QAEPAXXZ" )
};

ToggleMountedSpecialAbilityUpdate::ToggleMountedSpecialAbilityUpdate(
	Thing *thing, const ModuleData *moduleData )
	: SpecialAbilityUpdate( thing, moduleData )
{
}