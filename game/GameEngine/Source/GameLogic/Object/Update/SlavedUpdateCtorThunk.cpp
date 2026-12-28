// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getClassMemoryPool@SlavedUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002a42f0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002a4300@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?onObjectCreated@SlavedUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@SlavedUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@SlavedUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

private:
    void *m_unmodelled04;
    void *m_unmodelled08;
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
        : PB_DeepBase(thing, moduleData), m_nextCallFrame(0), m_moduleIndex(-1), m_wakeFrame(-1)
    {
    }

private:
    unsigned int m_nextCallFrame;
    int m_moduleIndex;
    int m_wakeFrame;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class SlavedUpdateInterface
{
public:
    virtual void slot();
};

struct SlavedGuardPointOffset
{
    SlavedGuardPointOffset() : x(0), y(0), z(0) {}

    unsigned int x;
    unsigned int y;
    unsigned int z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SlavedUpdate.h
class SlavedUpdate : public UpdateModule, public SlavedUpdateInterface
{
public:
    SlavedUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_slaver;
    SlavedGuardPointOffset m_guardPointOffset;
    int m_framesToWait;
    int m_repairState;
    bool m_repairing;
    unsigned int m_unmodelled40;
public:
	BFME_TABLE_SLOT( behaviorSlot25, BehaviorModuleInterface, "?m@Gen_002a4300@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?m@Gen_002a42f0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?xfer@SlavedUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@SlavedUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, PB_DeepBase, "?onObjectCreated@SlavedUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SlavedUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0SlavedUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SlavedUpdate::SlavedUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData),
      m_slaver(0),
      m_guardPointOffset(),
      m_framesToWait(0),
      m_repairState(0),
      m_repairing(false),
      m_unmodelled40(0)
{
}
