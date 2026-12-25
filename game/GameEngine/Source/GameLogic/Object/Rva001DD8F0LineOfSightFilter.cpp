// cl: /DNDEBUG /MD /EHsc
//
// Rva001DD8F0LineOfSightFilter::allow, retail 0x001DD8F0, 264 bytes. This is
// BFME's form of Zero Hour's PartitionFilterLineOfSight::allow: a 12-byte
// partition filter (vptr, next, source object) that lets a candidate through
// when both the terrain and the pathfinder's obstacles leave the view open.
// Retail's thunk table contradicts Zero Hour's class name, so the class keeps an
// address-derived one. AIFindAllyNear, AutoAbilityBehaviorUpdate and
// SpecialAbilityUpdate reach it through ILT 0x00013E71 under the older spelling
// BfmeObjEQT.
//
// The template reads go through Zero Hour's OVERRIDE<ThingTemplate>, whose
// inline recursive getFinalOverride also settles the order in which retail loads
// the last call's receiver and arguments.

#include "../../../../Libraries/Include/Lib/Coord3D.h"

typedef bool Bool;
typedef int Int;
typedef float Real;
typedef unsigned int UnsignedInt;

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_nextOverride;
};

template <class T> class OVERRIDE
{
public:
	const T *operator*() const
	{
		if (!m_overridable)
			return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	operator const T *() const { return operator*(); }

	const T *m_overridable;
};

class ThingTemplate : public Overridable
{
public:
	UnsignedInt isKindOf(Int kind) const
	{
		return m_kindOf[kind >> 5] & (1u << (kind & 31));
	}

private:
	unsigned char m_beforeKindOf[0xc8 - 8];
	UnsignedInt m_kindOf[6];
};

class GeometryInfo
{
public:
	Real getMaxHeightAbovePosition() const;
};

// This unit's Object view emits an inline getGeometryInfo that differs from
// the retail copies; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define getGeometryInfo getGeometryInfo_LocalView
class Object
{
public:
	const ThingTemplate *getTemplate() const { return m_template; }
	UnsignedInt isKindOf(Int kind) const { return getTemplate()->isKindOf(kind); }
	const Coord3D *getPosition() const { return &m_cachedPos; }
	const GeometryInfo &getGeometryInfo() const { return *(const GeometryInfo *)m_geometryInfo; }

private:
	void *m_vtable;
	OVERRIDE<ThingTemplate> m_template;			// +0x04
	unsigned char m_unmodelled008[0x38 - 0x08];
	Coord3D m_cachedPos;						// +0x38
	unsigned char m_unmodelled044[0xac - 0x44];
	unsigned char m_geometryInfo[92];			// +0xAC
};

class Pathfinder
{
public:
	void bfmeAdjustLOSPoints(Coord3D *victimPos, Coord3D *origin);
	Bool isAttackViewBlockedByObstacle(const Object *source, const Object *target);
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

private:
	unsigned char m_unmodelled000[0x0c];
	Pathfinder *m_pathfinder;					// +0x0C
};
extern AI *TheAI;

class TerrainLogic
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0;
	virtual void slot03() = 0; virtual void slot04() = 0; virtual void slot05() = 0;
	virtual void slot06() = 0; virtual void slot07() = 0; virtual void slot08() = 0;
	virtual void slot09() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0;
	virtual Bool isClearLineOfSight(const Coord3D &pos, const Coord3D &posOther) const = 0;
};
extern TerrainLogic *TheTerrainLogic;

// Retail kind bits; neither is named here.
const Int KindOfAdjustsSightPoints = 32 + 27;
const Int KindOfSeesFromOwnPosition = 7;

class Rva001DD8F0LineOfSightFilter
{
public:
	virtual ~Rva001DD8F0LineOfSightFilter();
	virtual Bool allow(Object *other);

private:
	Rva001DD8F0LineOfSightFilter *m_next;
	const Object *m_obj;
};

// ?allow@Rva001DD8F0LineOfSightFilter@@UAE_NPAVObject@@@Z
Bool Rva001DD8F0LineOfSightFilter::allow(Object *other)
{
	const Coord3D *from = m_obj->getPosition();
	Coord3D origin;
	origin.x = from->x;
	origin.y = from->y;
	origin.z = from->z;
	const Coord3D *to = other->getPosition();
	Coord3D victimPos;
	victimPos.x = to->x;
	victimPos.y = to->y;
	victimPos.z = to->z;

	if (other->isKindOf(KindOfAdjustsSightPoints))
	{
		if (TheAI && TheAI->pathfinder())
			TheAI->pathfinder()->bfmeAdjustLOSPoints(&victimPos, &origin);
	}

	if (!m_obj->isKindOf(KindOfSeesFromOwnPosition))
		origin.z += m_obj->getGeometryInfo().getMaxHeightAbovePosition();
	victimPos.z += other->getGeometryInfo().getMaxHeightAbovePosition();

	if (!TheTerrainLogic->isClearLineOfSight(origin, victimPos))
		return false;

	AI *ai = TheAI;
	if (ai != 0 && ai->pathfinder()->isAttackViewBlockedByObstacle(m_obj, other))
		return false;
	return true;
}
