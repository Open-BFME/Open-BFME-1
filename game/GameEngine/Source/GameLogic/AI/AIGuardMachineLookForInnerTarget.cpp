// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source /Igame/GameEngine/Include /Igame/Libraries/Include
// stlport
// AIGuardMachine::lookForInnerTarget, retail 0x0015D530, 2,514 bytes. Zero Hour's
// version (GameLogic/AI/AIGuard.cpp) extended by BFME: it skips open gates, falls
// back to the gates its own filter collected, guards a boxed area as well and
// answers with the horde of the found member.

#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include <vector>
#include <bitset>

#include "Common/ScalarTypes.h"
#include "Common/ScalarTypes/Source/TeamID.h"
#include "Common/NameKeyType.h"

#define NULL 0

#include "Lib/Coord3D.h"
#define BFME_HAVE_COORD3D

#include "Common/Enums/KindOfType.h"
#include "Common/Enums/Relationship.h"
#include "Common/Enums/WeaponSlotType.h"
#include "Common/Enums/IterOrderType.h"
#include "Common/Enums/GuardMode.h"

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

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))

__forceinline Real sqr(Real x) { return x * x; }

struct ICoord3D
{
	void set(Int ax, Int ay, Int az)
	{
		x = ax;
		y = ay;
		z = az;
	}

	Int x, y, z;
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class Team;
class Player;
class AIUpdateInterface;
class Weapon;
class Module;

// The template chain: retail expands the first null tests and calls
// Overridable::getFinalOverride for the rest.
class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *m_vftable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	__forceinline UnsignedInt isKindOf(KindOfType t) const { return m_kindof[t >> 5] & (1U << (t & 31)); }

private:
	UnsignedByte m_unmodelled08[0xc8 - 0x08];
	UnsignedInt m_kindof[6];							///< +0xC8
};

#define THING_TU_MEMBERS \
	Bool isKindOf(KindOfType t) const; \
	__forceinline const ThingTemplate *getTemplate() const \
	{ \
		if (!m_template) \
			return 0; \
		return (const ThingTemplate *)((const Overridable *)m_template)->getFinalOverride(); \
	} \
	const Coord3D *getPosition() const { return &m_cachedPos; }
#define OBJECT_TU_MEMBERS \
	Int getID() const { return m_id; } \
	Team *getTeam() const { return m_team; } \
	AIUpdateInterface *getAI() const { return m_ai; } \
	Bool isAbleToAttack() const; \
	Int getLayer() const; \
	Weapon *getCurrentWeapon(WeaponSlotType *slot); \
	Module *findModule(NameKeyType key) const; \
	Relationship getRelationship(const Object *that) const; \
	Object *bfmePostClosest(const Object *that, Bool flag);
#include "GameLogic/Object/object.h"

// WeaponTemplate's byte at +0x4ED, read out of line.
class Rva001E1770ByteField
{
public:
	unsigned char get() const;
};

class Weapon
{
public:
	Rva001E1770ByteField *getTemplate() const { return m_template; }

private:
	void *m_vftable;
	Rva001E1770ByteField *m_template;
};

class UpdateModule
{
public:
	virtual void updateSlot0();
	virtual void updateSlot1();
	virtual void updateSlot2();
	virtual void updateSlot3();
	virtual void updateSlot4();
	virtual void updateSlot5();
	virtual Bool updateSlot6();
};

class Module
{
public:
	virtual void moduleSlot();
};

class GateOpenAndCloseBehavior : public UpdateModule, public Module { };

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

struct BfmePt951;
class BfmeGap951
{
public:
	float bfmeGapB951(const BfmePt951 *other) const;
};

class StateMachine
{
public:
	Object *getGoalObject();
};

class AIUpdateInterface
{
public:
	StateMachine *getStateMachine() const { return m_stateMachine; }
	Int getInt70() const { return m_int70; }

private:
	UnsignedByte m_unmodelled00[0x30];
	StateMachine *m_stateMachine;					///< +0x30
	UnsignedByte m_unmodelled34[0x3c];
	Int m_int70;										///< +0x70
};

struct TeamTemplateInfoView
{
	UnsignedByte m_unmodelled000[0x1c2];
	Bool m_attackCommonTarget;
};

