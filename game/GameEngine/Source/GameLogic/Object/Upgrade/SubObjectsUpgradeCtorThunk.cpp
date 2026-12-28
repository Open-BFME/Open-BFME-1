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

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?slot0@Rva001F8380@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?slot1@Rva001F8390@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002D9AA0@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9ab0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?isSubObjectsUpgrade@SubObjectsUpgrade@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001EE7C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?removeUpgrade@SubObjectsUpgrade@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva002D8D90Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )() throw( ... );
extern "C" void __identifier( "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001F8910ChainedByte@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9b20@@QAEXXZ" )() throw( ... );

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
	virtual void upgradeMuxAnchor() = 0;

private:
	bool m_upgradeExecuted;
public:
	BFME_TABLE_BASE
	virtual void upgradeMuxSlot01() = 0;
	virtual void upgradeMuxSlot02() = 0;
	virtual void upgradeMuxSlot03() = 0;
	virtual void upgradeMuxSlot04() = 0;
	virtual void upgradeMuxSlot05() = 0;
	virtual void upgradeMuxSlot06() = 0;
	virtual void upgradeMuxSlot07() = 0;
	virtual void upgradeMuxSlot08() = 0;
	virtual void upgradeMuxSlot09() = 0;
	virtual void upgradeMuxSlot10() = 0;
	virtual void upgradeMuxSlot11() = 0;
	virtual void upgradeMuxSlot12() = 0;
	virtual void upgradeMuxSlot13() = 0;
	virtual void upgradeMuxSlot14() = 0;
	virtual void upgradeMuxSlot15() = 0;
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
	virtual void moduleInterfaceSlot02() = 0;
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
public:
	BFME_TABLE_SLOT( upgradeMuxAnchor, UpgradeMux, "?m@Gen_002d9ab0@@QAEDXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot01, UpgradeMux, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot02, UpgradeMux, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot03, UpgradeMux, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot04, UpgradeMux, "?isSubObjectsUpgrade@SubObjectsUpgrade@@MAE_NXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot05, UpgradeMux, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot06, UpgradeMux, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot07, UpgradeMux, "?removeUpgrade@SubObjectsUpgrade@@MAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot08, UpgradeMux, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot09, UpgradeMux, "?method@Rva002D8D90Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot10, UpgradeMux, "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot11, UpgradeMux, "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot12, UpgradeMux, "?get@Rva001F8910ChainedByte@@QBEEXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot13, UpgradeMux, "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot14, UpgradeMux, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot15, UpgradeMux, "?m@Gen_002d9b20@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?slot0@Rva001F8380@@QAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?slot1@Rva001F8390@@QAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?invoke@Rva002D9AA0@@QAEXHHH@Z" )
};

// ??0SubObjectsUpgrade@@QAE@PAVThing@@PBVModuleData@@@Z
SubObjectsUpgrade::SubObjectsUpgrade(Thing *thing, const ModuleData *moduleData)
	: UpgradeModule(thing, moduleData)
{
	m_field1c = ((GlobalThing *)TheGameLogic)->m_frame;
	m_byte20 = 0;
}
