// ?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// Weapon::privateFireWeapon in the role of Zero Hour's, retail 0x001E9FD0
// (1253 bytes), and its file-static helper at 0x001E49E0 (144 bytes). The
// shape follows Open BFME 2's Weapon::privateFireWeapon (0x002CE30A) and
// getLinearPosition (0x002CB594). The ILT order contradicts every tried
// spelling of privateFireWeapon at 0x001E9FD0, so the method keeps its address.
//
// - getLinearPosition gets its private register convention (vector in ECX,
//   index in EAX, object in EDI, result in ESI) because it is static.
// - targetPos shares the stack slot of bonus. The compiler does that only when
//   it sees that no callee keeps or reads bonus after it is passed, so the
//   matched bodies of computeBonus, bfmeApplyBonuses, getDelayBetweenShots and
//   bfmeTellLO are repeated here inline, and so is the 0x001E9380 body, which
//   ignores its bonus argument. The copies claim no rows. The 0x001E9380 copy
//   is the banked reconstruction (attempts/0x001e9380.cpp), not byte-exact yet.
// - The slot index is read through a getter, which selects EAX for it.

#include <math.h>
#include <list>
#include <vector>
#include <algorithm>
#pragma intrinsic(atan2)

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"

typedef int ObjectID;

#define WEAPON_CPP "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Weapon.cpp"

// class-gate: allow Coord3D the inline copy constructor and destructor make the
// helper's returned position go straight into the local, as retail does; the
// canonical plain struct changes the frame.
struct Coord3D
{
	Coord3D() {}
	Coord3D(const Coord3D &p) : x(p.x), y(p.y), z(p.z) {}
	~Coord3D() {}

	void set(const Coord3D *v) { x = v->x; y = v->y; z = v->z; }
	void add(const Coord2D *v) { x += v->x; y += v->y; }

	Real x;
	Real y;
	Real z;
};

enum KindOfType
{
	KINDOF_INFANTRY = 8,
	KINDOF_BRIDGE = 22
};

enum WeaponSlotType
{
	PRIMARY_WEAPON = 0,
	WEAPONSLOT_COUNT = 4
};

enum WeaponStatus
{
	READY_TO_FIRE = 0,
	OUT_OF_AMMO = 1,
	BETWEEN_FIRING_SHOTS = 2,
	RELOADING_CLIP = 3
};

class Object;
class Weapon;
class FXList;
class Player;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponBonus
{
public:
	enum Field
	{
		DAMAGE = 0,
		RADIUS,
		RANGE,
		RATE_OF_FIRE,
		PRE_ATTACK,
		BFME_FIELD_5,
		FIELD_COUNT
	};

	WeaponBonus() { clear(); }

	void clear()
	{
		for (Int i = 0; i < FIELD_COUNT; ++i)
			m_field[i] = 1.0f;
	}

	Real m_field[FIELD_COUNT];
};

class WeaponBonusSet
{
public:
	void bfmeApplyBonuses(UnsignedInt mask, WeaponBonus &bonus) const;

	WeaponBonus m_bonuses[0x16];
};

// Matched owners of three bodies this unit calls under other views.
class Object;
class BfmeHostERT
{
public:
	char bfmeQueryERT();
};
class BFMEObjectStealthQuery
{
public:
	Bool isStealthedAndUndetected(const Object *viewer) const;
};
extern "C" void __cdecl __identifier("?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z")();

class ObjectFilter
{
public:
	Bool hasRules() const { return ((BfmeHostERT *)this)->bfmeQueryERT() != 0; }

	Int m_index;
	Int m_04;
};

struct WeaponLinearTarget
{
	Real x;
	Real y;
	Int delay;
};

typedef _STL::vector<WeaponLinearTarget> LinearTargets;

struct TBridgeAttackInfo
{
	Coord3D attackPoint1;
	Coord3D attackPoint2;
};

class Matrix3D
{
public:
	Real Get_Z_Rotation() const;

	Real m_row[3][4];
};

class Drawable
{
public:
	Int getBarrelCount(WeaponSlotType slot) const;
	Bool handleWeaponFireFX(WeaponSlotType wslot, Int barrel, const FXList *fx, Real weaponSpeed,
		Real recoilAmount, Real recoilAngle, const Coord3D *victimPos);
};

