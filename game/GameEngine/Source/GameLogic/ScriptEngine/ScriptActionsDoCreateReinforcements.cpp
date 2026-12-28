// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline
// stlport
// ScriptActions::doCreateReinforcements, retail 0x003006B0, 2445 bytes.
//
// Creates a team at a waypoint or at a named unit: its transport first, then
// its units in rows, loads the units into the team's own transports and into
// the created one, and sends everybody to the destination.
//
// Zero Hour's method with BFME's additions. The statement order follows the
// Open BFME 2 twin (ScriptActionsReinforcements.cpp); the class views and the
// partition pass follow the matched sibling ScriptActions_doLoadAllTransports.cpp.
// BFME 1 differs: a unit moved to a free cell also claims it with
// Pathfinder::updateGoal, and units get no upgrades or experience level here.
// getFinalOverride is visible as it was in retail's header; its row is
// elsewhere.
#define _STLP_NO_EXCEPTIONS 1
#include "StringInline.h"
#include <vector>
#include <hash_map>
#include <utility>
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ObjectID.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../command_source_type.h"

typedef _STL::pair<ObjectID, unsigned int> PairObjectIDAndUInt;
typedef _STL::pair<ObjectID, ObjectID> PairObjectID;
typedef _STL::vector<PairObjectIDAndUInt> EntriesVec;
typedef _STL::vector<PairObjectIDAndUInt> SpacesVec;
typedef _STL::vector<PairObjectID> SolutionVec;
namespace _STL { template <> void vector<PairObjectIDAndUInt, allocator<PairObjectIDAndUInt> >::push_back(const PairObjectIDAndUInt &); }
enum SolutionType { PREFER_FAST_SOLUTION = 0, PREFER_CORRECT_SOLUTION = 0x7fffffff };
class PartitionSolver
{
    SolutionType m_howToSolve;
    EntriesVec m_data;
    SpacesVec m_spacesForData;
    SolutionVec m_currentSolution;
    unsigned int m_currentSolutionLeftovers;
    SolutionVec m_bestSolution;
public:
    PartitionSolver(const EntriesVec &, const SpacesVec &, SolutionType);
    ~PartitionSolver();
    void solve();
    const SolutionVec &getSolution() const;
};
class Object;
class Team;
class TeamPrototype;

class BfmeAsciiStringArg : public AsciiString
{
public:
    BfmeAsciiStringArg(const AsciiString &that) : AsciiString(that) {}
    ~BfmeAsciiStringArg();
};

class ScriptEngine
{
public:
#define SE_SLOT(n) virtual void slot##n() = 0
    SE_SLOT(00); SE_SLOT(01); SE_SLOT(02); SE_SLOT(03);
    SE_SLOT(04); SE_SLOT(05); SE_SLOT(06); SE_SLOT(07);
    SE_SLOT(08); SE_SLOT(09); SE_SLOT(10); SE_SLOT(11);
    SE_SLOT(12); SE_SLOT(13); SE_SLOT(14); SE_SLOT(15);
    virtual TeamPrototype *getTeamPrototypeNamed(BfmeAsciiStringArg name) = 0;
    SE_SLOT(17); SE_SLOT(18); SE_SLOT(19); SE_SLOT(20);
    SE_SLOT(21); SE_SLOT(22); SE_SLOT(23); SE_SLOT(24);
    SE_SLOT(25); SE_SLOT(26);
#undef SE_SLOT
    virtual Object *getUnitNamed(BfmeAsciiStringArg name) = 0;
};
extern ScriptEngine *TheScriptEngine;

class Overridable
{
public:
    virtual ~Overridable();
    const Overridable *getFinalOverride() const
    {
        if (m_nextOverride)
            return m_nextOverride->getFinalOverride();
        return this;
    }
    Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
    unsigned int isKindOf(unsigned int kind) const
    {
        return m_kindOf[kind >> 5] & (1u << (kind & 31));
    }
    Bool isEquivalentTo(const ThingTemplate *other) const;
private:
    unsigned char m_beforeKindOf[0xc8 - 8];
    unsigned int m_kindOf[6];
};

