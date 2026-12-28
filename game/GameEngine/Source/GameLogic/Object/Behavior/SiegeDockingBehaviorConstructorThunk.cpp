// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <vector>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@SiegeDockingBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SiegeDockingBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@SiegeDockingBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00206390Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002071E0TailPairForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002063a0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

// forward declaration only; the enumerators live in
// game/GameEngine/Include/GameLogic/Module/UpdateModule.h, which this TU
// cannot include without disturbing its matched layout.
enum UpdateSleepTime;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?handle@Rva002063C0@@WBE@AEXXZ" )() throw( ... );
extern "C" void __identifier( "?find@NearestPosition00206960@@QAE_NHPAUPosition00206960@@@Z" )() throw( ... );
extern "C" void __identifier( "?claimNearest@Rva00206B40Owner@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?query@Rva00206B40Owner@@QAE_NH@Z" )() throw( ... );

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
public:
	ObjectModule(Thing *thing, const ModuleData *data);
protected:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;

protected:
	Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *data) : ObjectModule(thing, data) {}
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *data) :
		BehaviorModule(thing, data),
		m_nextCallFrameAndPhase(0),
		m_indexInLogic(-1),
		m_updateState(-1)
	{
	}
	virtual ~UpdateModule() {}

protected:
	// defining name ?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z:
	// 'I' is protected access and the parameter is enum UpdateSleepTime.
	void setWakeFrame(Object *object, UpdateSleepTime frame);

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
	virtual void slot() = 0;
public:
	BFME_TABLE_BASE
	virtual void siegeDockingBehaviorSecondaryBaseSlot01() = 0;
	virtual void siegeDockingBehaviorSecondaryBaseSlot02() = 0;
	virtual void siegeDockingBehaviorSecondaryBaseSlot03() = 0;
};

class SiegeDockingBehavior : public UpdateModule, public SiegeDockingBehaviorSecondaryBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot33, BehaviorModuleInterface, "?m@Gen_002063a0@@QAEPADXZ" )
	SiegeDockingBehavior(Thing *thing, const ModuleData *data);
protected:
	virtual ~SiegeDockingBehavior();

private:
	_STL::vector<int> m_vector;
	bool m_enabled;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?invoke@Rva002071E0TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00206390Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@SiegeDockingBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@SiegeDockingBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@SiegeDockingBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
public:
	BFME_TABLE_SLOT( slot, SiegeDockingBehaviorSecondaryBase, "?handle@Rva002063C0@@WBE@AEXXZ" )
	BFME_TABLE_SLOT( siegeDockingBehaviorSecondaryBaseSlot01, SiegeDockingBehaviorSecondaryBase, "?find@NearestPosition00206960@@QAE_NHPAUPosition00206960@@@Z" )
	BFME_TABLE_SLOT( siegeDockingBehaviorSecondaryBaseSlot02, SiegeDockingBehaviorSecondaryBase, "?claimNearest@Rva00206B40Owner@@QAEHH@Z" )
	BFME_TABLE_SLOT( siegeDockingBehaviorSecondaryBaseSlot03, SiegeDockingBehaviorSecondaryBase, "?query@Rva00206B40Owner@@QAE_NH@Z" )
};

SiegeDockingBehavior::SiegeDockingBehavior(Thing *thing, const ModuleData *data) :
	UpdateModule(thing, data),
	m_enabled(false)
{
	setWakeFrame(m_object, (UpdateSleepTime)1);
}
