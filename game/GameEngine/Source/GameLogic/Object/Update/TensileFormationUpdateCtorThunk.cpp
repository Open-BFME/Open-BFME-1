// cl: /DNDEBUG /MD /EHsc

#include <string.h>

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
	virtual BodyModuleInterface *getBody() = 0;
};

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
};

class ObjectModule : public Module
{
public:
	ObjectModule(Thing *, const ModuleData *);

private:
	void *m_object;
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
protected:
	BehaviorModuleView(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}

public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// Retail teardown restores a distinct +0x10 vtable instead of the one shared by
// the other UpdateModule-derived classes, so this intermediate stays unnamed.
class TensileFormationUpdateBase : public BehaviorModuleView, public UpdateModuleInterface
{
protected:
	TensileFormationUpdateBase(Thing *thing, const ModuleData *moduleData)
		: BehaviorModuleView(thing, moduleData)
	{
	}

	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;

public:
	virtual ~TensileFormationUpdateBase() {}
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
	TensileFormationUpdate(Thing *, const ModuleData *);
	virtual ~TensileFormationUpdate();

private:
	unsigned char m_pad[0xb4];
	TensileFormationUpdateMember m_member;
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
