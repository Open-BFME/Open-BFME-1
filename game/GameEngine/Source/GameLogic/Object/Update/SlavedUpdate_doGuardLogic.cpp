// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// SlavedUpdate::doGuardLogic (0x002A4D40, 204 bytes) and SlavedUpdate::update (0x002A5500, 858
// bytes), both from the Zero Hour SlavedUpdate.cpp.
//
// They share a file because update passes the address of its pinnedPosition to doGuardLogic.
// VC7.1 keeps retail's order, all loads before the stores, only while it can see that no callee
// retains the pointer: doGuardLogic, aiAttackMoveToPosition below it and the distance helper all
// have to be visible here. With any of them only declared, each coordinate is stored right after
// its load.
//
// BFME differs from Zero Hour in update as follows: the slaved object can follow the layer of
// its master (+0x50), a second object at +0x30 can take over as the guarded position, and
// "no path" replaces the check that the master is moving.

#include <vector>
#include <math.h>
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../Include/Common/Enums/Relationship.h"
#include "../../../../Include/Common/Enums/RepairStates.h"
#include "../../../../Include/Common/Enums/WeaponSlotType.h"
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../command_source_type.h"

int GetGameLogicRandomValue(int lo, int hi, char *file, int line);
Real Cos(Real value);
Real Sin(Real value);  // Trig.cpp, retail 0x00873910

class Weapon
{
private:
    unsigned char m_unmodelled[0x34];

public:
    Int m_maxShotsToFire;
};

#define BFME_HAVE_COORD3D 1
#define OBJECT_TU_MEMBERS \
    const Coord3D *getPosition() const { return &m_cachedPos; } \
    AIUpdateInterface *getAIUpdateInterface() const { return m_ai; } \
    BodyModuleInterface *getBodyModule() const { return m_body; } \
    Team *getTeam() const { return m_team; } \
    Bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; } \
    Weapon *getCurrentWeapon(WeaponSlotType *slot); \
    void defect(Team *team, UnsignedInt detectionTime); \
    Int getLayer() const; \
    void setLayer(PathfindLayerEnum layer);
#include "../object.h"

class Waypoint;
class PolygonTrigger;
class CommandButton;

enum AICommandType
{
    AICMD_ATTACKMOVE_TO_POSITION = 0x0F
};

struct DamageInfo
{
    char m_bfme_body[0x5C];
};

class AICommandParms
{
public:
    AICommandParms(AICommandType commandType, CommandSourceType commandSource);

    AICommandType m_cmd;
    CommandSourceType m_cmdSource;
    Coord3D m_pos;
    Object *m_obj;
    Object *m_otherObj;
    const Team *m_team;
    std::vector<Coord3D> m_coords;
    const Waypoint *m_waypoint;
    const PolygonTrigger *m_polygon;
    int m_intValue;
    DamageInfo m_damage;
    const CommandButton *m_commandButton;
    class Path *m_path;
};

class AICommandInterface
{
public:
    virtual void aiDoCommand(const AICommandParms *parms);

    // The matched body is in AICommandInterfaceMovementOrders.cpp.
    __declspec(noinline) void aiAttackMoveToPosition(const Coord3D *position, Int maxShotsToFire,
        CommandSourceType commandSource)
    {
        AICommandParms parms(AICMD_ATTACKMOVE_TO_POSITION, commandSource);
        parms.m_pos = *position;
        parms.m_intValue = maxShotsToFire;
        aiDoCommand(&parms);
    }
};

class PathNode
{
private:
    unsigned char m_unmodelled[0x0c];

public:
    Coord3D m_position;
};

class Path
{
public:
    PathNode *getLastNode() const { return m_lastNode; }

private:
    unsigned char m_unmodelled[8];
    PathNode *m_lastNode;
};

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
    virtual void unused(char (*)[N]);
};
template <> class SlotRun<0>
{
};

class AIUpdateInterface : public SlotRun<96>
{
public:
    virtual Bool isIdle();                      // slot 96
    Object *getCurrentVictim() const;

private:
    unsigned char m_unmodelled_004[0x20 - 0x04];

public:
    AICommandInterface m_commands;              // +0x20

private:
    unsigned char m_unmodelled_024[0x140 - 0x24];

public:
    Path *m_path;                               // +0x140

private:
    unsigned char m_unmodelled_144[0x1cc - 0x144];

public:
    class Locomotor *m_curLocomotor;            // +0x1CC
};

class BodyModuleInterface
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual Real getHealth();
    virtual void slot05();
    virtual Real getMaxHealth();
};

class Team
{
public:
    Relationship getRelationship(const Team *that) const;
};

class GameLogic
{
public:
    Object *findObjectByID(Int id);
};

extern GameLogic *TheGameLogic;

class TerrainLogic
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual Real getGroundHeight(Real x, Real y, Int unused);
};

extern TerrainLogic *TheTerrainLogic;