class TeamPrototype
{
public:
	const TeamTemplateInfoView *getTemplateInfo() const { return (const TeamTemplateInfoView *)this; }
};

class Team
{
public:
	const TeamPrototype *getPrototype() const { return m_proto; }
	Object *getTeamTargetObject();
	void getPosition(Coord3D *position);

private:
	void *m_vptr;
	TeamPrototype *m_proto;
};

class GameLogic
{
public:
	Object *findObjectByID(Int id);
	UnsignedInt getFrame() const { return m_frame; }

private:
	UnsignedByte m_unmodelled000[0x3c];
	UnsignedInt m_frame;								///< +0x3C
};

class TeamFactory
{
public:
	Team *findTeamByID(TeamID id);
};

struct TAiData
{
	UnsignedByte m_unmodelled00[0x40];
	UnsignedInt getRate() const { return m_guardEnemyScanRate; }
	UnsignedInt m_guardEnemyScanRate;					///< +0x40
};

class Pathfinder
{
public:
	Bool bfmeGroundCellThreshold(const Coord3D *worldPosition, Bool requireClearType);
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }
	const TAiData *getAiData() const { return m_aiData; }

private:
	UnsignedByte m_unmodelled00[0x0c];
	Pathfinder *m_pathfinder;							///< +0x0C
	UnsignedByte m_unmodelled10[0x04];
	TAiData *m_aiData;									///< +0x14
};

class PolygonTrigger
{
public:
	Real getRadius() const;
	void getCenterPoint(Coord3D *pOutCenter) const;
	Bool pointInTrigger(ICoord3D &point) const;
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };

	BitFlags() {}
	BitFlags(BogusInitType k, Int idx1) { m_bits.set(idx1); }
	void set(Int i) { m_bits.set(i); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<192> KindOfMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;

class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *link(PartitionFilter *next);

	PartitionFilter *m_next;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	enum RelationshipAllowTypes
	{
		ALLOW_ALLIES = (1 << ALLIES),
		ALLOW_ENEMIES = (1 << ENEMIES),
		ALLOW_NEUTRAL = (1 << NEUTRAL)
	};
	PartitionFilterRelationship(const Object *obj, Int flags, Bool match)
		: m_obj(obj), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;

	const Object *m_obj;
	Int m_flags;
	Bool m_match;
};

class PartitionFilterSameMapStatus : public PartitionFilter
{
public:
	PartitionFilterSameMapStatus(const Object *obj) : m_obj(obj) {}
	
	protected: virtual bool Allow(const Object &) const;
	public:

	const Object *m_obj;
};

class PartitionFilterPolygonTrigger : public PartitionFilter
{
public:
	PartitionFilterPolygonTrigger(const PolygonTrigger *trigger) : m_trigger(trigger) {}
	virtual bool Allow(const Object &) const;

	const PolygonTrigger *m_trigger;
};

// Retail 0x01095FBC is already recorded as ?g_target_0015B910@@3HA
// (dir32_addresses.csv); this private filter spelling was the debt. Same repair
// as the root filter in DrawableTiming0041E9E0.cpp: novtable suppresses the
// private table, the ctor stores the recorded address.
// retired debt: ??_7PartitionFilterIsFlying@@6B@ replaced with ?g_target_0015B910@@3HA
extern "C" int __identifier("?g_target_0015B910@@3HA");
class __declspec(novtable) PartitionFilterIsFlying : public PartitionFilter
{
public:
	PartitionFilterIsFlying() { *(volatile void **)this = (void *)&__identifier("?g_target_0015B910@@3HA"); }
	virtual bool Allow(const Object &) const;
};

// Retail 0x010956C4, recorded as ?g_010956C4@@3PAPBXA (data_rows.csv).
extern "C" void *__identifier("?g_010956C4@@3PAPBXA")[];
class __declspec(novtable) PartitionFilter010956C4 : public PartitionFilter
{
public:
	PartitionFilter010956C4(Int kind, const Object *obj, Int source)
	{
		*(volatile void **)this = (void *)__identifier("?g_010956C4@@3PAPBXA");
		m_obj = obj;
		m_kind = kind;
		m_source = source;
	}
	virtual bool Allow(const Object &) const;

	const Object *m_obj;
	Int m_kind;
	Int m_source;
};

