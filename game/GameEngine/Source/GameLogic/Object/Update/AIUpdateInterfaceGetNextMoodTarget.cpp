// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// AIUpdateInterface::getNextMoodTarget, retail 0x00279A50, 1760 bytes.
//
// Picks the target an object attacks on its own: a target forced on it, its
// team's victim, the one that damaged it last, its nemesis, or the closest
// enemy in vision range. The mood matrix, the AI module's auto-acquire bits,
// stealth and the container can all forbid it.
//
// Zero Hour's method with BFME's additions. The statement order follows the
// Open BFME 2 twin (AIUpdateInterfaceGetNextMoodTarget.cpp). BFME 1 differs:
// it has no stance test, the attack test on the last attacker is absent, a
// container without a contain module does not forbid the search, and the
// distance to the nemesis is measured with the shared getDistanceSquared body.

#include "../../../../Include/Common/ScalarTypes.h"
#include <math.h>

enum KindOfType
{
	KINDOF_0E = 0x0E,
	KINDOF_3A = 0x3A,
	KINDOF_HORDE = 0x6C
};
enum { AI_NORMAL = 0 };
enum { PLAYER_HUMAN = 0, PLAYER_COMPUTER = 1 };
enum WeaponSlotType;
class Player;
class Weapon;
class Object;
class Team;
class AttackPriorityInfo;
class PartitionFilter;
class AIUpdateInterface;
class BfmeSpotCN;
class BfmeOutOfWeaponRangeObject;


// class-gate: allow Coord3D length() is a member retail calls here and the canonical struct has no methods
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

template <int N> class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]);
};
template <> class VirtualSlots<0>
{
};

class WordBitTest000D2F40
{
public:
	Bool test(UnsignedInt bit) const;
	UnsignedInt m_words[10];
};

namespace _STL
{
template <unsigned int N> class bitset
{
public:
	bool _Unchecked_test(unsigned int bit) const;
	unsigned int m_words[(N + 31) / 32];
};
}

class ContainRiderView : public VirtualSlots<56>
{
public:
	virtual Bool slot56();
};

struct ContainStatusView
{
	ContainStatusView();
	UnsignedInt m_words[3];
};

class ContainView26 : public VirtualSlots<26>
{
public:
	virtual ContainRiderView *slot26();
};
class ContainView41 : public ContainView26
{
public:
	virtual void c27(); virtual void c28(); virtual void c29(); virtual void c30(); virtual void c31();
	virtual void c32(); virtual void c33(); virtual void c34(); virtual void c35(); virtual void c36();
	virtual void c37(); virtual void c38();
	virtual ContainStatusView slot39(const Object *passenger);
	virtual void c40();
	virtual Bool slot41();
};

struct DamageInfoView
{
	unsigned char m_pad00[8];
	Int m_sourceID;
};
class BodyModuleView : public VirtualSlots<15>
{
public:
	virtual const DamageInfoView *getLastDamageInfo() const;
};

struct PlayerView
{
	unsigned char m_pad00[0x2C];
	Int getPlayerType() const { return m_playerType; }
	Int m_playerType;
};

struct TeamPrototypeView
{
	unsigned char m_pad000[0x1C2];
	Bool getAttackCommonTarget() const { return m_attackCommonTarget; }
	Bool m_attackCommonTarget;
};
class Team
{
public:
	Object *getTeamTargetObject();
	unsigned char m_pad00[4];
	const TeamPrototypeView *getPrototype() const { return m_proto; }
	TeamPrototypeView *m_proto;
};

class Weapon
{
public:
	Bool isWithinAttackRange(const Object *source, const Object *target, Int flags) const;
};

class WeaponSetFlags { public: UnsignedInt m_bits; };

class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;
};

class Object : public Thing
{
public:
	Bool testStatus(Int bit) const;
	Player *getControllingPlayer() const;
	Bool isStealthedAndUndetected(const Player *viewer) const;
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	Real getDistanceSquared(const Object *other) const;
	Object *bfmePostClosest(const Object *owner, Bool add);
	Bool isAbleToAttack() const;
	const WeaponSetFlags &getWeaponSetFlags() const;

