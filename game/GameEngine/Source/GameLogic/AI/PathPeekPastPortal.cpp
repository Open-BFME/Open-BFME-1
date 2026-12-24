// cl: /DNDEBUG /MD
// Retail 0x003FDCF0, 153 bytes, thiscall with one out pointer. Path's look ahead
// for the locomotor (sole caller Locomotor_rva001B7200.cpp, ILT 0x0002E2A3).
// The later engine calls the same walk PeekPastClimbPortal and starts from the
// path head; BFME 1 starts from the cached point. The method name is unproven
// here, so it stays address-derived.
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class PathNode
{
public:
	PathNode *m_next;
	PathNode *m_previous;
	PathNode *m_nextOpti;
	Coord3D m_position;
	int m_layer;
	Bool m_canOptimize;
	int m_waypointID;
};

class Path
{
public:
	void Rva003FDCF0(Coord3D &out);

private:
	unsigned char m_head[4];
	PathNode *m_path;
	PathNode *m_pathTail;
	int m_isOptimized;
	PathNode *m_cpopRecentStart;
	Coord3D m_cachedPosition;
	Real m_cachedDistance;
};

const int INVALID_WAYPOINT_ID = 0x7fffffff;

// ?Rva003FDCF0@Path@@QAEXAAUCoord3D@@@Z
void Path::Rva003FDCF0(Coord3D &out)
{
	Coord3D p;
	p.x = m_cachedPosition.x;
	p.y = m_cachedPosition.y;
	Real z = m_cachedPosition.z;

	// The early copy is merged with the last one, but only after the scratch
	// registers are handed out: it moves the rotation on by one register.
	PathNode *n = m_cpopRecentStart;
	if (n == 0)
	{
		out.x = p.x;
		out.y = p.y;
		out.z = z;
		return;
	}

	PathNode *a = n->m_nextOpti;
	if (a != 0)
	{
		p = a->m_position;
		PathNode *b = a->m_nextOpti;
		if (b != 0)
		{
			p = b->m_position;
			PathNode *c = b->m_nextOpti;
			if (c != 0 && c->m_waypointID != INVALID_WAYPOINT_ID)
				p = c->m_position;
		}
		z = p.z;
	}

	out.x = p.x;
	out.y = p.y;
	out.z = z;
}
