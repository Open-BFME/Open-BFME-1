// cl: /DNDEBUG /MD /EHsc
// ModuleFactory's 0x44-byte allocation and retail interface stores preserve
// the BFME fields missing from the Zero Hour StructureCollapseUpdate layout.

class Thing;
class ModuleData;
class Object;
class BodyModuleInterface;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@StructureCollapseUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002AE710@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002AE2E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

class Module
{
public:
    virtual ~Module();
protected:
    const ModuleData *m_moduleData;
};

class ObjectModule : public Module
{
public:
    ObjectModule(Thing *, const ModuleData *);
protected:
    Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

class BehaviorModuleInterface { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
    BehaviorModule(Thing *thing, const ModuleData *moduleData)
        : ObjectModule(thing, moduleData) {}
    virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class UpdateModuleInterface { public: virtual UpdateSleepTime update();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : BehaviorModule(thing, moduleData), m_bfmeField14(0),
          m_bfmeField18(-1), m_bfmeField1c(-1) {}
    virtual ~UpdateModule() {}
protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }
private:
    unsigned int m_bfmeField14;
    int m_bfmeField18;
    int m_bfmeField1c;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class DieModuleInterface { public: virtual void onDie(); };
class StructureCollapseUpdate : public UpdateModule, public DieModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
    StructureCollapseUpdate(Thing *, const ModuleData *);
protected:
    virtual ~StructureCollapseUpdate();
private:
    unsigned int m_collapseFrame;
    unsigned int m_burstFrame;
    unsigned int m_collapseState;
    float m_collapseVelocity;
    float m_currentHeight;
    unsigned int m_bfmeTail38;
    unsigned int m_bfmeTail3c;
    unsigned int m_bfmeTail40;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002AE2E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002AE710@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@StructureCollapseUpdate@@UBE?AW4NameKeyType@@XZ" )
};

StructureCollapseUpdate::StructureCollapseUpdate(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_collapseFrame = 0;
    m_collapseState = 0;
    m_collapseVelocity = 0.0f;
    m_burstFrame = 0;
    m_currentHeight = 0.0f;
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
    m_bfmeTail38 = 0;
    m_bfmeTail3c = 0;
    m_bfmeTail40 = 0;
}

StructureCollapseUpdate::~StructureCollapseUpdate()
{
}
