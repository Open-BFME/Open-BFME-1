// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@RubbleRiseUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@RubbleRiseUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002A3720Named@@QBEPBDXZ")() throw(...);

class Module
{
public:
	virtual ~Module();

private:
	unsigned int m_moduleStorage[2];
public:
	BFME_MODULE_SLOTS
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class BehaviorModule : public Module, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( Module )
};

class UpdateModuleInterface
{
public:
	virtual void updateAnchor();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_updateModuleStorage[3];
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( Module )
	BFME_UPDATE_MODULE_SLOT_01
};

class DieModuleInterface
{
public:
	virtual void onDie();
};

class RubbleRiseUpdate : public UpdateModule, public DieModuleInterface
{
public:
	static void forceDestructorEmission();

protected:
	virtual ~RubbleRiseUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, Module, "?name@Rva002A3720Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?xfer@RubbleRiseUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getModuleNameKey@RubbleRiseUpdate@@UBE?AW4NameKeyType@@XZ" )
};

RubbleRiseUpdate::~RubbleRiseUpdate()
{
}

// ?forceDestructorEmission@RubbleRiseUpdate@@SAXXZ absent-from-retail
void RubbleRiseUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	RubbleRiseUpdate value;
}
