// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// AIUpdateInterface::computeAttackPath, retail 0x00275F30, 1929 bytes.
//
// Finds a path to a place the current weapon can attack the victim (or the
// position) from. A unit already in range with a clear view needs no path, a
// contact weapon walks all the way to the target, an airborne unit gets a two
// node path, and everything else asks the path services for an attack path.
//
// Zero Hour's method with BFME's additions. The statement order follows the
// Open BFME 2 twin (AIUpdateInterface_computeAttackPath_ComputeAttackPath.cpp).
// BFME 1 differs: attacking a position also tests for a blocked view, there is
// one findAttackPath service and no short path flag, and the final goal goes
// to Pathfinder::updateGoal. The names of this method, computePath and
// moveAllies carry their addresses because retail's thunk table rejects the
// Zero Hour signatures.
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"
#include <stdio.h>

enum KindOfType
{
	KINDOF_16 = 0x16,
	KINDOF_1E = 0x1E,
	KINDOF_HORDE = 0x6C,
	KINDOF_7C = 0x7C
};
enum { AI_DEBUG_PATHS = 1 };
enum WeaponSlotType;
enum { LOCOMOTORSURFACE_AIR = 8 };
enum { INVALID_WAYPOINT_ID = 0x7FFFFFFF };
class Object;

// class-gate: allow Coord3D length() is a member retail calls here and the canonical struct has no methods
struct Coord3D
{
	Real length() const;
	void sub(const Coord3D *a) { x -= a->x; y -= a->y; z -= a->z; }

	Real x, y, z;
};

template <int N> class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]);
};
template <> class VirtualSlots<0>
{
};

class BfmeOutOfWeaponRangeTemplate
{
public:
	Bool isContactWeapon() const;
};
class Weapon
{
public:
	Bool isWithinAttackRange(const Object *source, const Object *target, Int flags) const;
	Bool isGoalPosWithinAttackRange(const Object *source, const Coord3D *goalPos, const Object *target, const Coord3D *targetPos, Int flags) const;
	Bool computeApproachTarget(const Object *source, const Object *target, const Coord3D *pos, Real angle, Coord3D &approachTargetPos) const;
	const BfmeOutOfWeaponRangeTemplate *getTemplate() const { return m_template; }

	unsigned char pad[4];
	BfmeOutOfWeaponRangeTemplate *m_template;	// +0x04
};

class Rva00216D20
{
public:
	Bool field() const;
};
class BFMESelectionStatusBits
{
public:
	Bool test(UnsignedInt bit) const;
};

class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;
	Real getHeightAboveTerrain() const;
	Bool isSignificantlyAboveTerrain() const;
	Bool isAboveTerrain() const { return getHeightAboveTerrain() > 0.0f; }
	const Coord3D *getPosition() const { return &m_position; }

	unsigned char pad[0x38];
	Coord3D m_position;							// +0x38
};
class Object : public Thing
{
public:
	Int getLayer() const;
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	Bool testStatus(Int bit) const;
	unsigned char getCrushableLevel() const;
};

class LocomotorSet
{
public:
	Int getValidSurfaces() const { return m_validSurfaces; }

	unsigned char pad[0x10];
	Int m_validSurfaces;						// +0x10
	unsigned char gap14[0x24 - 0x14];
};
class Rva001B7200Locomotor
{
public:
	void setNoSlowDownAsApproachingDest() { m_flags |= 0x10; }

	unsigned char pad[0x40];
	UnsignedInt m_flags;						// +0x40
};
struct Rva001B7200PathPoint
{
	unsigned char pad[0x20];
	Int m_waypointID;							// +0x20
};

class PathNode
{
public:
	PathNode(const Coord3D *pos, PathfindLayerEnum layer)
	{
		m_next = 0;
		m_prev = 0;
		m_nextOpti = 0;
		m_pos = *pos;
		m_layer = layer;
		m_canOptimize = false;
		m_costSoFar = 0x7FFFFFFF;
	}
	PathNode *getNext() { return m_next; }
	PathNode *getNextOptimized() const { return m_nextOpti; }
	const Coord3D *getPosition() const { return &m_pos; }
	void setNextOptimized(PathNode *node);

	PathNode *m_next;							// +0x00
	PathNode *m_prev;							// +0x04
	PathNode *m_nextOpti;						// +0x08
	Coord3D m_pos;								// +0x0C
	PathfindLayerEnum m_layer;					// +0x18
	Bool m_canOptimize;							// +0x1C
	Int m_costSoFar;							// +0x20
};
class Path
{
public:
	Path();
	void prependNode(const Coord3D *pos, PathfindLayerEnum layer);
	void computePointOnPath(Object *obj, Rva001B7200Locomotor *locomotor, Rva001B7200PathPoint *out, Bool flag);
	void updateLastNode(const Coord3D *pos) { bfmeUpdateLastNode(pos); }
	void bfmeUpdateLastNode(const Coord3D *pos);
	PathNode *getFirstNode() { return m_path; }
	PathNode *getLastNode() { return m_pathTail; }
	Bool getBlockedByAlly() const { return m_blockedByAlly; }

