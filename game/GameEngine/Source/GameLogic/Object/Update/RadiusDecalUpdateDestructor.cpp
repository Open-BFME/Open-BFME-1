// cl: /DNDEBUG /MD /EHsc

// The retail object is an UpdateModule-shaped multiple-inheritance object with
// one RadiusDecal member.  These declarations keep the BFME destructor layout
// local to the proper source area instead of changing shared engine headers.

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void getBehaviorModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
extern "C" const void *__identifier("??_7UpdateModule@@6B@")[];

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class __declspec(novtable) UpdateModuleView : public BehaviorModuleView, public UpdateModuleInterface
{
private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;

public:
	virtual ~UpdateModuleView()
	{
		*(const void ***)((unsigned char *)this + sizeof(BehaviorModuleView)) = __identifier("??_7UpdateModule@@6B@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/RadiusDecal.h
class RadiusDecal
{
public:
	void clear();
	~RadiusDecal();

private:
	const void *m_template;
	void *m_decal;
	unsigned char m_empty;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/RadiusDecalUpdate.h
class RadiusDecalUpdate : public UpdateModuleView
{
public:
	virtual ~RadiusDecalUpdate();

private:
	RadiusDecal m_deliveryDecal;
};

// ??1RadiusDecalUpdate@@UAE@XZ
RadiusDecalUpdate::~RadiusDecalUpdate()
{
	m_deliveryDecal.clear();
}
