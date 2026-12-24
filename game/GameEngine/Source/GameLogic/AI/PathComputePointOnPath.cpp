// cl: /DNDEBUG /DWIN32 /MD
// Retail 0x003FD7D0, 940 bytes, thiscall RET 0x10: BFME's counterpart of Zero
// Hour's Path::computePointOnPath. The name is the one its callers link against
// (pin on the thunk 0x00008A9E); its parameter types are stand-ins.
// It walks the optimized path from a cached cursor (node, position and distance
// along the segment) instead of projecting the object's position.
// It returns the point one locomotor look-ahead distance further on, the end of
// that segment, and the path distance that is left. The object is not used.
//
// A segment that ends in a waypoint of kind 1 clamps the distance to just before
// its end; one of kind 3 slows the walk by the slope of the segment.
//
// The null test of the loop goes through an inline predicate with two returns:
// a plain `while (current)` lets the compiler drop the test on the back edge,
// because `next` is known to be set there. Retail repeats it.

#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Object;

// The locomotor, under the type name of the pinned signature.
class Rva001B7200Locomotor;

// class-gate: allow Coord2D the canonical header is a bare struct and this body calls the out-of-line normalize() on it
struct Coord2D
{
	void normalize();

	Real x;
	Real y;
};

class Locomotor
{
public:
	Real getPreferredHeight() const;
};

static inline void setZero(Coord3D &c)
{
	c.x = 0.0f;
	c.y = 0.0f;
	c.z = 0.0f;
}

static inline void setCoord(Coord3D &c, const Coord3D *from)
{
	c.x = from->x;
	c.y = from->y;
	c.z = from->z;
}

static inline void subCoord(Coord3D &c, const Coord3D *by)
{
	c.x -= by->x;
	c.y -= by->y;
	c.z -= by->z;
}

static inline Real coordLength(const Coord3D &c)
{
	return (Real)sqrt(c.x * c.x + c.y * c.y + c.z * c.z);
}

const Int INVALID_WAYPOINT_ID = 0x7fffffff;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathNode
{
public:
	const PathNode *getNextOptimized(Coord2D *dir, Real *dist) const;
	const PathNode *getNextOptimized() const { return m_nextOptimized; }
	const Coord3D *getPosition() const { return &m_position; }
	Int getLayer() const { return m_layer; }
	Int getWaypointID() const { return m_waypointID; }

	PathNode *m_next;
	PathNode *m_previous;
	const PathNode *m_nextOptimized;
	Coord3D m_position;
	Int m_layer;
	unsigned int m_flags1C;
	Int m_waypointID;
};

struct Rva001B7200PathPoint
{
	Real m_distance;
	Coord3D m_position;
	Coord3D m_nextPosition;
	Int m_layer;
	Int m_waypointID;
};

struct WaypointKind003FD7D0
{
	char m_pad00[0x60];
	Int m_kind60;
};

#define TERRAIN_SLOT(n) virtual void slot##n();

class TerrainLogic
{
public:
	TERRAIN_SLOT(00) TERRAIN_SLOT(04) TERRAIN_SLOT(08) TERRAIN_SLOT(0C)
	TERRAIN_SLOT(10) TERRAIN_SLOT(14) TERRAIN_SLOT(18) TERRAIN_SLOT(1C)
	TERRAIN_SLOT(20) TERRAIN_SLOT(24) TERRAIN_SLOT(28) TERRAIN_SLOT(2C)
	TERRAIN_SLOT(30) TERRAIN_SLOT(34) TERRAIN_SLOT(38) TERRAIN_SLOT(3C)
	TERRAIN_SLOT(40) TERRAIN_SLOT(44) TERRAIN_SLOT(48) TERRAIN_SLOT(4C)
	TERRAIN_SLOT(50) TERRAIN_SLOT(54) TERRAIN_SLOT(58) TERRAIN_SLOT(5C)
	TERRAIN_SLOT(60) TERRAIN_SLOT(64) TERRAIN_SLOT(68) TERRAIN_SLOT(6C)
	TERRAIN_SLOT(70) TERRAIN_SLOT(74) TERRAIN_SLOT(78) TERRAIN_SLOT(7C)
	virtual WaypointKind003FD7D0 *slot80(Int waypointID);
};

#undef TERRAIN_SLOT

extern TerrainLogic *TheTerrainLogic;

struct BlockRva003D5C60BlockAssign
{
	unsigned int m_dword[3];
};

class Rva003D5C60BlockAssign
{
public:
	void set(const BlockRva003D5C60BlockAssign &block);
};

