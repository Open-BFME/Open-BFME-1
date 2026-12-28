// ?update@BezierProjectileBehavior@@UAE?AW4UpdateSleepTime@@XZ
// Retail 0x001F0960, 1733 bytes; row identity proven by the vtable slot and
// callers (HISTORY verdict 13): the BFME BezierProjectileBehavior per-frame
// update.  Body byte-identical to retail outside its relocation slots.
// cl: /DNDEBUG /DWIN32 /MD /O2 /Ob2 /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// BezierProjectileBehavior::update, retail 0x001F0960, 1733 bytes.
//
// Zero Hour twin DumbProjectileBehavior::update (BFME renamed the behavior):
// detonate past the end of the flight path, retarget a moving victim through
// calcFlightPath, orient along or snap to the flight path, and detonate on a
// bridge drop. BFME adds a model-condition burst (ModuleData+0x3C frames before
// the end: a debug icon when GlobalData+0xEC8 is set, then a partition query
// over three temporary filters that applies ModuleData+0xA4 to everything in
// ModuleData+0xA8), a 0.5-height victim-contact check through the projectile
// interface at +0x20, and the next-position hint at Object+0x178.
// `this` is the UpdateModuleInterface subobject (module+0x10), as for every
// update() override. Member offsets follow the matched constructor
// 0x001F1470 and xfer 0x001F1860; the filter and result model follows the
// matched Rva002113A0NearbyObjects.cpp, with the relationship filter built by
// its real out-of-line constructor 0x000EC770.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <math.h>
#include "vector3.h"
#include "matrix3d.h"
#include <vector>

#include "../../../../Include/Common/ScalarTypes.h"



typedef unsigned int ObjectID;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"






#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"





#include "../../../../Include/Common/Enums/IterOrderType.h"





// class-gate: allow Coord3D the canonical header is the bare 12-byte layout without members; this body's proven codegen needs the inlined sub/scale/normalize/length spellings (our=0 bytes without them).
struct Coord3D
{
	Real x, y, z;
	Real length() const;
	void normalize();
	void sub(const Coord3D *a) { x -= a->x; y -= a->y; z -= a->z; }
	void scale(Real k) { x *= k; y *= k; z *= k; }
};

class GeometryInfo
{
public:
	Real getMaxHeightAbovePosition() const;
	unsigned char m_pad00[0x10];
	Real m_boundingSphereRadius;			// +0x10
};

#define THING_TU_MEMBERS \
public: void rva00132200(const Matrix3D *mtx);
#include "../../../Common/Thing/thing.h"
#undef THING_TU_MEMBERS

class Object
{
public:
	void setPosition(const Coord3D *pos);
	Int getLayer() const;
	void setLayer(PathfindLayerEnum layer);
	void notifyModelConditionChanged();
	void bfmeApplySpecialModelCondition(Int condition, const void *source, Int mode);

	unsigned char m_pad000[0x38];
	Coord3D m_position;				// +0x38
	unsigned char m_pad044[0xac - 0x44];
	GeometryInfo m_geometryInfo;			// +0xAC
	unsigned char m_padc0[0x120 - 0xc0];
	UnsignedInt m_modelConditionBits;		// +0x120
	unsigned char m_pad124[0x178 - 0x124];
	Coord3D m_extraPos;				// +0x178
	unsigned char m_pad184[2];
	Bool m_at186;					// +0x186

	void setExtraPos(const Coord3D &pos) { m_at186 = true; m_extraPos = pos; }
	const Coord3D *getPosition() const { return &m_position; }
};

class WeaponTemplate
{
public:
	Coord3D *j_00001c17(Coord3D *out, const Object *source, const Object *victim, Int mode);
};

class GameLogic
{
public:
	Object *findObjectByID(Int id);
};
extern GameLogic *TheGameLogic;

class TerrainLogic
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
	virtual void v10(); virtual void v14();
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal);			// +0x18
	virtual Real getLayerHeight(Real x, Real y, Int layer, Coord3D *normal, Bool clip);	// +0x1C
	PathfindLayerEnum getHighestLayerForDestination(const Coord3D *pos, Bool onlyHealthyBridges);
};
extern TerrainLogic *TheTerrainLogic;

