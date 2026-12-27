// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// Path::bfmeFinishTurnArc, retail 0x003FEBB0, 1990 bytes.
//
// Rounds the corner of a path at its middle node: both legs are moved sideways
// by the turn radius, the crossing of the moved legs is the centre of the arc,
// and the points of the arc are appended to the path. A corner that is too
// sharp, too shallow or a waypoint is appended as it is.
//
// The statement order follows the Open BFME 2 twin (PathRva00364AA2.cpp).
// BFME 1 allocates its path nodes with plain new and passes no waypoint ID.
#include "vector3.h"
#include "vector2.h"
#include "lineseg.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

// class-gate: allow Coord3D the function copies positions through a user copy constructor and the canonical struct has none
struct Coord3D
{
	Coord3D() {}
	Coord3D(const Coord3D &c) : x(c.x), y(c.y), z(c.z) {}
	void set(Real ax, Real ay, Real az) { x = ax; y = ay; z = az; }

	Real x, y, z;
};

float ACos(float);
// The bodies of the matched rows 0x003FD650 and 0x0016A4B0 below are visible so
// that the compiler knows they do not keep the addresses they receive.
inline __declspec(noinline) Real bfmeUnitAngle(const Coord3D *a, const Coord3D *b)
{
	Real dot = a->z * b->z + a->y * b->y + a->x * b->x;
	if (dot > 1.0f)
		return 0.0f;
	if (dot < -1.0f)
		dot = -1.0f;
	else if (dot >= 0.99f)
		return 0.0f;
	Real result = ACos(dot);
	return result;
}

// Keep the same coordinate copy as PathAppendNodeCopy.cpp.
static __forceinline Coord3D &copyCoordinates(Coord3D &destination, const Coord3D &source)
{
	destination.x = source.x;
	destination.y = source.y;
	destination.z = source.z;
	return destination;
}

class PathNode
{
public:
	PathNode(const Coord3D *pos, PathfindLayerEnum layer)
	{
		m_next = 0;
		m_prev = 0;
		m_nextOpti = 0;
		copyCoordinates(m_pos, *pos);
		m_layer = layer;
		m_canOptimize = false;
		m_waypointID = 0x7FFFFFFF;
	}
	const Coord3D *getPosition() const { return &m_pos; }
	void setNextOptimized(PathNode *node);
	PathfindLayerEnum getLayer() const { return m_layer; }

	PathNode *m_next;							// +0x00
	PathNode *m_prev;							// +0x04
	PathNode *m_nextOpti;						// +0x08
	Coord3D m_pos;								// +0x0C
	PathfindLayerEnum m_layer;					// +0x18
	Bool m_canOptimize;							// +0x1C
	Int m_waypointID;							// +0x20
};
class Path
{
public:
	void appendNode(const PathNode *source);
	void appendNode(const Coord3D *pos, PathfindLayerEnum layer);
	Int bfmeScaledCount(Real angle, Real radius);
	void bfmeFinishTurnArc(PathNode *prev, PathNode *cur, PathNode *next, Real radius);

	unsigned char m_bfmeHead[4];
	PathNode *m_path;							// +0x04
	PathNode *m_pathTail;						// +0x08
	Bool m_isOptimized;							// +0x0C
};
inline __declspec(noinline) void Path::appendNode(const Coord3D *pos, PathfindLayerEnum layer)
{
	if (m_isOptimized && m_pathTail)
	{
		if (pos->x == m_pathTail->m_pos.x && pos->y == m_pathTail->m_pos.y)
			return;
	}
	PathNode *node = new PathNode(pos, layer);
	PathNode *tail = m_pathTail;
	if (tail)
	{
		tail->m_next = node;
		if (node)
			node->m_prev = tail;
	}
	if (m_isOptimized && m_pathTail)
		m_pathTail->setNextOptimized(node);
	m_pathTail = node;
	if (m_path == 0)
		m_path = node;
}

