// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <list>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




class PassiveAreaEffectBehaviorRoot
{
public:
	PassiveAreaEffectBehaviorRoot(Thing *, const ModuleData *);
	virtual ~PassiveAreaEffectBehaviorRoot();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

class PassiveAreaEffectBehaviorInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PassiveAreaEffectBehaviorInterface BehaviorModuleInterface;

typedef class PassiveAreaEffectUpdateInterface UpdateModuleInterface;
class PassiveAreaEffectUpdateInterface
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class PassiveAreaEffectUpdateModule : public PassiveAreaEffectBehaviorRoot,
	public PassiveAreaEffectBehaviorInterface,
	public PassiveAreaEffectUpdateInterface
{
public:
	PassiveAreaEffectUpdateModule(Thing *thing, const ModuleData *moduleData)
		: PassiveAreaEffectBehaviorRoot(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	Object *getObject() const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_UPDATE_MODULE_SLOT_01
};

class PassiveAreaEffectBehavior : public PassiveAreaEffectUpdateModule
{
public:
	PassiveAreaEffectBehavior(Thing *, const ModuleData *);

private:
	unsigned int m_unknown20;
	_STL::list<int> m_affectedObjects;
public:
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0PassiveAreaEffectBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
PassiveAreaEffectBehavior::PassiveAreaEffectBehavior(Thing *thing,
	const ModuleData *moduleData)
	: PassiveAreaEffectUpdateModule(thing, moduleData)
{
	m_unknown20 = 0;
	m_affectedObjects.clear();
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
