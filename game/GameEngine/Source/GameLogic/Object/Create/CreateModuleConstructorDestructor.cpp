// cl: /DNDEBUG /MD /EHsc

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
};
class BehaviorModuleInterface { public: virtual void anchor(); };
extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModuleView(Thing *thing, const ModuleData *data) : ObjectModule(thing, data)
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};
class CreateModuleInterface { public: virtual void onCreate() = 0; };
class CreateModule : public BehaviorModuleView, public CreateModuleInterface
{
public:
	CreateModule(Thing *, const ModuleData *);
protected:
	virtual ~CreateModule();
private:
	bool m_needToRunOnBuildComplete;
};

CreateModule::CreateModule(Thing *thing, const ModuleData *data)
	: BehaviorModuleView(thing, data), m_needToRunOnBuildComplete(true)
{
}

CreateModule::~CreateModule() {}
