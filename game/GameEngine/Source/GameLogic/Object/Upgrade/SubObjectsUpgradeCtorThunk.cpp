// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: SubObjectsUpgrade module ctor
// UpgradeModule base multi-inheritance vtbls, then global+0x3c to +0x1c, byte +0x20=0.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GGen_dtor_001f8a70@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSubObjectsUpgrade@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBNF@BfmeThingBNF@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D84E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D9BD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva001F8A50@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SubObjectsUpgrade@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002d8400@@QAEIXZ")() throw(...);
extern "C" void __identifier("?name@Rva001F8A20Named@@QBEPBDXZ")() throw(...);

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpgradeModule.h
class UpgradeMux
{
public:
	virtual void upgradeMuxAnchor();

private:
	bool m_upgradeExecuted;
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();
};

class UpgradeModule : public BehaviorModule,
                      public BehaviorModuleInterface,
                      public UpgradeMux,
                      public ModuleInterface
{
public:
	UpgradeModule(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?get@Rva001F8A50@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( BehaviorModule )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GGen_dtor_001f8a70@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva001F8A20Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_002D9BD0@@QAEXPAVBfmeSeedTarget@@@Z" )
};

class GlobalThing
{
public:
	unsigned char m_pad[0x3C];
	unsigned int m_frame;
};

// Retail 0x012F0898 is EA's game-logic singleton, which carries the ONE
// canonical spelling ?TheGameLogic@@3PAVGameLogic@@A.  GlobalThing above is this
// TU's own view of the same address, so the field read below casts at the use.
class GameLogic;

// DIR32 global filled from retail.
extern GameLogic *TheGameLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SubObjectsUpgrade.h
class SubObjectsUpgrade : public UpgradeModule
{
public:
	SubObjectsUpgrade(Thing *thing, const ModuleData *moduleData);

private:
	unsigned int m_field1c;
	unsigned char m_byte20;
public:
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GSubObjectsUpgrade@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, BehaviorModule, "?bfmeGoBNF@BfmeThingBNF@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?m@Gen_002d8400@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_002D84E0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@SubObjectsUpgrade@@CAPAVMemoryPool@@XZ" )
};

// ??0SubObjectsUpgrade@@QAE@PAVThing@@PBVModuleData@@@Z
SubObjectsUpgrade::SubObjectsUpgrade(Thing *thing, const ModuleData *moduleData)
	: UpgradeModule(thing, moduleData)
{
	m_field1c = ((GlobalThing *)TheGameLogic)->m_frame;
	m_byte20 = 0;
}