	virtual ~Path();
	PathNode *m_path;							// +0x04
	PathNode *m_pathTail;						// +0x08
	Bool m_isOptimized;							// +0x0C
	Bool m_blockedByAlly;						// +0x0D
	unsigned char pad[0x24 - 0x0E];
};
// The body of the matched row 0x0026E4D0: with it visible the compiler knows the
// call does not keep the coordinate's address.
inline __declspec(noinline) void Path::prependNode(const Coord3D *pos, PathfindLayerEnum layer)
{
	PathNode *node = new PathNode(pos, layer);
	PathNode *head = m_path;
	node->m_nextOpti = head;
	node->m_next = head;
	if (head)
		head->m_prev = node;
	m_path = node;
	m_isOptimized = false;
	if (m_pathTail == 0)
		m_pathTail = node;
}

class PathfindServicesInterface
{
public:
	virtual Path *findPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, const Coord3D *to) = 0;
	virtual Path *findClosestPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Coord3D *to, Bool blocked, Real pathCostMultiplier, Bool moveAllies) = 0;
	virtual Path *findAttackPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, const Object *victim, const Coord3D *victimPos, const Weapon *weapon, Bool flag) = 0;
};

class Rva003D5620DwordSlot
{
public:
	void set(Int value);
};
class Pathfinder
{
public:
	Bool isAttackViewBlockedByObstacle(const Object *obj, const Coord3D *attackerPos, const Object *victim, const Coord3D *victimPos);
	Bool adjustDestination(Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest, const Coord3D *groupDest);
	void removeGoal(Object *obj);
	void updateGoal003E9720(Object *obj, const Coord3D *goalPos, Int layer, const char *file, Int line);
	void setDebugPath(Path *path);
	Bool moveAlliesRva003EBA30(Object *obj, Path *path, Bool flag);
	void setIgnoreObstacleID(Int id) { ((Rva003D5620DwordSlot *)this)->set(id); }
};
struct TAiData
{
	unsigned char pad[0xB5];
	Bool m_hordesWaitForHordes;					// +0xB5
};
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
	const TAiData *getAiData() { return m_aiData; }

	unsigned char pad[0x0C];
	Pathfinder *m_pathfinder;					// +0x0C
	unsigned char gap10[4];
	TAiData *m_aiData;							// +0x14
};

struct TBridgeAttackInfo
{
	Coord3D attackPoint1;
	Coord3D attackPoint2;
};
class TerrainLogic : public VirtualSlots<7>
{
public:
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal, Bool clip) const;

	void getBridgeAttackPoints(const Object *bridge, TBridgeAttackInfo *info);
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
class GlobalData
{
public:
	unsigned char pad[0xA88];
	Int m_debugAI;								// +0xA88
};
class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

	unsigned char pad[0x3C];
	UnsignedInt m_frame;						// +0x3C
};
extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
extern GlobalData *TheWritableGlobalData;
extern GameLogic *TheGameLogic;
extern "C" unsigned char __identifier("?Glo012F0239@@3_NA");
#define g_012F0239 __identifier("?Glo012F0239@@3_NA")
extern "C" void *__identifier("?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A");
#define g_012ED4FC __identifier("?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A")
void Gen0003A17A(void *file, const char *message);

class State
{
public:
	unsigned char pad[4];
	Int m_ID;									// +0x04
};
class StateMachine
{
public:
	Int getCurrentStateID() const { return m_currentState ? m_currentState->m_ID : 999999; }

	unsigned char pad[0x1C];
	State *m_currentState;						// +0x1C
};

struct BfmeBoundaryPoint3D;
class BfmeBoundaryObject3D
{
public:
	Real bfmeBoundaryDistanceSquared3D(const BfmeBoundaryPoint3D *a, const BfmeBoundaryPoint3D *b) const;
};

static __forceinline Real distanceSquared(const Object *obj, const Coord3D *a, const Coord3D *b)
{
	return ((const BfmeBoundaryObject3D *)obj)->bfmeBoundaryDistanceSquared3D((const BfmeBoundaryPoint3D *)a, (const BfmeBoundaryPoint3D *)b);
}

class AIUpdateInterface : public VirtualSlots<123>
{
public:
	virtual Bool isDoingGroundMovement();

