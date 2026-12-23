// cl: /DNDEBUG /MD /EHsc
//
// ?update@TurretAIAimTurretState@@UAE?AW4StateReturnType@@XZ @ 0x0018E660
//
// Turns a turret to its machine's goal, in angle and in pitch, and succeeds once
// both are aligned and the goal is in range. BFME measures the bridge attack
// points with the 3D boundary distance, hands the relative angle to 0x0018E210
// (the TURRET_ANGLE model conditions) and dropped Zero Hour's v.length() > 0
// guard and its inter-turret delay. Donor for the shape: BFME 2's
// TurretAIAimTurretState::update (open-bfme-2, TurretAIIdleStates.cpp).
//
// friend_isSweepEnabled has to be compiled ahead of update: retail keeps edx
// alive across the call, which the compiler only does when it has already seen
// which registers the callee uses. Its ledger row stays with TurretAI.cpp.

#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/WeaponSlotType.h"

enum KindOfType
{
	KINDOF_IMMOBILE = 2,
	KINDOF_BRIDGE = 22
};

enum AbleToAttackType
{
	ATTACK_CONTINUED_TARGET = 2,
	ATTACK_CONTINUED_TARGET_FORCED = 3
};

enum CommandSourceType
{
	CMD_FROM_PLAYER = 0
};

enum CanAttackResult
{
	ATTACKRESULT_POSSIBLE_AFTER_MOVING = 2,
	ATTACKRESULT_POSSIBLE = 3
};

enum TurretTargetType
{
	TARGET_NONE,
	TARGET_OBJECT,
	TARGET_POSITION
};

enum StateReturnType
{
	STATE_CONTINUE = 0,
	STATE_SUCCESS = -1,
	STATE_FAILURE = -2
};

class Object;
class Team;
class AIUpdateInterface;

Real ASin(Real x);
Real normalizeAngle(Real angle);

// class-gate: allow Coord3D length() is a member retail calls out of line here
struct Coord3D
{
	Real x;
	Real y;
	Real z;

	Real length() const;
};

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

private:
	unsigned char m_pad00[0x3c];
	UnsignedInt m_frame;
};
extern GameLogic *TheGameLogic;

class GeometryInfo
{
public:
	Real getMaxHeightAbovePosition() const;
};

class StateMachine
{
public:
	Object *getGoalObject();
};

// The state machine's slot 14 and its goal position, as the BFME accessor
// friend_getTurretTarget reaches them.
template <int N> class GoalMachineSlots : public GoalMachineSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]) = 0;
};
template <> class GoalMachineSlots<0>
{
};

class TurretGoalMachine : public GoalMachineSlots<14>
{
public:
	virtual void clearGoal(const Object *obj) = 0;	// slot 14, +0x38
	Object *getGoalObject() { return reinterpret_cast<StateMachine *>(this)->getGoalObject(); }
	const Coord3D *getGoalPosition() const { return &m_goalPosition; }

private:
	unsigned char m_pad04[0x24 - 4];
	Coord3D m_goalPosition;	// +0x24
};

// Recorded names of helpers that ignore the object they are called on.
struct BfmeAEFC;
struct BfmeBEFC;
void __stdcall bfmeGoEFCa(BfmeAEFC *source, BfmeBEFC *position);	// 0x001E2AF0

class Rva0018E210Owner
{
public:
	static void __stdcall apply(Object *object, float angle);	// 0x0018E210
};

struct BfmeBoundaryPoint3D;
class BfmeBoundaryObject3D
{
public:
	Real bfmeBoundaryDistanceSquared3D(const BfmeBoundaryPoint3D *from,
		const BfmeBoundaryPoint3D *to) const;
};

class BfmeVec3DG : public Coord3D
{
};

class Gen_00148990
{
public:
	BfmeVec3DG bfmeDelta(const BfmeVec3DG *point) const;
};

