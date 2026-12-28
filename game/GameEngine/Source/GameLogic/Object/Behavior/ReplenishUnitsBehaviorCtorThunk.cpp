// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/ScalarTypes.h"

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@ReplenishUnitsBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00204710@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00204620Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_002043f0@@MAEXXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);




int largeGroupRandom(int low, int high, const char *file, int line);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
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
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
	}

	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}

	virtual ~UpdateModule() {}

protected:
	void setWakeFrame(Object *object, UpdateSleepTime sleepTime);

	UnsignedInt m_nextCallFrameAndPhase;
	int m_indexInLogic;
	UnsignedInt m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class SpawnBehaviorFourthBase
{
public:
	SpawnBehaviorFourthBase();

	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void setReplenishing(bool enabled);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
};

struct ReplenishUnitsBehaviorModuleDataView
{
	unsigned char m_pad00[0x88];
	int m_replenishDelay;
	bool m_primeSpawnBehavior;
};

class ReplenishUnitsBehavior : public UpdateModule, public SpawnBehaviorFourthBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	ReplenishUnitsBehavior(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ReplenishUnitsBehavior() {}
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@Gen_002043f0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00204620Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00204710@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@ReplenishUnitsBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0ReplenishUnitsBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
ReplenishUnitsBehavior::ReplenishUnitsBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	Object *object = m_object;
	const ReplenishUnitsBehaviorModuleDataView *data =
		reinterpret_cast<const ReplenishUnitsBehaviorModuleDataView *>(m_moduleData);

	if (data->m_primeSpawnBehavior)
	{
		SpawnBehaviorFourthBase *spawn = this;
		spawn->slot2c();
		spawn->slot34();
		spawn->slot24();
		spawn->setReplenishing(true);
		int replenishDelay =
			reinterpret_cast<const ReplenishUnitsBehaviorModuleDataView *>(m_moduleData)->m_replenishDelay;
		setWakeFrame(object, (UpdateSleepTime)largeGroupRandom(
			1, replenishDelay,
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Behavior\\ReplenishUnitsBehavior.cpp", 116));
	}
	else
	{
		setWakeFrame(object, UPDATE_SLEEP_FOREVER);
	}
}
