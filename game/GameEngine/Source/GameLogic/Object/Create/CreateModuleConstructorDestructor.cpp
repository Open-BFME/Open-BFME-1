// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_0024F500@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0024F4A0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0024f4b0@@QAEPADXZ")() throw(...);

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
class CreateModuleInterface { public: virtual void onCreate() = 0; };
class CreateModule : public BehaviorModule, public CreateModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?m@Gen_0024f4b0@@QAEPADXZ" )
	CreateModule(Thing *, const ModuleData *);
protected:
	virtual ~CreateModule();
private:
	bool m_needToRunOnBuildComplete;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0024F4A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_0024F500@@QAEXPAVBfmeSeedTarget@@@Z" )
};

CreateModule::CreateModule(Thing *thing, const ModuleData *data)
	: BehaviorModule(thing, data), m_needToRunOnBuildComplete(true)
{
}

CreateModule::~CreateModule() {}
