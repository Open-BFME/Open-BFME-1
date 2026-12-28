// cl: /DNDEBUG /MD /EHsc
// Readable body of ??1W3DProjectileStreamDraw@@UAE@XZ.
// Retail 0x00369CF0, 116 bytes. Tears down the +0x20 resources member,
// restores the shared Update-module base vtables
// ([+0x10]=0x109CBAC, [+0]=0x109CB5C, [+0xC]=0x109CA98) and chains to the
// pinned ObjectModule destructor. Same base-teardown tail as
// SpawnPointProductionExitUpdate::~SpawnPointProductionExitUpdate.

#include "../../../../../../GameEngine/Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@AttributeModifierPoolUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@AttributeModifierPoolUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@AttributeModifierPoolUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00369d90@@QAEIXZ")() throw(...);

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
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
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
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
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_14;
	int m_18;
	int m_1c;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class W3DProjectileStreamResources
{
public:
	~W3DProjectileStreamResources();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DProjectileStreamDraw.h
class W3DProjectileStreamDraw : public UpdateModule
{
public:
	virtual ~W3DProjectileStreamDraw();

private:
	W3DProjectileStreamResources m_resources;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_00369d90@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@AttributeModifierPoolUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@AttributeModifierPoolUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceAnchor, UpdateModuleInterface, "?update@AttributeModifierPoolUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1W3DProjectileStreamDraw@@UAE@XZ
W3DProjectileStreamDraw::~W3DProjectileStreamDraw()
{
}
