// cl: /DNDEBUG /MD /EHsc

// The retail object is an UpdateModule-shaped multiple-inheritance object with
// one RadiusDecal member.  These declarations keep the BFME destructor layout
// local to the proper source area instead of changing shared engine headers.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@RadiusDecalUpdate@@QAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@RadiusDecalUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002A07E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002A0590Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);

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
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;

public:
	virtual ~UpdateModule() {}
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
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
class RadiusDecalUpdate : public UpdateModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	virtual ~RadiusDecalUpdate();

private:
	RadiusDecal m_deliveryDecal;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002A0590Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002A07E0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@RadiusDecalUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@RadiusDecalUpdate@@QAE?AW4UpdateSleepTime@@XZ" )
};

// ??1RadiusDecalUpdate@@UAE@XZ
RadiusDecalUpdate::~RadiusDecalUpdate()
{
	m_deliveryDecal.clear();
}
