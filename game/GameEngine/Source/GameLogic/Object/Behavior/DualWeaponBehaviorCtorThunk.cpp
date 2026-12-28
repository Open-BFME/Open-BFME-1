// cl: /DNDEBUG /MD /EHsc
// The named ModuleFactory entry reaches this constructor through its unique
// 0x28-byte allocation, fixing the compact derived state.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_001F7FE0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@DualWeaponBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001F7F10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@TargetFlags001F8080@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class DWB_DeepBase
{
public:
    DWB_DeepBase(Thing *, const ModuleData *);
    virtual ~DWB_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class DWB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef DWB_Iface1 BehaviorModuleInterface;
typedef class DWB_Iface2 UpdateModuleInterface;
class DWB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public DWB_DeepBase, public DWB_Iface1, public DWB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : DWB_DeepBase(thing, moduleData),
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
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( DWB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class DualWeaponBehavior : public UpdateModule
{
public:
    DualWeaponBehavior(Thing *, const ModuleData *);

private:
    bool m_field20;
    unsigned int m_field24;
public:
	BFME_TABLE_SLOT( moduleSlot02, DWB_DeepBase, "?name@Rva001F7F10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DWB_DeepBase, "?bfmeSeed@Gen_001F7FE0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DWB_DeepBase, "?getModuleNameKey@DualWeaponBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@TargetFlags001F8080@@QAEHXZ" )
};

// ??0DualWeaponBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
DualWeaponBehavior::DualWeaponBehavior(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_field20 = false;
    m_field24 = 0;
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