void Path::bfmeFinishTurnArc(PathNode *prev, PathNode *cur, PathNode *next, Real radius)
{
	Coord3D prevPos(*prev->getPosition());
	Coord3D curPos(*cur->getPosition());
	Coord3D nextPos(*next->getPosition());
	prevPos.z = curPos.z;
	nextPos.z = curPos.z;
	LineSegClass seg1(Vector3(prevPos.x, prevPos.y, 0), Vector3(curPos.x, curPos.y, 0));
	LineSegClass seg2(Vector3(curPos.x, curPos.y, 0), Vector3(nextPos.x, nextPos.y, 0));
	Real minLen = seg1.Get_Length();
	if (seg2.Get_Length() < minLen)
		minLen = seg2.Get_Length();
	if (radius > minLen * 0.75f)
		radius = minLen * 0.75f;
	Vector2 a, b, c, d;
	Bool turnLeft;
	if (Vector3::Cross_Product_Z(seg1.Get_Dir(), seg2.Get_Dir()) < 0.0f)
	{
		a.Set(prevPos.x, prevPos.y);
		b.Set(curPos.x, curPos.y);
		c = b;
		d.Set(nextPos.x, nextPos.y);
		turnLeft = true;
	}
	else
	{
		d.Set(prevPos.x, prevPos.y);
		c.Set(curPos.x, curPos.y);
		b = c;
		a.Set(nextPos.x, nextPos.y);
		turnLeft = false;
		seg1.Set(Vector3(a.X, a.Y, 0), Vector3(b.X, b.Y, 0));
		seg2.Set(Vector3(c.X, c.Y, 0), Vector3(d.X, d.Y, 0));
	}
	Real angle = bfmeUnitAngle((const Coord3D *)&seg1.Get_Dir(), (const Coord3D *)&seg2.Get_Dir());
	if (angle < 0.7225663304328919)
		radius *= 1.75f;
	if (cur->m_waypointID != 0x7FFFFFFF || angle > 1.7278761f)
	{
		appendNode(cur);
		return;
	}
	Vector3 v1 = seg1.Get_Dir() * radius;
	Vector3 v2 = radius * seg2.Get_Dir();
	v1.Rotate_Z(-1.5707963705062866f);
	v2.Rotate_Z(-1.5707963705062866f);
	Vector3 p0 = Vector3(a.X, a.Y, 0) + v1;
	Vector3 p1 = Vector3(b.X, b.Y, 0) + v1;
	LineSegClass off1(p0, p1);
	p0 = Vector3(c.X, c.Y, 0) + v2;
	p1 = Vector3(d.X, d.Y, 0) + v2;
	LineSegClass off2(p0, p1);
	Vector3 center;
	Vector3 other;
	Real fraction;
	Real arc;
	{
		Vector3 n1 = v1;
		Vector3 n2 = v2;
		n1.Normalize();
		n2.Normalize();
		arc = bfmeUnitAngle((const Coord3D *)&n1, (const Coord3D *)&n2);
	}
	{
		Int count = bfmeScaledCount(arc, radius);
		if (count < 2)
		{
			appendNode(cur);
			return;
		}
		Real step = arc / count;
		if (!off1.Find_Intersection(off2, &center, &fraction, &other, &fraction))
			return;
		Coord3D pt;
		if (turnLeft)
		{
			Vector3 q = center - v1;
			pt.set(q.X, q.Y, curPos.z);
			appendNode(&pt, cur->getLayer());
			v1 *= -1.0f;
			for (Int i = 1; i < count; ++i)
			{
				q = center + v1;
				v1.Rotate_Z(-step);
				pt.set(q.X, q.Y, curPos.z);
				appendNode(&pt, cur->getLayer());
			}
			Vector3 t = center - v2;
			pt.set(t.X, t.Y, curPos.z);
			appendNode(&pt, cur->getLayer());
			cur->m_pos = pt;
		}
		else
		{
			Vector3 q = center - v2;
			pt.set(q.X, q.Y, curPos.z);
			appendNode(&pt, cur->getLayer());
			v2 *= -1.0f;
			for (Int i = 1; i < count; ++i)
			{
				v2.Rotate_Z(step);
				q = center + v2;
				pt.set(q.X, q.Y, curPos.z);
				appendNode(&pt, cur->getLayer());
			}
			Vector3 t = center - v1;
			pt.set(t.X, t.Y, curPos.z);
			appendNode(&pt, cur->getLayer());
			cur->m_pos = pt;
		}
	}
}
