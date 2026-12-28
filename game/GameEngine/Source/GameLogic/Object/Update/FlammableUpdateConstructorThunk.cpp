// cl: /DNDEBUG /MD /EHsc
// ModuleFactory's 0x50-byte allocation proves the compact BFME layout. Zero
// Hour names the fields through +0x3C; the remaining tail is BFME-only state
// whose initialization order is fixed by the retail constructor.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSaveAZ@BfmeHostAZ@@QAEXPAVBfmeAgentAZ@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@FlammableUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva00293360Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@FlameStep00294410@@QAEHXZ")() throw(...);

class Thing;
class GameLogic;
extern GameLogic *TheGameLogic;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class FU_DeepBase
{
public:
    FU_DeepBase(Thing *, const ModuleData *);
    virtual ~FU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class FU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef FU_Iface1 BehaviorModuleInterface;
typedef class FU_Iface2 UpdateModuleInterface;
class FU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public FU_DeepBase, public FU_Iface1, public FU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : FU_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }
    const ModuleData *getModuleData() const { return m_moduleData; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( FU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class DamageModuleInterface { public: virtual void slot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FlammableUpdate.h
class FlammableUpdateModuleData
{
private:
    unsigned char m_pad00[8];
    unsigned int m_burnedDelay;
    unsigned int m_aflameDuration;
    unsigned int m_aflameDamageDelay;
    int m_aflameDamageAmount;
    void *m_burningSoundName;

public:
    float m_flameDamageLimitData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FlammableUpdate.h
class FlammableUpdate : public UpdateModule, public DamageModuleInterface
{
public:
    FlammableUpdate(Thing *, const ModuleData *);
protected:
    virtual ~FlammableUpdate();

protected:
    // BFME's calcSleepTime: the Zero Hour body behind an early "1" for the
    // byte at +0x40, which the Zero Hour layout lacks.
    UpdateSleepTime calcSleepTime();

    friend class FlameStep00294410;

private:
    int m_status;
    unsigned int m_aflameEndFrame;
    unsigned int m_burnedEndFrame;
    unsigned int m_damageEndFrame;
    void *m_audioHandle;
    float m_flameDamageLimit;
    unsigned int m_lastFlameDamageDealt;
    bool m_flag40;
    unsigned int m_field44;
    unsigned int m_field48;
    bool m_flag4c;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, FU_DeepBase, "?name@Rva00293360Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, FU_DeepBase, "?bfmeSaveAZ@BfmeHostAZ@@QAEXPAVBfmeAgentAZ@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, FU_DeepBase, "?getClassMemoryPool@FlammableUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@FlameStep00294410@@QAEHXZ" )
};

// ??0FlammableUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
FlammableUpdate::FlammableUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_status = 0;
    m_aflameEndFrame = 0;
    m_burnedEndFrame = 0;
    m_damageEndFrame = 0;
    m_audioHandle = 0;
    m_flameDamageLimit =
        ((const FlammableUpdateModuleData *)getModuleData())->m_flameDamageLimitData;
    m_lastFlameDamageDealt = 0;
    m_flag40 = false;
    m_field44 = 0;
    m_field48 = 0;
    m_flag4c = false;
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}

// ?calcSleepTime@FlammableUpdate@@IAE?AW4UpdateSleepTime@@XZ
// One body at 0x00292FA0/84: tryToIgnite (ILT 0x0003D81B) and update
// (0x00294410) call its start; nothing reaches the old +0x0D split.
UpdateSleepTime FlammableUpdate::calcSleepTime()
{
    if ( m_flag40 )
        return (UpdateSleepTime)1;
    unsigned int now = *(const unsigned int *)((const char *)TheGameLogic + 0x3c);
    if (m_status == 1 && m_aflameEndFrame != 0 && m_aflameEndFrame > now)
    {
        unsigned int soonest = m_aflameEndFrame;
        if (m_burnedEndFrame != 0 && m_burnedEndFrame < soonest && m_burnedEndFrame > now)
            soonest = m_burnedEndFrame;
        if (m_damageEndFrame != 0 && m_damageEndFrame < soonest && m_damageEndFrame > now)
            soonest = m_damageEndFrame;
        return (UpdateSleepTime)(soonest - now);
    }
    return UPDATE_SLEEP_FOREVER;
}
