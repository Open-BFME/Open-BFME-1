// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual ~ObjectModule();

private:
	unsigned int m_storage[2];
};

extern "C" void __identifier("?Rva00119EC0ReturnZero@@YAHXZ")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor()
	{
		union { void (*symbol)(); void (BehaviorModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?Rva00119EC0ReturnZero@@YAHXZ");
		(this->*call.member)();
	}
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModule() {}
};

extern "C" void __identifier("?update@ObjectDefectionHelper@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor()
	{
		union { void (*symbol)(); void (UpdateModuleInterface::*member)(); } call;
		call.symbol = &__identifier("?update@ObjectDefectionHelper@@UAE?AW4UpdateSleepTime@@XZ");
		(this->*call.member)();
	}
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	virtual ~UpdateModule() {}

private:
	unsigned int m_storage[3];
};

class ObjectHelper : public UpdateModule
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
