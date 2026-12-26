// cl: /DNDEBUG /MD /EHsc

// The caller identity remains unknown, so the class keeps the retail address.
// GeometryInfo::bfmeIntersects is the pinned retail callee at 0x0087F2F0.
// This TU uses its minimal non-polymorphic declaration because geometry.h
// describes the later polymorphic GeometryInfo layout.

#include "../../Include/Common/ScalarTypes.h"

#include "../../../Libraries/Include/Lib/Coord3D.h"


class GeometryInfo
{
public:
	bool bfmeIntersects(const Coord3D &thisPosition, Real thisAngle,
		const GeometryInfo &otherGeometry, const Coord3D &otherPosition,
		Real otherAngle) const;
};

class Rva001DD2E0Item
{
public:
	unsigned char m_head[0x38];
	Coord3D m_position;
	Real m_angle;
	unsigned char m_middle[0x64];
	GeometryInfo m_geometry;
};

class Object;

class PartitionFilterWouldCollide
{
public:
	virtual bool Allow(const Object &object) const;

	void *m_next;
	Coord3D m_position;
	GeometryInfo *m_geometry;
	Real m_angle;
	bool m_kind;
};

bool PartitionFilterWouldCollide::Allow(const Object &object) const
{
	const Rva001DD2E0Item *item = reinterpret_cast<const Rva001DD2E0Item *>(&object);
	int value = *reinterpret_cast<const int *>(&item->m_angle);
	volatile int keep = value;

	return m_geometry->bfmeIntersects(m_position, m_angle, item->m_geometry,
		item->m_position, item->m_angle) == m_kind;
}

// ?Allow@PartitionFilterWouldCollide@@UBE_NABVObject@@@Z