	Bool computePathRva00274E30(PathfindServicesInterface *services, Coord3D *destination);
	Bool computeAttackPathRva00275F30(PathfindServicesInterface *services, const Object *victim, const Coord3D *victimPos);
	void destroyPath();
	Object *getObject() const { return m_object; }
	StateMachine *getStateMachine() const { return m_stateMachine; }

	unsigned char pad[0x08 - 0x04];
	Object *m_object;							// +0x008
	unsigned char gap00C[0x30 - 0x0C];
	StateMachine *m_stateMachine;				// +0x030
	unsigned char gap034[0x140 - 0x34];
	Path *m_path;								// +0x140
	unsigned char gap144[0x160 - 0x144];
	UnsignedInt m_pathTimestamp;				// +0x160
	Int m_ignoreObstacleID;						// +0x164
	unsigned char gap168[0x16C - 0x168];
	Int m_blockedFrames;						// +0x16C
	unsigned char gap170[0x1A8 - 0x170];
	LocomotorSet m_locomotorSet;				// +0x1A8
	Rva001B7200Locomotor *m_curLocomotor;		// +0x1CC
	unsigned char gap1D0[0x326 - 0x1D0];
	Bool m_isBlockedAndStuck;					// +0x326
	unsigned char gap327[0x33B - 0x327];
	Bool m_attackFlag;							// +0x33B
};

