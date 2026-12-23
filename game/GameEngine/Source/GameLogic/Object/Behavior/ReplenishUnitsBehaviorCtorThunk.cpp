// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/ScalarTypes.h"

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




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
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModuleView(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModuleView, public UpdateModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModuleView(thing, moduleData),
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
	ReplenishUnitsBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~ReplenishUnitsBehavior() {}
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
