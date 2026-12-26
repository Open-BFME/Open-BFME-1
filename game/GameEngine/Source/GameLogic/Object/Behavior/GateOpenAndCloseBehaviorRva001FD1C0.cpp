// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source
// stlport
//
// Retail 0x001FD1C0 (722 B): the gate's push-out scan. A 30-high cylinder with
// the gate template's radius is moved ahead of the gate by 0.66 of its radius;
// every object inside it that is alive, passes the kind and status filters and
// has an AI is told to move away from the gate. BFME 2 has the same routine at
// 0x00498FAA (GateOpenAndCloseBehavior.cpp in open-bfme-2).
//
// The collide filter assigns its members in the constructor body, in order, and
// the position is read back through a volatile view before the push offset is
// added; both carry retail's register and x87 operand order.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include <bitset>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/Enums/KindOfType.h"
#include "../../../../Include/Common/Enums/GeometryType.h"
#include "../../../../Include/Common/Enums/DistanceCalculationType.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"
#include "GameLogic/command_source_type.h"

class Object;

// BFME's 0x5C-byte GeometryInfo (see GeometryInfoConstructor.cpp).
class GeometryInfo
{
public:
	GeometryInfo(GeometryType type, Bool isSmall, Real height,
		Real majorRadius, Real minorRadius);
	virtual ~GeometryInfo();

	Real getRadiusAt10() const { return m_radius10; }
	Real getBoundingSphereRadius() const { return m_boundingSphereRadius; }

private:
	Bool m_isSmall;
	UnsignedInt m_word08;
	UnsignedInt m_word0c;
	Real m_radius10;
	Real m_boundingSphereRadius;
	UnsignedByte m_unmodelled18[0x44];
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *_vptr;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	const GeometryInfo &getTemplateGeometryInfo() const { return m_geometryInfo; }

private:
	UnsignedByte m_unmodelled08[0x58];
	GeometryInfo m_geometryInfo;
};

class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl == 0)
			return 0;
		if (tmpl->m_nextOverride)
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}
	const Coord3D *getPosition() const { return &m_cachedPos; }
	Real getOrientation() const { return m_cachedAngle; }
	void getUnitDirectionVector2D(Coord3D &dir) const;

private:
	void *_vptr;
	const ThingTemplate *m_template;
	UnsignedByte m_transform[0x30];
	Coord3D m_cachedPos;
	Real m_cachedAngle;
};

class AICommandInterface
{
public:
	virtual void aiDoCommand(const void *parms) = 0;
	void aiMoveAwayFromUnit(Object *unit, CommandSourceType cmdSource);
};

class UpdateModule
{
public:
	virtual ~UpdateModule();

private:
	UnsignedByte m_unmodelled04[0x1c];
};

class AIUpdateInterface : public UpdateModule, public AICommandInterface
{
};

class BfmeThingEP;
class Gen_0026F630
{
public:
	Bool bfmeMatches(const BfmeThingEP *thing) const;
};

class Object : public Thing
{
public:
	AIUpdateInterface *getAI() const { return m_ai; }

private:
	UnsignedByte m_unmodelled48[0x204 - 0x48];
	AIUpdateInterface *m_ai;
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags() {}
	BitFlags(BogusInitType k, Int idx1)
	{
		m_bits.set(idx1);
	}
	BitFlags(BogusInitType k, Int idx1, Int idx2, Int idx3, Int idx4) throw();

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<192> KindOfMaskType;
typedef BitFlags<86> ObjectStatusMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;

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

class PartitionFilterWouldCollide : public PartitionFilter
{
public:
	PartitionFilterWouldCollide(const Coord3D &pos, const GeometryInfo &geom,
		Real angle, Bool desired)
	{
		m_position.x = pos.x;
		m_position.y = pos.y;
		m_position.z = pos.z;
		m_geom = &geom;
		m_angle = angle;
		m_desired = desired;
	}
	virtual bool Allow(const Object &) const;

