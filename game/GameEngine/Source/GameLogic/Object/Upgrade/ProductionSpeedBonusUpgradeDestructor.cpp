// cl: /O2 /Ob1
//
// Open-BFME: ProductionSpeedBonusUpgrade complete destructor at retail RVA 0x002D76F0
// (32 bytes). The protected scalar-deleting wrapper (ProductionSpeedBonusUpgrade
// DeletingDestructor.cpp, 0x002D7860) reaches it through ILT 0x00027A6B; ilt_oracle
// confirms the protected ??1ProductionSpeedBonusUpgrade@@MAE@XZ decoration. The empty
// destructor inlines the UpgradeModule teardown (four vtable stores) and
// tail-jumps to the ObjectModule destructor ILT 0x00047C53.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
#include "../../../../Include/Common/bfme_behavior_module_slots.h"

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?slot0@Rva001F8380@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?slot1@Rva001F8390@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002D9AA0@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9ab0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001f8370@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001EE7C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )() throw( ... );
extern "C" void __identifier( "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001F8910ChainedByte@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9b20@@QAEXXZ" )() throw( ... );

class Module
{
public:
	virtual ~Module();

private:
	const void *m_moduleData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Module
{
public:
	virtual ~ObjectModule();

private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// UpgradeModule and its two non-primary bases (upstream UpgradeModule.h; BFME
// adds a third base at +0x18). Their vftables 0x010A36E0 and 0x010A36CC are
// recorded in dir32_addresses.csv only under the address-derived names below,
// so the layout keeps those names until the vftable identities are pinned.
class Rva002D44E0DeepDtorL1M0
{
public:
	virtual void upgradeMuxAnchor() = 0;

private:
	bool m_upgradeExecuted;
public:
	BFME_TABLE_BASE
	virtual void rva002D44E0DeepDtorL1M0Slot01() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot02() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot03() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot04() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot05() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot06() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot07() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot08() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot09() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot10() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot11() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot12() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot13() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot14() = 0;
	virtual void rva002D44E0DeepDtorL1M0Slot15() = 0;
};

class Rva002D44E0DeepDtorL1M1
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	virtual void rva002D44E0DeepDtorL1M1Slot01() = 0;
	virtual void rva002D44E0DeepDtorL1M1Slot02() = 0;
	BFME_TABLE_BASE
};

class Rva002D44E0DeepDtorL1 : public BehaviorModule, public Rva002D44E0DeepDtorL1M0, public Rva002D44E0DeepDtorL1M1
{
public:
	virtual ~Rva002D44E0DeepDtorL1() {}
public:
	BFME_TABLE_SLOT( upgradeMuxAnchor, Rva002D44E0DeepDtorL1M0, "?m@Gen_002d9ab0@@QAEDXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot01, Rva002D44E0DeepDtorL1M0, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot02, Rva002D44E0DeepDtorL1M0, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot03, Rva002D44E0DeepDtorL1M0, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot04, Rva002D44E0DeepDtorL1M0, "?m@Gen_001f8370@@QAE_NXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot05, Rva002D44E0DeepDtorL1M0, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot06, Rva002D44E0DeepDtorL1M0, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot08, Rva002D44E0DeepDtorL1M0, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot10, Rva002D44E0DeepDtorL1M0, "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot11, Rva002D44E0DeepDtorL1M0, "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot12, Rva002D44E0DeepDtorL1M0, "?get@Rva001F8910ChainedByte@@QBEEXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot13, Rva002D44E0DeepDtorL1M0, "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot14, Rva002D44E0DeepDtorL1M0, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M0Slot15, Rva002D44E0DeepDtorL1M0, "?m@Gen_002d9b20@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, Rva002D44E0DeepDtorL1M1, "?slot0@Rva001F8380@@QAEXI@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M1Slot01, Rva002D44E0DeepDtorL1M1, "?slot1@Rva001F8390@@QAEXI@Z" )
	BFME_TABLE_SLOT( rva002D44E0DeepDtorL1M1Slot02, Rva002D44E0DeepDtorL1M1, "?invoke@Rva002D9AA0@@QAEXHHH@Z" )
};

class __declspec(novtable) ProductionSpeedBonusUpgrade : public Rva002D44E0DeepDtorL1
{
protected:
	virtual ~ProductionSpeedBonusUpgrade();
};

ProductionSpeedBonusUpgrade::~ProductionSpeedBonusUpgrade()
{
}
