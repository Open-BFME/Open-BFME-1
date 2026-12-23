// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// Path::bfmeBuildTurnArc, retail 0x003FFB50, 2139 bytes.
//
// Bends the path at an optimized node into a circular arc, so that a unit that
// faces the input direction turns towards the next node. With useChecks set it
// only tests that the arc can be walked; without it the points of the arc are
// appended, and the corner where the arc ends is rounded as well.
//
// The statement order follows the Open BFME 2 twin (PathRva00365309.cpp).
// BFME 1 allocates its path nodes with plain new and passes no
// waypoint ID.
#include "vector3.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

// class-gate: allow Coord3D retail calls Coord3D::Add with a Coord3DBase here and the canonical struct has neither
struct Coord3DBase
{
	Real x, y, z;
};
struct Coord3D : public Coord3DBase
{
	Coord3D() {}
	Coord3D(const Coord3D &c) { x = c.x; y = c.y; z = c.z; }
	Coord3D &Add(const Coord3DBase &that);
	void scale(Real s) { x *= s; y *= s; z *= s; }
};

float ACos(float);
// The body of the matched row 0x003FD650: with it visible the compiler knows the
// call does not keep the addresses it receives.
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
static __forceinline Real angleBetween(const Vector3 &a, const Vector3 &b) { return bfmeUnitAngle((const Coord3D *)&a, (const Coord3D *)&b); }

class PathNode
{
public:
	__declspec(noinline) PathNode(const Coord3D *pos, PathfindLayerEnum layer)
	{
		m_next = 0;
		m_prev = 0;
		m_nextOpti = 0;
		m_pos.x = pos->x; m_pos.y = pos->y; m_pos.z = pos->z;
		m_layer = layer;
		m_canOptimize = false;
		m_waypointID = 0x7FFFFFFF;
	}
	PathfindLayerEnum getLayer() const { return m_layer; }

	PathNode *m_next;							// +0x00
	PathNode *m_prev;							// +0x04
	PathNode *m_nextOpti;						// +0x08
	Coord3D m_pos;								// +0x0C
	PathfindLayerEnum m_layer;					// +0x18
	Bool m_canOptimize;							// +0x1C
	Int m_waypointID;							// +0x20
};

class Object;
struct BfmeArcFlags;
class Path
{
public:
	void appendNode(const PathNode *source);
	void appendNode(const Coord3D *pos, PathfindLayerEnum layer);
	Int bfmeScaledCount(Real angle, Real radius);
	void bfmeFinishTurnArc(PathNode *prev, PathNode *cur, PathNode *next, Real radius);
	Bool bfmeBuildTurnArc(Object *obj, PathNode *node, const Coord3D *input, BfmeArcFlags *options, Int surfaces, Real maxAngle, Int blocked);

	unsigned char m_bfmeHead[4];
	PathNode *m_path;							// +0x04
	PathNode *m_pathTail;						// +0x08
	Bool m_isOptimized;							// +0x0C
};

class Pathfinder
{
public:
	Bool validMovementPosition(const Coord3D *pos, PathfindLayerEnum layer, UnsignedInt surfaces, Object *obj);
	Int isLinePassable(Object *obj, Int surfaces, PathfindLayerEnum layer, const Coord3D *from, const Coord3D *to, Int blocked, Int a, Int b);
};
class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

	unsigned char m_pad00[0x0C];
	Pathfinder *m_pathfinder;					// +0x0C
};
extern AI *TheAI;

class Rva001B59FloatView
{
public:
	Real getSecondFloat() const;
};
class Rva001BDFF0
{
public:
	Int get();
};

struct BfmeArcFlags
{
	Bool useChecks;								// +0x00
	Bool flip;									// +0x01
	Real maxRadius;								// +0x04
	Bool skipNewNode;							// +0x08
};

