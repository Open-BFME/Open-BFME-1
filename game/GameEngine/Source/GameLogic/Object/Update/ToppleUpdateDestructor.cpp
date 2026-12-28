// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@ToppleUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002B1490@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002B1150Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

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

class CollideModuleInterface { public: virtual void onCollide(); };
class ToppleUpdate : public UpdateModule, public CollideModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	static void forceDestructorEmission();
protected:
	virtual ~ToppleUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, Module, "?name@Rva002B1150Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?bfmeSeed@Gen_002B1490@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getModuleNameKey@ToppleUpdate@@UBE?AW4NameKeyType@@XZ" )
};

ToppleUpdate::~ToppleUpdate() {}

// ?forceDestructorEmission@ToppleUpdate@@SAXXZ absent-from-retail
void ToppleUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	ToppleUpdate value;
}
