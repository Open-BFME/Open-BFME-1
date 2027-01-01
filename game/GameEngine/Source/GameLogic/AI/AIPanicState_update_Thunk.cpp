// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// BFME layout for AIPanicState::update at retail RVA 0x0017B840.

typedef unsigned char Bool;
#include "../../../Include/Common/ScalarTypes/UnsignedInt.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

__forceinline long fast_float2long_round(float value)
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((float)floor((double)(x))))

#include "../../../Include/Common/Enums/StateReturnType.h"






#include "../../../../Libraries/Source/math/MathCoord2D.h"

class Object;
class Waypoint;

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
extern void j_0000ab1e();
extern void j_00012ebd();

extern void j_00019dc1();

extern void j_0002d24f();
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
extern int GetGameLogicRandomValue(int, int, char *, int);

class StateMachine
{
public:
	Object *getOwner() const
	{
		return m_owner;
	}

private:
	virtual void bfmeVSlot0() {}
	void *m_stateMap[3];
	Object *m_owner;
};

class State
{
public:
	virtual void bfmeVSlot00() {}
	virtual void bfmeVSlot01() {}
	virtual void bfmeVSlot02() {}
	virtual StateReturnType update();
	virtual void bfmeVSlot04() {}
	virtual void bfmeVSlot05() {}
	virtual void bfmeVSlot06() {}
	virtual void bfmeVSlot07() {}
	virtual void bfmeVSlot08() {}
	virtual void bfmeVSlot09() {}
	virtual void bfmeVSlot10() {}
	virtual void bfmeVSlot11() {}
	virtual void bfmeVSlot12() {}
	virtual void bfmeVSlot13() {}
	virtual void bfmeVSlot14() {}
	virtual void bfmeVSlot15() {}
	virtual void bfmeVSlot16() {}

protected:
	UnsignedInt m_stateID;
	UnsignedInt m_successStateID;
	UnsignedInt m_failureStateID;
	void *m_transitions[3];
	StateMachine *m_machine;
};

class BfmeThingTemplate
{
public:
	void *m_vptr;
	BfmeThingTemplate *m_nextOverride;
	unsigned char m_pad08[0xc4];
	UnsignedInt m_kindOfFlags;
};

class BfmeLocomotorTemplate
{
public:
	void *m_vptr;
	BfmeLocomotorTemplate *m_nextOverride;
	unsigned char m_pad08[0xe4];
	float m_wanderWidthFactor;

	float getWanderWidthFactor() const
	{
		return m_wanderWidthFactor;
	}
};

class BfmeLocomotor
{
public:
	void *m_vptr;
	BfmeLocomotorTemplate *m_template;

	float getWanderWidthFactor()
	{
		typedef float (BfmeLocomotor::*WanderWidthCall)();
		union { void *asVoid; WanderWidthCall asMember; } widthCast;
		widthCast.asVoid = (void *)j_00012ebd;
		return (this->*widthCast.asMember)();
	}
};

class BfmeAIUpdateInterface
{
public:
	BfmeLocomotor *getCurLocomotor() const
	{
		return m_curLocomotor;
	}

private:
	unsigned char m_pad00[0x1cc];
	BfmeLocomotor *m_curLocomotor;
};

class Object
{
public:
	BfmeAIUpdateInterface *getAI() const
	{
		return m_ai;
	}

	float getVisionRange() const;

	void *m_vptr;
	BfmeThingTemplate *m_template;
	unsigned char m_pad08[0x1fc];
	BfmeAIUpdateInterface *m_ai;
};

class AI
{
public:
	Object *findClosestRepulsor(const Object *object, float visionRange);
};

class AIInternalMoveToState : public State
{
public:
	virtual StateReturnType update();
	virtual Bool computePath();

	Object *getMachineOwner() const
	{
		return m_machine->getOwner();
	}

protected:
	unsigned char m_pad20[0x30];
};

class BfmeAIFollowWaypointPathState : public AIInternalMoveToState
{
protected:
	Coord2D m_groupOffset;
	float m_angle;
	int m_framesSleeping;
	const Waypoint *m_currentWaypoint;
	const Waypoint *m_priorWaypoint;
	Bool m_appendGoalPosition;
	Bool m_moveAsGroup;
	Bool m_isFollowWaypointPathState;

