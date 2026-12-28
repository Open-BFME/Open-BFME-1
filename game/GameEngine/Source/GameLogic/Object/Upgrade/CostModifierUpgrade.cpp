// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?method@Rva002D46A0@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_001f8a70@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D4710@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D9BD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?forward@Rva002D4510VCall@@QAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva001F8A50@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva002D45E0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@CostModifierUpgrade@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001F8A20Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva002D45D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onCapture@CostModifierUpgrade@@UAEXPAVPlayer@@0@Z")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpgradeModule.h
class UpgradeModuleInterface
{
public:
	virtual void upgradeModuleInterfaceAnchor();

private:
	unsigned int m_state;
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();
};

class UpgradeModule : public ObjectModule,
	public BehaviorModuleInterface,
	public UpgradeModuleInterface,
	public ModuleInterface
{
public:
	UpgradeModule( Thing *, const ModuleData * );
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
	BFME_MODULE_PRIMARY_COMMON_SLOTS( ObjectModule )
	BFME_TABLE_SLOT( moduleSlot00, ObjectModule, "??_GGen_dtor_001f8a70@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001F8A20Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002D9BD0@@QAEXPAVBfmeSeedTarget@@@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpgradeModule.h
class UpgradeMux
{
public:
	virtual void upgradeMuxAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CostModifierUpgrade.h
class CostModifierUpgrade : public UpgradeModule, public UpgradeMux
{
public:
	CostModifierUpgrade( Thing *, const ModuleData * );

private:
	bool m_enabled;
public:
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?get@Rva002D45E0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( moduleSlot00, ObjectModule, "?method@Rva002D46A0@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002D45D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002D4710@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@CostModifierUpgrade@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?forward@Rva002D4510VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?onCapture@CostModifierUpgrade@@UAEXPAVPlayer@@0@Z" )
};

CostModifierUpgrade::CostModifierUpgrade( Thing *thing, const ModuleData *moduleData )
	: UpgradeModule( thing, moduleData ),
	  m_enabled( true )
{
}
