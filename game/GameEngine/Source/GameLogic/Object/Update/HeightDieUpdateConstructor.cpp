// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
// EA's Generals source supplies the member semantics; BFME's ModuleFactory
// allocation proves that the same layout ends at 0x34 here.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002956A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@HeightDieUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002955D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@HeightDieUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;

class HDU_DeepBase
{
public:
    HDU_DeepBase(Thing *, const ModuleData *);
    virtual ~HDU_DeepBase();

protected:
    const ModuleData *m_moduleData;
    void *m_object;
public:
	BFME_MODULE_SLOTS
};

class HDU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef HDU_Iface1 BehaviorModuleInterface;
typedef class HDU_Iface2 UpdateModuleInterface;
class HDU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public HDU_DeepBase, public HDU_Iface1, public HDU_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : HDU_DeepBase(thing, moduleData),
          m_indexInLogic(-1), m_updateState(-1),
          m_nextCallFrameAndPhase(0)
    {
    }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( HDU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../Libraries/Source/math/MathCoord3D.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/HeightDieUpdate.h
class HeightDieUpdate : public UpdateModule
{
public:
    HeightDieUpdate(Thing *, const ModuleData *);

private:
    bool m_hasDied;
    bool m_particlesDestroyed;
    Coord3D m_lastPosition;
    unsigned int m_earliestDeathFrame;
public:
	BFME_TABLE_SLOT( moduleSlot02, HDU_DeepBase, "?name@Rva002955D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, HDU_DeepBase, "?bfmeSeed@Gen_002956A0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, HDU_DeepBase, "?getClassMemoryPool@HeightDieUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@HeightDieUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0HeightDieUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
HeightDieUpdate::HeightDieUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_hasDied = false;
    m_particlesDestroyed = false;
    m_lastPosition.x = -1.0f;
    m_lastPosition.y = -1.0f;
    m_lastPosition.z = -1.0f;
    m_earliestDeathFrame = (unsigned int)-1;
}