class PartitionFilterRejectBuildings : public PartitionFilter
{
public:
	PartitionFilterRejectBuildings(const Object *obj);
	
	protected: virtual bool Allow(const Object &) const;
	public:

	const Object *m_obj;
	Bool m_acquireEnemies;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf(const KindOfMaskType &mustBeSet,
		const KindOfMaskType &mustBeClear) throw();
	virtual bool Allow(const Object &) const;

	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

// Retail vftable 0x01095FCC: a position and the object that looks from it.
extern "C" void *__identifier("??_7Rva0015B940VptrZeroObject@@6B@")[];
class __declspec(novtable) PartitionFilter01095FCC : public PartitionFilter
{
public:
	PartitionFilter01095FCC(const Coord3D *pos, const Object *obj)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva0015B940VptrZeroObject@@6B@");
		m_pos = pos;
		m_obj = obj;
	}
	virtual bool Allow(const Object &) const;

	const Coord3D *m_pos;
	const Object *m_obj;
};

// Retail vftable 0x0109608C, recorded as ?R2Data0109608C@@3HA. The filter
// collects the object ids it sees; its destructor is the body at 0x0015C4B0.
extern int R2Data0109608C;
class __declspec(novtable) Gen_dtor_0015c540_base : public PartitionFilter
{
public:
	Gen_dtor_0015c540_base() { *(volatile void **)this = (void *)&R2Data0109608C; }
};
class __declspec(novtable) Gen_dtor_0015c540 : public Gen_dtor_0015c540_base
{
public:
	Gen_dtor_0015c540() {}
	virtual ~Gen_dtor_0015c540();
	virtual bool Allow(const Object &) const;

	_STL::vector<Int> m_ids;
};

struct IterEntry0015D530
{
	Object *object;
	UnsignedInt word04;
};
// Splits the block without leaving code: the arms are equal, so the compiler
// merges them and drops the test, but only after registers are assigned.
#define SPLIT_BLOCK(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

struct IterData0015D530
{
	_STL::vector<IterEntry0015D530> entries;
	IterEntry0015D530 *current;
	Int references;
};

struct Rva0025ED50WideResult
{
	IterData0015D530 *value;

	Rva0025ED50WideResult();
	Rva0025ED50WideResult(const Rva0025ED50WideResult &);
	__forceinline ~Rva0025ED50WideResult()
	{
		if (--value->references == 0)
			delete value;
	}

	__forceinline Object *next()
	{
		if (value->current == value->entries.end())
			return 0;
		return (value->current++)->object;
	}
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *pos, Real maxDist,
		Int dc, PartitionFilter *filters);
	Rva0025ED50WideResult iterate(const Coord3D *pos, Real maxDist,
		IterOrderType order, PartitionFilter *filters, Bool flag);
};

extern GameLogic *TheGameLogic;
extern TeamFactory *TheTeamFactory;
extern AI *TheAI;
extern PartitionManager *ThePartitionManager;
extern NameKeyGenerator *TheNameKeyGenerator;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIGuard.h
// BFME offsets as in AIGuard_getGuardScanPos.cpp.
class AIGuardMachine
{
public:
	static Real _bfme_getStdGuardRange(const Object *object);
	void getGuardScanPos(Coord3D *scanPosition);
	Bool lookForInnerTarget(void);

	Object *getOwner() const { return m_owner; }
	Object *findTargetToGuardByID() { return TheGameLogic->findObjectByID(m_targetToGuard); }
	Team *findTeamToGuardByID() { return TheTeamFactory->findTeamByID(m_teamToGuard); }
	const Coord3D *getPositionToGuard() const { return &m_positionToGuard; }
	const PolygonTrigger *getAreaToGuard() const { return m_areaToGuard; }
	GuardMode getGuardMode() const { return m_guardMode; }
	void setNemesisID(Int id) { m_nemesisToAttack = id; }

protected:
	UnsignedByte m_unmodelled00[0x10];
	Object *m_owner;									///< +0x10 StateMachine owner
	UnsignedByte m_unmodelled14[0x30];
	Int m_targetToGuard;								///< +0x44
	TeamID m_teamToGuard;								///< +0x48
	const PolygonTrigger *m_areaToGuard;				///< +0x4C
	Coord3D m_positionToGuard;							///< +0x50
	Coord3D m_areaBox;									///< +0x5C
	Bool m_areaFlag;									///< +0x68
	Int m_nemesisToAttack;								///< +0x6C
	GuardMode m_guardMode;								///< +0x70
	UnsignedInt m_nextScanFrame;						///< +0x74
};

