// cl: /DNDEBUG /MD /EHsc /Ob1 /Igame/Libraries/Source/WWVegas/WWMath /Igame/GameEngine/Include
#pragma comment(linker, "/alternatename:?setPathExtraDistance@AIUpdateInterface@@QAEXM@Z=?j_0000ebab@@YAXXZ")
//
// AIAttackMeleeHordeApproachTargetState::computePath, retail RVA 0x00182F70 (1107 bytes).
// Picks where a horde member walks to reach its melee target and asks the AI
// update for a path there: straight in front of the target when it is large,
// otherwise 0.7 bounding radii short of it. The thunk table contradicts the plain
// name, so the member carries the address. Vtable 0x0109A540 slot 17 reaches it
// through ILT 0x0000A867. The body follows the BFME 2 donor.
// The Coord3D members, the gap helper and isSamePosition have visible bodies:
// VC7.1 schedules the caller around them as retail does.

#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include <math.h>
extern "C" void __identifier("?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z")() throw(...);
typedef bool Bool;
typedef float Real;
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
__forceinline Coord3DBase &Coord3DBase::operator=(const Coord3DBase &p) {
    struct Raw { unsigned x,y,z; }; *(Raw*)this=*(const Raw*)&p; return *this;
}
__forceinline Coord3D &Coord3D::operator=(const Coord3D &p) { Coord3DBase *base=this; *base=p; return *this; }
inline Coord3D::Coord3D(const Coord3D &p) { x=p.x; y=p.y; z=p.z; }
inline void Coord3D::set(float ax, float ay, float az) { x=ax; y=ay; z=az; }
inline Coord3D &Coord3D::Sub2D(const Coord3DBase &p) {x-=p.x; y-=p.y; return *this;}
inline __declspec(noinline) float Coord3D::GetLength() const { return (float)sqrt(x*x+y*y+z*z); }
inline __declspec(noinline) void Coord3D::normalize() {
 float len=(float)sqrt(x*x+y*y+z*z);
 if(len != 0.0f) { float scale=1.0f/len; x*=scale; y*=scale; z*=scale; }
}
inline __declspec(noinline) Coord3D &Coord3D::Scale(float scale) { x*=scale; y*=scale; z*=scale; return *this; }
inline __declspec(noinline) Coord3D &Coord3D::Add(const Coord3DBase &that) { x+=that.x; y+=that.y; z+=that.z; return *this; }
inline __declspec(noinline) Coord3D &Coord3D::Sub(const Coord3DBase &that) { x-=that.x; y-=that.y; z-=that.z; return *this; }
__forceinline Coord3D &Coord3D::operator*=(float scale) { x*=scale; y*=scale; z*=scale; return *this; }
__forceinline Coord3D &Coord3D::operator-=(const Coord3DBase &that) { x-=that.x; y-=that.y; z-=that.z; return *this; }

#include "Common/Enums/KindOfType.h"
#include "Common/Enums/PathfindLayerEnum.h"
#include "Common/Enums/WeaponSlotType.h"
#include "Common/ObjectID.h"
class Object;
class Weapon;
class LocomotorSet;
extern void j_000294e2();
class Pathfinder
{
public:
    __forceinline bool slowDoesPathExistRva003EDF90(Object * a0, const Coord3D * a1, const Coord3D * a2, ObjectID a3) { union { void (*raw)(); bool (Pathfinder::*call)(Object *, const Coord3D *, const Coord3D *, ObjectID); } u; u.raw = __identifier("?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z"); return (this->*u.call)(a0, a1, a2, a3); }
    bool adjustToPossibleDestination(Object *obj, const LocomotorSet &set, Coord3D *dest);
    int lineBlocked(Object *obj, int surfaces, PathfindLayerEnum layer, const Coord3D *from, const Coord3D *to);
    void removeGoal003E3D20(Object *obj);
    bool rva003f5c70(Object *obj, void *set, Coord3D *dest);
};
// The updateGoal body at 0x003E9720 is reached through its thunk 0x000294E2:
// the pinned spellings of the name take Coord3D as a struct.
typedef void (Pathfinder::*UpdateGoalCall)(Object *obj, const Coord3D *pos,
    PathfindLayerEnum layer, const char *file, int line);
