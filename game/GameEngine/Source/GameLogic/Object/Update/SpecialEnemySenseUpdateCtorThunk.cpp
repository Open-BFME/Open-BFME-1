// cl: /DNDEBUG /MD /EHsc
// The named ModuleFactory entry reaches this constructor through its unique
// 0x20-byte allocation, leaving no derived state beyond UpdateModule.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeVirtWJ@@YGXPAUBfmeObjWJ@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SpecialEnemySenseUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002AAFE0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@SpecialEnemySenseUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class SESU_DeepBase
{
public:
    SESU_DeepBase(Thing *, const ModuleData *);
    virtual ~SESU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class SESU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef SESU_Iface1 BehaviorModuleInterface;
typedef class SESU_Iface2 UpdateModuleInterface;
class SESU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public SESU_DeepBase, public SESU_Iface1, public SESU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : SESU_DeepBase(thing, moduleData),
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
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( SESU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class SpecialEnemySenseUpdate : public UpdateModule
{
public:
    SpecialEnemySenseUpdate(Thing *, const ModuleData *);
protected:
    virtual ~SpecialEnemySenseUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, SESU_DeepBase, "?name@Rva002AAFE0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, SESU_DeepBase, "?bfmeVirtWJ@@YGXPAUBfmeObjWJ@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, SESU_DeepBase, "?getModuleNameKey@SpecialEnemySenseUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SpecialEnemySenseUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0SpecialEnemySenseUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SpecialEnemySenseUpdate::SpecialEnemySenseUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
