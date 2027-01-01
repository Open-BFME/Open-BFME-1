// cl: /DNDEBUG /MD /EHsc /D_STLP_NO_EXCEPTIONS
// GiantBirdGuardInnerState::onEnter at retail RVA 0x002BD020.

#include "../../../../../Include/Common/ScalarTypes.h"




#include "../../../../../Include/Common/Enums/StateReturnType.h"






#include "../../../../../../Libraries/Source/math/MathCoord3D.h"

class Object
{
public:
	unsigned char m_pad00[0x38];
	Coord3D m_position;
};

class GameLogic
{
public:
	Object *findObjectByID(Int id);
};

extern GameLogic *TheGameLogic;

class Team
{
public:
	void getEstimateTeamPosition_000EDCD0(Coord3D *position) const;
};

class TeamFactory
{
public:
	Team *findTeamByID(UnsignedInt id);
};

extern TeamFactory *TheTeamFactory;

class AI
{
public:
	static Real getAdjustedVisionRangeForObject(const Object *object, Int factors);
};

class PolygonTrigger
{
public:
	void getCenterPoint(Coord3D *position) const;
};

class GiantBirdGuardMachine
{
public:
	unsigned char m_pad00[0x10];
	Object *m_owner;
	unsigned char m_pad14[0x30];
	Int m_targetToGuard;
	UnsignedInt m_teamToGuard;
	PolygonTrigger *m_areaToGuard;
	Coord3D m_positionToGuard;
	unsigned char m_pad5c[0x10];
	Int m_nemesisToAttack;
};

class StateMachine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void setGoalObject(const Object *object);
};

class AttackExitConditionsInterface
{
public:
	virtual Bool shouldExit(const StateMachine *machine) const;
};

class GiantBirdGuardExitConditions : public AttackExitConditionsInterface
{
public:
	Int m_conditionsToConsider;
	Coord3D m_center;
	Real m_radiusSqr;
	UnsignedInt m_attackGiveUpFrame;
};

class Rva002BD020AIAttackState
{
	protected:
	virtual ~Rva002BD020AIAttackState();

	public:
	enum MagicEnum
	{
		GLUE_NOT_IMPLEMENTED = 0
	};

	static void *operator new(unsigned int size, MagicEnum)
	{
		return ::operator new(size);
	}

	static void operator delete(void *memory, MagicEnum)
	{
		::operator delete(memory);
	}

	protected:
	static void *operator new(unsigned int size)
	{
		return ::operator new(size);
	}
	static void operator delete(void *memory)
	{
		::operator delete(memory);
	}

	public:
	Rva002BD020AIAttackState(StateMachine *machine, Bool follow, Bool attackingObject,
		Bool forceAttacking, AttackExitConditionsInterface *conditions);
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual StateReturnType onEnter();

	private:
	virtual void *getObjectMemoryPool();

	public:
	unsigned char m_pad04[0x18];
	StateMachine *m_machine;
	unsigned char m_tail20[0x34];
};

class State
{
public:
	virtual ~State() { }
	virtual StateReturnType onEnter();
	virtual void onExit();
	virtual StateReturnType update();
	virtual Bool isIdle() const;
	virtual Bool isAttack() const;
	virtual Bool isBusy() const;

	unsigned char m_pad04[0x18];
	StateMachine *m_machine;
};

class GiantBirdGuardInnerState : public State
{
public:
	virtual ~GiantBirdGuardInnerState() { }
	virtual StateReturnType onEnter();
	virtual StateReturnType update();
	virtual void onExit();

	protected:
	virtual void crc();
	virtual void xfer();
	virtual void loadPostProcess();

	unsigned char m_pad20[4];
	GiantBirdGuardExitConditions m_exitConditions;
	Rva002BD020AIAttackState *m_attackState;
};

typedef Real (PolygonTrigger::*GetAreaValueCall)() const;


extern void j_00007ad6();
extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
extern void j_000241fe();
extern "C" void __identifier("?findTeamByID@TeamFactory@@QAEPAVTeam@@I@Z")() throw(...);
extern void j_00045a02();