static __forceinline Real gapTo(const Object *obj, const Coord3D *pos)
{
	return ((const BfmeGap951 *)obj)->bfmeGapB951((const BfmePt951 *)pos);
}

static __forceinline Object *resolveContained(Object *obj, const Object *viewer)
{
	return obj->bfmePostClosest(viewer, true);
}

static __forceinline bool isOpenGate(Object *obj, const NameKeyType &key)
{
	if (obj->isKindOf((KindOfType)136))
	{
		GateOpenAndCloseBehavior *gate = static_cast<GateOpenAndCloseBehavior *>(obj->findModule(key));
		if (gate && gate->updateSlot6())
			return true;
	}
	return false;
}

// ?lookForInnerTarget@AIGuardMachine@@QAE_NXZ
Bool AIGuardMachine::lookForInnerTarget(void)
{
	Object *owner = getOwner();
	if (!owner->isAbleToAttack())
		return false;

	Object *goal = owner->getAI()->getStateMachine()->getGoalObject();
	if (goal && goal->getRelationship(owner) == ENEMIES)
	{
		setNemesisID(goal->getID());
		return true;
	}

	// Check if team auto targets same victim.
	if (owner->getTeam()->getPrototype()->getTemplateInfo()->m_attackCommonTarget)
	{
		Object *teamVictim = owner->getTeam()->getTeamTargetObject();
		if (teamVictim)
		{
			setNemesisID(teamVictim->getID());
			return true;
		}
	}

	Object *targetToGuard = findTargetToGuardByID();
	Team *teamToGuard = findTeamToGuardByID();
	Coord3D pos;
	if (targetToGuard)
		pos = *targetToGuard->getPosition();
	else if (teamToGuard)
		teamToGuard->getPosition(&pos);
	else
		pos = *getPositionToGuard();

	const PolygonTrigger *area = getAreaToGuard();
	PartitionFilterRelationship f1(owner, PartitionFilterRelationship::ALLOW_ENEMIES, false);
	PartitionFilter010956C4 f2(2, owner, 0);
	PartitionFilterRejectBuildings filterBuildings(owner);
	PartitionFilterAcceptByKindOf filterKind(KINDOFMASK_NONE,
		KindOfMaskType(KindOfMaskType::kInit, 129));
	PartitionFilterSameMapStatus filterMapStatus(owner);
	PartitionFilterPolygonTrigger f3(area);
	PartitionFilterIsFlying f4;
	PartitionFilter01095FCC filterSight(&pos, owner);

	f1.link(f2.link(&filterMapStatus));
	f1.link(&filterKind);

	Real visionRange = AIGuardMachine::_bfme_getStdGuardRange(owner);
	Bool scan = true;
	if (area != NULL)
	{
		UnsignedInt rate = TheAI->getAiData()->m_guardEnemyScanRate;
		UnsignedInt checkFrame = m_nextScanFrame + rate;
		if (TheGameLogic->getFrame() < checkFrame)
			scan = false;
		else
			m_nextScanFrame = TheGameLogic->getFrame();
		f1.link(&f3);
		visionRange = area->getRadius();
		area->getCenterPoint(&pos);
	}

	if (getGuardMode() == GUARDMODE_GUARD_FLYING_UNITS_ONLY)
		f1.link(&f4);

	if (owner->getCurrentWeapon(0) && !owner->getCurrentWeapon(0)->getTemplate()->get()
		&& owner->getLayer() != 1)
		f1.link(&filterSight);

	Gen_dtor_0015c540 gates;
	f1.link(&gates);
	f1.link(&filterBuildings);

	static const NameKeyType key_GateOpenAndCloseBehavior = TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");

	if (scan)
	{
		Object *target = NULL;
		{
			Rva0025ED50WideResult iter = ThePartitionManager->iterate(&pos, visionRange,
				ITER_SORTED_NEAR_TO_FAR, &f1, true);
			while (1)
			{
				// SimpleObjectIterator::next, written out: the data pointer is
				// copied before the barrier, so the copy keeps its own register
				// and the current entry is read again through it.
				if (iter.value->current == iter.value->entries.end())
				{
					target = NULL;
					_ReadWriteBarrier();
					break;
				}
				IterData0015D530 *data = iter.value;
				SPLIT_BLOCK((Int)data > 5)
				IterEntry0015D530 *current = data->current;
				if ((Int)current > 5)
					target = current->object;
				else
					target = current->object;
				data->current = current + 1;

				if (target == NULL)
					break;
				if (target->getTemplate()->isKindOf((KindOfType)136))
				{
					GateOpenAndCloseBehavior *gate = static_cast<GateOpenAndCloseBehavior *>(
						target->findModule(key_GateOpenAndCloseBehavior));
					if (gate && gate->updateSlot6())
						continue;
				}
				goto found;
			}
			{
				_STL::vector<Int>::iterator it;
				it = gates.m_ids.begin();
				for (; it != gates.m_ids.end(); ++it)
				{
					Object *obj = TheGameLogic->findObjectByID(*it);
					if (!obj || isOpenGate(obj, key_GateOpenAndCloseBehavior))
						continue;
					if (!target || gapTo(obj, &pos) < gapTo(target, &pos))
						target = obj;
				}
			}
		}
		found:;

		if (target)
			;
		else if (!area)
		{
			Coord3D scanPos;
			getGuardScanPos(&scanPos);
			const Coord3D *ownerPos = owner->getPosition();
			Real dx = scanPos.x - ownerPos->x;
			Real dy = scanPos.y - ownerPos->y;
			double range = visionRange * 0.5f;
			Real half = range;
			if (sqr(dx) + sqr(dy) > half * half)
				target = ThePartitionManager->getClosestObject(ownerPos, range, 1, &f1);
		}

		if (target)
		{
			if (target->getTemplate()->isKindOf(KINDOF_HORDE))
				target = resolveContained(target, owner);
			if (target)
			{
				setNemesisID(target->getID());
				return true;
			}
		}
	}

	if (area)
	{
		Coord3D box;
		box.x = m_areaBox.x;
		box.y = m_areaBox.y;
		box.z = m_areaBox.z;
		ICoord3D point;
		point.set(REAL_TO_INT_FLOOR(box.x), REAL_TO_INT_FLOOR(box.y), REAL_TO_INT_FLOOR(box.z));
		if (m_areaFlag && !area->pointInTrigger(point))
		{
			PartitionFilterSameMapStatus g0(owner);
			PartitionFilterRelationship g1(owner, PartitionFilterRelationship::ALLOW_ENEMIES, false);
			g0.link(&g1);
			PartitionFilter010956C4 g2(2, owner, 0);
			g0.link(&g2);
			PartitionFilterRejectBuildings g3(owner);
			g0.link(&g3);
			PartitionFilterIsFlying g4;
			if (getGuardMode() == GUARDMODE_GUARD_FLYING_UNITS_ONLY)
				g0.link(&g4);
			PartitionFilter01095FCC g5(&pos, owner);
			if (owner->getCurrentWeapon(0) && !owner->getCurrentWeapon(0)->getTemplate()->get()
				&& TheAI->pathfinder()->bfmeGroundCellThreshold(&pos, false))
				f1.link(&g5);

			Rva0025ED50WideResult iter = ThePartitionManager->iterate(&pos, visionRange,
				ITER_SORTED_NEAR_TO_FAR, &f1, true);
			Object *target = NULL;
			while ((target = iter.next()) != 0)
			{
				if (!target->getTemplate()->isKindOf((KindOfType)136))
					break;
				GateOpenAndCloseBehavior *gate = static_cast<GateOpenAndCloseBehavior *>(
					target->findModule(key_GateOpenAndCloseBehavior));
				if (!gate || !gate->updateSlot6())
					break;
			}
			if (target)
			{
				if (target->getTemplate()->isKindOf(KINDOF_HORDE))
					target = resolveContained(target, owner);
				if (target)
				{
					setNemesisID(target->getID());
					return true;
				}
			}
		}
	}

	return false;
}