class AI
{
public:
	char m_pad00[0x0C];
	Rva003D5C60BlockAssign *m_pathfinder;
};

extern AI *TheAI;

static inline bool isNode(const PathNode *node)
{
	if (node)
		return true;
	return false;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Path
{
public:
	void computePointOnPath(Object *object, Rva001B7200Locomotor *locomotor,
		Rva001B7200PathPoint *point, bool useCache);

private:
	unsigned int m_word00;
	const PathNode *m_path;
	const PathNode *m_pathTail;
	unsigned int m_word0C;
	const PathNode *m_cachedNode;
	Coord3D m_cachedPosition;
	Real m_cachedDistance;
};

// ?computePointOnPath@Path@@QAEXPAVObject@@PAVRva001B7200Locomotor@@PAURva001B7200PathPoint@@_N@Z
void Path::computePointOnPath(Object *, Rva001B7200Locomotor *locomotor,
	Rva001B7200PathPoint *point, bool useCache)
{
	Real distance = 40.0f;
	if (locomotor)
	{
		distance = ((Locomotor *)locomotor)->getPreferredHeight();
		if (distance <= 0.1f)
			distance = useCache ? 0.1f : 1.0f;
	}

	point->m_layer = 1;
	setZero(point->m_position);
	point->m_distance = 0.0f;
	point->m_waypointID = INVALID_WAYPOINT_ID;
	setZero(point->m_nextPosition);
	if (!m_path)
		return;

	if (!m_cachedNode)
	{
		m_cachedNode = m_path;
		m_cachedDistance = 0.0f;
		m_cachedPosition = *m_path->getPosition();
	}

	const PathNode *current = m_cachedNode;
	Real along = m_cachedDistance;
	Real segment = 0.00001f;
	Coord3D position;
	setCoord(position, &m_cachedPosition);
	Coord2D direction;

	while (isNode(current))
	{
		const PathNode *next = current->getNextOptimized(&direction, &segment);
		if (!next)
			break;

		Real scale = 1.0f;
		if (next->getWaypointID() != INVALID_WAYPOINT_ID)
		{
			WaypointKind003FD7D0 *waypoint = TheTerrainLogic->slot80(next->getWaypointID());
			if (waypoint)
			{
				if (waypoint->m_kind60 == 1 && segment - along > distance)
					distance = (segment - along) - 0.001;
				if (waypoint->m_kind60 == 3)
				{
					scale = segment /
						((Real)fabs(next->getPosition()->z - current->getPosition()->z) + 1.0f);
					if (scale > 1.0f)
						scale = 1.0f;
					else if (scale < 0.5f)
						scale *= 0.85f;
				}
			}
		}

		if (segment - along > distance * scale)
		{
			distance *= scale;
			point->m_position = position;
			direction.normalize();
			Coord2D delta;
			delta.x = direction.x * distance;
			delta.y = direction.y * distance;
			point->m_position.x += delta.x;
			point->m_position.y += delta.y;
			point->m_position.z +=
				(next->getPosition()->z - current->getPosition()->z) * (distance / segment);
			point->m_distance = segment - along;
			along += distance;
			point->m_nextPosition = *next->getPosition();
			point->m_waypointID = next->getWaypointID();
			point->m_layer = next->getLayer();
			goto finished;
		}

		distance = distance - (segment - along) / scale;
		current = next;
		position = *current->getPosition();
		along = 0.0f;
	}

	if (m_pathTail)
	{
		point->m_position = *m_pathTail->getPosition();
		point->m_nextPosition = *m_pathTail->getPosition();
		point->m_waypointID = m_pathTail->getWaypointID();
		point->m_layer = m_pathTail->getLayer();
		current = m_pathTail;
		along = 0.0f;
		point->m_distance = 0.0f;
		Coord3D offset;
		setCoord(offset, &point->m_position);
		subCoord(offset, &m_cachedPosition);
		point->m_distance = coordLength(offset);
	}

finished:
	if (useCache)
	{
		m_cachedNode = current;
		m_cachedDistance = along;
		m_cachedPosition = point->m_position;
		TheAI->m_pathfinder->set(*(const BlockRva003D5C60BlockAssign *)&point->m_position);
	}

	if (current)
	{
		const PathNode *next = current->getNextOptimized();
		Real remaining = 0.0f;
		while (next)
		{
			point->m_distance = remaining + point->m_distance;
			next = next->getNextOptimized(&direction, &remaining);
		}
	}
}
