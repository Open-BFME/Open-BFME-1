// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// ?computePath@AIAttackMeleeEngageState@@MAE_NXZ
// RVA 00177A90, 952 bytes. Vtable 0x01099848 slot 17 routes through ILT
// 0x0002E5CD to this body; AIStateMachine.h declares virtual Bool computePath.
// The diagnostic string "masiwar called by AIAttackMeleeEngageState::computePath"
// names the owner. Layout/ABI evidence: docs/analysis/0x003e8e10.md sections
// 1b-1d and this caller's complete retail instructions.
// The goal offset is an inlined helper: the direction vector arrives as the
// helper's parameter and is copied into the helper's own local, so VC7.1 knows
// the copy cannot alias its source and loads all three components before the
// Scale call (retail +0x15A..+0x17A). Written in the caller, the copy is
// ordered load/store per component.
#include "basetype.h"

extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
extern void j_00031a7f();
extern void j_0003a4e5();
extern void j_000296b8();
extern "C" void __identifier("?getLayerForDestination@TerrainLogic@@QAE?AW4PathfindLayerEnum@@PAVObject@@PBUCoord3D@@@Z")() throw(...);
extern void j_000294e2();

class Rva00177A90Receiver {};
template<class T> __forceinline T Rva00177A90Member(void (*raw)())
{
    union { void (*raw)(); T member; } fn;
    fn.raw = raw;
    return fn.member;
}
#define CALL(T, obj, fn) (((Rva00177A90Receiver*)(obj))->*Rva00177A90Member<T>(fn))

struct AIUpdateInterface
{
    char pad00[0x140];
    void *m_path; // oracle AIUpdateInterface+140; retail +67
    char pad144[0x31e-0x144];
    bool flag31e;
    char pad31f[7];
    bool m_isBlockedAndStuck; // oracle +326; retail +33
};
struct Rva00177A90Object
{
    char pad00[0x38];
    Coord3D m_cachedPos;
    char pad44[0xbc-0x44];
    float valueBC; // 177A90+154/+15c; twice this field plus literal 60.0
    char padC0[0x204-0xc0];
    AIUpdateInterface *m_ai;
};
struct StateMachine
{
    char pad00[0x10];
    Rva00177A90Object *m_owner;
};
class GameLogic
{
public:
    char pad00[0x3c];
    unsigned m_frame;
    char pad40[0x1a0-0x40];
    int m_field1A0;
};
class AI { public: char pad00[0xc]; void *m_pathfinder; };
class CRCParameterCheck;
extern GameLogic *TheGameLogic;
extern AI *TheAI;
extern CRCParameterCheck *TheCRCParameterCheck;
// retail singleton: TerrainLogic *TheTerrainLogic (mangled ?TheTerrainLogic@@3PAVTerrainLogic@@A),
// defined in GameLogic/Map/TerrainLogic.cpp. Only its receiver slot is called here.
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;
extern bool Glo012F0239;

typedef void (__cdecl *BfmeCritterDesyncLog)(void *, const char *, ...);
typedef Rva00177A90Object* (Rva00177A90Receiver::*Rva0009A510)(int);
typedef void* (Rva00177A90Receiver::*Rva001BE230)(int*);
typedef bool (Rva00177A90Receiver::*Rva001E6930)(Rva00177A90Object*,const Coord3D*,Rva00177A90Object*,const Coord3D*,float);
typedef bool (Rva00177A90Receiver::*Rva003E8E10)(Rva00177A90Object*,void*,void*,Coord3D*,Rva00177A90Object*);
typedef int (Rva00177A90Receiver::*Rva001A7C20)(Rva00177A90Object*,const Coord3D*);
typedef void (Rva00177A90Receiver::*Rva003E9720)(Rva00177A90Object*,const Coord3D*,int,const char*,int);
typedef void (Rva00177A90Receiver::*Rva00270470)(Coord3D*);

// Authentic static helper from AIStates.cpp / ZH AIStates.cpp, not an ABI stub.
// Its TU-private register ABI must be independently byte-verified at 0016AA70.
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


extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);
extern void j_00027bc9();
extern void j_0002056d();
extern void j_00040246();
extern void j_0000e1c4();
extern void j_0002f66c();
extern void j_00011252();
extern void j_0003bcff();
extern void j_0001e0d3();
extern void j_00027ffc();
typedef Rva00177A90Object* (Rva00177A90Receiver::*Rva000A1490)();
typedef void (Rva00177A90Receiver::*Rva001C0010)(Coord3D*);
typedef const Coord3D* (Rva00177A90Receiver::*Rva00132140)();
typedef Coord3D& (Rva00177A90Receiver::*Rva0014FFD0)(float);
typedef Coord3D& (Rva00177A90Receiver::*Rva000EC6F0)(const Coord3D&);
typedef void (Rva00177A90Receiver::*Rva003EAC80)(Rva00177A90Object*,void*,Coord3D*);
typedef void (Rva00177A90Receiver::*Rva0027BD90)(Coord3D*,bool);
typedef void (Rva00177A90Receiver::*Rva003F6090)(Rva00177A90Object*,void*,Coord3D*,bool);
typedef bool (__cdecl *Rva00175820)(Rva00177A90Object*,Rva00177A90Object*);
typedef bool (__cdecl *Rva001752A0)(Coord3D*,Rva00177A90Object*,Rva00177A90Object*);

