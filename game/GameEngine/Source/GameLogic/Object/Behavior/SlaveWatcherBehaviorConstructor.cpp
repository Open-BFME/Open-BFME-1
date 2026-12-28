// cl: /DNDEBUG /MD /EHsc
// Constructor store at 0x00207341 writes UpdateModule+0x14; its independently
// matched setWakeFrame callee and layout witness name m_nextCallFrameAndPhase.
// Field +0x20 is passed to named findObjectByID by destructor 0x00207580;
// retain its offset because the object relationship is not independently proved.
// Open-BFME5: SlaveWatcherBehavior module ctor.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00207470@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SlaveWatcherBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002073B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@SlaveWatcherBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
    void *m_p4;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class SlaveWatcherBehaviorIface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef SlaveWatcherBehaviorIface1 BehaviorModuleInterface;
typedef class SlaveWatcherBehaviorIface2 UpdateModuleInterface;
class SlaveWatcherBehaviorIface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public SlaveWatcherBehaviorIface1,
    public SlaveWatcherBehaviorIface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class SlaveWatcherBehavior : public UpdateModule
{
public:
    SlaveWatcherBehavior(Thing *, const ModuleData *);
protected:
    virtual ~SlaveWatcherBehavior();

private:
    unsigned int m_objectID20;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva002073B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00207470@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@SlaveWatcherBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SlaveWatcherBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0SlaveWatcherBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
SlaveWatcherBehavior::SlaveWatcherBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_objectID20(0)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
