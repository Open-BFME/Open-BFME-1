// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getClassMemoryPool@LifetimeUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00297F70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00298200Named@@QBEPBDXZ")() throw(...);

class Module
{
public:
	virtual ~Module();

private:
	const void *m_moduleData;
};

class ObjectModule : public Module
{
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_wakeFrame;
	int m_moduleStateA;
	int m_moduleStateB;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class LifetimeUpdate : public UpdateModule
{
public:
	static void forceDestructorEmission();

protected:
	virtual ~LifetimeUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00298200Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00297F70@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@LifetimeUpdate@@CAPAVMemoryPool@@XZ" )
};

LifetimeUpdate::~LifetimeUpdate()
{
}

// ?forceDestructorEmission@LifetimeUpdate@@SAXXZ absent-from-retail
void LifetimeUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	LifetimeUpdate value;
}
