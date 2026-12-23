// cl: /O2 /Ob1
//
// Open-BFME: CivilianSpawnCollide complete destructor at retail RVA 0x00217320
// (25 bytes). The protected scalar-deleting wrapper (CivilianSpawnCollide
// DeletingDestructor.cpp, 0x002174D0) reaches it through ILT 0x0003A6B1;
// ilt_oracle confirms the protected ??1CivilianSpawnCollide@@MAE@XZ
// decoration. The empty destructor inlines the CollideModule teardown (three
// vtable stores) and tail-jumps to the ObjectModule destructor ILT 0x00047C53.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class Module
{
public:
	virtual ~Module();

private:
	const void *m_moduleData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Module
{
public:
	virtual ~ObjectModule();

private:
	void *m_thing;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor() = 0;
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
extern "C" const void *__identifier("??_7CollideModule@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CollideModule.h
class CollideModuleInterface
{
public:
	virtual void collideModuleInterfaceAnchor() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CollideModule.h
class __declspec(novtable) CollideModuleView : public BehaviorModuleView, public CollideModuleInterface
{
public:
	virtual ~CollideModuleView()
	{
		*(const void ***)((unsigned char *)this + sizeof(BehaviorModuleView)) = __identifier("??_7CollideModule@@6B@");
	}
};

class __declspec(novtable) CivilianSpawnCollide : public CollideModuleView
{
protected:
	virtual ~CivilianSpawnCollide();
};

CivilianSpawnCollide::~CivilianSpawnCollide()
{
}