extern "C" Real __identifier("?g_rva01075350@@3MB");                    // 0.0f
#define g_bfmeDefaultBR __identifier("?g_rva01075350@@3MB")
// The shared read-only zero at 0x01075350, owned by BfmeAngleWrap0079D0.cpp.
Real g_Va012B20E0 = 225.0f;                       // 225.0f, Zero Hour's CLOSE_ENOUGH_SQR

// Object helpers that the ledger holds under address-derived owners.
class Rva000C8950
{
public:
    Rva000C8950 *clear(UnsignedInt bit);        // clearWeaponBonusCondition
};

struct BfmePt951
{
    Real x;
    Real y;
};

class BfmeGap951
{
public:
    Real bfmeGapB951(const BfmePt951 *other) const;
};

class BfmeVec3EJ
{
public:
    Real x;
    Real y;
    Real z;
};

class Gen_000E5A50
{
private:
    unsigned char m_unmodelled[0x38];
    Real m_x;
    Real m_y;
    Real m_z;

public:
    // The matched body is in LocomotorDistance002774C0.cpp.
    __declspec(noinline) Real bfmeDistanceSquared(const BfmeVec3EJ *point) const
    {
        Real dx = m_x - point->x;
        Real dy = m_y - point->y;
        Real dz = m_z - point->z;
        return dx * dx + dy * dy + dz * dz;
    }
};

class Gen_000E5A90
{
public:
    Real bfmeDistanceSquared(const Gen_000E5A90 *other) const;
};

class SlavedUpdateModuleData
{
private:
    unsigned char m_unmodelled_00[8];

public:
    Int m_guardMaxRange;                        // +0x08
    Int m_guardWanderRange;                     // +0x0C
    Int m_attackRange;                          // +0x10
    Int m_attackWanderRange;                    // +0x14
    Int m_scoutRange;                           // +0x18
    Int m_scoutWanderRange;                     // +0x1C
    Int m_distToTargetToGrantRangeBonus;        // +0x20
    Int m_repairRange;                          // +0x24
    Real m_repairMinAltitude;                   // +0x28
    Real m_repairMaxAltitude;                   // +0x2C
    Real m_repairRatePerSecond;                 // +0x30
    Int m_repairWhenHealthBelowPercentage;      // +0x34

private:
    unsigned char m_unmodelled_38[0x50 - 0x38];

public:
    Bool m_stayOnSameLayerAsMaster;             // +0x50
};

class UpdateModuleHead
{
public:
    virtual void headAnchor();
    SlavedUpdateModuleData *m_moduleData;       // +0x04
    Object *m_object;                           // +0x08
};

class BehaviorModuleInterface
{
public:
    virtual void behaviorAnchor();
};

class UpdateModuleInterface
{
public:
    virtual UpdateSleepTime update() = 0;
};

class UpdateModule : public UpdateModuleHead, public BehaviorModuleInterface,
    public UpdateModuleInterface
{
private:
    unsigned char m_unmodelled_14[0x20 - 0x14];
};

class SlavedUpdateInterface
{
public:
    virtual void slavedUpdateAnchor();
};

class SlavedUpdate : public UpdateModule, public SlavedUpdateInterface
{
public:
    virtual UpdateSleepTime update();
    void doRepairLogic();
    void endRepair();
    void doAttackLogic(const Object *target);
    void doScoutLogic(const Coord3D *mastersDestination);
    void doGuardLogic(Coord3D *pinnedPosition);
    Object *getObject() const { return m_object; }
    SlavedUpdateModuleData *getSlavedUpdateModuleData() const { return m_moduleData; }

private:
    void stopSlavedEffects();

    Int m_slaver;                               // +0x24
    Coord3D m_guardPointOffset;                 // +0x28
    Int m_framesToWait;                         // +0x34
    RepairStates m_repairState;                 // +0x38
    Bool m_repairing;                           // +0x3C
    Int m_guardObjectID;                        // +0x40
};

// ?doGuardLogic@SlavedUpdate@@QAEXPAUCoord3D@@@Z
void SlavedUpdate::doGuardLogic(Coord3D *pinnedPosition)
{
    SlavedUpdateModuleData *data = getSlavedUpdateModuleData();
    Object *me = getObject();

    if (data->m_guardWanderRange)
    {
        Real randomDirection = (Real)GetGameLogicRandomValue(
            0,
            6,
            "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\SlavedUpdate.cpp",
            0x1a7);

        { Coord3D *const position = &m_guardPointOffset; position->x = 0.0f; position->y = 0.0f; position->z = 0.0f; }
        m_guardPointOffset.x += Cos(randomDirection) * data->m_guardWanderRange;
        m_guardPointOffset.y += Sin(randomDirection) * data->m_guardWanderRange;

        pinnedPosition->x += m_guardPointOffset.x;
        pinnedPosition->y += m_guardPointOffset.y;
        m_guardPointOffset.z = TheTerrainLogic->getGroundHeight(
            pinnedPosition->x, pinnedPosition->y, 0);
    }

    Int maxShotsToFire = 0;
    AIUpdateInterface *ai = me->getAIUpdateInterface();
    if (ai)
    {
        Weapon *weapon = getObject()->getCurrentWeapon(0);
        if (weapon)
            maxShotsToFire = weapon->m_maxShotsToFire;

        ai->m_commands.aiAttackMoveToPosition(
            pinnedPosition, maxShotsToFire, CMD_FROM_AI);
    }
}

