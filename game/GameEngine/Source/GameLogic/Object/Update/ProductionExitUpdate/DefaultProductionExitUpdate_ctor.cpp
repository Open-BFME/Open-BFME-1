// cl: /DNDEBUG /MD /EHsc
// readable body of ??0DefaultProductionExitUpdate@@: game/GameEngine/Source/GameLogic/Object/Update/ProductionExitUpdate/DefaultProductionExitUpdate.cpp
// ModuleFactory reaches this constructor body through ILT 0x00025581. The
// explicit retail layout keeps this per-TU copy independent of Zero Hour's
// incompatible UpdateModule layout.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002CFFD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@DefaultProductionExitUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002CFE10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DefaultProductionExitUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class DPEU_DeepBase
{
public:
    DPEU_DeepBase(Thing *, const ModuleData *);
    virtual ~DPEU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class DPEU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef DPEU_Iface1 BehaviorModuleInterface;
typedef class DPEU_Iface2 UpdateModuleInterface;
class DPEU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public DPEU_DeepBase, public DPEU_Iface1, public DPEU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : DPEU_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( DPEU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class ExitInterface
{
public:
    virtual void exitObject();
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DefaultProductionExitUpdate.h
class DefaultProductionExitUpdate : public UpdateModule, public ExitInterface
{
public:
    DefaultProductionExitUpdate(Thing *, const ModuleData *);

private:
    Coord3D m_rallyPoint;
    bool m_rallyPointExists;
public:
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, DPEU_DeepBase, "?name@Rva002CFE10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DPEU_DeepBase, "?bfmeSeed@Gen_002CFFD0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DPEU_DeepBase, "?getClassMemoryPool@DefaultProductionExitUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DefaultProductionExitUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0DefaultProductionExitUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DefaultProductionExitUpdate::DefaultProductionExitUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_rallyPointExists = false;
    m_rallyPoint.zero();
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
