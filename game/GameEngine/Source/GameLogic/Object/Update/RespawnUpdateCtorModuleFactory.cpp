// cl: /DNDEBUG /MD /EHsc
// ModuleFactory reaches this constructor through ILT 0x0000FA38. The
// registration string and 0x44-byte allocation identify the retail-only
// RespawnUpdate class.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002A1280@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@SlowDeathBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@RespawnUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002A15F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@RespawnUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class RU_DeepBase
{
public:
    RU_DeepBase(Thing *, const ModuleData *);
    virtual ~RU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class RU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef RU_Iface1 BehaviorModuleInterface;
typedef class RU_Iface2 UpdateModuleInterface;
class RU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public RU_DeepBase, public RU_Iface1, public RU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : RU_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( RU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class RespawnUpdate : public UpdateModule
{
public:
    RespawnUpdate(Thing *, const ModuleData *);
    virtual ~RespawnUpdate();

private:
    float m_f20;
    unsigned int m_f24;
    int m_f28;
    unsigned int m_f2c;
    unsigned int m_f30;
    int m_f34;
    int m_f38;
    int m_f3c;
    bool m_f40;
    bool m_f41;
public:
	BFME_TABLE_SLOT( moduleSlot02, RU_DeepBase, "?name@Rva002A15F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, RU_DeepBase, "?bfmeSeed@Gen_002A1280@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, RU_DeepBase, "?getModuleNameKey@RespawnUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@RespawnUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@SlowDeathBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0RespawnUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
RespawnUpdate::RespawnUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_f34 = -1;
    m_f38 = -1;
    m_f3c = -1;
    m_f28 = -1;
    m_f2c = 0;
    m_f30 = 0;
    m_f40 = false;
    m_f20 = -1.0f;
    m_f41 = false;
    m_f24 = 0;
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