	Coord3D m_position;
	const GeometryInfo *m_geom;
	Real m_angle;
	Bool m_desired;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(
		const KindOfMaskType &mustBeSet, const KindOfMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual bool Allow(const Object &) const;

	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

// The status filter, vtable 0x010A40B4; out-of-line constructor 0x001FC280.
class Rva001FC280VptrZeroBlockObject : public PartitionFilter
{
public:
	Rva001FC280VptrZeroBlockObject(const ObjectStatusMaskType &mustBeSet,
		const ObjectStatusMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual bool Allow(const Object &) const;

	ObjectStatusMaskType m_mustBeSet;
	ObjectStatusMaskType m_mustBeClear;
};

// Member-less filter, vtable 0x010860B0, spelled as in
// BuildAssistant_moveObjectsForConstruction.cpp.
extern "C" int __identifier("?g_target_000FBDC0@@3HA");
class __declspec(novtable) Rva000FBDC0Filter : public PartitionFilter
{
public:
	Rva000FBDC0Filter() { *(volatile void **)this = (void *)&__identifier("?g_target_000FBDC0@@3HA"); }
	virtual bool Allow(const Object &) const;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

struct SimpleObjectIteratorClump
{
	Object *m_object;
	Int m_distanceBits;
};

struct SimpleObjectIterator
{
	_STL::vector<SimpleObjectIteratorClump> m_entries;
	SimpleObjectIteratorClump *m_cursor;
	Int m_refCount;
};

struct BfmeWideResult
{
	SimpleObjectIterator *m_mpo;
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_mpo->m_refCount == 0)
			delete m_mpo;
	}

	Object *next() const
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return 0;
		SimpleObjectIteratorClump *cursor = m_mpo->m_cursor;
		Object *object = cursor->m_object;
		++cursor;
		m_mpo->m_cursor = cursor;
		return object;
	}
};

class PartitionManager;
class BfmeWideForwardC
{
private:
	UnsignedByte m_pad[0x0c];
	void *m_source;

public:
	BfmeWideResult bfmeForwardWideC(Int a, Real b, Int c, Int d, Int e);
};

extern PartitionManager *ThePartitionManager;

class GateOpenAndCloseBehavior
{
public:
	void rva001FD1C0();

private:
	void pushAway(Object *unit)
	{
		Object *us = m_object;
		if (!us)
			return;
		AIUpdateInterface *ai = unit->getAI();
		if (!ai)
			return;
		if (((const Gen_0026F630 *)ai)->bfmeMatches((const BfmeThingEP *)us))
			return;
		ai->aiMoveAwayFromUnit(us, CMD_FROM_AI);
	}

	UnsignedByte m_unmodelled00[0x0c];
	Object *m_object;
};

void GateOpenAndCloseBehavior::rva001FD1C0()
{
	Object *us = m_object;
	if (!us)
		return;

	Coord3D pos;
	const Coord3D *center = us->getPosition();
	pos.x = center->x;
	pos.y = center->y;
	pos.z = center->z;
	Real radius = us->getTemplate()->getTemplateGeometryInfo().getRadiusAt10();
	GeometryInfo geom(GEOMETRY_CYLINDER, false, 30.0f, radius, radius);
	Real offset = geom.getRadiusAt10() * 0.66;
	Coord3D dir;
	us->getUnitDirectionVector2D(dir);
	dir.x *= offset;
	dir.y *= offset;
	dir.z *= offset;
	volatile Coord3D *view = &pos;
	pos.x = view->x + dir.x;
	pos.y = view->y + dir.y;

	const BfmeWideResult &hits =
		((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
			(Int)&pos,
			geom.getBoundingSphereRadius() * 1.1f,
			FROM_BOUNDINGSPHERE_3D,
			(Int)Rva0025ED50RootFilter().link(&Rva000FBDC0Filter())
				->link(&PartitionFilterAcceptByKindOf(KINDOFMASK_NONE,
					KindOfMaskType(KindOfMaskType::kInit, KINDOF_INERT,
						KINDOF_BASE_FOUNDATION, KINDOF_WALK_ON_TOP_OF_WALL, KINDOF_IMMOBILE)))
				->link(&Rva001FC280VptrZeroBlockObject(ObjectStatusMaskType(),
					ObjectStatusMaskType(ObjectStatusMaskType::kInit, 37)))
				->link(&PartitionFilterWouldCollide(pos, geom,
					us->getOrientation(), true)),
			0);

	Object *them;
	while ((them = hits.next()) != 0)
		pushAway(them);
}
