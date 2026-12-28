// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath
// readable body of ??0StealthDetectorUpdate@@: game/GameEngine/Source/GameLogic/Object/Update/StealthDetectorUpdate.cpp

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002AB430@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@StealthDetectorUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002AB580Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@StealthDetectorUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

extern int GetGameLogicRandomValue(int, int, char *, int);

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }
protected:
    void *m_moduleData;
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
private:
    unsigned int m_nextCallFrameAndPhase;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StealthDetectorUpdate.h
class StealthDetectorUpdateModuleData
{
public:
    unsigned char m_f00[8];
    unsigned int m_updateRate;
    unsigned char m_f0c[4];
    unsigned char m_initiallyDisabled;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StealthDetectorUpdate.h
class StealthDetectorUpdate : public UpdateModule
{
public:
    StealthDetectorUpdate(Thing *, const ModuleData *);
private:
    bool m_enabled;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva002AB580Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_002AB430@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@StealthDetectorUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@StealthDetectorUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

#define GameLogicRandomValue(lo, hi) GetGameLogicRandomValue((lo), (hi), __FILE__, __LINE__)

// ??0StealthDetectorUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
StealthDetectorUpdate::StealthDetectorUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    const StealthDetectorUpdateModuleData *data = (const StealthDetectorUpdateModuleData *)m_moduleData;
    m_enabled = !data->m_initiallyDisabled;
#line 77 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\StealthDetectorUpdate.cpp"
    setWakeFrame(getObject(), m_enabled ? (UpdateSleepTime)GameLogicRandomValue(1, data->m_updateRate) : UPDATE_SLEEP_FOREVER);
}