class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;
	Real bfmeRelativeAngleTo(const Coord3D *position) const;
	const Coord3D *getPosition() const { return &m_cachedPos; }

protected:
	unsigned char m_pad00[0x38];
	Coord3D m_cachedPos;	// +0x38
};

class Weapon
{
public:
	// The range left at the height of pos.
	Real getAttackRangeToPos(const Object *source, const Coord3D *pos) const
	{
		typedef Real (Weapon::*View)(const Object *, const Coord3D *) const;
		union
		{
			void (__stdcall *function)(BfmeAEFC *, BfmeBEFC *);
			View member;
		} view;
		view.function = &bfmeGoEFCa;
		return (this->*view.member)(source, pos);
	}
	Bool isWithinAttackRange(const Object *source, const Object *target, Int reserved) const;
	Bool isWithinAttackRange(const Object *source, const Coord3D *pos, Int reserved) const;
};

class Object : public Thing
{
public:
	Bool isAbleToAttack() const;
	CanAttackResult getAbleToAttackSpecificObject(AbleToAttackType attackType,
		const Object *target, CommandSourceType commandSource) const;
	Weapon *getCurrentWeapon(WeaponSlotType *slot);

	Bool isDead() const { return (m_privateStatus & 1) != 0; }
	UnsignedInt getID() const { return m_id; }
	AIUpdateInterface *getAI() const { return m_ai; }
	Team *getTeam() const { return m_team; }
	const GeometryInfo &getGeometryInfo() const
	{
		return *reinterpret_cast<const GeometryInfo *>(m_geometryInfo);
	}
	Real getBoundaryDistanceSquared3D(const Coord3D *from, const Coord3D *to) const
	{
		return reinterpret_cast<const BfmeBoundaryObject3D *>(this)->bfmeBoundaryDistanceSquared3D(
			reinterpret_cast<const BfmeBoundaryPoint3D *>(from),
			reinterpret_cast<const BfmeBoundaryPoint3D *>(to));
	}

private:
	unsigned char m_pad44[0x74 - 0x44];
	UnsignedInt m_id;	// +0x74
	unsigned char m_pad78[0xac - 0x78];
	unsigned char m_geometryInfo[0x204 - 0xac];	// +0xac
	AIUpdateInterface *m_ai;	// +0x204
	unsigned char m_pad208[0x23c - 0x208];
	Team *m_team;	// +0x23c
	unsigned char m_pad240[0x344 - 0x240];
	unsigned char m_privateStatus;	// +0x344
};

struct TBridgeAttackInfo
{
	Coord3D attackPoint1;
	Coord3D attackPoint2;
};

class TerrainLogic
{
public:
	void getBridgeAttackPoints(const Object *bridge, TBridgeAttackInfo *info);
};
extern TerrainLogic *TheTerrainLogic;

template <int N> class TurretAimAISlots : public TurretAimAISlots<N - 1>
{
public:
	virtual void gap(char (*)[N]) = 0;
};
template <> class TurretAimAISlots<0>
{
};

class AIUpdateInterface : public TurretAimAISlots<115>
{
public:
	virtual void addTargeter(UnsignedInt id, Bool add) = 0;	// +0x1cc
	virtual Bool isTemporarilyPreventingAimSuccess() const = 0;	// +0x1d0
	virtual void slot117() = 0;
	virtual void slot118() = 0;
	virtual void slot119() = 0;
	virtual void slot120() = 0;
	virtual void slot121() = 0;
	virtual void slot122() = 0;
	virtual Bool isDoingGroundMovement() const = 0;	// +0x1ec
	virtual void slot124() = 0;
	virtual void slot125() = 0;
	virtual void slot126() = 0;
	virtual void slot127() = 0;
	virtual CommandSourceType getLastCommandSource() const = 0;	// +0x200

	Object *getGoalObject() { return m_stateMachine->getGoalObject(); }

private:
	unsigned char m_pad04[0x30 - 4];
	StateMachine *m_stateMachine;	// +0x30
};

