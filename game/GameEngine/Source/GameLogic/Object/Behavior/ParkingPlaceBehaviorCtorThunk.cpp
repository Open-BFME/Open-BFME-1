// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/vendor/stlport
// ModuleFactory reaches this body through ILT 0x0001002D. The 0x60-byte
// allocation and EA constructor source fix its compact BFME layout.

#include <vector>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@BridgeScaffoldBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_001f5ab0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva001F5AA0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onObjectCreated@BridgeScaffoldBehavior@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?update@BridgeScaffoldBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

class PPB_DeepBase
{
public:
    PPB_DeepBase(Thing *, const ModuleData *);
    virtual ~PPB_DeepBase();

protected:
    const ModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class PPB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef PPB_Iface1 BehaviorModuleInterface;
typedef class PPB_Iface2 UpdateModuleInterface;
class PPB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PPB_DeepBase, public PPB_Iface1, public PPB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PPB_DeepBase(thing, moduleData),
          m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1)
    {
    }

private:
    unsigned int m_nextCallFrameAndPhase;
    int m_indexInLogic;
    int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PPB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class PPB_DieInterface
{
public:
    virtual void slot();
};

class PPB_InterfaceState
{
public:
    PPB_InterfaceState() : m_state(0) {}

private:
    unsigned int m_state;
};

class PPB_Coord3D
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ParkingPlaceBehavior.h
class ParkingPlaceBehavior : public UpdateModule,
                             public PPB_DieInterface,
                             public PPB_InterfaceState
{
public:
    ParkingPlaceBehavior(Thing *, const ModuleData *);
protected:
    virtual ~ParkingPlaceBehavior();
public:

private:
    std::vector<unsigned int> m_spaces;
    std::vector<unsigned int> m_runways;
    std::vector<unsigned int> m_healing;
    float m_field4c;
    float m_field50;
    PPB_Coord3D m_rallyPoint;
public:
	BFME_TABLE_SLOT( behaviorSlot13, BehaviorModuleInterface, "?m@Gen_001f5ab0@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PPB_DeepBase, "?name@Rva001F5AA0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PPB_DeepBase, "?onObjectCreated@BridgeScaffoldBehavior@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PPB_DeepBase, "?getModuleNameKey@BridgeScaffoldBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@BridgeScaffoldBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0ParkingPlaceBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
ParkingPlaceBehavior::ParkingPlaceBehavior(
    Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    m_rallyPoint.zero();
    m_field4c = 1.0f;
    m_field50 = 1.0f;
}
