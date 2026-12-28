// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class SpecialAbilityUpdate
{
public:
	virtual ~SpecialAbilityUpdate();

private:
	unsigned int m_behaviorModuleStorage[2];
};

class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

class UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned int m_updateModuleStorage[3];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ModuleInterface
{
public:
	virtual void moduleAnchor();
};

class ModelConditionSpecialAbilityUpdate : public SpecialAbilityUpdate,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public ModuleInterface
{
protected:
	virtual ~ModelConditionSpecialAbilityUpdate();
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

ModelConditionSpecialAbilityUpdate::~ModelConditionSpecialAbilityUpdate()
{
}