class TurretAIData
{
public:
	unsigned char m_pad00[0x10];
	Real m_turretFireAngleSweep[4];	// +0x10
	Real m_turretSweepSpeedModifier[4];	// +0x20
	Real m_firePitch;	// +0x30
	Real m_minPitch;	// +0x34
	Real m_groundUnitPitch;	// +0x38
	unsigned char m_pad3c[0x56 - 0x3c];
	Bool m_isAllowsPitch;	// +0x56
};

class BfmeFourSlotOwner
{
public:
	bool bfmeAnyAccepts(int victim);
};

// BFME's two-argument accessor on a turret; same body as in TurretAI.cpp.
class BFMETurretTargetAccessor
{
public:
	__declspec(noinline) TurretTargetType friend_getTurretTarget(Object *&obj, Coord3D &pos) const
	{
		obj = 0;
		pos.x = 0.0f;
		pos.y = 0.0f;
		pos.z = 0.0f;

		if (m_target == TARGET_OBJECT)
		{
			obj = m_turretStateMachine->getGoalObject();
			if (obj == 0 || obj->isDead())
			{
				m_turretStateMachine->clearGoal(0);
				m_target = TARGET_NONE;
				m_targetWasSetByIdleMood = false;
			}
		}
		else if (m_target == TARGET_POSITION)
		{
			obj = 0;
			pos = *m_turretStateMachine->getGoalPosition();
		}

		return m_target;
	}

private:
	unsigned char m_pad00[0x14];
	TurretGoalMachine *m_turretStateMachine;	// +0x14
	unsigned char m_pad18[0x98 - 0x18];
	mutable TurretTargetType m_target;	// +0x98
	unsigned char m_pad9c[0xab - 0x9c];
	mutable Bool m_targetWasSetByIdleMood;	// +0xab
};

class TurretAI
{
public:
	Object *getOwner() { return m_owner; }
	Real getTurretAngle() const { return m_angle; }
	Bool isForceAttacking() const { return m_isForceAttacking; }
	Bool isAllowsPitch() const { return m_data->m_isAllowsPitch; }
	Real getFirePitch() const { return m_data->m_firePitch; }
	Real getMinPitch() const { return m_data->m_minPitch; }
	Real getGroundUnitPitch() const { return m_data->m_groundUnitPitch; }
	Real getTurretFireAngleSweepForWeaponSlot(WeaponSlotType slot) const { return m_data->m_turretFireAngleSweep[slot]; }
	Real getTurretSweepSpeedModifierForWeaponSlot(WeaponSlotType slot) const { return m_data->m_turretSweepSpeedModifier[slot]; }
	Bool friend_getPositiveSweep() const { return m_positiveSweep; }
	void friend_setPositiveSweep(Bool b) { m_positiveSweep = b; }
	Bool friend_getTargetWasSetByIdleMood() const { return m_targetWasSetByIdleMood; }
	Team *friend_getVictimInitialTeam() const { return m_victimInitialTeam; }
	Bool friend_isAnyWeaponInRangeOf(Object *victim)
	{
		return reinterpret_cast<BfmeFourSlotOwner *>(this)->bfmeAnyAccepts(reinterpret_cast<int>(victim));
	}

	Bool friend_isSweepEnabled() const;
	Bool friend_turnTowardsAngle(Real desiredAngle, Real rateModifier, Real relThresh);
	Bool friend_turnTowardsPitch(Real pitch, Real rateModifier);
	void setTurretTargetObject(Object *victim, Bool forceAttacking);

private:
	unsigned char m_pad00[0x08];
	const TurretAIData *m_data;	// +0x08
	unsigned char m_pad0c[0x10 - 0x0c];
	Object *m_owner;	// +0x10
	unsigned char m_pad14[0x18 - 0x14];
	Real m_angle;	// +0x18
	unsigned char m_pad1c[0x90 - 0x1c];
	UnsignedInt m_enableSweepUntil;	// +0x90
	Team *m_victimInitialTeam;	// +0x94
	unsigned char m_pad98[0xa6 - 0x98];
	Bool m_positiveSweep;	// +0xa6
	unsigned char m_pada7[0xaa - 0xa7];
	Bool m_isForceAttacking;	// +0xaa
	Bool m_targetWasSetByIdleMood;	// +0xab
};