class ContainModuleInterface
{
public:
#define CO_SLOT(n) virtual void slot##n() = 0
    CO_SLOT(00); CO_SLOT(01); CO_SLOT(02); CO_SLOT(03);
    CO_SLOT(04); CO_SLOT(05); CO_SLOT(06); CO_SLOT(07);
    CO_SLOT(08); CO_SLOT(09); CO_SLOT(10); CO_SLOT(11);
    CO_SLOT(12); CO_SLOT(13); CO_SLOT(14); CO_SLOT(15);
    CO_SLOT(16); CO_SLOT(17); CO_SLOT(18); CO_SLOT(19);
    CO_SLOT(20); CO_SLOT(21); CO_SLOT(22);
#undef CO_SLOT
    virtual unsigned int getContainMax() const = 0;
#define CO_SLOT(n) virtual void slot##n() = 0
    CO_SLOT(24); CO_SLOT(25); CO_SLOT(26); CO_SLOT(27);
    CO_SLOT(28); CO_SLOT(29); CO_SLOT(30); CO_SLOT(31);
    CO_SLOT(32);
#undef CO_SLOT
    virtual Bool isValidContainerFor(const Object *object, Bool checkCapacity) const = 0;
    virtual void addToContain(Object *object) = 0;
};

// The downcast to TransportContain, whose ContainModuleInterface view sits at
// +0x20, is what gives retail's MOV ECX,EAX receiver.
class Rva003014C0ContainPrimary
{
public:
    virtual ~Rva003014C0ContainPrimary();
private:
    unsigned char m_pad[0x1c];
};
class TransportContain : public Rva003014C0ContainPrimary, public ContainModuleInterface
{
public:
    virtual unsigned int getContainMax() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameCommon.h

class LocomotorSet
{
public:
    unsigned char m_pad[4];
};
class AICommandInterface
{
public:
    void aiMoveToPosition(const Coord3D *pos, CommandSourceType cmdSource);
    void aiMoveToAndEvacuate(const Coord3D *pos, CommandSourceType cmdSource);
    void aiMoveToAndEvacuateAndExit(const Coord3D *pos, CommandSourceType cmdSource);
};
class AIUpdateInterface
{
public:
    const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }

    unsigned char m_pad000[0x20];
    AICommandInterface m_command;               // +0x020
    unsigned char m_pad021[0x1a8 - 0x21];
    LocomotorSet m_locomotorSet;                // +0x1A8
};