Bool AIUpdateInterface::computeAttackPathRva00275F30(PathfindServicesInterface *services, const Object *victim, const Coord3D *victimPos)
{
	if (m_path)
	{
		Rva001B7200PathPoint point;
		m_path->computePointOnPath(getObject(), m_curLocomotor, &point, false);
		if (point.m_waypointID != INVALID_WAYPOINT_ID)
		{
			m_pathTimestamp = TheGameLogic->getFrame();
			m_blockedFrames = 0;
			m_isBlockedAndStuck = false;
			return true;
		}
	}

	Bool landBound = false;
	if (!(m_locomotorSet.getValidSurfaces() & LOCOMOTORSURFACE_AIR))
		landBound = true;

	Object *source = getObject();
	if (!victim && !victimPos)
		return false;

	PathfindLayerEnum victimLayer = LAYER_GROUND;
	if (victim)
		victimLayer = (PathfindLayerEnum)victim->getLayer();

	const Weapon *weapon = source->getCurrentWeapon(0);
	if (!weapon)
		return false;

	if (victim)
	{
		if (weapon->isWithinAttackRange(source, victim, 0))
		{
			Bool viewBlocked = false;
			if (isDoingGroundMovement() && !victim->isSignificantlyAboveTerrain())
				viewBlocked = TheAI->pathfinder()->isAttackViewBlockedByObstacle(source, source->getPosition(), victim, victim->getPosition());
			if (!viewBlocked)
			{
				destroyPath();
				return true;
			}
		}
	}
	else if (victimPos)
	{
		if (weapon->isGoalPosWithinAttackRange(source, source->getPosition(), 0, victimPos, 0))
		{
			Bool viewBlocked = false;
			if (isDoingGroundMovement())
				viewBlocked = TheAI->pathfinder()->isAttackViewBlockedByObstacle(source, source->getPosition(), 0, victimPos);
			if (!viewBlocked)
			{
				destroyPath();
				return true;
			}
		}
	}

	if (weapon->getTemplate()->isContactWeapon())
	{
		Coord3D tmp;
		tmp.x = victimPos->x;
		tmp.y = victimPos->y;
		tmp.z = victimPos->z;
		destroyPath();
		if (m_curLocomotor)
			m_curLocomotor->setNoSlowDownAsApproachingDest();
		if (g_012F0239 && g_012ED4FC)
			Gen0003A17A(g_012ED4FC, "CritterDesync: ComputePath44");
		Bool ok = computePathRva00274E30(services, &tmp);
		if (!m_path)
			return false;
		Real dx, dy;
		dx = victimPos->x - m_path->getLastNode()->getPosition()->x;
		dy = victimPos->y - m_path->getLastNode()->getPosition()->y;
		if (dx * dx + dy * dy < 400.0f)
			m_path->updateLastNode(victimPos);
		dx = source->getPosition()->x - m_path->getLastNode()->getPosition()->x;
		dy = source->getPosition()->y - m_path->getLastNode()->getPosition()->y;
		if (dx * dx + dy * dy < 100.0f)
		{
			destroyPath();
			return false;
		}
		return ok;
	}

	Coord3D localVictimPos;
	if (victim)
	{
		if (victim->isKindOf(KINDOF_16))
		{
			TBridgeAttackInfo info;
			TheTerrainLogic->getBridgeAttackPoints(victim, &info);
			Real distSqr1 = distanceSquared(source, source->getPosition(), &info.attackPoint1);
			Real distSqr2 = distanceSquared(source, source->getPosition(), &info.attackPoint2);
			if (distSqr2 < distSqr1)
				localVictimPos = info.attackPoint2;
			else
				localVictimPos = info.attackPoint1;
		}
		else
			localVictimPos = *victim->getPosition();
	}
	else
		localVictimPos = *victimPos;

	localVictimPos.z = TheTerrainLogic->getLayerHeight(localVictimPos.x, localVictimPos.y, victimLayer, 0, true);

	if (getObject()->isAboveTerrain() && !landBound)
	{
		weapon->computeApproachTarget(getObject(), victim, &localVictimPos, 0.0f, localVictimPos);
		if (m_path)
		{
			PathNode *closeNode = m_path->getFirstNode()->getNextOptimized();
			if (closeNode && closeNode->getNextOptimized() == 0)
			{
				Real dxSqr = localVictimPos.x - closeNode->getPosition()->x;
				dxSqr *= dxSqr;
				Real dySqr = localVictimPos.y - closeNode->getPosition()->y;
				dySqr *= dySqr;
				if (dxSqr + dySqr < 0.25f)
					return true;
			}
		}
		destroyPath();
		m_path = new Path;
		m_path->prependNode(&localVictimPos, LAYER_GROUND);
		const Coord3D *position = getObject()->getPosition();
		Coord3D pos;
		pos.x = position->x;
		pos.y = position->y;
		pos.z = localVictimPos.z;
		m_path->prependNode(&pos, LAYER_GROUND);
		m_path->getFirstNode()->setNextOptimized(m_path->getFirstNode()->getNext());
		if (TheWritableGlobalData->m_debugAI == AI_DEBUG_PATHS)
			TheAI->pathfinder()->setDebugPath(m_path);
	}
	else
	{
		destroyPath();
		TheAI->pathfinder()->removeGoal(getObject());
		TheAI->pathfinder()->setIgnoreObstacleID(m_ignoreObstacleID);
		Bool attackFlag = false;
		if (getStateMachine() && getStateMachine()->getCurrentStateID() == 16)
			attackFlag = m_attackFlag;
		m_path = services->findAttackPath(getObject(), m_locomotorSet, getObject()->getPosition(), victim, &localVictimPos, weapon, attackFlag);
		if (m_path)
		{
			const Coord3D *lastPos = m_path->getLastNode()->getPosition();
			Coord3D goal;
			goal.x = lastPos->x;
			goal.y = lastPos->y;
			goal.z = lastPos->z;
			if (!weapon->isGoalPosWithinAttackRange(getObject(), &goal, victim, &localVictimPos, 0) && !attackFlag)
			{
				const Coord3D *position = getObject()->getPosition();
				Coord3D objPos;
				objPos.x = position->x;
				objPos.y = position->y;
				objPos.z = position->z;
				goal.sub(&objPos);
				if (goal.length() < 30.0f)
				{
					destroyPath();
					TheAI->pathfinder()->adjustDestination(getObject(), m_locomotorSet, &objPos, 0);
					m_path = services->findClosestPath(getObject(), m_locomotorSet, getObject()->getPosition(), &objPos, false, 0.2f, true);
				}
				if (!m_path)
				{
					TheAI->pathfinder()->setIgnoreObstacleID(0);
					return false;
				}
			}
			goal = *m_path->getLastNode()->getPosition();
			TheAI->pathfinder()->updateGoal003E9720(getObject(), &goal, TheTerrainLogic->getLayerForDestination(getObject(), &goal),
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate.cpp", 3460);
		}
		TheAI->pathfinder()->setIgnoreObstacleID(0);
		if (attackFlag)
			return true;
		if (m_path)
		{
			Bool moveAllies = m_path->getBlockedByAlly() && !getObject()->isKindOf(KINDOF_1E);
			Object *obj = getObject();
			Bool isHorde = obj->isKindOf(KINDOF_HORDE);
			AI *ai = TheAI;
			if (isHorde && !ai->getAiData()->m_hordesWaitForHordes)
				moveAllies = false;
			if (((const Rva00216D20 *)obj)->field() || obj->isKindOf(KINDOF_7C))
				moveAllies = true;
			if (!obj->testStatus(0x38) && !obj->testStatus(0x31) && !((const BFMESelectionStatusBits *)obj)->test(0x7C) && moveAllies)
				ai->pathfinder()->moveAlliesRva003EBA30(obj, m_path, (signed char)obj->getCrushableLevel() >= 4);
		}
	}

	m_pathTimestamp = TheGameLogic->getFrame();
	m_blockedFrames = 0;
	m_isBlockedAndStuck = false;
	if (m_path)
		return true;
	return false;
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z=?j_000294e2@@YAXXZ")
