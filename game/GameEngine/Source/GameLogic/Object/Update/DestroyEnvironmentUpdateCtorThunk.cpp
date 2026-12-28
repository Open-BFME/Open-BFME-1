// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift the DestroyEnvironmentUpdate constructor to clean C++.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@DestroyEnvironmentUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_0028CE90@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0028CDF0Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@DestroyEnvironmentUpdate@@UAE?AW4UpdateSleepTime@@XZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
    unsigned int getFrame() const { return m_frame; }

private:
    unsigned char m_pad[0x3C];
    unsigned int m_frame;
};

extern GameLogic *TheGameLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
    ObjectModule(Thing *, const ModuleData *);
    virtual ~ObjectModule();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class BehaviorModuleInterface
{
public:
    BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class ModuleInterface
{
public:
    virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public ObjectModule,
    public BehaviorModuleInterface,
    public ModuleInterface
{
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : ObjectModule(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1)
    {
    }

protected:
    const ModuleData *getModuleData() const { return m_moduleData; }

private:
    unsigned int m_f14;
    int m_f18;
    int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
public:
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

class DestroyEnvironmentUpdate : public UpdateModule
{
protected:
    virtual ~DestroyEnvironmentUpdate();
public:
    DestroyEnvironmentUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_nextCallFrame;
    unsigned int m_flags;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0028CDF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_0028CE90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@DestroyEnvironmentUpdate@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?update@DestroyEnvironmentUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0DestroyEnvironmentUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DestroyEnvironmentUpdate::DestroyEnvironmentUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData),
      m_nextCallFrame(0x3FFFFFFF),
      m_flags(0)
{
    if (getModuleData() != 0)
        m_nextCallFrame = TheGameLogic->getFrame();
}
