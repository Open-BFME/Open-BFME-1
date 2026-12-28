// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// The complete destructor 0x002067C0 also emits scalar wrapper 0x00207200;
// the wrapper's retail ILT call independently reaches this complete body.
//
// SiegeDockingBehavior's retail destructor uses the BFME UpdateModule layout,
// with a vector at +0x24 and a nothrow stopDocking call.  Keep this recovered
// view in the proper behavior source family instead of changing shared headers.

#include <vector>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@SiegeDockingBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SiegeDockingBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@SiegeDockingBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00206390Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002071E0TailPairForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002063a0@@QAEPADXZ")() throw(...);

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
class ObjectModule
{
protected:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;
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
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class SiegeDockingBehaviorSecondaryBase
{
public:
	virtual void slot();
};

class SiegeDockingBehavior
	: public UpdateModule,
	  public SiegeDockingBehaviorSecondaryBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot33, BehaviorModuleInterface, "?m@Gen_002063a0@@QAEPADXZ" )
protected:
	virtual ~SiegeDockingBehavior();

private:
	void stopDocking() throw();

	_STL::vector<int> m_vector;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?invoke@Rva002071E0TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00206390Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@SiegeDockingBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@SiegeDockingBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@SiegeDockingBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1SiegeDockingBehavior@@MAE@XZ
SiegeDockingBehavior::~SiegeDockingBehavior()
{
	stopDocking();
}