// The object's contain module (+0x1FC); only the slots used here are typed.
class WeaponContainView
{
public:
	virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
	virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
	virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
	virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
	virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
	virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
	virtual void v024(); virtual void v025();
	virtual void *slot68();
	virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
	virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
	virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038();
	virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042();
	virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046();
	virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050();
	virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
	virtual void v055();
	virtual Object *slotE0(const Coord3D *position);
	virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060();
	virtual void v061(); virtual void v062(); virtual void v063();
	virtual UnsignedInt getRemainingAmmo(const ObjectFilter *descriptor);
};

class WeaponBodyView
{
public:
	virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
	virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
	virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
	virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
	virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
	virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
	virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
	virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
	virtual void v032(); virtual void v033(); virtual void v034();
	virtual Real slot8C();
};

class AIUpdateInterface
{
public:
	virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
	virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
	virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
	virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
	virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
	virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
	virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
	virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
	virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
	virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
	virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
	virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
	virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
	virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
	virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
	virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
	virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
	virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
	virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
	virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
	virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
	virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
	virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
	virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
	virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
	virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
	virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
	virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
	virtual void v112(); virtual void v113();
	virtual Bool getSneakyTargetingOffset(Coord3D *offset);
};

class Rva001EB140
{
public:
	bool get();
};

class WeaponSet
{
public:
	Bool isReloadTimeShared() const { return ((Rva001EB140 *)this)->get(); }
	Weapon *getWeaponInWeaponSlot(WeaponSlotType slot) const;
};

class Thing
{
public:
	virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
	virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
	virtual void v008(); virtual void v009();
	virtual Drawable *getDrawable() const;

	Bool isKindOf(KindOfType kind) const;
	const Matrix3D *getTransformMatrix() const { return &m_transform; }
	const Coord3D *getPosition() const { return &m_cachedPos; }

	const void *m_template;
	Matrix3D m_transform;
	Coord3D m_cachedPos;
};

class Object : public Thing
{
public:
	Bool isLocallyControlled() const;
	Real getDistanceSquared(const Object *other) const;
	WeaponContainView *getContain() const { return m_contain; }
	AIUpdateInterface *getAI() const { return m_ai; }
	Bool isReloadTimeShared() const { return m_weaponSet.isReloadTimeShared(); }
	Weapon *getWeaponInWeaponSlot(WeaponSlotType slot) const { return m_weaponSet.getWeaponInWeaponSlot(slot); }

	char m_pad44[0x1FC - 0x44];
	WeaponContainView *m_contain;		// +0x1FC
	WeaponBodyView *m_body;				// +0x200
	AIUpdateInterface *m_ai;			// +0x204
	char m_pad208[0x264 - 0x208];
	WeaponSet m_weaponSet;				// +0x264
	char m_pad265[0x2A0 - 0x265];
	UnsignedInt m_weaponBonusCondition;	// +0x2A0
};

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
	UnsignedInt getFrame() const { return m_frame; }

	char m_pad00[0x3C];
	UnsignedInt m_frame;
};

class TerrainLogic
{
public:
	virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
	virtual void v004(); virtual void v005();
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal) const;

	void getBridgeAttackPoints(const Object *victim, TBridgeAttackInfo *info);
};

class GlobalData
{
public:
	char m_pad000[0xB94];
	WeaponBonusSet *m_weaponBonusSet;
};

class Pathfinder
{
public:
	Bool bfmeGroundCellThreshold(const Coord3D *position, Bool flag);
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }

	char m_pad00[0x0C];
	Pathfinder *m_pathfinder;
};

class FXList
{
public:
	static void doFXObj(const FXList *fx, const Object *primary, const Object *secondary);
};

extern GameLogic *TheGameLogic;
extern TerrainLogic *TheTerrainLogic;
extern GlobalData *TheWritableGlobalData;
extern AI *TheAI;
extern Real g_bfmeDefaultBU;

