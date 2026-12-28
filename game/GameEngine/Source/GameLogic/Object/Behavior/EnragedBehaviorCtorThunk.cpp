// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: EnragedBehavior module ctor.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_001FADA0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@EnragedBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001FACB0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva001FAFE0@Rva001FAFE0Secondary@@UAEIXZ")() throw(...);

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

class EnragedBehaviorIface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef EnragedBehaviorIface1 BehaviorModuleInterface;
typedef class EnragedBehaviorIface2 UpdateModuleInterface;
class EnragedBehaviorIface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public EnragedBehaviorIface1,
    public EnragedBehaviorIface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class EnragedBehavior : public UpdateModule
{
public:
    EnragedBehavior(Thing *, const ModuleData *);
    virtual ~EnragedBehavior();

private:
    unsigned int m_f20;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva001FACB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_001FADA0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@EnragedBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?rva001FAFE0@Rva001FAFE0Secondary@@UAEIXZ" )
};

// ??0EnragedBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
EnragedBehavior::EnragedBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_f20(0)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
