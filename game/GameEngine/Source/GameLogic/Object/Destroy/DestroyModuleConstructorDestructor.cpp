// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?invoke@Rva00253CE0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00253C80Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;

class Module
{
public:
	virtual ~Module();
private:
	const ModuleData *m_moduleData;
};
class ObjectModule : public Module
{
public:
	ObjectModule(Thing *, const ModuleData *);
private:
	Thing *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};
class BehaviorModuleInterface { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *data) : ObjectModule(thing, data) {}
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};
class DestroyModuleInterface { public: virtual void onDestroy() = 0; };
class DestroyModule : public BehaviorModule, public DestroyModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	DestroyModule(Thing *, const ModuleData *);
protected:
	virtual ~DestroyModule();
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00253C80Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva00253CE0Caller@@QAEXPAVFlagPairTarget@@@Z" )
};

DestroyModule::DestroyModule(Thing *thing, const ModuleData *data)
	: BehaviorModule(thing, data)
{
}

DestroyModule::~DestroyModule() {}
