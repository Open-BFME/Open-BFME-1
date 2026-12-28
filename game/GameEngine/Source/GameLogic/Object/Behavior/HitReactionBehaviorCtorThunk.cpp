// cl: /DNDEBUG /MD /EHsc
// The named ModuleFactory entry reaches this constructor through its unique
// 0x28-byte allocation, fixing the two derived words.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00200380@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@HitReactionBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002002b0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?update@ReactionUpdate00200420@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class HRB_DeepBase
{
public:
    HRB_DeepBase(Thing *, const ModuleData *);
    virtual ~HRB_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class HRB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef HRB_Iface1 BehaviorModuleInterface;
typedef class HRB_Iface2 UpdateModuleInterface;
class HRB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public HRB_DeepBase, public HRB_Iface1, public HRB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : HRB_DeepBase(thing, moduleData),
          m_indexInLogic(-1), m_updateState(-1),
          m_nextCallFrameAndPhase(0)
    {
    }

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( HRB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class HitReactionBehavior : public UpdateModule
{
public:
    HitReactionBehavior(Thing *, const ModuleData *);

private:
    unsigned int m_field20;
    unsigned int m_field24;
public:
	BFME_TABLE_SLOT( moduleSlot02, HRB_DeepBase, "?m@Gen_002002b0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, HRB_DeepBase, "?bfmeSeed@Gen_00200380@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, HRB_DeepBase, "?getModuleNameKey@HitReactionBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@ReactionUpdate00200420@@QAEHXZ" )
};

// ??0HitReactionBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
HitReactionBehavior::HitReactionBehavior(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_field20 = 0;
    m_field24 = 0;
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
