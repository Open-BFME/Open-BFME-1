// cl: /DNDEBUG /MD /EHsc
// The named ModuleFactory entry reaches this constructor through its unique
// 0x24-byte allocation, fixing the two bytes of derived state.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_001F6900@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@BuildingBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001F6830Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@BuildingBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class BB_DeepBase
{
public:
    BB_DeepBase(Thing *, const ModuleData *);
    virtual ~BB_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class BB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef BB_Iface1 BehaviorModuleInterface;
typedef class BB_Iface2 UpdateModuleInterface;
class BB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BB_DeepBase, public BB_Iface1, public BB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : BB_DeepBase(thing, moduleData),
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
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( BB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class BuildingBehavior : public UpdateModule
{
public:
    BuildingBehavior(Thing *, const ModuleData *);

private:
    bool m_field20;
    bool m_field21;
public:
	BFME_TABLE_SLOT( moduleSlot02, BB_DeepBase, "?name@Rva001F6830Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BB_DeepBase, "?bfmeSeed@Gen_001F6900@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BB_DeepBase, "?getModuleNameKey@BuildingBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@BuildingBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0BuildingBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
BuildingBehavior::BuildingBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_field20 = false;
    m_field21 = true;
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