typedef Object *(GameLogic::*FindObjectByIDCall)(Int);
typedef Team *(TeamFactory::*FindTeamByIDCall)(UnsignedInt);
typedef Coord3D *(Team::*EstimateTeamPositionCall)(Coord3D *) const;
typedef void (PolygonTrigger::*GetCenterPointCall)(Coord3D *) const;

inline Object *findBfmeObject(GameLogic *logic, Int id)
{
	union
	{
		void *asVoid;
		FindObjectByIDCall asMember;
	} findObjectCast;
	findObjectCast.asVoid = (void *)__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
	return (logic->*findObjectCast.asMember)(id);
}

inline Object *getGuardOwner(GiantBirdGuardMachine *machine)
{
	return machine->m_owner;
}

#pragma comment(linker, "/alternatename:??0Rva002BD020AIAttackState@@QAE@PAVStateMachine@@_N11PAVAttackExitConditionsInterface@@@Z=?j_0000bf3c@@YAXXZ")

StateReturnType GiantBirdGuardInnerState::onEnter()
{
	GiantBirdGuardInnerState *state = this;
	Coord3D position;
	{
	register GiantBirdGuardMachine *machine = (GiantBirdGuardMachine *)state->m_machine;
	union
		{
			void *asVoid;
			FindObjectByIDCall asMember;
		} findObjectCast;
		findObjectCast.asVoid = (void *)__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		Object *target = (TheGameLogic->*findObjectCast.asMember)(
			machine->m_targetToGuard);
		union
		{
			void *asVoid;
			FindTeamByIDCall asMember;
		} findTeamCast;
		findTeamCast.asVoid = (void *)__identifier("?findTeamByID@TeamFactory@@QAEPAVTeam@@I@Z");
		Team *team = (TheTeamFactory->*findTeamCast.asMember)(
			machine->m_teamToGuard);

		if (target)
		{
			position = target->m_position;
		}
		else if (team)
		{
			union
			{
				void *asVoid;
				EstimateTeamPositionCall asMember;
			} estimateTeamPositionCast;
			estimateTeamPositionCast.asVoid = (void *)j_000241fe;
			(team->*estimateTeamPositionCast.asMember)(&position);
		}
		else
		{
			position = ((GiantBirdGuardMachine *)state->m_machine)->m_positionToGuard;
		}

	}

	register GiantBirdGuardMachine *machine = (GiantBirdGuardMachine *)state->m_machine;
	register Object *nemesis = findBfmeObject(TheGameLogic,
		machine->m_nemesisToAttack);
	if (!nemesis)
		return STATE_SUCCESS;

	register Coord3D *center = &state->m_exitConditions.m_center;
	*center = position;
	Real range = AI::getAdjustedVisionRangeForObject(machine->m_owner, 7);
	state->m_exitConditions.m_radiusSqr = range * range;
	state->m_exitConditions.m_conditionsToConsider = 5;

	GiantBirdGuardMachine *machineForArea =
		(GiantBirdGuardMachine *)state->m_machine;
	PolygonTrigger *area = machineForArea->m_areaToGuard;
	if (area)
	{
		union
		{
			void *asVoid;
			GetAreaValueCall asMember;
		} getAreaValueCast;
		getAreaValueCast.asVoid = (void *)j_00045a02;
		Real areaRange = (area->*getAreaValueCast.asMember)();
		state->m_exitConditions.m_radiusSqr =
			(area->*getAreaValueCast.asMember)() * areaRange;
		union
		{
			void *asVoid;
			GetCenterPointCall asMember;
		} getCenterPointCast;
		getCenterPointCast.asVoid = (void *)j_00007ad6;
		(area->*getCenterPointCast.asMember)(center);
	}
	else
	{
		Real fallbackRange = AI::getAdjustedVisionRangeForObject(
			getGuardOwner(machineForArea), 7);
		state->m_exitConditions.m_radiusSqr = fallbackRange * fallbackRange;
	}

	m_attackState = new(
		Rva002BD020AIAttackState::GLUE_NOT_IMPLEMENTED) Rva002BD020AIAttackState(
		m_machine, false, true, false,
		&m_exitConditions);
	m_attackState->m_machine->setGoalObject(nemesis);
	StateReturnType result = m_attackState->onEnter();
	return result == STATE_CONTINUE ? STATE_CONTINUE : STATE_SUCCESS;
}
