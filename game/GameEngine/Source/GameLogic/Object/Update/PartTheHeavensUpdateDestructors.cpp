// cl: /DNDEBUG /MD /EHsc

// Complete destructor 0x00299820 and emitted scalar wrapper 0x00299A50.
// The matched constructor at 0x002999D0, typed factories, and module-name
// getter establish identity; wrapper ILT 0x0000806C reaches this teardown.
// The retail object is an UpdateModule-shaped multiple-inheritance object.  The
// declarations are deliberately TU-local: only the ABI-relevant base layout and
// the one explicitly destroyed pointee are needed here.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@PartTheHeavensUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@PartTheHeavensUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00299B60@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002998C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00299D80TailPairForwarder@@QAEXXZ")() throw(...);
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
	unsigned int m_nextUpdateFrame;

public:
	virtual ~UpdateModule() {}
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class PartTheHeavensUpdatePointee
{
public:
	virtual void pointeeSlot0();
	virtual void pointeeSlot1();
	virtual void releasePointee();
};

class PartTheHeavensUpdate : public UpdateModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
protected:
	virtual ~PartTheHeavensUpdate();

private:
	PartTheHeavensUpdatePointee *m_pointee;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?invoke@Rva00299D80TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002998C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00299B60@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@PartTheHeavensUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@PartTheHeavensUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1PartTheHeavensUpdate@@MAE@XZ
PartTheHeavensUpdate::~PartTheHeavensUpdate()
{
	if (m_pointee)
		m_pointee->releasePointee();
}
