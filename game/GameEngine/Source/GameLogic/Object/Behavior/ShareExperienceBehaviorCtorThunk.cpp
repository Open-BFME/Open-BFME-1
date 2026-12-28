// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@ShareExperienceBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00205950Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00205810@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva00205800Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@ShareExperienceBehavior@@MAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
    void *m_f04;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class ShareExperienceBehaviorIface1
{
public:
    
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef ShareExperienceBehaviorIface1 BehaviorModuleInterface;

typedef class ShareExperienceBehaviorIface2 UpdateModuleInterface;
class ShareExperienceBehaviorIface2
{
public:
    virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase,
    public ShareExperienceBehaviorIface1,
    public ShareExperienceBehaviorIface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class ShareExperienceBehaviorInterface
{
public:
    virtual void slot();
};

class ShareExperienceBehavior : public UpdateModule,
    public ShareExperienceBehaviorInterface
{
public:
    ShareExperienceBehavior(Thing *, const ModuleData *);
    virtual ~ShareExperienceBehavior();
	BFME_TABLE_SLOT( behaviorSlot38, BehaviorModuleInterface, "?m@Gen_00205810@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00205800Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?invoke@Rva00205950Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@ShareExperienceBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@ShareExperienceBehavior@@MAE?AW4UpdateSleepTime@@XZ" )
};

// ??0ShareExperienceBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
ShareExperienceBehavior::ShareExperienceBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
}