class View
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
	virtual void addIcon(const Coord3D *pos, Real width, Int color, Int duration);	// +0x30
};
extern View *TheTacticalView;

// EA's GlobalData is a class (GlobalData.h); a `struct` here mangled the extern as
// ?TheWritableGlobalData@@3PAUGlobalData@@A and left the linked global undefined.
class GlobalData
{
public:
	unsigned char m_pad000[0xec8];
	Bool m_ec8;					// +0xEC8 debug icon switch
};
extern GlobalData *TheWritableGlobalData;

// The calls below are bound to their retail targets, measured
// from this row's own bytes (callees.py on 0x001F0960, 1733 B) and from the
// filter vtables the row materialises:
//
//   PartitionManager::iterate -> 0x009F2960, the rowed six-argument forwarder
//     ?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z (57 B,
//     BfmeWideResultForward.cpp); hidden return pointer plus five 4-byte slots,
//     the same shape this call site passes.
//   Object::setPosition -> ILT 0x0003A1A7 (x2 in this row), the 5-byte thunk
//     onto the rowed Thing::setPosition body 0x00132CE0.
//   WeaponTemplate::j_00001c17 -> ILT 0x00001C17 (this row's own call),
//     thunk onto the 444-byte body 0x001E65C0; same binding as
//     Rva001E7C30WeaponTemplateComputeScatter.cpp.
//   Rva0025ED50RootFilter::allow -> vtable ??_7Rva0025ED50RootFilter@@6B@ at
//     0x01083B80, slot [1] = 0x0043E748 = ILT ?j_0003e748 (target 0x001DCD70,
//     the 19-byte bool body ?rva001dcd70@@YGHPAVObj001DCD70@@@Z).
//   Rva0025ED50ObjectFilter::allow -> vtable ??_7Rva0025ED50ObjectFilter@@6B@
//     slot [1] = 0x00427958 = ILT ?j_00027958 (target 0x001DCDB0).
//   PartitionFilter::getPlayerMask -> the same three filter vtables share slot
//     [2] = 0x0043B9E4 = ILT ?j_0003b9e4 (target 0x000C3BA0).
//
// The last three are virtuals, so an /alternatename alias is not judgeable (the
// target name has no ledger row of its own). They are spelled instead: each
// override forwards into the pinned ILT, so the call reaches exactly retail's
// code and no body is invented here.
#pragma comment(linker, "/alternatename:?iterate@PartitionManager@@QAE?AURva0025ED50WideResult@@PBUCoord3D@@MW4IterOrderType@@PAVPartitionFilter@@_N@Z=?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z")
#pragma comment(linker, "/alternatename:?setPosition@Object@@QAEXPBUCoord3D@@@Z=?j_0003a1a7@@YAXXZ")


extern "C" void __identifier("?rva001dcd70@@YGHPAVObj001DCD70@@@Z")() throw(...);		// ILT onto Rva0025ED50RootFilter::allow body 0x001DCD70
extern "C" void __identifier("?Allow@PartitionFilterSameMapStatus@@MBE_NABVObject@@@Z")() throw(...);		// ILT onto Rva0025ED50ObjectFilter::allow body 0x001DCDB0
extern "C" void __identifier("?AllowPlayer@PartitionFilter@@UBEIXZ")() throw(...);		// ILT onto the shared getPlayerMask leaf 0x000C3BA0

// ---- partition filters and the owning result (Rva002113A0NearbyObjects.cpp) ----
class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	// Retail's slot [2] of all three filter vtables is 0x0043B9E4, the ILT
	// ?j_0003b9e4 onto the 4-byte leaf 0x000C3BA0; forward to it.

	PartitionFilter *link(PartitionFilter *next);

	PartitionFilter *m_next;
};

