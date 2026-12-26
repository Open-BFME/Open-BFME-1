// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x000FEF90, 613 bytes, between the BuildAssistant bodies: looks for an
// allied object that is in the way of a structure about to be placed. It asks
// the partition manager for everything within 1.1 bounding sphere radii of the
// position that the new structure would collide with, and returns true for the
// first object of kind 103 that is an ally of the given object, has no
// projectile interface answering true in slot 3, and whose centre is less than
// half its own bounding circle radius away.
// The thunk table rules out a BuildAssistant member name, so the owner stays
// address-derived. The receiver and the last argument are not used.
#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum Relationship
{
	ENEMIES,
	NEUTRAL,
	ALLIES
};

enum
{
	KIND_103_MASK = 0x80	// kind 103 in the fourth word
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;	// +0x04
};

class GeometryInfo
{
public:
	Real getBoundingCircleRadius() const { return m_boundingCircleRadius; }
	Real getBoundingSphereRadius() const { return m_boundingSphereRadius; }

private:
	unsigned char m_pad00[0x10];
	Real m_boundingCircleRadius;	// +0x10
	Real m_boundingSphereRadius;	// +0x14
};

class ThingTemplate : public Overridable
{
public:
	const ThingTemplate *friend_getFinalOverride() const
	{
		return m_nextOverride ? static_cast<const ThingTemplate *>(m_nextOverride->getFinalOverride()) : this;
	}
	const GeometryInfo &getTemplateGeometryInfo() const { return m_geometryInfo; }
	UnsignedInt getKindOfWord(Int word) const { return m_kindof[word]; }

private:
	unsigned char m_pad08[0x60 - 0x08];
	GeometryInfo m_geometryInfo;	// +0x60
	unsigned char m_pad78[0xC8 - 0x78];
	UnsignedInt m_kindof[4];	// +0xC8
};

class ProjectileUpdateInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual Bool slot0C() = 0;
};

class Object
{
public:
	Relationship getRelationship(const Object *that) const;
	ProjectileUpdateInterface *getProjectileUpdateInterface() const;

	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return m_template->friend_getFinalOverride();
	}
	UnsignedInt getKindOfWord(Int word) const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl != 0 && tmpl->m_nextOverride != 0)
			tmpl = static_cast<const ThingTemplate *>(tmpl->m_nextOverride->getFinalOverride());
		return tmpl->getKindOfWord(word);
	}
	const Coord3D *getPosition() const { return &m_position; }

private:
	void *m_vtable;
	const ThingTemplate *m_template;	// +0x04
	unsigned char m_pad08[0x38 - 0x08];
	Coord3D m_position;	// +0x38
};

struct ResultEntry
{
	Object *object;
	Real distance;
};

struct ResultData
{
	_STL::vector<ResultEntry> entries;
	ResultEntry *current;
	Int references;
};

// Owning result of the partition query, returned through a hidden pointer.
struct BfmeWideResult
{
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--value->references == 0)
			delete value;
	}

	Object *next()
	{
		if (value->current == value->entries.end())
			return 0;
		return (value->current++)->object;
	}

	ResultData *value;
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(Int position, Real range, Int order, Int filter, Int flag);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

private:
	PartitionFilter *m_next;
};

// Its allow() is defined in AerialPathfinder_separationPush.cpp (vtable 0x010860A0).
class PartitionFilterWouldCollide : public PartitionFilter
{
public:
	PartitionFilterWouldCollide(const Coord3D &position, const GeometryInfo &geometry,
		Real angle, Bool desired)
	{
		m_position.x = position.x;
		m_position.y = position.y;
		m_position.z = position.z;
		m_geometry = &geometry;
		m_angle = angle;
		m_desired = desired;
	}
	virtual bool Allow(const Object &) const;

private:
	Coord3D m_position;
	const GeometryInfo *m_geometry;
	Real m_angle;
	Bool m_desired;
};

class Rva000FEF90Task
{
public:
	Bool run(const Coord3D *position, const ThingTemplate *build, Real angle,
		const Object *builder, Int unused);
};

// ?run@Rva000FEF90Task@@QAE_NPBUCoord3D@@PBVThingTemplate@@MPBVObject@@H@Z
Bool Rva000FEF90Task::run(const Coord3D *position, const ThingTemplate *build, Real angle,
	const Object *builder, Int unused)
{
	BfmeWideResult iterator = (*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
		(Int)position, build->getTemplateGeometryInfo().getBoundingSphereRadius() * 1.1f, 3,
		(Int)&PartitionFilterWouldCollide(*position, build->getTemplateGeometryInfo(), angle, true), 0);

	Object *other;
	while ((other = iterator.next()) != 0)
	{
		if (!(other->getKindOfWord(3) & KIND_103_MASK))
			continue;
		if (builder->getRelationship(other) != ALLIES)
			continue;
		ProjectileUpdateInterface *projectile = other->getProjectileUpdateInterface();
		if (projectile && projectile->slot0C())
			continue;

		Coord3D delta;
		delta.x = other->getPosition()->x;
		delta.y = other->getPosition()->y;
		delta.z = other->getPosition()->z;
		delta.x -= position->x;
		delta.y -= position->y;
		delta.z -= position->z;
		Real lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
		Real distance = (Real)sqrt(lengthSquared);
		Real limit = other->getTemplate()->getTemplateGeometryInfo().getBoundingCircleRadius() * 0.5f;
		if (distance < limit)
			return true;
	}
	return false;
}
