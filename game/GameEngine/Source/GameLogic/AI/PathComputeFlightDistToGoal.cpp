// BFME's Path::computeFlightDistToGoal always begins at the path head. The
// later reference body consults m_cpopRecentStart, so this focused TU keeps the
// retail traversal under a collision-free selector.

#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord2D.h"
static __forceinline void normalizePathCoord(Coord2D &p){float length=(float)sqrt(p.x*p.x+p.y*p.y);if(length!=0.0f){p.x/=length;p.y/=length;}}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathNode
{
public:
	PathNode *m_next;
	PathNode *m_previous;
	PathNode *m_nextOptimized;
	Coord3D m_position;
	int m_layer;
	Bool m_canOptimize;
	int m_waypointID;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Path
{
public:
	Real bfmeComputeFlightDistToGoal(const Coord3D *currentPosition,
		Coord3D &goalPosition);

private:
	unsigned char m_head[4];
	PathNode *m_path;
	PathNode *m_pathTail;
	Bool m_isOptimized;
	PathNode *m_cpopRecentStart;
};

// ?bfmeComputeFlightDistToGoal@Path@@QAEMPBVCoord3D@@AAV2@@Z
Real Path::bfmeComputeFlightDistToGoal(const Coord3D *currentPosition,
	Coord3D &goalPosition)
{
	if (m_path == 0)
	{
		goalPosition.x = 0.0f;
		goalPosition.y = 0.0f;
		goalPosition.z = 0.0f;
		return 0.0f;
	}

	PathNode *curNode = m_path;
	PathNode *nextNode = curNode->m_nextOptimized;
	goalPosition = curNode->m_position;
	Real distance = 0.0f;
	Bool useNext = true;
	while (nextNode)
	{
		if (useNext)
			goalPosition = nextNode->m_position;

		Coord2D posToGoalVector;
		posToGoalVector.x = nextNode->m_position.x - currentPosition->x;
		posToGoalVector.y = nextNode->m_position.y - currentPosition->y;

		Coord2D pathVector;
		pathVector.x = nextNode->m_position.x - curNode->m_position.x;
		pathVector.y = nextNode->m_position.y - curNode->m_position.y;
		normalizePathCoord(pathVector);

		Real dotProduct = posToGoalVector.x * pathVector.x +
			posToGoalVector.y * pathVector.y;
		if (dotProduct >= 0.0f)
		{
			distance += dotProduct;
			useNext = false;
		}
		curNode = nextNode;
		nextNode = curNode->m_nextOptimized;
	}
	return distance;
}