enum KindOfType { KINDOF_07 = 7, KINDOF_TRANSPORT = 21 };
class Thing
{
public:
    Bool isKindOf(KindOfType kind) const;
    void setOrientation(float angle);
};
class Bfme5WalkOwner
{
public:
    void bfmeNotifyAll();
};
class BfmeObjectVirtualTail { public: unsigned char m_vt[4]; };
class BfmeObjectVbptrCarrier : public virtual BfmeObjectVirtualTail
{
public:
    unsigned char m_carrier[4];
};
class BfmeObjectVtbl { public: virtual void slot0(); };
class BfmeObjectDlinkBase
{
public:
    Object *dlink_next_TeamMemberList() const;
};
class BfmeObjectDlinkPad { public: const ThingTemplate *m_template; unsigned char m_pad08[0x38 - 8]; Coord3D m_position; unsigned char m_pad44[0x68 - 0x44]; };
class Object : public BfmeObjectVtbl, public BfmeObjectDlinkBase,
    public BfmeObjectDlinkPad, public BfmeObjectVbptrCarrier
{
public:
    const ThingTemplate *getTemplate() const
    {
        if (!m_template)
            return 0;
        return (const ThingTemplate *)m_template->getFinalOverride();
    }
    unsigned int isKindOf(unsigned int kind) const
    {
        return getTemplate()->isKindOf(kind);
    }
    ObjectID getID() const { return m_id; }
    ContainModuleInterface *getContain() const { return m_contain; }
    AIUpdateInterface *getAIUpdateInterface() const { return m_ai; }
    Object *getContainedBy() const { return m_containedBy; }
    int getTransportSlotCount() const;
    const Coord3D *getPosition() const { return &m_position; }
    float getMajorRadius() const { return m_majorRadius; }
    unsigned int isDisabledHeld() const { return m_disabledMask & 8; }
    void setPosition(const Coord3D *pos);
    void setOrientation(float angle) { ((Thing *)this)->setOrientation(angle); }
    void notifyAll() { ((Bfme5WalkOwner *)this)->bfmeNotifyAll(); }
private:
    unsigned char m_pad070[0x74 - 0x70];
    ObjectID m_id;
    unsigned char m_pad078[0xbc - 0x78];
    float m_majorRadius;                        // +0x0BC
    unsigned char m_pad0c0[0x1a4 - 0xc0];
    unsigned int m_disabledMask;                // +0x1A4
    unsigned char m_pad1a8[0x1fc - 0x1a8];
    ContainModuleInterface *m_contain;
    unsigned char m_pad200[0x204 - 0x200];
    AIUpdateInterface *m_ai;
    unsigned char m_pad208[0x214 - 0x208];
    Object *m_containedBy;
};

#define callMemberFunction(object, ptrToMember) ((object).*(ptrToMember))
template<class Type> class DLINK_ITERATOR
{
public:
    typedef Type *(Type::*GetNextFunc)() const;
private:
    Type *m_cur;
    GetNextFunc m_next;
public:
    DLINK_ITERATOR(Type *cur, GetNextFunc next) : m_cur(cur), m_next(next) {}
    void advance() { if (m_cur) m_cur = callMemberFunction(*m_cur, m_next)(); }
    Bool done() const { return m_cur == 0; }
    Type *cur() const { return m_cur; }
};
class AIGroup;
class Team
{
    void *m_vptr;
    void *m_proto;
    void *m_id;
    Object *m_head;
    unsigned char m_pad10[0x31 - 0x10];
    Bool m_active;                              // +0x31
    Bool m_created;                             // +0x32
public:
    void setActive() { if (!m_active) { m_created = true; m_active = true; } }
    void getTeamAsAIGroup(AIGroup *group);
    DLINK_ITERATOR<Object> iterate_TeamMemberList() const
    { return DLINK_ITERATOR<Object>(m_head, Object::dlink_next_TeamMemberList); }
};

typedef _STL::hash_map<int, Object *, _STL::hash<int>, _STL::equal_to<int> > ObjectPtrHash;
class GameLogic
{
    char m_pad[0xb0];
    ObjectPtrHash m_objectHash;
public:
    Object *findObjectByID(ObjectID id)
    {
        if (id == 0) return 0;
        ObjectPtrHash::iterator it = m_objectHash.find((int)id);
        if (it == m_objectHash.end()) return 0;
        return (*it).second;
    }
};
extern GameLogic *TheGameLogic;