Bool Path::bfmeBuildTurnArc(Object *obj, PathNode *node, const Coord3D *input, BfmeArcFlags *options, Int surfaces, Real maxAngle, Int blocked)
{
	PathNode *next = node->m_nextOpti;
	if (node->m_waypointID != 0x7FFFFFFF || !next)
	{
		if (!options->useChecks)
			appendNode(node);
		return true;
	}
	Real radius = options->maxRadius;
	Coord3D start = node->m_pos;
	Coord3D dest = next->m_pos;
	{
		Vector3 d(dest.x - start.x, dest.y - start.y, dest.z - start.z);
		Real halfLength = sqrtf(d.Y * d.Y + d.Z * d.Z + d.X * d.X) * 0.5f;
		if (halfLength < radius)
			radius = halfLength;
	}
	Vector3 direction(input->x, input->y, input->z);
	direction.Normalize();
	Vector3 towards(dest.x - start.x, dest.y - start.y, dest.z - start.z);
	towards.Normalize();
	Real sign = Vector3::Cross_Product_Z(direction, towards) > 0.0f ? 1 : -1;
	Bool positive = true;
	Real bend = angleBetween(direction, towards);
	if (bend < 0.19634955f || bend > maxAngle)
	{
		if (!options->useChecks)
			appendNode(node);
		return true;
	}
	Real rotation = 1.5707963705062866f;
	if (options->flip)
	{
		if (bend < 1.5707963705062866)
		{
			options->flip = false;
			if (options->useChecks)
				return false;
		}
		else
			sign = -sign;
	}
	if (sign < 0.0f)
	{
		positive = false;
		rotation = -rotation;
	}
	Vector3 offset = direction;
	offset.Rotate_Z(rotation);
	offset *= radius;
	if (!options->useChecks)
		appendNode(node);
	Coord3D center = node->m_pos;
	center.x += offset.X;
	center.y += offset.Y;
	Vector3 toDest(dest.x, dest.y, dest.z);
	toDest.X -= center.x;
	toDest.Y -= center.y;
	Vector3 radial = toDest;
	radial.Rotate_Z(-rotation);
	radial.Normalize();
	radial *= radius;
	Coord3D end = center;
	end.x += radial.X;
	end.y += radial.Y;
	offset *= -1.0f;
	Vector3 firstRadial = offset;
	firstRadial.Z = 0.0f;
	firstRadial.Normalize();
	Vector3 secondRadial = radial;
	secondRadial.Z = 0.0f;
	secondRadial.Normalize();
	Real sweep = angleBetween(firstRadial, secondRadial);
	Real radialSign = Vector3::Cross_Product_Z(secondRadial, firstRadial) > 0.0f ? 1 : -1;
	if (radialSign == sign)
		sweep = 6.2831855f - sweep;
	Vector3 remainder(dest.x, dest.y, 0.0f);
	remainder.X -= end.x;
	remainder.Y -= end.y;
	remainder.Normalize();
	remainder.Rotate_Z(-rotation);
	Real extra = angleBetween(remainder, secondRadial);
	sweep += extra;
	if (options->flip)
		sweep = 6.2831855f - sweep;
	if (sweep > 4.712389f)
	{
		sweep -= 6.2831855f;
		if (sweep < 0.0f)
			sweep = 0.0f;
	}
	Int segments = bfmeScaledCount(sweep, radius);
	if (segments < 2)
		return true;
	if (!positive)
		sweep = -sweep;
	Real step = sweep / (Real)segments;
	for (Int i = 1; i <= segments; i++)
	{
		Vector3 point = offset;
		point.Rotate_Z(step * i);
		Coord3D position = center;
		position.x += point.X;
		position.y += point.Y;
		position.z = start.z;
		if (options->useChecks)
		{
			if (!TheAI->pathfinder()->validMovementPosition(&position, node->getLayer(), surfaces, obj))
				return false;
			if (i == segments && !(unsigned char)TheAI->pathfinder()->isLinePassable(obj, surfaces, node->getLayer(), &position, &dest, blocked, 0, 0))
				return false;
		}
		else
		{
			appendNode(&position, node->getLayer());
			node->m_pos = position;
		}
	}
	if (!options->useChecks && !options->skipNewNode)
	{
		PathNode *saved = new PathNode(&node->m_pos, LAYER_GROUND);
		dest.Add(node->m_pos);
		dest.scale(0.5f);
		node->m_pos = dest;
		const Rva001B59FloatView *locomotor = (const Rva001B59FloatView *)((Rva001BDFF0 *)obj)->get();
		if (locomotor)
			radius = locomotor->getSecondFloat();
		bfmeFinishTurnArc(saved, node, next, radius);
		if (saved)
			delete saved;
	}
	return true;
}