	Int getPlayerType() const { return ((const PlayerView *)getControllingPlayer())->getPlayerType(); }
	Bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; }
	Bool isDestroyed() const { return (m_privateStatus & 8) != 0; }
	UnsignedInt getStatus98() const { return m_status98; }
	Real getBoundingRadius() const { return m_boundingRadius; }
	const Coord3D *getPosition() const { return &m_position; }

	unsigned char m_pad000[0x38];
	Coord3D m_position;							// +0x38
	unsigned char m_pad044[0x90 - 0x44];
	UnsignedInt m_status90;						// +0x90
	unsigned char m_pad094[0x98 - 0x94];
	UnsignedInt m_status98;						// +0x98
	unsigned char m_pad09C[0xBC - 0x9C];
	Real m_boundingRadius;						// +0xBC
	unsigned char m_pad0C0[0x110 - 0xC0];
	WordBitTest000D2F40 m_modelConditions;		// +0x110
	unsigned char m_pad138[0x1FC - 0x138];
	ContainView41 *m_contain;					// +0x1FC
	BodyModuleView *m_body;						// +0x200
	AIUpdateInterface *m_ai;					// +0x204
	unsigned char m_pad208[0x214 - 0x208];
	Object *m_containedBy;						// +0x214
	unsigned char m_pad218[0x23C - 0x218];
	Team *m_team;								// +0x23C
	unsigned char m_pad240[0x344 - 0x240];
	unsigned char m_privateStatus;				// +0x344
};

class Rva001BE3D0 { public: Int call(); };
class Gen_0016E370 { public: Real bfmeDistanceSquared(const BfmeSpotCN *spot) const; };
// getMoodMatrixValue's retail body, 0x00279780 through ILT 0x0001BB3F, is matched as bfmeStateFlags.
class BfmeObjectAI { public: Int bfmeStateValue(); UnsignedInt bfmeStateFlags(); };
Bool rva0014ca60(BfmeOutOfWeaponRangeObject *object, BfmeOutOfWeaponRangeObject *target);

class GameLogic
{
public:
	Object *findObjectByID(Int id);
	UnsignedInt getFrame() const { return m_frame; }
	unsigned char m_pad00[0x3C];
	UnsignedInt m_frame;
};
extern GameLogic *TheGameLogic;

struct TAiData
{
	unsigned char m_pad00[0x67];
	Bool m_attackUsesLineOfSight;
	Bool m_attackIgnoreInsignificantBuildings;
};
class AI
{
public:
	static Real getAdjustedVisionRangeForObject(const Object *object, Int flags);
	Object *findClosestEnemy(const Object *me, Real range, UnsignedInt qualifiers, const AttackPriorityInfo *info, PartitionFilter *optionalFilter);
	const TAiData *getAiData() const { return m_aiData; }
	unsigned char m_pad00[0x14];
	TAiData *m_aiData;
};
extern AI *TheAI;

class GlobalData;
extern GlobalData *TheWritableGlobalData;
struct GlobalDataView { unsigned char m_pad000[0xEC8]; Bool m_flagEC8; };

class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;
class TerrainLogicView : public VirtualSlots<6>
{
public:
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal = 0) const;
};
class View;
extern View *TheTacticalView;
class TacticalViewView : public VirtualSlots<12>
{
public:
	virtual void drawCircle(const Coord3D *center, Real radius, UnsignedInt color, Int width = 0);
};

Int GetGameLogicRandomValue(Int lo, Int hi, char *file, Int line);

extern "C" void *__identifier("??_7Rva0026FA60FunctorValueWrapper@@6B@")[];
extern "C" void *bfmeVftPartitionFilter[];
#pragma comment(linker, "/alternatename:_bfmeVftPartitionFilter=??_7PartitionFilter@@6B@")

// The partition filter only a human player's units search with.
class Rva0026FA60Filter
{
public:
	Rva0026FA60Filter(const Object *object) 
	{
		m_next = 0;
		m_vtable = __identifier("??_7Rva0026FA60FunctorValueWrapper@@6B@");
		m_object = object;
	}
	~Rva0026FA60Filter() { m_vtable = bfmeVftPartitionFilter; }

private:
	void *m_vtable;
	PartitionFilter *m_next;
	const Object *m_object;
};

struct AIUpdateModuleData
{
	unsigned char m_pad00[0x1C];
	Int m_moodAttackCheckRate;					// +0x1C
	UnsignedInt m_autoAcquireEnemiesWhenIdle;	// +0x20
	unsigned char m_pad24[0x29 - 0x24];
	Bool m_flag29;								// +0x29
	unsigned char m_pad2A[0x2C - 0x2A];
	Real m_range2C;								// +0x2C
};

class IdleBlockerView : public VirtualSlots<8>
{
public:
	virtual Bool slot08();
	virtual Int slot09();
};

class AIUpdateSlots79 : public VirtualSlots<79>
{
public:
	virtual IdleBlockerView *slot79();
};

class AIUpdateInterface : public VirtualSlots<97>
{
public:
	virtual Bool isAttacking() const;			// slot 97
	Object *getNextMoodTarget(Bool calledByAI, Bool calledDuringIdle);
	Int getAttitude() const { return ((BfmeObjectAI *)this)->bfmeStateValue(); }
	Object *getObject() const { return m_object; }
	const AIUpdateModuleData *getAIUpdateModuleData() const { return m_moduleData; }
	const AttackPriorityInfo *getAttackInfo() const { return m_attackInfo; }