// ?update@SlavedUpdate@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime SlavedUpdate::update()
{
    if (m_framesToWait > 0)
        --m_framesToWait;

    if (m_repairState == REPAIRSTATE_NONE)
    {
        if (m_framesToWait > 0)
            return UPDATE_SLEEP_NONE;
        m_framesToWait = 1;
    }

    Int slaver = m_slaver;
    if (slaver == 0)
        return UPDATE_SLEEP_NONE;

    const SlavedUpdateModuleData *data = getSlavedUpdateModuleData();
    Object *me = getObject();
    if (!me)
        return UPDATE_SLEEP_NONE;

    AIUpdateInterface *myAI = me->getAIUpdateInterface();
    if (!myAI)
        return UPDATE_SLEEP_NONE;

    if (!myAI->m_curLocomotor)
        return UPDATE_SLEEP_NONE;

    if (m_guardObjectID)
    {
        Object *guardObject = TheGameLogic->findObjectByID(m_guardObjectID);
        if (!guardObject || guardObject->isEffectivelyDead())
            m_guardObjectID = 0;
    }

    Object *master = TheGameLogic->findObjectByID(slaver);
    if (!master || master->isEffectivelyDead())
    {
        stopSlavedEffects();
        return UPDATE_SLEEP_NONE;
    }

    Team *masterTeam = master->getTeam();
    if (masterTeam->getRelationship(me->getTeam()) != ALLIES)
        me->defect(masterTeam, 0);

    if (data->m_stayOnSameLayerAsMaster)
        me->setLayer((PathfindLayerEnum)master->getLayer());

    ((Rva000C8950 *)master)->clear(6);

    // Attack what the master is attacking.
    Object *target = 0;
    AIUpdateInterface *masterAI = master->getAIUpdateInterface();
    if (masterAI)
        target = masterAI->getCurrentVictim();

    Int healthPercentage = 100;
    if (data->m_repairRatePerSecond > g_bfmeDefaultBR)
    {
        BodyModuleInterface *body = master->getBodyModule();
        if (body)
        {
            Real health = body->getHealth();
            Real maxHealth = body->getMaxHealth();
            healthPercentage = (Int)(health / maxHealth * 100.0f);
        }
    }

    // A badly hurt master is repaired before anything else.
    if (healthPercentage <= data->m_repairWhenHealthBelowPercentage)
    {
        doRepairLogic();
        return UPDATE_SLEEP_NONE;
    }

    if (data->m_attackRange && target)
    {
        endRepair();
        doAttackLogic(target);
        return UPDATE_SLEEP_NONE;
    }

    if (data->m_scoutRange)
    {
        if (masterAI->m_path)
        {
            const Coord3D *destination = &masterAI->m_path->getLastNode()->m_position;
            Real range = data->m_guardMaxRange * 0.5f;
            if (((const BfmeGap951 *)master)->bfmeGapB951((const BfmePt951 *)destination) > range * range)
            {
                endRepair();
                doScoutLogic(destination);
                return UPDATE_SLEEP_NONE;
            }
        }
    }

    if (healthPercentage < 100)
    {
        doRepairLogic();
        return UPDATE_SLEEP_NONE;
    }

    // With nothing else to do, stay near the master.
    Coord3D pinnedPosition;
    pinnedPosition.x = master->getPosition()->x;
    pinnedPosition.y = master->getPosition()->y;
    pinnedPosition.z = master->getPosition()->z;
    pinnedPosition.x += m_guardPointOffset.x;
    pinnedPosition.y += m_guardPointOffset.y;
    m_guardPointOffset.z = TheTerrainLogic->getGroundHeight(pinnedPosition.x, pinnedPosition.y, 0);

    if (data->m_guardMaxRange)
    {
        Object *guardObject = TheGameLogic->findObjectByID(m_guardObjectID);
        if (guardObject)
        {
            endRepair();
            pinnedPosition.x = guardObject->getPosition()->x;
            pinnedPosition.y = guardObject->getPosition()->y;
            pinnedPosition.z = guardObject->getPosition()->z;
            doGuardLogic(&pinnedPosition);
        }
        else if (myAI->isIdle() &&
            ((const Gen_000E5A50 *)me)->bfmeDistanceSquared(
                (const BfmeVec3EJ *)&pinnedPosition) > g_Va012B20E0)
        {
            endRepair();
            doGuardLogic(&pinnedPosition);
        }
        else if (((const Gen_000E5A90 *)me)->bfmeDistanceSquared((const Gen_000E5A90 *)master) >
            data->m_guardMaxRange * data->m_guardMaxRange)
        {
            endRepair();
            doGuardLogic(&pinnedPosition);
        }
    }

    return UPDATE_SLEEP_NONE;
}
