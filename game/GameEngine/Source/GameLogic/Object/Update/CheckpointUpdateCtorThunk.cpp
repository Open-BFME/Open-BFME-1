// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Open-BFME5: lift the CheckpointUpdate ICF constructor to clean C++.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_0020D890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SupplyWarehouseCripplingBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva0020D680Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@SupplyWarehouseCripplingBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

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

class CP_Iface1
{
public:
    
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef CP_Iface1 BehaviorModuleInterface;

typedef class CP_Iface2 UpdateModuleInterface;
class CP_Iface2
{
public:
    virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public CP_Iface1, public CP_Iface2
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

class CheckpointUpdateInterface
{
public:
    virtual void slot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CheckpointUpdate.h
class CheckpointUpdate : public UpdateModule, public CheckpointUpdateInterface
{
public:
    CheckpointUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_allyNear;
    unsigned int m_enemyNear;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva0020D680Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_0020D890@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@SupplyWarehouseCripplingBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SupplyWarehouseCripplingBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0CheckpointUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
CheckpointUpdate::CheckpointUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_allyNear(0), m_enemyNear(0)
{
    setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
}
