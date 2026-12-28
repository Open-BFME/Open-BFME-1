// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@OCLUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00298AE0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002989d0@@QAEIXZ")() throw(...);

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

class OCLUpdate : public UpdateModule
{
public:
	static void forceDestructorEmission();

protected:
	virtual ~OCLUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_002989d0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00298AE0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@OCLUpdate@@UBE?AW4NameKeyType@@XZ" )
};

OCLUpdate::~OCLUpdate()
{
}

// ?forceDestructorEmission@OCLUpdate@@SAXXZ absent-from-retail
void OCLUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	OCLUpdate value;
}
