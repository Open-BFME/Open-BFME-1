// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// stlport
// readable body of ??0PhysicsBehavior@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngine/Source/GameLogic/Object/Update/PhysicsUpdate.cpp
// ModuleFactory reaches this constructor through ILT 0x0003C3BC. Its 0x60-byte
// allocation proves the compact BFME layout, which predates Zero Hour fields.

#include <vector>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?Rva0029AA20Seed@@YGPAHPAH@Z")() throw(...);
extern "C" void __identifier("?bfmeSaveBB@BfmeHostBB@@QAEXPAVBfmeAgentBB@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@PhysicsBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva0029A980Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@PhysicsBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
    unsigned char m_pad[0x58];
    bool m_allowBouncing;
};

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
    const ModuleData *m_moduleData;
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public PB_Iface1, public PB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }
    const ModuleData *getModuleData() const { return m_moduleData; }

private:
    // name_oracle: UpdateModule+0x14, layout_witness confidence 1.00.
    unsigned int m_nextCallFrameAndPhase;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
class Coord3D
{
public:
    void zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }

private:
    float x;
    float y;
    float z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/PhysicsUpdate.h
class PhysicsBehavior : public UpdateModule
{
public:
    PhysicsBehavior(Thing *, const ModuleData *);
    virtual ~PhysicsBehavior();

private:
    std::vector<Coord3D> m_overlapForces;
    Coord3D m_accel;
    Coord3D m_vel;
    float m_velMag;
    float m_yawRate;
    float m_rollRate;
    float m_pitchRate;
    float m_mass;
    unsigned int m_motiveForceExpires;
    bool m_flag5c;
    bool m_allowBouncing;
    bool m_flag5e;
    bool m_flag5f;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva0029A980Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSaveBB@BfmeHostBB@@QAEXPAVBfmeAgentBB@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@PhysicsBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PhysicsBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?Rva0029AA20Seed@@YGPAHPAH@Z" )
};

// ??0PhysicsBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
PhysicsBehavior::PhysicsBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_velMag = 0.0f;
    m_yawRate = 0.0f;
    m_rollRate = 0.0f;
    m_pitchRate = 0.0f;
    m_mass = 0.0f;
    m_motiveForceExpires = 0;
    m_flag5c = false;
    m_flag5e = false;
    m_flag5f = false;
    m_accel.zero();
    m_vel.zero();
    m_allowBouncing = getModuleData()->m_allowBouncing;
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
