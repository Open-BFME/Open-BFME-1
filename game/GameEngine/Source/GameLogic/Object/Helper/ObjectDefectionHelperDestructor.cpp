// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual ~ObjectModule();

private:
	unsigned int m_storage[2];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor();
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
extern "C" const void *__identifier("??_7UpdateModule@@6B@")[];

class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor();
};

class __declspec(novtable) UpdateModuleView : public BehaviorModuleView, public UpdateModuleInterface
{
public:
	virtual ~UpdateModuleView()
	{
		*(const void ***)((unsigned char *)this + sizeof(BehaviorModuleView)) = __identifier("??_7UpdateModule@@6B@");
	}

private:
	unsigned int m_storage[3];
};

class ObjectHelper : public UpdateModuleView
{
public:
	virtual ~ObjectHelper();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ObjectDefectionHelper.h
class ObjectDefectionHelper : public ObjectHelper
{
public:
	static void forceDestructorEmission();
protected:
	virtual ~ObjectDefectionHelper();
};

ObjectDefectionHelper::~ObjectDefectionHelper()
{
}

// ?forceDestructorEmission@ObjectDefectionHelper@@SAXXZ absent-from-retail
void ObjectDefectionHelper::forceDestructorEmission()
{
	// Instantiation makes MSVC emit the scalar-deleting destructor used by the retail vtable.
	ObjectDefectionHelper value;
}
