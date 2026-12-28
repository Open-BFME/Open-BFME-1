// cl: /DNDEBUG /MD /EHsc
// Retail 0x001ECF40: the matched factory at 0x00115130 constructs this class,
// and vtable 0x010A1A24 routes to its named deleting destructor. The constructor
// initializes UpdateModule, clears an as-yet unnamed byte at +0x20, and sets
// the wake frame to UPDATE_SLEEP_NONE.

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@AimWeaponBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001ED0C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001ecff0@@QAEIXZ")() throw(...);





// Upstream layout: GameLogic/Module/ObjectModule.h.
// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
	virtual ~ObjectModule();

protected:
	void *m_moduleData;
	Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateInterfaceAnchor();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// Upstream layout: GameLogic/Module/UpdateModule.h.
// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public ObjectModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_pad(-1)
	{
	}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	Object *getObject() const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_pad;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// BFME-specific subclass; the retail constructor and factory prove this view.
class AimWeaponBehavior : public UpdateModule
{
public:
	AimWeaponBehavior(Thing *, const ModuleData *);
protected:
	virtual ~AimWeaponBehavior();
public:

private:
	bool m_unreconstructed_20;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_001ecff0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_001ED0C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@AimWeaponBehavior@@UBE?AW4NameKeyType@@XZ" )
};

AimWeaponBehavior::AimWeaponBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	m_unreconstructed_20 = false;
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
