// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x00401070 (ILT 0x00049DEB, 851 B): the BFME-only second pass that
// Pathfinder::buildActualPath, AIUpdateInterface::computeQuickPath and the
// AIUpdate path rebuild run after Path::optimize with the unit's direction
// vector. It rebuilds the optimized chain from the old node list through the
// locomotor's turn helpers, then frees the old nodes.
//
// The segment length has its own local instead of reusing dist, and the final
// free loop is a do/while; both carry retail's register choice.

#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

typedef int Int;
typedef float Real;
typedef bool Bool;
typedef int LocomotorSurfaceTypeMask;

// STLport's min/max: both return a reference to the chosen operand.
template <class T>
inline const T &stlMin(const T &a, const T &b)
{
	return b < a ? b : a;
}

template <class T>
inline const T &stlMax(const T &a, const T &b)
{
	return b > a ? b : a;
}

class Object;
class Thing;

enum
{
	INVALID_WAYPOINT_ID = 0x7fffffff
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathNode
{
public:
	const Coord3D *getPosition() const { return &m_pos; }
	const PathNode *getNextOptimized(Coord2D *dir, Real *dist) const;

	PathNode *m_next;
	PathNode *m_previous;
	PathNode *m_nextOpti;
	Coord3D m_pos;
	Int m_layer;
	Bool m_canOptimize;
	Int m_waypointID;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

private:
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
template <class T>
class OVERRIDE
{
public:
	const T *operator->() const
	{
		if (!m_overridable)
			return 0;
		return (T *)m_overridable->getFinalOverride();
	}

private:
	const T *m_overridable;
};

// Offsets from the retail LocomotorTemplate FieldParse table; +0x3C and +0x80
// have no parse entry and keep their offsets.
class LocomotorTemplate : public Overridable
{
public:
	Real getFloat03c() const { return m_float03c; }
	Real getFloat080() const { return m_float080; }

	char m_pad08[0x3c - 0x08];
	Real m_float03c;
	char m_pad40[0x6c - 0x40];
	Int m_behaviorZ;
	char m_pad70[0x80 - 0x70];
	Real m_float080;
	char m_pad84[0xd4 - 0x84];
	Int m_canMoveBackward;
};

// The matched accessors this body reaches keep their landed spellings.
class Rva001BDFF0
{
public:
	int get();
};

class Rva001B59FloatView
{
public:
	float getFirstFloat(void) const;
	float getSecondFloat(void) const;
};

class BfmeSub1CC_EC3
{
public:
	int queryBelowQuarter(void *obj);
};

class Locomotor
{
public:
	// The landed callee returns int; this caller tests only the low byte.
	unsigned char queryBelowQuarter(const Object *obj) { return (unsigned char)((BfmeSub1CC_EC3 *)this)->queryBelowQuarter((void *)obj); }
	Bool rva001B5B40(const Thing *thing, const Coord3D *pos) const;

	Real getFirstFloat() const { return ((const Rva001B59FloatView *)this)->getFirstFloat(); }
	Real getSecondFloat() const { return ((const Rva001B59FloatView *)this)->getSecondFloat(); }

	virtual ~Locomotor();

	OVERRIDE<LocomotorTemplate> m_template;
};

// The per-call options the 0x003FFB50 helper reads.
struct BfmeArcFlags
{
	Bool useChecks;
	Bool flip;
	Real maxRadius;
	Bool skipNewNode;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Path
{
public:
	void appendNode(const PathNode *source);
	void bfmeFinishTurnArc(PathNode *prev, PathNode *node, PathNode *next, Real dist);
	Bool bfmeBuildTurnArc(Object *obj, PathNode *node, const Coord3D *dir,
		BfmeArcFlags *options, LocomotorSurfaceTypeMask acceptableSurfaces,
		Real limit, Int blocked);
	void rva004005D0(Object *obj, PathNode *prev, PathNode *node,
		const Coord3D *dir, Real radius);

	void bfmeOptimizeDirRva00401070(const Object *obj, const Coord3D *direction,
		LocomotorSurfaceTypeMask acceptableSurfaces, Bool blocked);

private:
	char m_head[4];
	PathNode *m_path;
	PathNode *m_pathTail;
	Bool m_isOptimized;
};

void Path::bfmeOptimizeDirRva00401070(const Object *obj, const Coord3D *direction,
	LocomotorSurfaceTypeMask acceptableSurfaces, Bool blocked)
{
	PathNode *oldHead = m_path;
	m_isOptimized = true;
	m_path = 0;
	m_pathTail = 0;
	Coord3D dir;
	dir.x = direction->x;
	dir.y = direction->y;
	dir.z = direction->z;
	Real locoValue = 0.0f;
	Real dist = 5.0f;
	Locomotor *loco = (Locomotor *)((Rva001BDFF0 *)obj)->get();
	Bool reversed = false;
	Bool farEnough = false;
	Real radius = 5.0f;
	if (loco)
	{
		if (loco->queryBelowQuarter(obj))
			locoValue = loco->getSecondFloat();
		else
			locoValue = loco->getFirstFloat();
		if (loco->m_template->m_canMoveBackward)
		{
			Coord2D segment;
			Real length;
			const PathNode *next = oldHead->getNextOptimized(&segment, &length);
			if (next && loco->rva001B5B40((const Thing *)obj, next->getPosition()))
			{
				dir.x *= -1.0f;
				dir.y *= -1.0f;
				dir.z *= -1.0f;
				reversed = true;
				Real first = loco->getFirstFloat();
				Real second = loco->getSecondFloat();
				radius = stlMax(first, second);
				if (radius * 3.0f < length)
					farEnough = true;
			}
		}
		dist = loco->getSecondFloat();
	}

	PathNode *node = oldHead->m_nextOpti;
	PathNode *prev = oldHead;
	if (reversed && farEnough)
		rva004005D0((Object *)obj, prev, node, direction, radius);
	else if (locoValue > 0.0f)
	{
		BfmeArcFlags options;
		options.useChecks = true;
		options.flip = false;
		options.maxRadius = locoValue;
		options.skipNewNode = false;
		Real limit = loco->m_template->getFloat080();
		if (loco->queryBelowQuarter(obj))
			limit = stlMin(loco->m_template->getFloat03c(), limit);

		Bool ok = bfmeBuildTurnArc((Object *)obj, oldHead, &dir, &options, acceptableSurfaces, limit, *(const Int *)&blocked);
		if (loco->m_template->m_behaviorZ != 8 && !ok)
		{
			options.flip = true;
			if (!bfmeBuildTurnArc((Object *)obj, oldHead, &dir, &options, acceptableSurfaces, limit, *(const Int *)&blocked))
			{
				options.flip = false;
				options.maxRadius = 5.0f;
			}
		}
		options.useChecks = false;
		bfmeBuildTurnArc((Object *)obj, oldHead, &dir, &options, acceptableSurfaces, limit, *(const Int *)&blocked);
	}
	else
		appendNode(oldHead);

	while (node)
	{
		PathNode *next = node->m_nextOpti;
		if (next && node->m_waypointID == INVALID_WAYPOINT_ID && next->m_waypointID == INVALID_WAYPOINT_ID)
			bfmeFinishTurnArc(prev, node, next, dist);
		else
			appendNode(node);
		prev = node;
		node = next;
	}

	// Free the old chain; a head node always exists here.
	PathNode *cur = oldHead;
	do
	{
		PathNode *next = cur->m_next;
		delete cur;
		cur = next;
	} while (cur);
}
