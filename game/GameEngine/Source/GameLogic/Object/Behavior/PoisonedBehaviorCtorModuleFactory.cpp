// cl: /DNDEBUG /MD /EHsc
// ModuleFactory's PoisonedBehavior allocation reaches this per-TU constructor
// through ILT 0x00041547. Its DamageModuleInterface base makes this body longer
// than the independently emitted constructor already held elsewhere.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00202D30@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@PoisonedBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@PhysicsBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00202ad0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva00202AC0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@PoisonedBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../Include/Common/Enums/DeathType.h"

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

class PB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef PB_Iface1 BehaviorModuleInterface;
typedef class PB_Iface2 UpdateModuleInterface;
class PB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};
class PB_DamageInterface_002029F0
{
public:
    virtual void onDamage();
    virtual void onHealing();
    virtual void onBodyDamageStateChange();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public PB_Iface1, public PB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1C(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1C;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class Gen_002029F0 : public UpdateModule, public PB_DamageInterface_002029F0
{
public:
    Gen_002029F0(Thing *, const ModuleData *);

private:
    unsigned int m_poisonDamageFrame;
    unsigned int m_poisonOverallStopFrame;
    float m_poisonDamageAmount;
    DeathType m_deathType;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?m@Gen_00202ad0@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00202AC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00202D30@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@PoisonedBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PoisonedBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@PhysicsBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0Gen_002029F0@@QAE@PAVThing@@PBVModuleData@@@Z matched
Gen_002029F0::Gen_002029F0(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_poisonDamageFrame(0),
      m_poisonOverallStopFrame(0), m_poisonDamageAmount(0.0f),
      m_deathType(DEATH_POISONED)
{
    setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
}
