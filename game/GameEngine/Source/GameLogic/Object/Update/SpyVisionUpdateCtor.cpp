// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_001EE830@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?field@Rva001EEAE0Part@@QAEPAVRva001EEAE0Field@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@AutoHealBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@AIUpdateInterface@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_001ee8a0@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001EEAB0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@AutoHealBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




struct SpyVisionModuleData
{
    unsigned char m_pad00[0x70];
    bool m_startUpgraded;
    bool m_active;
    unsigned char m_pad72[6];
    int m_maximumDelay;
};

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
    const SpyVisionModuleData *m_moduleData;
    Object *m_object;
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
        : PB_DeepBase(thing, moduleData),
          m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1)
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
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class SpyVisionUpgradeMux
{
public:
    SpyVisionUpgradeMux();
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void setUpgradeExecuted(bool);
    virtual void upgradeImplementation();
    virtual void slot28();
    virtual void performUpgradeFX();
    virtual void slot30();
    virtual void processUpgradeRemoval();

protected:
    void giveSelfUpgrade()
    {
        performUpgradeFX();
        processUpgradeRemoval();
        upgradeImplementation();
        setUpgradeExecuted(true);
    }

private:
    bool m_upgradeExecuted;
};

class SpyVisionUpdateInterface
{
public:
    virtual void slot();
};

extern int __cdecl spyVisionRandom(int minimum, int maximum,
                                   const char *file, int line);
extern const char g_spyVisionSourceFile;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpyVisionUpdate.h
class SpyVisionUpdate : public UpdateModule,
                        public SpyVisionUpgradeMux,
                        public SpyVisionUpdateInterface
{
public:
    SpyVisionUpdate(Thing *, const ModuleData *);

private:
    int getMaximumDelay() const { return m_moduleData->m_maximumDelay; }
    unsigned int m_deactivateFrame;
    bool m_active;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?field@Rva001EEAE0Part@@QAEPAVRva001EEAE0Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot01, PB_DeepBase, "?loadPostProcess@Gen_001ee8a0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva001EEAB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_001EE830@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@AutoHealBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@AutoHealBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@AIUpdateInterface@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0SpyVisionUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SpyVisionUpdate::SpyVisionUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData),
      SpyVisionUpgradeMux(),
      m_deactivateFrame(0)
{
    m_active = m_moduleData->m_active;
    if (m_moduleData->m_startUpgraded)
    {
        giveSelfUpgrade();
        setWakeFrame(getObject(),
                     (UpdateSleepTime)spyVisionRandom(
                         1, getMaximumDelay(),
                         &g_spyVisionSourceFile, 121));
    }
    else
    {
        setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
    }
}
