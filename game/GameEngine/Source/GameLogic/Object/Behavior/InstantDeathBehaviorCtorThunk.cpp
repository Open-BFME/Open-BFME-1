// cl: /DNDEBUG /MD /EHsc
// readable body of ??0InstantDeathBehavior@@: game/GameEngine/Source/GameLogic/Object/Behavior/InstantDeathBehavior.cpp

// Open-BFME5: InstantDeathBehavior module ctor.
// Base call then interim dual iface vtbls at +0xC/+0x10, then three
// most-derived vtbls at +0/+0xC/+0x10.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GInstantDeathBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@InstantDeathBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00200890Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00200BF0Named@@QBEPBDXZ")() throw(...);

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

class InstantDeathBehaviorIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef InstantDeathBehaviorIface1 BehaviorModuleInterface;

class InstantDeathBehaviorIface2
{
public:
	virtual void instantDeathIface2Anchor();
};

class InstantDeathBehaviorBase : public BehaviorModule
{
public:
	InstantDeathBehaviorBase(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( BehaviorModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/InstantDeathBehavior.h
class InstantDeathBehavior : public InstantDeathBehaviorBase,
	public InstantDeathBehaviorIface1,
	public InstantDeathBehaviorIface2
{
public:
	InstantDeathBehavior(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GInstantDeathBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva00200BF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva00200890Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@InstantDeathBehavior@@CAPAVMemoryPool@@XZ" )
};

// ??0InstantDeathBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
InstantDeathBehavior::InstantDeathBehavior(Thing *thing, const ModuleData *moduleData)
	: InstantDeathBehaviorBase(thing, moduleData)
{
}