class TurretStateMachine
{
public:
	TurretAI *getTurretAI() const { return m_turretAI; }

private:
	unsigned char m_pad00[0x44];
	TurretAI *m_turretAI;	// +0x44
};

class TurretAIAimTurretState
{
public:
	virtual StateReturnType update();

protected:
	TurretAI *getTurretAI() { return m_machine->getTurretAI(); }

	// 0x0018E210 clears and sets the object's TURRET_ANGLE model conditions.
	void setTurretAngleConditions(Object *obj, Real angle)
	{
		typedef void (TurretAIAimTurretState::*View)(Object *, Real);
		union
		{
			void (__stdcall *function)(Object *, float);
			View member;
		} view;
		view.function = &Rva0018E210Owner::apply;
		(this->*view.member)(obj, angle);
	}

private:
	unsigned char m_pad04[0x1c - 4];
	TurretStateMachine *m_machine;	// +0x1c
};

// Same body as in TurretAI.cpp.
Bool TurretAI::friend_isSweepEnabled() const
{
	if (m_enableSweepUntil != 0 && m_enableSweepUntil > TheGameLogic->getFrame())
		return true;

	return false;
}

// ?update@TurretAIAimTurretState@@UAE?AW4StateReturnType@@XZ
StateReturnType TurretAIAimTurretState::update()
{
	TurretAI *turret = getTurretAI();
	Object *obj = turret->getOwner();
	AIUpdateInterface *ai = obj->getAI();
	if (!ai)
		return STATE_FAILURE;

	Object *enemy;
	AIUpdateInterface *enemyAI = 0;
	Coord3D enemyPosition;
	Bool preventing = false;
	TurretTargetType targetType = reinterpret_cast<const BFMETurretTargetAccessor *>(turret)->friend_getTurretTarget(enemy, enemyPosition);
	Object *enemyForDistanceCheckOnly = enemy;

	Bool nothingInRange = false;
	switch (targetType)
	{
		case TARGET_NONE:
			return STATE_FAILURE;

		case TARGET_OBJECT:
		{
			Bool isPrimaryEnemy = (enemy && enemy == ai->getGoalObject());
			Bool ableToAttackTarget = obj->isAbleToAttack();
			if (ableToAttackTarget)
			{
				CanAttackResult result = obj->getAbleToAttackSpecificObject(
					turret->isForceAttacking() ? ATTACK_CONTINUED_TARGET_FORCED : ATTACK_CONTINUED_TARGET,
					enemy, ai->getLastCommandSource());
				ableToAttackTarget = result == ATTACKRESULT_POSSIBLE || result == ATTACKRESULT_POSSIBLE_AFTER_MOVING;
			}

			nothingInRange = !turret->friend_isAnyWeaponInRangeOf(enemy);
			if (enemy == 0 || !ableToAttackTarget ||
				(!isPrimaryEnemy && nothingInRange) ||
				enemy->getTeam() != turret->friend_getVictimInitialTeam())
			{
				if (turret->friend_getTargetWasSetByIdleMood())
					turret->setTurretTargetObject(0, false);
				return STATE_FAILURE;
			}

			if (enemy->isKindOf(KINDOF_BRIDGE))
			{
				TBridgeAttackInfo info;
				TheTerrainLogic->getBridgeAttackPoints(enemy, &info);
				Real distSqr = obj->getBoundaryDistanceSquared3D(obj->getPosition(), &info.attackPoint1);
				if (distSqr > obj->getBoundaryDistanceSquared3D(obj->getPosition(), &info.attackPoint2))
					enemyPosition = info.attackPoint2;
				else
					enemyPosition = info.attackPoint1;
			}
			else
			{
				enemyPosition = *enemy->getPosition();
			}

			enemyAI = enemy ? enemy->getAI() : 0;
			if (enemyAI)
				enemyAI->addTargeter(obj->getID(), true);

			preventing = enemyAI && enemyAI->isTemporarilyPreventingAimSuccess();
			enemy = 0;
			break;
		}

		case TARGET_POSITION:
			break;
	}

	WeaponSlotType slot;
	const Weapon *curWeapon = obj->getCurrentWeapon(&slot);
	if (!curWeapon)
		return STATE_FAILURE;

	Real turnSpeedModifier = 1.0f;
	Real relAngle = obj->bfmeRelativeAngleTo(&enemyPosition);
	setTurretAngleConditions(obj, relAngle);

	Real aimAngle = relAngle;
	Real sweep = turret->getTurretFireAngleSweepForWeaponSlot(slot);
	if (sweep > 0.0f && turret->friend_isSweepEnabled())
	{
		
		if (turret->friend_getPositiveSweep())
			aimAngle += sweep;
		else
			aimAngle -= sweep;

		turnSpeedModifier = turret->getTurretSweepSpeedModifierForWeaponSlot(slot);
	}

	const Real REL_THRESH = 0.035f;
	Bool turnAlignedToNemesis = turret->friend_turnTowardsAngle(aimAngle, turnSpeedModifier, REL_THRESH);

	if (sweep > 0.0f)
	{
		if (turnAlignedToNemesis)
			turret->friend_setPositiveSweep(!turret->friend_getPositiveSweep());

		Real angleDiff = normalizeAngle(relAngle - turret->getTurretAngle());
		turnAlignedToNemesis = (fabsf(angleDiff) < sweep);
	}

	Bool pitchAlignedToNemesis = true;
	if (turret->isAllowsPitch())
	{
		Real desiredPitch = 0;
		if (turret->getFirePitch() > 0)
		{
			desiredPitch = turret->getFirePitch();
		}
		else
		{
			BfmeVec3DG v = reinterpret_cast<const Gen_00148990 *>(obj)->bfmeDelta(
				static_cast<const BfmeVec3DG *>(&enemyPosition));
			v.z -= obj->getGeometryInfo().getMaxHeightAbovePosition() / 2;

			Real actualPitch = ASin(v.z / v.length());
			desiredPitch = actualPitch;
			if (desiredPitch < turret->getMinPitch())
				desiredPitch = turret->getMinPitch();
			if (turret->getGroundUnitPitch() > 0)
			{
				Bool adjust = false;
				if (!enemy)
					adjust = true;
				if (enemy && enemy->isKindOf(KINDOF_IMMOBILE))
					adjust = true;
				if (enemyAI && enemyAI->isDoingGroundMovement())
					adjust = true;
				if (adjust)
				{
					Real range = curWeapon->getAttackRangeToPos(obj, &enemyPosition);
					Real dist = v.length();
					if (range < 1)
						range = 1;
					Real groundPitch = turret->getGroundUnitPitch() * (dist / range);
					desiredPitch = actualPitch + groundPitch;
					if (desiredPitch < turret->getMinPitch())
						desiredPitch = turret->getMinPitch();
				}
			}
		}

		pitchAlignedToNemesis = turret->friend_turnTowardsPitch(desiredPitch, 1.0f);
	}

	if (turnAlignedToNemesis && pitchAlignedToNemesis &&
		((enemyForDistanceCheckOnly && curWeapon->isWithinAttackRange(obj, enemyForDistanceCheckOnly, 0)) ||
		 (!enemyForDistanceCheckOnly && curWeapon->isWithinAttackRange(obj, &enemyPosition, 0))))
	{
		if (preventing || nothingInRange)
			return STATE_CONTINUE;
		return STATE_SUCCESS;
	}

	return STATE_CONTINUE;
}