	const AIUpdateModuleData *m_moduleData;		// +0x04
	Object *m_object;							// +0x08
	unsigned char m_pad00C[0x34 - 0x0C];
	Int m_34;									// +0x34
	unsigned char m_pad038[0x70 - 0x38];
	const AttackPriorityInfo *m_attackInfo;		// +0x70
	unsigned char m_pad074[0x1A4 - 0x74];
	Int m_forcedTargetID;						// +0x1A4
	unsigned char m_pad1A8[0x1FC - 0x1A8];
	UnsignedInt m_nextMoodCheckTime;			// +0x1FC
	unsigned char m_pad200[0x32A - 0x200];
	Bool m_randomlyOffsetMoodCheck;				// +0x32A
	unsigned char m_pad32B[0x33A - 0x32B];
	Bool m_retaliate;							// +0x33A
};

// The body of the matched row 0x000B6CA0: with it visible the compiler knows the
// call does not keep the vector's address.
__declspec(noinline) inline Real Coord3D::length() const { return (Real)sqrt(x * x + y * y + z * z); }

static __forceinline Bool canReach(Object *object, Object *target)
{
	return rva0014ca60((BfmeOutOfWeaponRangeObject *)object, (BfmeOutOfWeaponRangeObject *)target);
}

Object *AIUpdateInterface::getNextMoodTarget(Bool calledByAI, Bool calledDuringIdle)
{
	Object *obj = getObject();
	if (obj->isEffectivelyDead())
		return 0;
	if (obj->isDestroyed())
		return 0;
	if (obj->getStatus98() & 0x20)
		return 0;
	if (obj->m_ai && obj->m_ai->m_34)
		return 0;
	if (obj->m_status90 & 0x800000)
		return 0;
	if (obj->testStatus(0x25))
		return 0;
	if (obj->testStatus(0x49))
		return 0;
	if (obj->m_modelConditions.test(0xCF) || obj->m_modelConditions.test(0x12C))
		return 0;

	Bool humanControlled = obj->testStatus(0x43) || obj->getPlayerType() == PLAYER_HUMAN;

	if (obj->isKindOf(KINDOF_0E))
	{
		IdleBlockerView *view = ((AIUpdateSlots79 *)this)->slot79();
		if (view && (view->slot09() != -1 || view->slot08()))
			return 0;
	}

	if (m_forcedTargetID)
	{
		Object *forced = TheGameLogic->findObjectByID(m_forcedTargetID);
		if (forced && !forced->isEffectivelyDead() && !forced->testStatus(0x31))
			return forced;
		m_forcedTargetID = 0;
	}

	const AIUpdateModuleData *data = getAIUpdateModuleData();
	if (calledDuringIdle && !(data->m_autoAcquireEnemiesWhenIdle & 1))
		return 0;
	if (isAttacking() && (data->m_autoAcquireEnemiesWhenIdle & 8))
		return 0;

	if (obj->m_containedBy && !data->m_flag29 && !obj->testStatus(0x24))
	{
		ContainView41 *contain = obj->m_contain;
		if (contain && !contain->slot41())
			return 0;
	}

	if (calledDuringIdle && obj->isStealthedAndUndetected(0) && !(getAIUpdateModuleData()->m_autoAcquireEnemiesWhenIdle & 2))
	{
		Object *container = obj->m_containedBy;
		if (!container)
			return 0;
		if (!((const _STL::bitset<116> &)container->m_contain->slot39(obj))._Unchecked_test(1))
			return 0;
	}

	if (obj->testStatus(0x10))
		return 0;

	UnsignedInt now = TheGameLogic->getFrame();
	if (calledByAI)
	{
		Team *team = obj->m_team;
		if (team && team->getPrototype()->getAttackCommonTarget())
		{
			Object *teamVictim = team->getTeamTargetObject();
			if (teamVictim && getAttitude() >= AI_NORMAL)
				return teamVictim;
		}
		if (now < m_nextMoodCheckTime)
			return 0;
		Int checkRate = data->m_moodAttackCheckRate;
		m_nextMoodCheckTime = now + checkRate;
		if (m_randomlyOffsetMoodCheck)
		{
			Int halfRate = checkRate >> 1;
			m_nextMoodCheckTime += GetGameLogicRandomValue(-halfRate, halfRate, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate.cpp", 7527);
			m_randomlyOffsetMoodCheck = false;
		}
	}

	Real rangeToFindWithin = AI::getAdjustedVisionRangeForObject(obj, 3);
	if (rangeToFindWithin <= 0.0f)
		return 0;
	if (obj->m_containedBy)
		rangeToFindWithin = obj->m_containedBy->getBoundingRadius() + rangeToFindWithin;

	UnsignedInt moodMatrixVal = ((BfmeObjectAI *)this)->bfmeStateFlags();
	if ((moodMatrixVal & 2) && (moodMatrixVal & 0x200))
	{
		BodyModuleView *body = obj->m_body;
		if (!body)
			return 0;
		return TheGameLogic->findObjectByID(body->getLastDamageInfo()->m_sourceID);
	}
	if (moodMatrixVal & 0x2000)
		return 0;

	if (obj->isKindOf(KINDOF_HORDE) && obj->testStatus(0x39))
	{
		ContainView41 *contain = obj->m_contain;
		if (contain)
		{
			ContainRiderView *rider = contain->slot26();
			if (rider && !rider->slot56())
				return 0;
		}
	}

	const TAiData *ai = TheAI->getAiData();
	UnsignedInt flags = 2;
	if (ai->m_attackUsesLineOfSight && obj->isKindOf(KINDOF_3A))
		flags = 3;
	if (ai->m_attackIgnoreInsignificantBuildings)
		flags |= 4;
	if (data->m_autoAcquireEnemiesWhenIdle & 0x10)
		flags |= 8;
	if (calledByAI && obj->getControllingPlayer() && obj->getPlayerType() == PLAYER_HUMAN)
		flags |= 0x20;
	flags |= 0x40;
	if (humanControlled)
		flags |= 0x10;
	if (obj->getPlayerType() == PLAYER_COMPUTER)
		flags |= 0x80;

	Object *target = 0;
	if (m_retaliate && calledByAI && calledDuringIdle)
	{
		BodyModuleView *body = obj->m_body;
		if (body)
		{
			const DamageInfoView *info = body->getLastDamageInfo();
			if (info)
			{
				Weapon *weapon = obj->getCurrentWeapon(0);
				Object *attacker = TheGameLogic->findObjectByID(info->m_sourceID);
				if (attacker && weapon)
				{
					if (obj->getDistanceSquared(attacker) < 1.0f)
					{
						m_retaliate = false;
						target = attacker;
					}
					if (weapon->isWithinAttackRange(obj, attacker, 0))
						target = attacker;
				}
			}
		}
	}

	if (!target)
	{
		Object *nemesis = TheGameLogic->findObjectByID(((Rva001BE3D0 *)obj)->call());
		target = nemesis ? nemesis->bfmePostClosest(obj, true) : 0;
		if (target)
		{
			if (((Gen_0016E370 *)target)->bfmeDistanceSquared((const BfmeSpotCN *)obj) > rangeToFindWithin * rangeToFindWithin)
				target = 0;
		}
	}

	if (!target)
	{
		if (((GlobalDataView *)TheWritableGlobalData)->m_flagEC8)
		{
			Coord3D pos;
			pos.x = obj->getPosition()->x;
			pos.y = obj->getPosition()->y;
			pos.z = obj->getPosition()->z;
			pos.z = ((TerrainLogicView *)TheTerrainLogic)->getGroundHeight(pos.x, pos.y);
			((TacticalViewView *)TheTacticalView)->drawCircle(&pos, rangeToFindWithin, 0xFF00FF00);
		}
		Rva0026FA60Filter filter(obj);
		target = TheAI->findClosestEnemy(obj, rangeToFindWithin, flags, getAttackInfo(),
			obj->getPlayerType() == PLAYER_HUMAN ? (PartitionFilter *)&filter : 0);
	}

	if (target)
	{
		if (!obj->isKindOf(KINDOF_HORDE) && target->isKindOf(KINDOF_HORDE))
			target = target->bfmePostClosest(obj, false);
	}
	if (calledByAI && humanControlled && target && !canReach(obj, target))
		return 0;
	if (!obj->isAbleToAttack())
		return 0;
	if (target)
	{
		if (obj->getWeaponSetFlags().m_bits & 0x80)
		{
			if (!canReach(obj, target))
			{
				Real maxRange = data->m_range2C;
				if (maxRange > 0.0f)
				{
					Coord3D delta;
					delta.x = target->getPosition()->x;
					delta.y = target->getPosition()->y;
					delta.z = target->getPosition()->z;
					delta.x -= obj->getPosition()->x;
					delta.y -= obj->getPosition()->y;
					delta.z -= obj->getPosition()->z;
					if (delta.length() > maxRange)
						return 0;
				}
			}
		}
		if (obj->isKindOf(KINDOF_HORDE) && target->m_containedBy)
		{
			Object *horde = target->m_containedBy;
			if (horde->isKindOf(KINDOF_HORDE))
				target = horde;
		}
	}
	return target;
}
