// cl: /DNDEBUG /MD /EHsc
// The ModuleFactory registration and 0x34-byte allocation identify this
// constructor. Two extra interface bases account for the vftable slots at
// +0x20 and +0x24 after the common UpdateModule layout.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002B2150@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@WallUpgradeUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002b2350@@QAEIXZ")() throw(...);
extern "C" void __identifier("?update@WallUpgradeUpdate@@MAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class WUU_DeepBase
{
public:
    WUU_DeepBase(Thing *, const ModuleData *);
    virtual ~WUU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class WUU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef WUU_Iface1 BehaviorModuleInterface;
typedef class WUU_Iface2 UpdateModuleInterface;
class WUU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public WUU_DeepBase, public WUU_Iface1, public WUU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : WUU_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( WUU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class WUU_Iface3 { public: virtual void slot(); };
class WUU_Iface4 { public: virtual void slot(); };

class WallUpgradeUpdate
    : public UpdateModule, public WUU_Iface3, public WUU_Iface4
{
public:
    WallUpgradeUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_f28;
    unsigned int m_f2c;
    bool m_f30;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, WUU_DeepBase, "?m@Gen_002b2350@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, WUU_DeepBase, "?bfmeSeed@Gen_002B2150@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, WUU_DeepBase, "?getModuleNameKey@WallUpgradeUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@WallUpgradeUpdate@@MAE?AW4UpdateSleepTime@@XZ" )
};

// ??0WallUpgradeUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
WallUpgradeUpdate::WallUpgradeUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_f28(0), m_f2c(0), m_f30(true)
{
    setWakeFrame(getObject(), (UpdateSleepTime)1);
}
