// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSaveBD@BfmeHostBD@@QAEXPAVBfmeAgentBD@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@DelayedLuaEventUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva0028BD50Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DelayedLuaEventUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../Include/GameLogic/Module/UpdateSleepTime.h"




class DelayedLuaEventUpdateBase
{
public:
    DelayedLuaEventUpdateBase(Thing *, const ModuleData *);
    virtual ~DelayedLuaEventUpdateBase();

protected:
    // ObjectModule ctor 0x00113C78 loads its second (ModuleData*) argument;
    // 0x00113C83 stores it at this+4. Common/Module.h names m_moduleData.
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class DelayedLuaEventUpdateInterface1
{
public:
    
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DelayedLuaEventUpdateInterface1 BehaviorModuleInterface;

typedef class DelayedLuaEventUpdateInterface2 UpdateModuleInterface;
class DelayedLuaEventUpdateInterface2
{
public:
    virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public DelayedLuaEventUpdateBase,
                     public DelayedLuaEventUpdateInterface1,
                     public DelayedLuaEventUpdateInterface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : DelayedLuaEventUpdateBase(thing, moduleData),
          m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1)
    {
    }

protected:
    // defining name ?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( DelayedLuaEventUpdateBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class DelayedLuaEventList
{
public:
    DelayedLuaEventList();
    ~DelayedLuaEventList();

private:
    unsigned char m_data[0x4c];
};

class DelayedLuaEventUpdate : public UpdateModule
{
public:
    DelayedLuaEventUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_f20;
    DelayedLuaEventList m_events;
    unsigned int m_f70;
    bool m_f74;
    bool m_f75;
public:
	BFME_TABLE_SLOT( moduleSlot02, DelayedLuaEventUpdateBase, "?name@Rva0028BD50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DelayedLuaEventUpdateBase, "?bfmeSaveBD@BfmeHostBD@@QAEXPAVBfmeAgentBD@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DelayedLuaEventUpdateBase, "?getModuleNameKey@DelayedLuaEventUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DelayedLuaEventUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0DelayedLuaEventUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DelayedLuaEventUpdate::DelayedLuaEventUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_events()
{
    setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
    m_f20 = 0;
    m_f70 = 0;
    m_f74 = false;
    m_f75 = false;
}