template<int N> class Rva00177A90Slots : public Rva00177A90Slots<N-1> {
public: virtual void unused(char (*)[N]) = 0;
};
template<> class Rva00177A90Slots<0> {};
class AIAttackMeleeEngageState : public Rva00177A90Slots<17>
{
public:
    char pad004[0x1c-4];
    StateMachine *m_machine;
    char pad20[4];
    Coord3D m_goalPosition;
    char pad30[0x4c-0x30];
    bool m_adjustDestinations;
    bool flag4d;
    char pad4e[0x58-0x4e];
    unsigned frame58;
    Coord3D position5c;
    char pad68[8];
    unsigned frame70;
    bool flag74;
    bool flag75;
protected:
    virtual Bool computePath();
    __forceinline void setGoalAlongDirection00177A90(const Coord3D *directionVector, Rva00177A90Object *targetObject, const Coord3D &goalPosition);
};

__forceinline void AIAttackMeleeEngageState::setGoalAlongDirection00177A90(const Coord3D *directionVector, Rva00177A90Object *targetObject, const Coord3D &goalPosition)
{
    Coord3D direction = *directionVector;
    CALL(Rva0014FFD0,&direction,j_0000e1c4)(2.0f*targetObject->valueBC + 60.0f);
    m_goalPosition = goalPosition;
    CALL(Rva000EC6F0,&m_goalPosition,j_0002f66c)(direction);
}

Bool AIAttackMeleeEngageState::computePath()
{
    if (Glo012F0239 && TheCRCParameterCheck)
        ((BfmeCritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
            "CritterDesync: ComputePath26");
    bool forceRepath = false;
    AIUpdateInterface *ai = m_machine->m_owner->m_ai;
    if (ai->m_isBlockedAndStuck)
        return false;
    if (flag4d)
    {
        if (ai->m_path || ai->flag31e)
            return true;
        flag4d = false;
    }
    if (!ai->m_path && !ai->flag31e)
        forceRepath = true;
    if (!forceRepath && TheGameLogic->m_frame - frame58 < 5)
        return true;
    frame58 = TheGameLogic->m_frame;
    if (CALL(Rva000A1490,m_machine,__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))())
    {
        Rva00177A90Object *source = m_machine->m_owner;
        if (!forceRepath && isSamePosition(&source->m_cachedPos,&position5c,
            &CALL(Rva000A1490,m_machine,__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))()->m_cachedPos))
            return true;
        void *weapon = CALL(Rva001BE230,source,j_00031a7f)(0);
        if (!weapon)
            return false;
        Rva00177A90Object *victim = CALL(Rva000A1490,m_machine,__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))();
        Coord3D victimPosition;
        victimPosition.x = victim->m_cachedPos.x;
        victimPosition.y = victim->m_cachedPos.y;
        victimPosition.z = victim->m_cachedPos.z;
        CALL(Rva001C0010,victim,j_00027bc9)(&victimPosition);
        position5c = victimPosition;
        if (((Rva00175820)j_0002056d)(source,victim))
        {
            setGoalAlongDirection00177A90(
                CALL(Rva00132140,victim,j_00040246)(), victim, victimPosition);
            CALL(Rva003EAC80,TheAI->m_pathfinder,j_00011252)(source,(char*)ai+0x1a8,&m_goalPosition);
            if (Glo012F0239 && TheCRCParameterCheck)
                ((BfmeCritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
                    "CritterDesync: setAdjustDestination(FALSE) 34");
            m_adjustDestinations = false;
            CALL(Rva0027BD90,ai,j_0003bcff)(&m_goalPosition,false);
            flag4d = ai->flag31e;
            if (ai->m_path)
                flag4d = false;
            return true;
        }
        if (TheGameLogic->m_field1A0 > 0 && !forceRepath && TheCRCParameterCheck)
            ((BfmeCritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
                "masiwar called by AIAttackMeleeEngageState::computePath [1]");
        if (!forceRepath && CALL(Rva001E6930,weapon,j_0003a4e5)(source,&m_goalPosition,victim,&position5c,0.0f))
            return true;
        if (TheGameLogic->m_field1A0 > 0 && TheCRCParameterCheck)
            ((BfmeCritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(TheCRCParameterCheck,
                "AIAttackFireDuringApproachState::computePath[2] will call FindMeleeEngagmentLocation with %f,%f (m_goalPosition:%f,%f = m_prevVictimPosition:%f, %f;)",
                (double)m_goalPosition.x,(double)m_goalPosition.y,
                (double)m_goalPosition.x,(double)m_goalPosition.y,
                (double)position5c.x,(double)position5c.y);
        m_goalPosition = position5c;
        void *finder = TheAI->m_pathfinder;
        flag75 = !CALL(Rva003E8E10,finder,j_000296b8)(source,weapon,(char*)ai+0x1a8,&m_goalPosition,victim);
        if (flag75)
        {
            m_goalPosition = position5c;
            if (((Rva001752A0)j_0001e0d3)(&m_goalPosition,source,victim))
            {
                CALL(Rva003F6090,TheAI->m_pathfinder,j_00027ffc)(source,(char*)ai+0x1a8,&m_goalPosition,false);
                CALL(Rva0027BD90,ai,j_0003bcff)(&m_goalPosition,true);
                return true;
            }
            flag74 = true;
            frame70 = TheGameLogic->m_frame + 50;
            return true;
        }
        void *pathfinder = TheAI->m_pathfinder;
        CALL(Rva003E9720,pathfinder,j_000294e2)(source,&m_goalPosition,
            CALL(Rva001A7C20,TheTerrainLogic,__identifier("?getLayerForDestination@TerrainLogic@@QAE?AW4PathfindLayerEnum@@PAVObject@@PBUCoord3D@@@Z"))(source,&m_goalPosition),
            "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIStates.cpp",0x1c38);
        CALL(Rva0027BD90,ai,j_0003bcff)(&m_goalPosition,true);
        flag4d = ai->flag31e;
        return true;
    }
    return false;
}