extern Int GetGameLogicRandomValue(Int lo, Int hi, char *file, Int line);
extern Real GetGameLogicRandomValueReal(Real lo, Real hi, char *file, Int line);

class WeaponNugget
{
public:
	virtual void v00();
	virtual Bool v01(Weapon *weapon, Object *victim);
	virtual Bool v02(Weapon *weapon, const Coord3D *position);
	virtual void v03();
	virtual void v04();
	virtual void v05(Weapon *weapon, Object *victim);
	virtual void v06(Weapon *weapon, const Coord3D *position);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponTemplate
{
public:
	Int getDelayBetweenShots(const WeaponBonus &bonus) const;
	Int getTimingExtra(const WeaponBonus &) const { return (Int)(Real)m_timingExtra; }
	Real getScatterTargetScalar() const { return m_scatterTargetScalar; }
	const _STL::vector<Coord2D> &getScatterTargetsVector() const { return m_scatterTargets; }
	Real getWeaponSpeed() const { return m_weaponSpeed; }
	Real getWeaponRecoilAmount() const { return m_weaponRecoil; }
	Real getMinimumAttackRange() const;
	Coord3D rva001e7c30(const Object *source, const Object *victim, Coord3D position);
	Coord3D adjustTargetPosition(const Object *source, const Object *victim, Bool flag)
	{
		union { void (__cdecl *symbol)(); Coord3D (WeaponTemplate::*member)(const Object *, const Object *, Bool); } c;
		c.symbol = &__identifier("?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z");
		return (this->*c.member)(source, victim, flag);
	}
	void rva001E9380(const Object *sourceObj, const Coord3D *sourcePos, WeaponSlotType wslot, Int barrel,
		Object *victimObj, ObjectID victimID, const Coord3D *victimPos, const WeaponBonus &bonus,
		Bool ignoreRanges, Weapon *weapon, ObjectID *projectileID);
	void fireWeaponTemplate(const Object *sourceObj, const Coord3D *sourcePos, WeaponSlotType wslot, Int barrel,
		Object *victimObj, ObjectID victimID, const Coord3D *victimPos, const WeaponBonus &bonus,
		Bool ignoreRanges, Weapon *weapon, ObjectID *projectileID)
	{
		rva001E9380(sourceObj, sourcePos, wslot, barrel, victimObj, victimID, victimPos, bonus,
			ignoreRanges, weapon, projectileID);
	}

	char m_pad000[0x1C];
	Real m_requestAssistRange;						// +0x01C
	char m_pad020[0x2C - 0x20];
	Real m_scatterTargetScalar;						// +0x02C
	unsigned char m_byte30;							// +0x030
	unsigned char m_disableScatterForTargetsOnWall;	// +0x031
	char m_pad032[2];
	_STL::vector<Coord2D> m_scatterTargets;			// +0x034
	LinearTargets m_linearTargets;				// +0x040
	char m_pad04C[0x58 - 0x4C];
	Real m_weaponSpeed;								// +0x058
	char m_pad05C[0x65 - 0x5C];
	Bool m_byte65;									// +0x065
	char m_pad066[0x74 - 0x66];
	Real m_weaponRecoil;							// +0x074
	char m_pad078[0x94 - 0x78];
	const FXList *m_fireFXs[8];						// +0x094
	char m_pad0B4[0x4A8 - 0xB4];
	WeaponBonusSet *m_weaponBonusSet;				// +0x4A8
	char m_pad4AC[0x4B8 - 0x4AC];
	Int m_minDelayBetweenShots;						// +0x4B8
	Int m_maxDelayBetweenShots;						// +0x4BC
	char m_pad4C0[0x4D0 - 0x4C0];
	Int m_shotsPerBarrel;							// +0x4D0
	char m_pad4D4[0x4E4 - 0x4D4];
	Bool m_damageDealtAtSelfPosition;				// +0x4E4
	ObjectFilter m_ammoFilter;						// +0x4E8
	Int m_reloadType;								// +0x4F0
	char m_pad4F4[4];
	Bool m_leechRangeWeapon;						// +0x4F8
	char m_pad4F9[0x4FD - 0x4F9];
	Bool m_playFXWhenStealthed;						// +0x4FD
	char m_pad4FE[0x50C - 0x4FE];
	Int m_timingExtra;								// +0x50C
	char m_pad510[4];
	Real m_infantryInaccuracyDist;					// +0x514
	char m_pad518[4];
	Bool m_skipFirstLinearShot;						// +0x51C
	Real m_hitPercentage;							// +0x520
	Real m_hitPassengerPercentage;					// +0x524
	char m_pad528[0x538 - 0x528];
	_STL::list<WeaponNugget *> m_nuggetList;		// +0x538
};

// The special-fire dispatch over the template's nuggets, 0x001E41D0.
class BfmeItemLO
{
public:
	virtual void bfmeSpare000LO(void) = 0;
	virtual unsigned char bfmeWantLO(void *one, void *two) = 0;
	virtual void bfmeSpare002LO(void) = 0;
	virtual void bfmeSpare003LO(void) = 0;
	virtual void bfmeSpare004LO(void) = 0;
	virtual void bfmeDoLO(void *one, void *two) = 0;
	virtual void bfmeSpare006LO(void) = 0;
	virtual unsigned char bfmeAskLO(void) = 0;
};

struct BfmeLinkLO
{
	BfmeLinkLO *m_bfmeNext;
	unsigned char m_bfmeGap[4];
	BfmeItemLO *m_bfmeItem;
};

class BfmeThingLO
{
public:
	void bfmeTellLO(void *one, void *two, void *three, void *four);

private:
	unsigned char m_bfmeHead[0x538];
	BfmeLinkLO *m_bfmeRing;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class Weapon
{
public:
	virtual void unused();

	Bool rva001E9FD0(const Object *sourceObj, const Coord3D *sourcePos, Object *victimObj, ObjectID victimID,
		const Coord3D *victimPos, Bool ignoreRanges, Bool special, UnsignedInt extraBonusFlags, ObjectID *projectileID);
	Real getAttackRange(const Object *source, Real heightDifference) const;
	Bool isGoalPosWithinAttackRange(const Object *source, const Coord3D *goalPos, const Object *target,
		const Coord3D *targetPos, Real extra) const;
	void reloadAmmo(const Object *source);
	UnsignedInt getRemainingAmmo(Bool countReloadingAsEmpty) const;
	UnsignedInt getRemainingAmmoInline(Bool countReloadingAsEmpty) const;

	WeaponSlotType getWeaponSlot() const { return m_wslot; }
	WeaponStatus getStatus() const
	{
		Bool valid = true;
		WeaponStatus status = bfmeComputeStatus(&valid);
		if (valid)
			setStatus(status);
		return status;
	}
	void setStatus(WeaponStatus status) const
	{
		if (m_status != status)
			m_status = status;
	}
	void setLeechUntil(Int frames) { m_leechUntil = TheGameLogic->getFrame() + frames; }

protected:
	void computeBonus(const Object *source, UnsignedInt extraBonusFlags, WeaponBonus &bonus) const;
	void processRequestAssistance(const Object *source, Object *victim);

private:
	WeaponStatus bfmeComputeStatus(Bool *valid) const;

public:
	WeaponTemplate *m_template;						// +0x04
	ObjectID m_sourceID;							// +0x08
	WeaponSlotType m_wslot;							// +0x0C
	mutable WeaponStatus m_status;					// +0x10
	UnsignedInt m_ammoInClip;						// +0x14
	UnsignedInt m_whenWeCanFireAgain;				// +0x18
	UnsignedInt m_whenPreAttackFinished;			// +0x1C
	UnsignedInt m_whenStatus5;						// +0x20
	UnsignedInt m_24;
	UnsignedInt m_whenLastReloadStarted;			// +0x28
	UnsignedInt m_lastFireFrame;					// +0x2C
	UnsignedInt m_suspendFXFrame;					// +0x30
	Int m_maxShotCount;								// +0x34
	Int m_curBarrel;								// +0x38
	Int m_numShotsForCurBarrel;						// +0x3C
	_STL::vector<Int> m_scatterTargetsUnused;		// +0x40
	Bool m_4C;
	UnsignedInt m_leechUntil;						// +0x50
	UnsignedInt m_linearIndex;						// +0x54
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

__forceinline long fast_float2long_round(float f)
{
	long i;

	__asm {
		fld [f]
		fistp [i]
	}

	return i;
}

// The callees below are matched in other files. They are repeated so that the
// compiler can see them.

__forceinline UnsignedInt Weapon::getRemainingAmmoInline(Bool countReloadingAsEmpty) const
{
	const WeaponTemplate *tmpl = m_template;
	if (tmpl->m_ammoFilter.hasRules())
	{
		Object *owner = TheGameLogic->findObjectByID(m_sourceID);
		WeaponContainView *provider = owner ? owner->getContain() : 0;
		if (provider)
		{
			UnsignedInt remaining = provider->getRemainingAmmo(&m_template->m_ammoFilter);
			_ReadWriteBarrier();
			return remaining;
		}
	}
	if (countReloadingAsEmpty && bfmeComputeStatus(0) == RELOADING_CLIP)
		return 0;
	return m_ammoInClip;
}

inline __declspec(noinline) void WeaponBonusSet::bfmeApplyBonuses(UnsignedInt mask, WeaponBonus &bonus) const
{
	if (mask != 0)
	{
		int one = 1;
		for (int i = 0; i < 0x16; ++i)
			if (mask & (one << i))
				for (int j = 0; j < 6; ++j)
					bonus.m_field[j] += m_bonuses[i].m_field[j] - g_bfmeDefaultBU;
	}
}
inline __declspec(noinline) void Weapon::computeBonus(const Object *source, UnsignedInt extraBonusFlags, WeaponBonus &bonus) const
{
	bonus.clear();
	UnsignedInt mask = source->m_weaponBonusCondition | extraBonusFlags;
	WeaponBonusSet *global = TheWritableGlobalData->m_weaponBonusSet;
	if (global)
		global->bfmeApplyBonuses(mask, bonus);
	WeaponBonusSet *own = m_template->m_weaponBonusSet;
	if (own)
		own->bfmeApplyBonuses(mask, bonus);
}
inline __declspec(noinline) Int WeaponTemplate::getDelayBetweenShots(const WeaponBonus &bonus) const
{
	Int delayToUse;
	if (m_minDelayBetweenShots == m_maxDelayBetweenShots)
		delayToUse = m_minDelayBetweenShots;
	else
		delayToUse = GetGameLogicRandomValue(m_minDelayBetweenShots, m_maxDelayBetweenShots, WEAPON_CPP, 845);
	return fast_float2long_round((Real)floor((double)((Real)delayToUse / bonus.m_field[WeaponBonus::RATE_OF_FIRE])));
}
inline __declspec(noinline) void BfmeThingLO::bfmeTellLO(void *one, void *two, void *three, void *)
{
	if (two == 0)
		return;

	if (three == 0)
		return;

	BfmeLinkLO *ring = m_bfmeRing;

	for (BfmeLinkLO *at = ring->m_bfmeNext; at != m_bfmeRing; at = at->m_bfmeNext)
	{
		BfmeItemLO *item = at->m_bfmeItem;

		if (item->bfmeAskLO() != 0)
		{
			if (item->bfmeWantLO(one, three) != 0)
				item->bfmeDoLO(one, three);
		}
	}
}

struct BfmePt951
{
public:
	Real m_x;
	Real m_y;
};

class BfmeGap951
{
public:
	Real bfmeGapB951(const BfmePt951 *other) const;

private:
	Int m_pad00[14];
	Real m_x;
	Real m_y;
	Int m_pad40[31];
	Real m_radius;
};

static Real distanceToPoint(const Object *source, const Coord3D *point)
{
	return ((const BfmeGap951 *)source)->bfmeGapB951((const BfmePt951 *)point);
}

// ---- 0x001E9380, the banked reconstruction (no row claimed) ----

inline __declspec(noinline) void WeaponTemplate::rva001E9380(const Object *sourceObj,
    const Coord3D *sourcePos, WeaponSlotType wslot, Int specificBarrelToUse,
    Object *victimObj, ObjectID victimID, const Coord3D *victimPos,
    const WeaponBonus &, Bool isProjectileDetonation,
    Weapon *firingWeapon, ObjectID *)
{
    if (sourceObj == 0 || (victimObj == 0 && victimPos == 0))
        return;
    const Coord3D *targetPosition = victimPos;
    Real distanceSquared;
    TBridgeAttackInfo bridge;
    Coord3D victimPosStorage;
    if (victimObj)
    {
        targetPosition = &victimObj->m_cachedPos;
        Coord3D sneakyOffset;
        AIUpdateInterface *ai = victimObj->getAI();
        if (ai && ai->getSneakyTargetingOffset(&sneakyOffset))
        {
            victimPosStorage = *targetPosition;
            victimPosStorage.x += sneakyOffset.x;
            victimPosStorage.y += sneakyOffset.y;
            victimPosStorage.z += sneakyOffset.z;
            targetPosition = &victimPosStorage;
            victimObj = 0;
            distanceSquared = distanceToPoint(sourceObj, targetPosition);
        }
        else if (((const Thing *)victimObj)->isKindOf(KINDOF_BRIDGE))
        {
            TheTerrainLogic->getBridgeAttackPoints(victimObj, &bridge);
            distanceSquared = distanceToPoint(sourceObj, &bridge.attackPoint1);
            Real second = distanceToPoint(sourceObj, &bridge.attackPoint2);
            if (distanceSquared > second)
            {
                distanceSquared = second;
                targetPosition = &bridge.attackPoint2;
            }
        }
        else
            distanceSquared = sourceObj->getDistanceSquared(victimObj);
    }
    else
        distanceSquared = distanceToPoint(sourceObj, targetPosition);

    if (!isProjectileDetonation && firingWeapon->m_leechUntil <= TheGameLogic->getFrame())
    {
        Real attackRange = firingWeapon->getAttackRange(sourceObj, targetPosition->z-sourceObj->m_cachedPos.z);
        if (distanceSquared > attackRange * attackRange &&
            !firingWeapon->isGoalPosWithinAttackRange(sourceObj, &sourceObj->m_cachedPos, victimObj, targetPosition, 0.0f))
            return;
        Real minimumRange = getMinimumAttackRange();
        if (distanceSquared < minimumRange * minimumRange)
            return;
    }
    if (sourceObj->getDrawable())
    {
        Coord3D aimPosition;
        if (victimObj)
        {
            aimPosition = adjustTargetPosition(sourceObj, victimObj, true);
        }
        else
            aimPosition.set(targetPosition);
        Real recoilAngle = getWeaponRecoilAmount();
        Real direction = recoilAngle != 0.0f ? (Real)atan2(targetPosition->y-sourceObj->m_cachedPos.y, targetPosition->x-sourceObj->m_cachedPos.x) : 0.0f;
        const FXList *fx = m_fireFXs[0];
        if (TheGameLogic->getFrame() < firingWeapon->m_suspendFXFrame)
            fx = 0;
        Bool handled;
        if (!sourceObj->isLocallyControlled() && ((const BFMEObjectStealthQuery *)sourceObj)->isStealthedAndUndetected(0) && !m_playFXWhenStealthed)
            handled = true;
        else
        {
            Real speed = getWeaponSpeed();
            handled = sourceObj->getDrawable()->handleWeaponFireFX(wslot, specificBarrelToUse, fx, speed, recoilAngle, direction, &aimPosition);
        }
        if (!handled && fx)
            FXList::doFXObj(fx,sourceObj,victimObj);
    }
    if (m_damageDealtAtSelfPosition)
    {
        targetPosition = &sourceObj->m_cachedPos;
        victimObj = 0;
    }
    if (!targetPosition)
        targetPosition = &victimObj->m_cachedPos;
    Coord3D damagePosition = *targetPosition;
    Bool scatter = false;
    if (m_infantryInaccuracyDist > 0.0f && victimObj && ((const Thing *)victimObj)->isKindOf(KINDOF_INFANTRY) &&
        (!m_disableScatterForTargetsOnWall || !TheAI->pathfinder()->bfmeGroundCellThreshold(&victimObj->m_cachedPos,false)))
        scatter = true;
    if (m_hitPercentage < 1.0f)
    {
        Real percentage=m_hitPercentage;
        if (GetGameLogicRandomValueReal(0.0f,1.0f,WEAPON_CPP,0x536) >= percentage)
            scatter=true;
    }
    if (m_byte65 && victimObj && victimObj->m_body->slot8C() > 0.0f &&
        GetGameLogicRandomValueReal(0.0f,1.0f,WEAPON_CPP,0x53c) <= victimObj->m_body->slot8C())
        scatter = true;
    Bool passenger = false;
    if (!scatter && victimObj && victimObj->getContain() && !victimObj->getContain()->slot68() &&
        m_hitPassengerPercentage > 0.0f)
    {
        Real percentage=m_hitPassengerPercentage;
        if (GetGameLogicRandomValueReal(0.0f,1.0f,WEAPON_CPP,0x546) <= percentage)
        {
            passenger = true;
            scatter = false;
        }
    }
    if (m_byte30)
    {
        for (_STL::list<WeaponNugget *>::iterator node=m_nuggetList.begin(); node!=m_nuggetList.end(); ++node)
        {
            WeaponNugget *nugget=*node;
            if (scatter)
            {
                damagePosition = rva001e7c30(sourceObj, victimObj, damagePosition);
                victimObj = 0;
            }
            if (nugget->v02(firingWeapon,&damagePosition))
                nugget->v06(firingWeapon,&damagePosition);
        }
    }
    else
    {
        if (scatter)
        {
            damagePosition = rva001e7c30(sourceObj,victimObj,damagePosition);
            victimObj=0;
        }
        else if (passenger == true && victimObj->getContain())
        {
            Object *selected = victimObj->getContain()->slotE0(&victimObj->m_cachedPos);
            if (selected)
                victimObj=selected;
        }
        for (_STL::list<WeaponNugget *>::iterator node=m_nuggetList.begin(); node!=m_nuggetList.end(); ++node)
        {
            WeaponNugget *nugget=*node;
            if (victimObj)
            {
                if (nugget->v01(firingWeapon,victimObj))
                    nugget->v05(firingWeapon,victimObj);
            }
            else
            {
                if (nugget->v02(firingWeapon,&damagePosition))
                    nugget->v06(firingWeapon,&damagePosition);
            }
        }
    }
}

// ---- the two functions this file claims ----

static Coord3D getLinearPosition(const LinearTargets &positions, Int index, const Object *object)
{
	const WeaponLinearTarget &point = positions[index];
	Coord2D offset = { point.x, point.y };
	Real angle = object->getTransformMatrix()->Get_Z_Rotation();
	Real sine = sinf(angle);
	Real cosine = cosf(angle);
	Coord3D rotated;
	rotated.x = cosine * offset.x - sine * offset.y;
	rotated.y = sine * offset.x + cosine * offset.y;
	Coord3D position;
	position.x = object->getPosition()->x;
	position.y = object->getPosition()->y;
	position.x += rotated.x;
	position.y += rotated.y;
	position.z = TheTerrainLogic->getGroundHeight(position.x, position.y, 0);
	return position;
}

Bool Weapon::rva001E9FD0(const Object *sourceObj, const Coord3D *sourcePos, Object *victimObj, ObjectID victimID, const Coord3D *victimPos,
	Bool ignoreRanges, Bool special, UnsignedInt extraBonusFlags, ObjectID *projectileID)
{
	WeaponBonus bonus;
	computeBonus(sourceObj, extraBonusFlags, bonus);
	if (projectileID)
		*projectileID = 0;
	if (!m_template)
		return false;
	if (m_template->m_requestAssistRange && victimObj)
		processRequestAssistance(sourceObj, victimObj);
	if (m_template->m_leechRangeWeapon)
	{
		Int frames = m_template->getTimingExtra(bonus);
		setLeechUntil(_STL::max(frames, 1));
	}
	if (getStatus() != READY_TO_FIRE)
		return false;
	UnsignedInt now = TheGameLogic->getFrame();
	Bool reloaded = false;
	Int delay = m_template->getDelayBetweenShots(bonus);
	if (getRemainingAmmoInline(false) > 0)
	{
		Int barrelCount = sourceObj->getDrawable()->getBarrelCount(getWeaponSlot());
		if (m_curBarrel >= barrelCount)
		{
			m_curBarrel = 0;
			m_numShotsForCurBarrel = m_template->m_shotsPerBarrel;
		}
		if (special)
		{
			((BfmeThingLO *)m_template)->bfmeTellLO(this, (void *)sourceObj, victimObj, &bonus);
		}
		else if (m_template->m_linearTargets.size())
		{
			delay = 0;
			UnsignedInt count = 0;
			while (!delay)
			{
				if (count++ == m_template->m_linearTargets.size())
					break;
				Coord3D targetPos = getLinearPosition(m_template->m_linearTargets, m_linearIndex, sourceObj);
				if (!m_template->m_skipFirstLinearShot || m_linearIndex != 0)
					m_template->fireWeaponTemplate(sourceObj, sourcePos, m_wslot, m_curBarrel, victimObj, victimID, &targetPos, bonus, ignoreRanges, this, projectileID);
				delay = m_template->m_linearTargets[m_linearIndex].delay;
				m_linearIndex = (m_linearIndex + 1) % m_template->m_linearTargets.size();
			}
		}
		else if (m_scatterTargetsUnused.size())
		{
			if (victimObj)
			{
				victimPos = victimObj->getPosition();
				victimObj = 0;
			}
			Coord3D targetPos;
			targetPos = *victimPos;
			Int randomPick = GetGameLogicRandomValue(0, m_scatterTargetsUnused.size() - 1, WEAPON_CPP, 2915);
			Int targetIndex = m_scatterTargetsUnused[randomPick];
			Real scatterTargetScalar = m_template->getScatterTargetScalar();
			const Coord2D &point = m_template->getScatterTargetsVector()[targetIndex];
			Coord2D scatterOffset = { point.x, point.y };
			scatterOffset.x *= scatterTargetScalar;
			scatterOffset.y *= scatterTargetScalar;
			targetPos.add(&scatterOffset);
			targetPos.z = TheTerrainLogic->getGroundHeight(targetPos.x, targetPos.y, 0);
			m_scatterTargetsUnused[randomPick] = m_scatterTargetsUnused.back();
			m_scatterTargetsUnused.pop_back();
			m_template->fireWeaponTemplate(sourceObj, sourcePos, m_wslot, m_curBarrel, victimObj, victimID, &targetPos, bonus, ignoreRanges, this, projectileID);
		}
		else
		{
			m_template->fireWeaponTemplate(sourceObj, sourcePos, m_wslot, m_curBarrel, victimObj, victimID, victimPos, bonus, ignoreRanges, this, projectileID);
		}
		m_lastFireFrame = now;
		--m_ammoInClip;
		--m_maxShotCount;
		--m_numShotsForCurBarrel;
		if (m_numShotsForCurBarrel <= 0)
		{
			++m_curBarrel;
			m_numShotsForCurBarrel = m_template->m_shotsPerBarrel;
		}
		if (getRemainingAmmo(false) <= 0)
		{
			if (m_template->m_reloadType == 0)
			{
				reloadAmmo(sourceObj);
				reloaded = true;
			}
			else
			{
				setStatus(OUT_OF_AMMO);
				if (!m_template->m_ammoFilter.hasRules())
					m_whenWeCanFireAgain = 0x7fffffff;
			}
		}
		else
		{
			setStatus(BETWEEN_FIRING_SHOTS);
			m_whenLastReloadStarted = now;
			m_whenWeCanFireAgain = now + delay;
			if (sourceObj->isReloadTimeShared())
			{
				for (Int wt = 0; wt < WEAPONSLOT_COUNT; wt++)
				{
					Weapon *weapon = sourceObj->getWeaponInWeaponSlot((WeaponSlotType)wt);
					if (weapon)
					{
						weapon->m_whenWeCanFireAgain = m_whenWeCanFireAgain;
						weapon->setStatus(BETWEEN_FIRING_SHOTS);
					}
				}
			}
			Int extra = m_template->getTimingExtra(bonus);
			if (extra > 0)
				m_whenStatus5 = TheGameLogic->getFrame() + extra;
		}
	}
	return reloaded;
}