struct TCreateUnitsInfo
{
    int minUnits;
    int maxUnits;
    AsciiString unitThingName;
};
class TeamTemplateInfo
{
public:
    unsigned char m_vtable[4];
    TCreateUnitsInfo m_unitsInfo[7];            // +0x04
    int m_numUnitsInfo;                         // +0x58
    unsigned char m_pad5c[0xac - 0x5c];
    AsciiString m_transportUnitType;            // +0xAC
    AsciiString m_startReinforceWaypoint;       // +0xB0
    Bool m_teamStartsFull;                      // +0xB4
    Bool m_transportsExit;                      // +0xB5
};
// This unit's TeamPrototype view emits an inline getTemplateInfo that differs from
// retail's 0x003BCD70; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define getTemplateInfo getTemplateInfo_LocalView
class TeamPrototype
{
public:
    const AsciiString &getOwnerName() const { return m_owner; }
    const AsciiString &getName() const { return m_name; }
    const TeamTemplateInfo *getTemplateInfo() const { return &m_teamTemplate; }
private:
    unsigned char m_pad00[0x10];
    AsciiString m_owner;                        // +0x10
    AsciiString m_name;                         // +0x14
    unsigned char m_pad18[0x12c - 0x18];
    TeamTemplateInfo m_teamTemplate;            // +0x12C
};
class TeamFactory
{
public:
    Team *createInactiveTeam(const AsciiString &owner, const AsciiString &name);
};
extern TeamFactory *TheTeamFactory;

template <int N> class BitFlags
{
public:
    BitFlags() { memset(m_bits, 0, sizeof(m_bits)); }
private:
    unsigned int m_bits[(N + 31) / 32];
};
class BfmeThingFactory
{
public:
    const ThingTemplate *findTemplate(const AsciiString &name);
};
class ThingFactory
{
public:
    Object *newObject(const ThingTemplate *tmplate, Team *team, const BitFlags<0x56> &flags = BitFlags<0x56>(), unsigned int id = 0);
};
extern ThingFactory *TheThingFactory;