__forceinline UpdateGoalCall updateGoalViaIlt()
{
    union { void (*thunk)(); UpdateGoalCall call; } u;
    u.thunk = j_000294e2;
    return u.call;
}
class AIUpdateInterface
{
public:
    void requestPath(Coord3D *destination, bool isFinalGoal);
    void ignoreObstacle(const Object *obj);
    void setPathExtraDistance(float dist);
    bool isBlockedAndStuck() const { return m_isBlockedAndStuck; }
    void *getPath() const { return m_path; }
    bool isWaitingForPath() const { return m_waitingForPath; }
    const LocomotorSet &getLocomotorSet() const { return *(const LocomotorSet *)m_locomotorSet; }
    int getValidSurfaces() const { return m_validSurfaces; }
    char pad00[0x140];
    void *m_path;
    char pad144[0x1a8-0x144];
    char m_locomotorSet[0x10];
    int m_validSurfaces;
    char pad1BC[0x31e-0x1bc];
    bool m_waitingForPath;
    char pad31f[7];
    bool m_isBlockedAndStuck;
};
template<int N> class Slots00182F70 : public Slots00182F70<N-1> {
public: virtual void unused(char (*)[N]) = 0;
};
template<> class Slots00182F70<0> {};
class HordeContainInterface : public Slots00182F70<73> { public: virtual bool slot124(Object *victim) = 0; };
class ContainModuleInterface : public Slots00182F70<26> { public: virtual HordeContainInterface *getHordeContainInterface() = 0; };
class Thing
{
public:
    bool isKindOf(KindOfType kind) const;
    const Coord3D *getUnitDirectionVector2D() const;
    const Coord3D *getPosition() const { return &m_cachedPos; }
    char pad00[0x38];
    Coord3D m_cachedPos;
};
class Object : public Thing
{
public:
    bool isMobile() const;
    Weapon *getCurrentWeapon(WeaponSlotType *slot = 0);
    int getLayer() const;
    AIUpdateInterface *getAI() const { return m_ai; }
    ContainModuleInterface *getContain() const { return m_contain; }
    float getMajorRadius() const { return m_majorRadius; }
    char pad44[0x94-0x44];
    unsigned char m_status94;
    char pad95[0xbc-0x95];
    float m_majorRadius;
    char padC0[0x1fc-0xc0];
    ContainModuleInterface *m_contain;
    char pad200[4];
    AIUpdateInterface *m_ai;
    char pad208[0x214-0x208];
    Object *m_containedBy;
};
// Squared 2D gap from an object's edge to a point, 0x0015BE50 (BfmeConv951.cpp).
// The body is visible because retail stores the first result before it pushes
// the second call's argument.
struct GapPoint { float m_bfmeX; float m_bfmeY; };
struct BfmePt951 : public GapPoint {};
class BfmeGap951
{
public:
    float bfmeGapB951(const BfmePt951 *other) const;
private:
    int m_bfmeGap[14];
    float m_bfmeX;
    float m_bfmeY;
    int m_bfmeGap2[31];
    float m_bfmeRadius;
};
inline __declspec(noinline) float BfmeGap951::bfmeGapB951(const BfmePt951 *other) const
{
    float dx = m_bfmeX - other->m_bfmeX;
    float dy = m_bfmeY - other->m_bfmeY;
    float gap = (float)sqrt(dx * dx + dy * dy) - m_bfmeRadius;
    if (gap < 0.0f)
        return 0.0f;
    return gap * gap;
}
class StateMachine
{
public:
    Object *getGoalObject();
    char pad00[0x10];
    Object *m_owner;
};
class GameLogic { public: unsigned getFrame() const { return frame; } char pad00[0x3c]; unsigned frame; };
class AI
{
public:
    Pathfinder *pathfinder() const { return m_pathfinder; }
    char pad00[0xc];
    Pathfinder *m_pathfinder;
};
class TerrainLogic { public: PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos); };
class CRCParameterCheck;
extern GameLogic *TheGameLogic;
extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool Glo012F0239;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(void *check, const char *format, ...);
bool bfmeMeleeHordeTargetInvalid(Object *source, Object *victim);
bool Rva001752A0(Coord3D *pos, Object *source, Object *victim);

struct CoordWords { float x,y,z; };
// ?isSamePosition@@YA_NPBUCoord3D@@00@Z
static __declspec(noinline) Bool isSamePosition(const Coord3D *ourPos,
    const Coord3D *prevTargetPos, const Coord3D *curTargetPos)
{
    Coord3D diff;
    diff.x = curTargetPos->x - prevTargetPos->x;
    diff.y = curTargetPos->y - prevTargetPos->y;
    Coord3D toTarget;
    toTarget.x = curTargetPos->x - ourPos->x;
    toTarget.y = curTargetPos->y - ourPos->y;
    const Real TOLERANCE_FACTOR = 1.0f / (10.0f * 10.0f);
    Real toleranceSqr = (toTarget.x*toTarget.x+toTarget.y*toTarget.y) * TOLERANCE_FACTOR;
    if (diff.x * diff.x + diff.y * diff.y > toleranceSqr)
        return false;
    return true;
}


class Rva0016F150 { public: bool method(Coord3D *pos, Object *source, void *victim); };
class AIAttackMeleeHordeApproachTargetState : public Slots00182F70<17>
{
public:
    char pad004[0x1c-4];
    StateMachine *m_machine;
    char pad20[4];
    Coord3D m_goalPosition;
    char pad30[0x4c-0x30];
    bool m_adjustDestinations;
    bool m_waitingForPath;
    char pad4e[2];
    Coord3D m_prevVictimPos;
    unsigned m_approachTimestamp;
    bool m_successOnPathFailure;
    bool m_isInitialApproach;
    Object *getMachineOwner() const { return m_machine->m_owner; }
    Object *getMachineGoalObject() const { return m_machine->getGoalObject(); }
    void setAdjustsDestination(bool b) { m_adjustDestinations = b; }
    virtual bool computePathRva00182F70();
};

