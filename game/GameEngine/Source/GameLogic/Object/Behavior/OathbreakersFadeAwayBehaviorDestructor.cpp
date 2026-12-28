// cl: /O2 /Ob1
//
// Open-BFME: OathbreakersFadeAwayBehavior complete destructor at retail RVA 0x00201AE0
// (25 bytes). The scalar-deleting wrapper (OathbreakersFadeAwayBehaviorDeletingDestructor.cpp)
// reaches it through ILT 0x00038262; ilt_oracle confirms the protected
// ??1OathbreakersFadeAwayBehavior@@MAE@XZ decoration. The empty destructor inlines
// the UpdateModule teardown (three vtable stores) and tail-jumps to the
// ObjectModule destructor ILT 0x00047C53.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
#include "../../../../Include/Common/bfme_behavior_module_slots.h"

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class __declspec(novtable) OathbreakersFadeAwayBehavior : public UpdateModule
{
protected:
	virtual ~OathbreakersFadeAwayBehavior();
};

OathbreakersFadeAwayBehavior::~OathbreakersFadeAwayBehavior()
{
}
