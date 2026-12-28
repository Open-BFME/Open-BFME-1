// cl: /DNDEBUG /MD /EHsc

// DominateEnemySpecialPower's constructor, retail 0x0025ACF0.
//
// Despite the name it does not derive from SpecialPowerModule: the base it
// forwards to is 0x002A6360, which the ledger already carries as
// SpecialAbilityUpdate's constructor. The five *SpecialPower constructors
// landed alongside all reach 0x00011E50 instead.
//
// The store at +0x20 is a MEMBER with a vftable, not a fourth base: retail
// writes it after all three base pointers, which is member-construction order.
// A fourth base is written first and misses by the ordering.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();

private:
	unsigned char m_data[8];
};

class SpecialAbilityUpdateInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SpecialAbilityUpdateInterface BehaviorModuleInterface;

typedef class ModuleInterface UpdateModuleInterface;
class ModuleInterface
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialAbilityUpdate.h
class SpecialAbilityUpdate : public BehaviorModule,
	public SpecialAbilityUpdateInterface,
	public ModuleInterface
{
public:
	SpecialAbilityUpdate( Thing *thing, const ModuleData *moduleData );
	virtual ~SpecialAbilityUpdate();

private:
	// Twelve bytes of state that only this derived class pins down: the fourth
	// vftable pointer lands at +0x20, and the three module bases alone reach
	// only +0x14.
	unsigned char m_unmodelled_14[ 0x0C ];
public:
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

// The store at +0x20 is a MEMBER with a vftable, not a fourth base: retail
// writes it after all three base pointers, which is member-construction order.
// A fourth base is written first instead, and misses.
class DominateEnemySpecialPowerHelper
{
public:
	DominateEnemySpecialPowerHelper() {}
	~DominateEnemySpecialPowerHelper() {}

	virtual void dominateEnemySpecialPowerHelperAnchor();
};

class DominateEnemySpecialPower : public SpecialAbilityUpdate
{
public:
	DominateEnemySpecialPower( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~DominateEnemySpecialPower();

private:
	DominateEnemySpecialPowerHelper m_helper;		// +0x20
};

DominateEnemySpecialPower::DominateEnemySpecialPower( Thing *thing, const ModuleData *moduleData )
	: SpecialAbilityUpdate( thing, moduleData )
{
}

DominateEnemySpecialPower::~DominateEnemySpecialPower()
{
}
