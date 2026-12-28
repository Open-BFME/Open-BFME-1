// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getClassMemoryPool@DefaultProductionExitUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002CFFD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002CFE10Named@@QBEPBDXZ")() throw(...);

class Module
{
public:
	virtual ~Module();
private:
	unsigned int m_moduleStorage[2];
public:
	BFME_MODULE_SLOTS
};

class BehaviorModuleInterface { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
class BehaviorModule : public Module, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( Module )
};

class UpdateModuleInterface { public: virtual void updateAnchor();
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

class ExitInterface { public: virtual void exitObject(); };
class DefaultProductionExitUpdate : public UpdateModule, public ExitInterface
{
public:
	static void forceDestructorEmission();
protected:
	virtual ~DefaultProductionExitUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, Module, "?name@Rva002CFE10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?bfmeSeed@Gen_002CFFD0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getClassMemoryPool@DefaultProductionExitUpdate@@CAPAVMemoryPool@@XZ" )
};

DefaultProductionExitUpdate::~DefaultProductionExitUpdate() {}

// ?forceDestructorEmission@DefaultProductionExitUpdate@@SAXXZ absent-from-retail
void DefaultProductionExitUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	DefaultProductionExitUpdate value;
}