	void computeGoal(Bool useGroupOffsets)
	{
		typedef void (BfmeAIFollowWaypointPathState::*ComputeGoalCall)(Bool);
		union { void *asVoid; ComputeGoalCall asMember; } goalCast;
		goalCast.asVoid = (void *)j_00019dc1;
		(this->*goalCast.asMember)(useGroupOffsets);
	}

	const Waypoint *getNextWaypoint()
	{
		typedef const Waypoint *(BfmeAIFollowWaypointPathState::*NextWaypointCall)();
		union { void *asVoid; NextWaypointCall asMember; } nextCast;
		nextCast.asVoid = (void *)j_0000ab1e;
		return (this->*nextCast.asMember)();
	}
};

class AIPanicState : public BfmeAIFollowWaypointPathState
{
public:
	virtual StateReturnType update();

protected:
	int m_waitFrames;
	int m_timer;
};

class CRCParameterCheck;
extern AI *TheAI;
extern bool Glo012F0239;
extern CRCParameterCheck *TheCRCParameterCheck;

#define CritterDesyncFlag Glo012F0239
#define CritterDesyncSink TheCRCParameterCheck
#define g_rva01075350 0.0f
#define BfmeK1253 0.5f
#define BfmeRandomFile ((char *)"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIStates.cpp")
#define BfmePanicMessage "CritterDesync: ComputePath40"

typedef void (__cdecl *DebugLogFunction)(void *, const char *);

StateReturnType AIPanicState::update()
{
	StateReturnType status = AIInternalMoveToState::update();

	StateMachine *machine = m_machine;
	Object *obj = machine->getOwner();
	BfmeThingTemplate *thing = obj->m_template;
	if (thing != 0 && thing->m_nextOverride != 0)
	{
		typedef BfmeThingTemplate *(BfmeThingTemplate::*FinalOverrideCall)();
		union { void *asVoid; FinalOverrideCall asMember; } overrideCast;
		overrideCast.asVoid = (void *)__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
		thing = (thing->m_nextOverride->*overrideCast.asMember)();
	}
	if ((thing->m_kindOfFlags & 0x00002000) != 0)
	{
		--m_timer;
		if (m_timer < 0)
		{
			m_timer = m_waitFrames;
			Object *enemy = TheAI->findClosestRepulsor(
				machine->getOwner(), obj->getVisionRange());
			if (enemy)
				return STATE_FAILURE;
		}
	}

	if (status == STATE_SUCCESS)
	{
		Object *obj = getMachineOwner();
		BfmeAIUpdateInterface *ai = obj->getAI();

		m_currentWaypoint = getNextWaypoint();
		if (m_currentWaypoint == 0)
		{
			typedef void (BfmeAIUpdateInterface::*CompletedWaypointCall)(const Waypoint *);
			union { void *asVoid; CompletedWaypointCall asMember; } completedCast;
			completedCast.asVoid = (void *)j_0002d24f;
			(ai->*completedCast.asMember)(m_priorWaypoint);
			return STATE_SUCCESS;
		}

		BfmeLocomotor *curLoco = ai->getCurLocomotor();
		if (curLoco)
		{
			BfmeLocomotorTemplate *locoTemplate = curLoco->m_template;
			if (locoTemplate != 0 && locoTemplate->m_nextOverride != 0)
			{
				typedef BfmeLocomotorTemplate *(BfmeLocomotorTemplate::*FinalOverrideCall)();
				union { void *asVoid; FinalOverrideCall asMember; } overrideCast;
				overrideCast.asVoid = (void *)__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
				locoTemplate = (locoTemplate->m_nextOverride->*overrideCast.asMember)();
			}
			if (locoTemplate->getWanderWidthFactor() > g_rva01075350)
			{
				int delta = REAL_TO_INT_FLOOR(
					curLoco->getWanderWidthFactor() + BfmeK1253);
				if (delta < 1)
					delta = 1;
				int negativeDelta = -delta;
				int offsetX = GetGameLogicRandomValue(
					negativeDelta, delta, BfmeRandomFile, 0x2688);
				m_groupOffset.x = (float)(offsetX * 10);
				int offsetY = GetGameLogicRandomValue(
					negativeDelta, delta, BfmeRandomFile, 0x2689);
				m_groupOffset.y = (float)(offsetY * 10);
			}
		}

		computeGoal(0);
		if (CritterDesyncFlag && CritterDesyncSink)
			((DebugLogFunction)__identifier("bfmeRetailCritterDesyncLog"))(CritterDesyncSink, BfmePanicMessage);
		computePath();
		return STATE_CONTINUE;
	}

	return STATE_CONTINUE;
}
