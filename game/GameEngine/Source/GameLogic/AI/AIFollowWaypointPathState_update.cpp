// ?update@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ
// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /MD /EHsc
//
// AIFollowWaypointPathState::update, retail 0x001888B0 (835 bytes), slot 6 of
// the vtable at VA 0x0109A7B0 through ILT 0x00047EEC.
//
// The body follows Zero Hour's AIStates.cpp and the matched BFME 2 function
// (Open-BFME-2 e2e99959950e, AIStatesDerivedOnExit_ComputeGoal_ComputeGoal.cpp).
// BFME logs before each computePath() call and passes a source location to
// Pathfinder::updateGoal003E9720. The layout is the one the matched onEnter sibling
// (0x0017A8E0) measured. Three callees keep their address-derived ledger names.
//
// Evidence: targets/game/reverse/identity_evidence/001888b0-follow-waypoint-path-update.md

// This unit's Team view would emit an inline setCurrentWaypoint copy under the
// real name; rename it, as the onEnter unit does. Inlined calls are unchanged.
#define setCurrentWaypoint setCurrentWaypoint_LocalView
#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/StateReturnType.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum MoodMatrixAction
{
	MM_Action_Move = 1
};

enum CommandSourceType
{
	CMD_FROM_AI = 2
};

enum PathfindLayerEnum
{
	LAYER_GROUND = 1
};

enum
{
	MAA_Action_To_AttackMove = 4,
	NO_MAX_SHOTS_LIMIT = 0x7fffffff
};

class Object;
class LocomotorSet;

class Waypoint
{
public:
	const Coord3D *getLocation() const { return &m_location; }
	UnsignedInt getID() const { return m_id; }

private:
	void *m_vftable;
	UnsignedInt m_id;				// +0x04
	void *m_name;
	Coord3D m_location;				// +0x0C
};

class StateMachine
{
public:
	void setGoalPosition(const Coord3D *position);
	Object *getOwner() const { return m_owner; }

private:
	unsigned char m_pad00[0x10];
	Object *m_owner;				// +0x10
};

class Path
{
public:
	void appendNode(const Coord3D *position, PathfindLayerEnum layer);
};

class AICommandInterface
{
public:
	void aiAttackFollowWaypointPathAsTeam(const Waypoint *waypoint, Int maxShots, CommandSourceType source);
	void aiAttackFollowWaypointPath(const Waypoint *waypoint, Int maxShots, CommandSourceType source);

	void *m_interfaceVftable;
	Int m_interface04;
};

template <int N>
class AIUpdateVirtualSlots : public AIUpdateVirtualSlots<N - 1>
{
public:
	virtual void unusedSlot(char (*)[N]);
};

template <> class AIUpdateVirtualSlots<0> {};

// This unit's AIUpdateInterface view emits an inline setCompletedWaypoint that differs from
// the retail copies; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define setCompletedWaypoint setCompletedWaypoint_LocalView
class AIUpdateInterface : public AIUpdateVirtualSlots<123>
{
public:
	virtual Bool isDoingGroundMovement() const;

	UnsignedInt getMoodMatrixActionAdjustment(MoodMatrixAction action) const;
	void friend_startingMove();
	void bfmeSetCompletedWaypoint(const Waypoint *waypoint);	// ledger name
	void setCompletedWaypoint(const Waypoint *waypoint) { bfmeSetCompletedWaypoint(waypoint); }

	AICommandInterface *getCommandInterface() { return &m_commands; }
	Path *getPath() const { return m_path; }
	Bool isWaitingForPath() const { return m_waitingForPath; }
	const LocomotorSet &getLocomotorSet() const { return *(const LocomotorSet *)m_locomotorSet; }
	void setPriorWaypointID(UnsignedInt id) { m_priorWaypointID = id; }
	void setCurrentWaypointID(UnsignedInt id) { m_currentWaypointID = id; }

private:
	unsigned char m_pad04[0x1C];
	AICommandInterface m_commands;	// +0x20
	UnsignedInt m_priorWaypointID;	// +0x28
	UnsignedInt m_currentWaypointID;	// +0x2C
	unsigned char m_pad30[0x140 - 0x30];
	Path *m_path;					// +0x140
	unsigned char m_pad144[0x1A8 - 0x144];
	unsigned char m_locomotorSet[0x31E - 0x1A8];	// +0x1A8
	Bool m_waitingForPath;			// +0x31E
};

