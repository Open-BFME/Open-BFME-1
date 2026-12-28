// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: RadarUpgrade module ctor via UpgradeModule multi-inheritance.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GGen_dtor_001f8a70@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRadarUpgrade@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D9BD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeStepZB@BfmeOwnerZB@@QAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva001F8A50@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@RadarUpgrade@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002D7C30Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001F8A20Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva002D7AF0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onCapture@RadarUpgrade@@UAEXPAVPlayer@@0@Z")() throw(...);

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
extern "C" void __identifier( "?isSubObjectsUpgrade@RadarUpgrade@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001EE7C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?removeUpgrade@RadarUpgrade@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?upgradeImplementation@RadarUpgrade@@MAEXXZ" )() throw( ... );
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
	UpgradeModule( Thing *thing, const ModuleData *moduleData );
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/RadarUpgrade.h
class RadarUpgrade : public UpgradeModule
{
public:
	RadarUpgrade( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GRadarUpgrade@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva002D7AF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva002D7C30Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@RadarUpgrade@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, BehaviorModule, "?bfmeStepZB@BfmeOwnerZB@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, BehaviorModule, "?onCapture@RadarUpgrade@@UAEXPAVPlayer@@0@Z" )
public:
	BFME_TABLE_SLOT( upgradeMuxAnchor, UpgradeMux, "?m@Gen_002d9ab0@@QAEDXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot01, UpgradeMux, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot02, UpgradeMux, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot03, UpgradeMux, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot04, UpgradeMux, "?isSubObjectsUpgrade@RadarUpgrade@@MAE_NXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot05, UpgradeMux, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot06, UpgradeMux, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot07, UpgradeMux, "?removeUpgrade@RadarUpgrade@@UAEXXZ" )
	BFME_TABLE_SLOT( upgradeMuxSlot08, UpgradeMux, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( upgradeMuxSlot09, UpgradeMux, "?upgradeImplementation@RadarUpgrade@@MAEXXZ" )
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

// ??0RadarUpgrade@@QAE@PAVThing@@PBVModuleData@@@Z
RadarUpgrade::RadarUpgrade(
	Thing *thing, const ModuleData *moduleData )
	: UpgradeModule( thing, moduleData )
{
}