class Waypoint
{
public:
    const Coord3D *getLocation() const { return &m_location; }
private:
    unsigned char m_pad[0xc];
    Coord3D m_location;
};
class TerrainLogic
{
public:
#define TL_SLOT(n) virtual void slot##n() = 0
    TL_SLOT(00); TL_SLOT(01); TL_SLOT(02); TL_SLOT(03);
    TL_SLOT(04); TL_SLOT(05);
    virtual float getGroundHeight(float x, float y, Coord3D *normal = 0) const = 0;
    TL_SLOT(07); TL_SLOT(08); TL_SLOT(09); TL_SLOT(10);
    TL_SLOT(11); TL_SLOT(12); TL_SLOT(13); TL_SLOT(14);
    TL_SLOT(15); TL_SLOT(16); TL_SLOT(17); TL_SLOT(18);
    TL_SLOT(19); TL_SLOT(20); TL_SLOT(21); TL_SLOT(22);
    TL_SLOT(23); TL_SLOT(24); TL_SLOT(25); TL_SLOT(26);
    TL_SLOT(27); TL_SLOT(28); TL_SLOT(29); TL_SLOT(30);
#undef TL_SLOT
    virtual Waypoint *getWaypointByName(BfmeAsciiStringArg name) = 0;
    PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

class Pathfinder
{
public:
    Bool adjustDestination(Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest, const Coord3D *groupDest = 0);
    void updateGoal003E9720(Object *obj, const Coord3D *goalPos, int layer, const char *file, int line);
};
class AI
{
public:
    Pathfinder *pathfinder() { return m_pathfinder; }
    AIGroup *createGroup();
private:
    unsigned char m_pad[0xc];
    Pathfinder *m_pathfinder;
};
extern AI *TheAI;

struct Rva0015A190Packet
{
    const Coord3D *m_first;                     // +0x00
    Bool m_flag;                                // +0x04
    void *m_objA;                               // +0x08
    void *m_objB;                               // +0x0C
};
class Rva0015A190Owner
{
public:
    void applyPacket(Rva0015A190Packet *packet, int cmdSource);
};

static __forceinline Bool isEmptyString(const AsciiString &string)
{
    const unsigned char *data = *(const unsigned char *const *)&string;
    return data == 0 || *(const unsigned short *)(data + 4) == 0;
}

class ScriptActions
{
protected:
    void doCreateReinforcements(const AsciiString &team, const AsciiString &waypoint, Bool useUnit);
};

void ScriptActions::doCreateReinforcements(const AsciiString &team, const AsciiString &waypoint, Bool useUnit)
{
    TeamPrototype *theTeamProto = TheScriptEngine->getTeamPrototypeNamed(team);
    Coord3D destination;
    Bool needToMoveToDestination = false;
    Bool adjustToPathable = false;
    if (useUnit)
    {
        Object *unit = TheScriptEngine->getUnitNamed(waypoint);
        if (!unit)
            return;
        destination = *unit->getPosition();
        if (((Thing *)unit)->isKindOf(KINDOF_07))
            adjustToPathable = true;
    }
    else
    {
        Waypoint *way = TheTerrainLogic->getWaypointByName(waypoint);
        if (!way)
            return;
        destination = *way->getLocation();
    }
    if (!theTeamProto)
        return;

    const TeamTemplateInfo *pInfo = theTeamProto->getTemplateInfo();
    Coord3D origin;
    origin.x = destination.x;
    origin.y = destination.y;
    origin.z = destination.z;
    Waypoint *way = TheTerrainLogic->getWaypointByName(pInfo->m_startReinforceWaypoint);
    if (way)
    {
        origin = *way->getLocation();
        if (origin.x != destination.x || origin.y != destination.y)
            needToMoveToDestination = true;
    }

    Team *theTeam = TheTeamFactory->createInactiveTeam(theTeamProto->getOwnerName(), theTeamProto->getName());
    if (!theTeam)
        return;

    const ThingTemplate *transportTemplate = 0;
    Object *transport = 0;
    if (!isEmptyString(pInfo->m_transportUnitType))
    {
        transportTemplate = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(pInfo->m_transportUnitType);
        if (transportTemplate)
        {
            BitFlags<0x56> mask;
            transport = TheThingFactory->newObject(transportTemplate, theTeam, mask);
            if (transport)
            {
                transport->setPosition(&origin);
                transport->setOrientation(0.0f);
                transport->notifyAll();
            }
        }
    }

    int transportCount = 1;
    int i, j;
    for (i = 0; i < pInfo->m_numUnitsInfo; i++)
    {
        const ThingTemplate *unitTemplate = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(pInfo->m_unitsInfo[i].unitThingName);
        Coord3D pos = origin;
        if (unitTemplate && theTeam)
        {
            Object *obj = 0;
            for (j = 0; j < pInfo->m_unitsInfo[i].maxUnits; j++)
            {
                BitFlags<0x56> mask;
                obj = TheThingFactory->newObject(unitTemplate, theTeam, mask);
                if (obj)
                {
                    pos.x = origin.x + 2.25 * j * obj->getMajorRadius();
                    if (adjustToPathable && !needToMoveToDestination)
                    {
                        AIUpdateInterface *ai = obj->getAIUpdateInterface();
                        if (ai)
                        {
                            TheAI->pathfinder()->adjustDestination(obj, ai->getLocomotorSet(), &pos);
                            TheAI->pathfinder()->updateGoal003E9720(obj, &pos, TheTerrainLogic->getLayerForDestination(obj, &pos),
                                "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\ScriptActions.cpp", 0x3b3);
                        }
                    }
                    pos.z = TheTerrainLogic->getGroundHeight(pos.x, pos.y);
                    obj->setPosition(&pos);
                    obj->setOrientation(0.0f);
                    obj->notifyAll();
                }
            }
            if (obj)
                pos.y += 2 * obj->getMajorRadius();
        }
        origin.y = pos.y;
    }

    origin = destination;
    if (pInfo->m_teamStartsFull)
    {
        EntriesVec vecOfUnits;
        SpacesVec vecOfTransports;
        for (DLINK_ITERATOR<Object> iter = theTeam->iterate_TeamMemberList(); !iter.done(); iter.advance())
        {
            Object *obj = iter.cur();
            if (!obj)
                continue;
            if (obj == transport)
                continue;
            if (obj->isKindOf(KINDOF_TRANSPORT))
            {
                ContainModuleInterface *contain = obj->getContain();
                if (contain)
                    vecOfTransports.push_back(_STL::make_pair(obj->getID(), ((TransportContain *)contain)->getContainMax()));
            }
            else
            {
                int slots = obj->getTransportSlotCount();
                if (slots == 0)
                    slots = 0x7fffff;
                vecOfUnits.push_back(_STL::make_pair(obj->getID(), slots));
            }
        }
        PartitionSolver partition(vecOfUnits, vecOfTransports, PREFER_FAST_SOLUTION);
        partition.solve();
        SolutionVec solution = partition.getSolution();
        for (int k = 0; k < solution.size(); ++k)
        {
            Object *unit = TheGameLogic->findObjectByID(solution[k].first);
            Object *trans = TheGameLogic->findObjectByID(solution[k].second);
            if (!unit || !trans)
                continue;
            ContainModuleInterface *contain = trans->getContain();
            if (contain)
                contain->addToContain(unit);
        }
    }

    if (transport)
    {
        ContainModuleInterface *contain = transport->getContain();
        if (contain)
        {
            for (DLINK_ITERATOR<Object> iter = theTeam->iterate_TeamMemberList(); !iter.done(); iter.advance())
            {
                Object *obj = iter.cur();
                if (!obj)
                    continue;
                if (transport && obj->getTemplate()->isEquivalentTo(transport->getTemplate()))
                    continue;
                if (obj->getContainedBy())
                    continue;
                Coord3D pos;
                pos.x = origin.x;
                pos.y = origin.y;
                pos.z = origin.z;
                pos.z = TheTerrainLogic->getGroundHeight(pos.x, pos.y);
                if (transport)
                    pos.x += transportCount * transport->getMajorRadius();
                if (contain->isValidContainerFor(obj, false))
                {
                    if (!contain->isValidContainerFor(obj, true))
                    {
                        BitFlags<0x56> mask;
                        transport = TheThingFactory->newObject(transportTemplate, theTeam, mask);
                        if (transport)
                        {
                            transportCount++;
                            transport->setPosition(&pos);
                            transport->setOrientation(0.0f);
                            contain = transport->getContain();
                            transport->notifyAll();
                        }
                    }
                    contain->addToContain(obj);
                }
            }
        }
    }

    if (transport)
    {
        for (DLINK_ITERATOR<Object> iter = theTeam->iterate_TeamMemberList(); !iter.done(); iter.advance())
        {
            Object *obj = iter.cur();
            if (!obj)
                continue;
            AIUpdateInterface *ai = obj->getAIUpdateInterface();
            if (obj->getTemplate()->isEquivalentTo(transport->getTemplate()))
            {
                if (pInfo->m_transportsExit)
                {
                    if (ai)
                        ai->m_command.aiMoveToAndEvacuateAndExit(&destination, CMD_FROM_SCRIPT);
                }
                else
                {
                    if (ai)
                        ai->m_command.aiMoveToAndEvacuate(&destination, CMD_FROM_SCRIPT);
                }
            }
            else if (!obj->isDisabledHeld())
            {
                if (ai)
                    ai->m_command.aiMoveToPosition(&destination, CMD_FROM_SCRIPT);
            }
        }
    }
    else
    {
        theTeam->setActive();
        if (needToMoveToDestination)
        {
            AIGroup *theGroup = TheAI->createGroup();
            if (theGroup)
            {
                theTeam->getTeamAsAIGroup(theGroup);
                Rva0015A190Packet packet;
                packet.m_first = &destination;
                packet.m_flag = false;
                packet.m_objA = 0;
                packet.m_objB = 0;
                ((Rva0015A190Owner *)theGroup)->applyPacket(&packet, CMD_FROM_SCRIPT);
            }
        }
    }
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z=?j_000294e2@@YAXXZ")