class Player;

// Player::isSkirmishAIPlayer under its ledger name.
class Rva000C93E0
{
public:
	Bool call();
};

// AIGroup::getCount under its ledger name.
class Gen_001500c0
{
public:
	int m();
};

class AIGroup
{
public:
	Bool getCenter(Coord3D *center);
};

class Team
{
public:
	void getTeamAsAIGroup(AIGroup *group);
	const Waypoint *getCurrentWaypoint() const { return m_currentWaypoint; }
	void setCurrentWaypoint(const Waypoint *waypoint) { m_currentWaypoint = waypoint; }

private:
	unsigned char m_pad00[0x40];
	const Waypoint *m_currentWaypoint;	// +0x40
};

class Object
{
public:
	Player *getControllingPlayer() const;
	AIUpdateInterface *getAI() const { return m_ai; }
	Team *getTeam() const { return m_team; }

private:
	unsigned char m_pad00[0x204];
	AIUpdateInterface *m_ai;		// +0x204
	unsigned char m_pad208[0x34];
	Team *m_team;					// +0x23C
};

extern "C" void __identifier("?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z")() throw(...);
class Pathfinder
{
public:
	Bool adjustDestination(Object *object, const LocomotorSet &locomotorSet,
		Coord3D *destination, const Coord3D *groupDestination);
	__forceinline void updateGoal003E9720(Object *object, const Coord3D *destination, int layer, const char *source, int line)
	{
		union { void (*symbol)(); void (Pathfinder::*member)(Object *, const Coord3D *, int, const char *, int); } call;
		call.symbol = &__identifier("?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z");
		(this->*call.member)(object, destination, layer, source, line);
	}
};

class AIData
{
public:
	unsigned char m_pad00[0x58];
	Real m_skirmishGroupFudgeValue;	// +0x58
};

class AI
{
public:
	AIGroup *createGroup();
	Pathfinder *pathfinder() const { return m_pathfinder; }
	const AIData *getAiData() const { return m_aiData; }

private:
	unsigned char m_pad00[0x0C];
	Pathfinder *m_pathfinder;		// +0x0C
	unsigned char m_pad10[4];
	AIData *m_aiData;				// +0x14
};

extern AI *TheAI;
extern Bool Glo012F0239;
extern class CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(void *check, const char *format, ...);

#define CRITTER_DESYNC_LOG(text) \
	if (Glo012F0239 && TheCRCParameterCheck) \
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck, text)

#define AI_STATES_FILE "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIStates.cpp"

class AIInternalMoveToState
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual StateReturnType onEnter();
	virtual void slot05();
	virtual StateReturnType update();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual Bool computePath();

protected:
	Bool getAdjustsDestination() const;
	StateMachine *getMachine() const { return m_machine; }
	Object *getMachineOwner() const { return m_machine->getOwner(); }

	unsigned char m_prefix[0x18];
	StateMachine *m_machine;		// +0x1C
	unsigned char m_pad20[4];
	Coord3D m_goalPosition;			// +0x24
	int m_goalLayer;				// +0x30
	unsigned char m_pad34[0x18];
	Bool m_adjustDestinations;		// +0x4C
};

class AIFollowWaypointPathState : public AIInternalMoveToState
{
public:
	virtual StateReturnType update();

protected:
	void computeGoal(Bool useGroupOffsets);
	const Waypoint *getNextWaypoint();

	Coord2D m_groupOffset;			// +0x50
	Real m_angle;
	Int m_framesSleeping;			// +0x5C
	const Waypoint *m_currentWaypoint;	// +0x60
	const Waypoint *m_priorWaypoint;	// +0x64
	Bool m_appendGoalPosition;		// +0x68
	Bool m_moveAsGroup;				// +0x69
	Bool m_isFollowWaypointPathState;	// +0x6A
};

// Coord3D::length; the canonical shared struct has no methods.
static __forceinline Real coordLength(const Coord3D &c)
{
	return (Real)sqrt(c.x * c.x + c.y * c.y + c.z * c.z);
}