class Rva0025ED50ObjectFilter : public PartitionFilter
{
public:
	explicit Rva0025ED50ObjectFilter(Object *object) : m_object(object) {}
	virtual ~Rva0025ED50ObjectFilter() {}
	// Retail's vtable slot [1] is 0x00427958 = ?j_00027958 (target 0x001DCDB0).
	virtual bool Allow(const Object &that) const { Object *obj = (Object *)&that;
		typedef Bool (__stdcall *Call)(Object *);
		return ((Call)__identifier("?Allow@PartitionFilterSameMapStatus@@MBE_NABVObject@@@Z"))(obj);
	}

	Object *m_object;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(const Object *obj, Int flags, Bool match) throw();	// 0x000EC770
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;

	const Object *m_obj;
	Int m_flags;
	Bool m_match;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual ~Rva0025ED50RootFilter() {}
	// Retail's vtable slot [1] is 0x0043E748 = ?j_0003e748 (target 0x001DCD70).
	virtual bool Allow(const Object &that) const { Object *obj = (Object *)&that;
		typedef Bool (__stdcall *Call)(Object *);
		return ((Call)__identifier("?rva001dcd70@@YGHPAVObj001DCD70@@@Z"))(obj);
	}
};

struct Rva0025ED50Entry
{
	Object *object;
	UnsignedInt unknown04;
};

struct Rva0025ED50ResultData
{
	std::vector<Rva0025ED50Entry> entries;
	Rva0025ED50Entry *current;
	Int references;
};

struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { std::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct Rva0025ED50WideResult
{
	Rva0025ED50ResultData *value;

	Rva0025ED50WideResult();
	Rva0025ED50WideResult(const Rva0025ED50WideResult &);
	~Rva0025ED50WideResult()
	{
		if (--value->references == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(value);
	}

	Object *next(Object *&object)
	{
		if (value->current == value->entries.end())
			return 0;
		object = (value->current++)->object;
		return object;
	}
};

class PartitionManager
{
public:
	Rva0025ED50WideResult iterate(const Coord3D *, Real, IterOrderType, PartitionFilter *, Bool);
};
extern PartitionManager *ThePartitionManager;

// ---- module ----


struct BezierProjectileBehaviorModuleData
{
	unsigned char m_pad00[0x3c];
	Int m_fxLeadSteps;					// +0x3C burst lead, frames before the end
	unsigned char m_pad40[8];
	Bool m_flag48;					// +0x48 tumble
	Bool m_enabled;					// +0x49 orient to flight path
	unsigned char m_pad4a[0x84 - 0x4a];
	Real m_flightPathAdjustDistPerFrame;					// +0x84 flight path adjust distance per frame
	unsigned char m_pad88[0xa4 - 0x88];
	Int m_invalidA4;				// +0xA4 special model condition (-1 none)
	Real m_valueA8;					// +0xA8 burst radius
};

class Module
{
public:
	virtual ~Module() {}
	const BezierProjectileBehaviorModuleData *m_moduleData;	// +0x04
	Object *m_object;					// +0x08
};

class BehaviorModuleInterface
{
public:
	virtual void getBehaviorModuleInterface() = 0;
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
};

class BezierProjectileInterface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0C(Object *victim);
};

class BezierProjectileSecondary
{
public:
	virtual void slot00();
};

class UpdateModule : public Module, public BehaviorModuleInterface, public UpdateModuleInterface
{
public:
	UnsignedInt m_nextCallFrameAndPhase;		// +0x14
	Int m_indexInLogic;				// +0x18
	Int m_currentUpdatePhase;			// +0x1C
};

class BezierProjectileBehavior
	: public UpdateModule, public BezierProjectileInterface, public BezierProjectileSecondary
{
public:
	virtual UpdateSleepTime update();
	void projectileFire();

private:
	Bool calcFlightPath(Bool recalcNumSegments);

private:

	// 0x001EFCE0
	UpdateSleepTime calcSleepTime() const
	{
		return m_flightPath.size() > 0 ? UPDATE_SLEEP_NONE : UPDATE_SLEEP_FOREVER;
	}

public:
	ObjectID m_launcherID;				// +0x28
	Coord3D m_at2C;					// +0x2C
	ObjectID m_victimID;				// +0x38
	WeaponTemplate *m_aimWeapon;				// +0x3C
	const WeaponTemplate *m_at40;			// +0x40
	std::vector<Coord3D> m_flightPath;		// +0x44
	Coord3D m_flightPathStart;			// +0x50
	Coord3D m_flightPathEnd;			// +0x5C
	Real m_flightPathSpeed;				// +0x68
	Int m_flightPathSegments;			// +0x6C
	Int m_currentFlightPathStep;			// +0x70
	UnsignedInt m_extraBonusFlags;			// +0x74
	Int m_altCurve;					// +0x78
	unsigned char m_at7C[4];			// +0x7C list
	Bool m_hasDetonated;				// +0x80
	Real m_heightScale;				// +0x84
};

// The inlined normalize at retail +0x3F4..+0x463 accumulates its
// length-squared products in X, Z, Y order (retail +0x408 loads the component
// slots +0x20, +0x28, +0x24).  The shared WWMath vector3.h Length2() spelling
// compiles to X, Y, Z from this TU, so keep the retail order in a local
// force-inlined Normalize twin and leave the shared header untouched.
static WWINLINE void BfmeRetailOrderNormalize(Vector3 &v)
{
	float len2 = v.X*v.X;
	len2 += v.Z*v.Z;
	len2 += v.Y*v.Y;
	if (len2 != 0.0f)
	{
		float oolen = WWMath::Inv_Sqrt(len2);
		v.X *= oolen;
		v.Y *= oolen;
		v.Z *= oolen;
	}
}

// ?update@BezierProjectileBehavior@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime BezierProjectileBehavior::update()
{
	const BezierProjectileBehaviorModuleData *moduleData = m_moduleData;
	Object *obj = m_object;
	if (!moduleData || !obj)
		return UPDATE_SLEEP_FOREVER;

	Int size = m_flightPath.size();
	if (m_currentFlightPathStep >= size)
	{
		slot0C(0);
		return calcSleepTime();
	}

	if (moduleData->m_fxLeadSteps != 0 && m_currentFlightPathStep == size - moduleData->m_fxLeadSteps)
	{
		if (!(obj->m_modelConditionBits & 0x20000))
		{
			obj->m_modelConditionBits |= 0x20000;
			obj->notifyModelConditionChanged();
		}
		if (moduleData->m_invalidA4 != -1)
		{
			if (TheWritableGlobalData->m_ec8)
			{
				Coord3D pos;
				pos.x = m_flightPathEnd.x;
				pos.y = m_flightPathEnd.y;
				pos.z = m_flightPathEnd.z;
				pos.z = TheTerrainLogic->getGroundHeight(pos.x, pos.y, 0);
				TheTacticalView->addIcon(&pos, moduleData->m_valueA8, 0xFFFF00FF, 0);
			}
			Rva0025ED50WideResult iterator = ThePartitionManager->iterate(
				&m_flightPathEnd, moduleData->m_valueA8, ITER_SORTED_NEAR_TO_FAR,
				PartitionFilterRelationship(obj, 7, false).link(
					Rva0025ED50RootFilter().link(&Rva0025ED50ObjectFilter(obj))), true);
			Object *other;
			while (iterator.next(other))
			{
				if (other != obj)
					other->bfmeApplySpecialModelCondition(moduleData->m_invalidA4, obj, 1);
			}
		}
	}

	if (m_victimID != 0 && moduleData->m_flightPathAdjustDistPerFrame > 0.0f)
	{
		Object *victim = TheGameLogic->findObjectByID(m_victimID);
		if (victim)
		{
			Coord3D aim;
			Coord3D newVictimPos = *m_aimWeapon->j_00001c17(&aim, obj, victim, 1);
			Coord3D delta;
			delta.x = newVictimPos.x - m_flightPathEnd.x;
			delta.y = newVictimPos.y - m_flightPathEnd.y;
			delta.z = newVictimPos.z - m_flightPathEnd.z;
			Real distVictimMovedSqr = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
			if (distVictimMovedSqr > 0.1f)
			{
				Real distVictimMoved = sqrtf(distVictimMovedSqr);
				if (distVictimMoved > moduleData->m_flightPathAdjustDistPerFrame)
					distVictimMoved = moduleData->m_flightPathAdjustDistPerFrame;
				delta.normalize();
				m_flightPathEnd.x += distVictimMoved * delta.x;
				m_flightPathEnd.y += distVictimMoved * delta.y;
				m_flightPathEnd.z += distVictimMoved * delta.z;
				if (!calcFlightPath(false))
				{
					projectileFire();
					return calcSleepTime();
				}
			}
		}
	}

	const Coord3D *flightStep = &m_flightPath[m_currentFlightPathStep];

	if (moduleData->m_enabled && !moduleData->m_flag48)
	{
		Real drop = m_heightScale * 20.0f;
		Coord3D prevPos;
		Coord3D curPos;
		if (m_currentFlightPathStep > 0)
			prevPos = m_flightPath[m_currentFlightPathStep - 1];
		else
		{
			prevPos = m_flightPath[m_currentFlightPathStep];
			prevPos.z -= drop;
		}
		if (m_currentFlightPathStep < size - 1)
			curPos = m_flightPath[m_currentFlightPathStep + 1];
		else
		{
			curPos = m_flightPath[m_currentFlightPathStep];
			curPos.z -= drop;
		}
		Vector3 curDir(curPos.x - prevPos.x, curPos.y - prevPos.y, curPos.z - prevPos.z);
		BfmeRetailOrderNormalize(curDir);
		Matrix3D orientMtx;
		orientMtx.buildTransformMatrix(Vector3(flightStep->x, flightStep->y, flightStep->z), curDir);
		((Thing *)obj)->rva00132200(&orientMtx);
	}
	else
	{
		obj->setPosition(flightStep);
	}

	if (m_currentFlightPathStep < size - 1)
	{
		obj->setExtraPos(m_flightPath[m_currentFlightPathStep + 1]);
	}
	else
	{
		Coord3D pos;
		pos.x = obj->getPosition()->x;
		pos.y = obj->getPosition()->y;
		pos.z = obj->getPosition()->z;
		Coord3D next;
		next.x = flightStep->x;
		next.y = flightStep->y;
		next.z = flightStep->z;
		next.scale(2.0f);
		next.sub(&pos);
		obj->setExtraPos(next);
	}

	if (m_victimID != 0)
	{
		Object *victim = TheGameLogic->findObjectByID(m_victimID);
		if (victim)
		{
			Coord3D top;
			top.x = victim->getPosition()->x;
			top.y = victim->getPosition()->y;
			top.z = victim->getPosition()->z;
			top.z += victim->m_geometryInfo.getMaxHeightAbovePosition() * 0.5f;
			if (top.length() < victim->m_geometryInfo.m_boundingSphereRadius + m_flightPathSpeed)
				slot0C(victim);
		}
	}

	Int oldLayer = obj->getLayer();
	const Coord3D *pos = obj->getPosition();
	PathfindLayerEnum newLayer = TheTerrainLogic->getHighestLayerForDestination(pos, false);
	obj->setLayer(newLayer);

	if (oldLayer != LAYER_GROUND && newLayer == LAYER_GROUND)
	{
		Coord3D tmp;
		tmp.x = pos->x;
		tmp.y = pos->y;
		tmp.z = 9999.0f;
		PathfindLayerEnum testLayer = TheTerrainLogic->getHighestLayerForDestination(&tmp, false);
		if (testLayer == oldLayer)
		{
			tmp.z = TheTerrainLogic->getLayerHeight(tmp.x, tmp.y, testLayer, 0, true) + 2.0f;
			obj->setPosition(&tmp);
			projectileFire();
			return calcSleepTime();
		}
	}

	++m_currentFlightPathStep;
	return calcSleepTime();
}
