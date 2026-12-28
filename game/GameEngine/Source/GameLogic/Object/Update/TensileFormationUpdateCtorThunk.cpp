// cl: /DNDEBUG /MD /EHsc

#include <string.h>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?onHealing@TransitionDamageFX@@UAEXPAVDamageInfo@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoFDE@BfmeThingFDE@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@TransitionDamageFX@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00251BC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00252FD0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva002539F0@TransitionDamageFX@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;
class BodyModuleInterface;

class Module
{
public:
	virtual ~Module();

private:
	const void *m_moduleData;
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ObjectModule : public Module
{
public:
	ObjectModule(Thing *, const ModuleData *);

private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS

protected:
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
	}

public:
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// Retail teardown restores a distinct +0x10 vtable instead of the one shared by
// the other UpdateModule-derived classes, so this intermediate stays unnamed.
class TensileFormationUpdateBase : public BehaviorModule, public UpdateModuleInterface
{
protected:
	TensileFormationUpdateBase(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData)
	{
	}

	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;

public:
	virtual ~TensileFormationUpdateBase() {}
	virtual void updateSlot01() = 0;
};

class TensileFormationUpdateMember
{
public:
	TensileFormationUpdateMember()
		: m_begin(0), m_end(0), m_capacity(0)
	{
	}

	~TensileFormationUpdateMember();

private:
	void *m_begin;
	void *m_end;
	void *m_capacity;
};

class TensileFormationUpdate : public TensileFormationUpdateBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?rva002539F0@TransitionDamageFX@@UAEXH@Z" )
	TensileFormationUpdate(Thing *, const ModuleData *);
	virtual ~TensileFormationUpdate();

private:
	unsigned char m_pad[0xb4];
	TensileFormationUpdateMember m_member;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00252FD0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00251BC0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@TransitionDamageFX@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot06, ObjectModule, "?bfmeGoFDE@BfmeThingFDE@@QAEXXZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?onHealing@TransitionDamageFX@@UAEXPAVDamageInfo@@@Z" )
};

TensileFormationUpdate::TensileFormationUpdate(Thing *thing, const ModuleData *moduleData)
	: TensileFormationUpdateBase(thing, moduleData)
{
	// Retail clears the three witnessed base words and contiguous derived storage
	// in one operation.
	memset(&m_nextCallFrameAndPhase, 0, 0xc0);
}

TensileFormationUpdate::~TensileFormationUpdate()
{
}