StateReturnType AIFollowWaypointPathState::update()
{
	if (m_framesSleeping > 0)
	{
		m_framesSleeping--;
		return STATE_CONTINUE;
	}
	Object *obj = getMachineOwner();
	AIUpdateInterface *ai = obj->getAI();

	getMachine()->setGoalPosition(m_currentWaypoint->getLocation());

	UnsignedInt adjustment = ai->getMoodMatrixActionAdjustment(MM_Action_Move);
	if (m_isFollowWaypointPathState && (adjustment & MAA_Action_To_AttackMove))
	{
		if (m_moveAsGroup)
			ai->getCommandInterface()->aiAttackFollowWaypointPathAsTeam(m_currentWaypoint, NO_MAX_SHOTS_LIMIT, CMD_FROM_AI);
		else
			ai->getCommandInterface()->aiAttackFollowWaypointPath(m_currentWaypoint, NO_MAX_SHOTS_LIMIT, CMD_FROM_AI);
	}

	if (m_appendGoalPosition)
	{
		Path *thePath = ai->getPath();
		if (!ai->isWaitingForPath() && ai->getPath())
		{
			thePath->appendNode(&m_goalPosition, LAYER_GROUND);
			m_appendGoalPosition = false;
		}
	}
	if (m_moveAsGroup && m_currentWaypoint != obj->getTeam()->getCurrentWaypoint())
	{
		m_priorWaypoint = m_currentWaypoint;
		m_currentWaypoint = obj->getTeam()->getCurrentWaypoint();
		if (m_currentWaypoint == 0)
			return STATE_SUCCESS;
		computeGoal(false);
		if (getAdjustsDestination() && ai->isDoingGroundMovement())
		{
			if (!TheAI->pathfinder()->adjustDestination(obj, ai->getLocomotorSet(), &m_goalPosition, 0))
				return STATE_FAILURE;
		}
		ai->friend_startingMove();
		CRITTER_DESYNC_LOG("CritterDesync: ComputePath36");
		computePath();
		if (getAdjustsDestination())
			TheAI->pathfinder()->updateGoal003E9720(obj, &m_goalPosition, m_goalLayer, AI_STATES_FILE, 0x2405);
	}

	StateReturnType status = AIInternalMoveToState::update();

	if (m_moveAsGroup)
	{
		if (((Rva000C93E0 *)obj->getControllingPlayer())->call())
		{
			Team *team = obj->getTeam();
			AIGroup *group = TheAI->createGroup();
			team->getTeamAsAIGroup(group);

			Coord3D pos;
			group->getCenter(&pos);

			pos.x -= m_goalPosition.x;
			pos.y -= m_goalPosition.y;
			pos.z = 0;

			Int numInGroup = ((Gen_001500c0 *)group)->m();
			if (coordLength(pos) <= (numInGroup * TheAI->getAiData()->m_skirmishGroupFudgeValue))
				status = STATE_SUCCESS;
		}
	}

	if (status != STATE_CONTINUE)
	{
		m_currentWaypoint = getNextWaypoint();

		Object *obj = getMachineOwner();
		AIUpdateInterface *ai = obj->getAI();
		if (m_priorWaypoint)
			ai->setPriorWaypointID(m_priorWaypoint->getID());
		if (m_currentWaypoint)
			ai->setCurrentWaypointID(m_currentWaypoint->getID());

		if (m_currentWaypoint == 0)
		{
			ai->setCompletedWaypoint(m_priorWaypoint);
			return STATE_SUCCESS;
		}
		if (m_moveAsGroup)
			obj->getTeam()->setCurrentWaypoint(m_currentWaypoint);

		computeGoal(false);
		if (getAdjustsDestination() && ai->isDoingGroundMovement())
		{
			if (!TheAI->pathfinder()->adjustDestination(obj, ai->getLocomotorSet(), &m_goalPosition, 0))
				return STATE_FAILURE;
		}
		ai->friend_startingMove();
		CRITTER_DESYNC_LOG("CritterDesync: ComputePath37");
		computePath();
		if (getAdjustsDestination())
			TheAI->pathfinder()->updateGoal003E9720(obj, &m_goalPosition, m_goalLayer, AI_STATES_FILE, 0x244d);

		return STATE_CONTINUE;
	}
	return status;
}

// Retail calls this body through its incremental-link thunk.