bool AIAttackMeleeHordeApproachTargetState::computePathRva00182F70()
{
    bool forceRepath = false;
    m_successOnPathFailure = false;
    Object *source = getMachineOwner();
    if (!source->isMobile())
        return false;
    AIUpdateInterface *ai = source->getAI();
    if (ai->isBlockedAndStuck())
        forceRepath = true;
    if (m_waitingForPath)
        return true;
    if (!forceRepath && !ai->getPath() && !ai->isWaitingForPath())
        forceRepath = true;
    if (!forceRepath && TheGameLogic->getFrame() - m_approachTimestamp < 5)
        return true;
    m_approachTimestamp = TheGameLogic->getFrame();
    Object *victim = getMachineGoalObject();
    if (victim)
    {
        if ((victim->m_status94 & 0x20) && victim->m_containedBy)
            victim = victim->m_containedBy;
        if (!forceRepath && isSamePosition(source->getPosition(), &m_prevVictimPos, victim->getPosition()))
            return true;
        Weapon *weapon = source->getCurrentWeapon();
        if (!weapon)
            return false;
        m_prevVictimPos = *victim->getPosition();
        ai->ignoreObstacle(0);
        ai->setPathExtraDistance(100.0f);
        *(CoordWords*)&m_goalPosition = *(const CoordWords*)&m_prevVictimPos;
        Coord3D delta(m_goalPosition);
        if (bfmeMeleeHordeTargetInvalid(source, victim) &&
            TheAI->pathfinder()->slowDoesPathExistRva003EDF90(source, source->getPosition(), victim->getPosition(), (ObjectID)0))
        {
            delta = *victim->getUnitDirectionVector2D();
            delta.Scale(2.0f*victim->m_majorRadius + 60.0f);
            m_goalPosition.Add(delta);
            TheAI->pathfinder()->adjustToPossibleDestination(source, ai->getLocomotorSet(), &m_goalPosition);
            if (Glo012F0239 && TheCRCParameterCheck)
                bfmeRetailCritterDesyncLog(TheCRCParameterCheck,"CritterDesync: setAdjustDestination(FALSE) 23");
            setAdjustsDestination(false);
            ai->requestPath(&m_goalPosition, false);
            m_waitingForPath = ai->isWaitingForPath();
            if (ai->getPath())
                m_waitingForPath = false;
            return true;
        }
        delta.Sub(*source->getPosition());
        delta.normalize();
        delta *= source->getMajorRadius() * 0.7f;
        if (victim->getLayer() == 1)
        {
            Coord3D destination = m_goalPosition;
            destination -= delta;
            if (!(unsigned char)TheAI->pathfinder()->lineBlocked(source, ai->getValidSurfaces(),
                    LAYER_GROUND, &m_goalPosition, &destination))
                m_goalPosition = destination;
            if (victim->isKindOf(KINDOF_STRUCTURE))
                ((Rva0016F150 *)this)->method(&m_goalPosition, source, victim);
        }
        if (!Rva001752A0(&m_goalPosition, source, victim))
        {
            m_successOnPathFailure = true;
            return false;
        }
        TheAI->pathfinder()->removeGoal003E3D20(source);
        if (m_isInitialApproach)
            TheAI->pathfinder()->rva003f5c70(source, ai->m_locomotorSet, &m_goalPosition);
        else
            ((Rva0016F150 *)this)->method(&m_goalPosition, source, 0);
        delta = m_goalPosition;
        delta -= *source->getPosition();
        float before = ((const BfmeGap951 *)victim)->bfmeGapB951((const BfmePt951 *)source->getPosition());
        float after = ((const BfmeGap951 *)victim)->bfmeGapB951((const BfmePt951 *)&m_goalPosition);
        float improvement = before - after;
        float dist = delta.GetLength();
        if (improvement < dist * 0.5f && ai->getPath() && source->getContain())
        {
            HordeContainInterface *horde = source->getContain()->getHordeContainInterface();
            if (horde && horde->slot124(victim))
            {
                m_successOnPathFailure = true;
                return false;
            }
        }
        if (m_isInitialApproach)
            (TheAI->pathfinder()->*updateGoalViaIlt())(source, &m_goalPosition,
                TheTerrainLogic->getLayerForDestination(source, &m_goalPosition),
                "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIStates.cpp", 0x13eb);
        ai->requestPath(&m_goalPosition, false);
        m_waitingForPath = ai->isWaitingForPath();
        if (ai->getPath())
            m_waitingForPath = false;
        return true;
    }
    return false;
}
