// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_0028A260@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@CivilianSpawnUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva0028A3B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@CivilianSpawnUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
private:
    unsigned char m_pad[8];

public:
    unsigned int m_spawnDelay;
};

int __cdecl GetGameLogicRandomValue(int, int, char *, int);

enum UpdateSleepTime
{
    UPDATE_SLEEP_DUMMY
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

class PB_Iface1
{
public:
    
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PB_Iface1 BehaviorModuleInterface;

typedef class PB_Iface2 UpdateModuleInterface;
class PB_Iface2
{
public:
    virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public PB_Iface1, public PB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData),
          m_nextCallFrameAndPhase(0),
          m_indexInLogic(-1),
          m_indexInUpdate(-1)
    {
    }

protected:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_indexInUpdate;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class CivilianSpawnUpdate : public UpdateModule
{
public:
    CivilianSpawnUpdate(Thing *, const ModuleData *);
protected:
    virtual ~CivilianSpawnUpdate();
public:

private:
    unsigned int m_spawnFrame;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva0028A3B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_0028A260@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@CivilianSpawnUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@CivilianSpawnUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0CivilianSpawnUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
CivilianSpawnUpdate::CivilianSpawnUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_spawnFrame(0)
{
    m_spawnFrame = GetGameLogicRandomValue(
        m_moduleData->m_spawnDelay / 2,
        m_moduleData->m_spawnDelay,
        "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\CivilianSpawnUpdate.cpp",
        61);
}
