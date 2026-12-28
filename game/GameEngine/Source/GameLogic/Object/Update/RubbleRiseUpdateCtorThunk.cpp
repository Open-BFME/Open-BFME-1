// cl: /DNDEBUG /MD /EHsc
// ModuleFactory's 0x48-byte allocation and the adjacent RubbleRiseUpdate
// helpers fix this BFME-specific layout.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@RubbleRiseUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002A3720Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@RubbleRiseStep002A3B40@@QAEIXZ")() throw(...);
extern "C" void __identifier("?xfer@RubbleRiseUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class RRU_DeepBase
{
public:
    RRU_DeepBase(Thing *, const ModuleData *);
    virtual ~RRU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class RRU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef RRU_Iface1 BehaviorModuleInterface;
typedef class RRU_Iface2 UpdateModuleInterface;
class RRU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public RRU_DeepBase, public RRU_Iface1, public RRU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : RRU_DeepBase(thing, moduleData),
          m_indexInLogic(-1), m_updateState(-1),
          m_nextCallFrameAndPhase(0)
    {
    }

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( RRU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class DieModuleInterface { public: virtual void onDie(); };

class RRU_State
{
public:
    __forceinline RRU_State()
    {
        m_field00 = 0;
        m_field08 = 0;
        m_field0c = 0;
        m_field04 = 0;
        m_field10 = 0;
        m_field14 = 0;
        m_field18 = 0;
        m_field1c = 0;
        m_field20 = 0;
    }

private:
    unsigned int m_field00;
    unsigned int m_field04;
    unsigned int m_field08;
    unsigned int m_field0c;
    unsigned int m_field10;
    unsigned int m_field14;
    unsigned int m_field18;
    unsigned int m_field1c;
    unsigned int m_field20;
};

class RubbleRiseUpdate : public UpdateModule, public DieModuleInterface
{
public:
    RubbleRiseUpdate(Thing *, const ModuleData *);

private:
    RRU_State m_state;
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, RRU_DeepBase, "?name@Rva002A3720Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, RRU_DeepBase, "?xfer@RubbleRiseUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, RRU_DeepBase, "?getModuleNameKey@RubbleRiseUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@RubbleRiseStep002A3B40@@QAEIXZ" )
};

// ??0RubbleRiseUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
RubbleRiseUpdate::RubbleRiseUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
