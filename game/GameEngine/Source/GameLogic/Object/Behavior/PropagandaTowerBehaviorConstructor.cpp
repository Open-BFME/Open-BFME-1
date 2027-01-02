// cl: /DNDEBUG /MD /EHsc
// readable body of ??0PropagandaTowerBehavior@@: game/GameEngine/Source/GameLogic/Object/Behavior/PropagandaTowerBehavior.cpp

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeGoBMD@BfmeThingBMD@@QAEXXZ")() throw(...);
extern "C" void __identifier("?dispatch@Rva00202EB0VirtualSlot11DispatchThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@SlowDeathBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@PropagandaTowerBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva00203000Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onCapture@PropagandaTowerBehavior@@UAEXPAVPlayer@@0@Z")() throw(...);
extern "C" void __identifier("?update@PropagandaTowerBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@PropagandaTowerBehavior@@MAEXPAVXfer@@@Z")() throw(...);

// The retail BFME UpdateModule prefix has three interface vptrs before the
// PropagandaTowerBehavior interface.  Keep that verified view local to this
// constructor; the shared ZH declaration has a different base layout.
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

class PropagandaTowerBehaviorIface
{
public:
    virtual void slot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/PropagandaTowerBehavior.h
class PropagandaTowerBehavior : public UpdateModule,
    public PropagandaTowerBehaviorIface
{
public:
    PropagandaTowerBehavior(Thing *, const ModuleData *);
    virtual ~PropagandaTowerBehavior();

private:
    unsigned int m_lastScanFrame;
    void *m_insideList;
    const void *m_upgradeRequired;
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00203000Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?xfer@PropagandaTowerBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@PropagandaTowerBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, PB_DeepBase, "?bfmeGoBMD@BfmeThingBMD@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, PB_DeepBase, "?dispatch@Rva00202EB0VirtualSlot11DispatchThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, PB_DeepBase, "?onCapture@PropagandaTowerBehavior@@UAEXPAVPlayer@@0@Z" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PropagandaTowerBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@SlowDeathBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0PropagandaTowerBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
PropagandaTowerBehavior::PropagandaTowerBehavior(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData),
      m_lastScanFrame(0),
      m_insideList(0),
      m_upgradeRequired(0)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
