// cl: /DNDEBUG /MD /EHsc
// ModuleFactory reaches this constructor body through ILT 0x0004773F. The
// registration string and 0x24-byte allocation independently identify the
// retail-only DetachableRiderUpdate class.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?Rva0028D880Seed@@YGPAHPAH@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_0028D3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@DetachableRiderUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_0028d630@@QAEIXZ")() throw(...);
extern "C" void __identifier("?update@DetachableRiderUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class DRU_DeepBase
{
public:
    DRU_DeepBase(Thing *, const ModuleData *);
    virtual ~DRU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class DRU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef DRU_Iface1 BehaviorModuleInterface;
typedef class DRU_Iface2 UpdateModuleInterface;
class DRU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public DRU_DeepBase, public DRU_Iface1, public DRU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : DRU_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( DRU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class DetachableRiderUpdate : public UpdateModule
{
public:
    DetachableRiderUpdate(Thing *, const ModuleData *);

private:
    bool m_flag20;
    bool m_flag21;
public:
	BFME_TABLE_SLOT( moduleSlot02, DRU_DeepBase, "?m@Gen_0028d630@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DRU_DeepBase, "?bfmeSeed@Gen_0028D3C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DRU_DeepBase, "?getModuleNameKey@DetachableRiderUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DetachableRiderUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?Rva0028D880Seed@@YGPAHPAH@Z" )
};

// ??0DetachableRiderUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DetachableRiderUpdate::DetachableRiderUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_flag20(false), m_flag21(false)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
