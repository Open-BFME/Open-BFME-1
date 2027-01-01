// cl: /DNDEBUG /MD /EHsc
// readable body of ??0StructureToppleUpdate@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngine/Source/GameLogic/Object/Update/StructureToppleUpdate.cpp

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002AF780@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@StructureToppleUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002AF2E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@StructureToppleUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../Libraries/Source/math/MathCoord2D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Geometry.h
class GeometryInfo
{
public:
    float getMaxHeightAbovePosition() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
    const GeometryInfo& getGeometryInfo() const
    {
        return *(const GeometryInfo *)((const char *)this + 0xAC);
    }
};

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

class StructureToppleUpdateIface
{
public:
    virtual void slot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StructureToppleUpdate.h
class StructureToppleUpdate : public UpdateModule,
    public StructureToppleUpdateIface
{
public:
    StructureToppleUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_toppleFrame;
    Coord2D m_toppleDirection;
    int m_toppleState;
    float m_toppleVelocity;
    float m_accumulatedAngle;
    float m_structuralIntegrity;
    float m_lastCrushedLocation;
    int m_nextBurstFrame;
    Coord3D m_delayBurstLocation;
    float m_buildingHeight;
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva002AF2E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_002AF780@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@StructureToppleUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@StructureToppleUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0StructureToppleUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
StructureToppleUpdate::StructureToppleUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData)
{
    { Coord3D *const position = &m_delayBurstLocation; position->x = 0.0f; position->y = 0.0f; position->z = 0.0f; }
    m_structuralIntegrity = 0.0f;
    m_toppleDirection.x = m_toppleDirection.y = 0;
    m_toppleFrame = 0;
    m_toppleState = 0;
    m_toppleVelocity = 0.0f;
    m_accumulatedAngle = 0.001f;
    m_lastCrushedLocation = 0.0f;
    m_nextBurstFrame = -1;
    setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
    Object *building = getObject();
    m_buildingHeight = building->getGeometryInfo().getMaxHeightAbovePosition();
}
