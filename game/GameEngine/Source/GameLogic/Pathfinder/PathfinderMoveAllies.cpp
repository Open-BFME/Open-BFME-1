// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
//
// Pathfinder::moveAllies, retail RVA 0x003EBA30, 1268 bytes.
//
// Asks the allied units standing on a path to step aside.  Zero Hour twin:
// GameLogic/AI/AIPathfind.cpp, Pathfinder::moveAllies.  BFME samples each path
// segment cell by cell instead of only testing the nodes, treats harvesters
// separately, and takes a third argument that also moves units that are busy.
//
// getRadiusAndCenter and worldToCell have their bodies here on purpose: the
// compiler then knows neither keeps the address of a local passed to it, which
// decides the register use of the whole loop nest.
//
// The linker's thunk order rules out the plain spelling of the name with this
// signature, so the name carries its address.
//
// The views below are local to this file: the vendored headers have the Zero
// Hour layout of Pathfinder and Object.
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/Relationship.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../command_source_type.h"
#include <hash_map>

extern "C" int __cdecl abs(int n);
#pragma intrinsic(abs)

typedef int ObjectID;

extern "C" __declspec(dllimport) double __cdecl floor(double);

__forceinline long fast_float2long_round(float value)
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((float)floor((double)(x))))

extern const float g_bfmeDirectionWeight1285;
extern float g_Rva01095F98;

enum KindOfType
{
	KINDOF_BFME_0A = 0x0a,
	KINDOF_BFME_0E = 0x0e,
	KINDOF_BFME_10 = 0x10,
	KINDOF_BFME_INFANTRY = 0x6c,
	KINDOF_BFME_73 = 0x73,
	KINDOF_BFME_HARVESTER = 0x7c,
	KINDOF_BFME_B4 = 0xb4
};

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride();

	void *m_vtable;
	BfmeOverridable *m_nextOverride;
};

class MoveAlliesThingTemplate : public BfmeOverridable
{
public:
	float getPathfindDiameter() const { return m_pathfindDiameter; }
	__forceinline bool kindBit(int kind) const { return (m_kindOf[kind >> 5] >> (kind & 31)) & 1; }
	__forceinline unsigned int isKindOf(int kind) const { return m_kindOf[kind >> 5] & (1u << (kind & 31)); }

private:
	char m_unmodelled08[0xc8 - 8];
	unsigned int m_kindOf[6];						///< this+0xc8
	char m_unmodelledE0[0x408 - 0xe0];
	float m_pathfindDiameter;						///< this+0x408
};

class Thing
{
public:
	bool isKindOf(KindOfType kind) const;

	__forceinline MoveAlliesThingTemplate *getTemplate() const
	{
		MoveAlliesThingTemplate *t = m_template;
		if (t && t->m_nextOverride)
			t = (MoveAlliesThingTemplate *)t->m_nextOverride->friend_getFinalOverride();
		return t;
	}

protected:
	void *m_vtable;
	MoveAlliesThingTemplate *m_template;			///< this+0x04
};

class Object;

class AICommandInterface
{
public:
	void aiMoveAwayFromUnit(Object *object, CommandSourceType commandSource);

private:
	void *m_vtable;
};

class BfmeHordeMember
{
public:
	bool bfmeBlocksFormationRefresh();				///< true while the unit moves
};

class AIUpdateInterface
{
public:
	int getIgnoredObstacleID();

#define PAD(n) virtual void pad##n();
#define PAD8(n) PAD(n##0) PAD(n##1) PAD(n##2) PAD(n##3) PAD(n##4) PAD(n##5) PAD(n##6) PAD(n##7)
	PAD8(0) PAD8(1) PAD8(2) PAD8(3) PAD8(4) PAD8(5) PAD8(6) PAD8(7)
	PAD8(8) PAD8(9) PAD8(a) PAD8(b)
	virtual bool canMoveAwaySlot180();
	virtual bool isBusySlot184();
#undef PAD8
#undef PAD

	bool isMoving() { return ((BfmeHordeMember *)this)->bfmeBlocksFormationRefresh(); }
	AICommandInterface *getCommands() { return (AICommandInterface *)((char *)this + 0x20); }
};

class Object : public Thing
{
public:
	Relationship getRelationship(const Object *other) const;
	bool isHarvester() const { return getTemplate()->kindBit(KINDOF_BFME_HARVESTER); }
	ObjectID getID() const { return m_id; }
	float getBoundingCircleRadius() const { return m_boundingCircleRadius; }
	AIUpdateInterface *getAI() const { return m_ai; }
	unsigned int testStatus25() const { return m_status[1] & 0x20; }

private:
	char m_unmodelled08[0x74 - 8];
	ObjectID m_id;									///< this+0x74
	char m_unmodelled78[0x90 - 0x78];
	unsigned int m_status[2];						///< this+0x90
	char m_unmodelled98[0xbc - 0x98];
	float m_boundingCircleRadius;					///< this+0xbc
	char m_unmodelledC0[0x204 - 0xc0];
	AIUpdateInterface *m_ai;						///< this+0x204
};

typedef _STL::hash_map<int, Object *, _STL::hash<int>, _STL::equal_to<int> > ObjectPtrHash;

class GameLogic
{
public:
	__forceinline Object *findObjectByID(ObjectID id)
	{
		if (id == 0)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}

private:
	char m_unmodelled00[0xb0];
	ObjectPtrHash m_objHash;						///< buckets at this+0xb4
};

extern GameLogic *TheGameLogic;

class PathNode
{
public:
	PathNode *getPrevious() { return m_prev; }
	const Coord3D *getPosition() const { return &m_pos; }
	PathfindLayerEnum getLayer() const { return m_layer; }

private:
	PathNode *m_next;
	PathNode *m_prev;								///< this+0x04
	PathNode *m_nextOpti;
	Coord3D m_pos;									///< this+0x0c
	PathfindLayerEnum m_layer;						///< this+0x18
};

class Path
{
public:
	PathNode *getFirstNode() { return m_path; }
	PathNode *getLastNode() { return m_pathTail; }
	bool getBlockedByAlly() { return m_blockedByAlly; }

private:
	void *m_vtable;
	PathNode *m_path;								///< this+0x04
	PathNode *m_pathTail;							///< this+0x08
	bool m_isOptimized;
	bool m_blockedByAlly;							///< this+0x0d
};

class PathfindCellInfo
{
public:
	char m_unmodelled00[0x18];
	ObjectID m_posUnit;								///< this+0x18
};

class PathfindCell
{
public:
	ObjectID getPosUnit() const
	{
		if (m_info)
			return m_info->m_posUnit;
		return 0;
	}

private:
	PathfindCellInfo *m_info;
	char m_unmodelled04[0x10 - 4];
};

class PathfindLayer
{
public:
	PathfindCell *getCell(int cellX, int cellY);

private:
	char m_unmodelled00[0x44];
};

// Zero Hour's LatchRestore<Int>: puts the old value back when the scope ends.
class Rva003D6790
{
public:
	Rva003D6790(int &dest, const int &src) : m_whereToRestore(dest)
	{
		m_valueToRestore = dest;
		dest = src;
	}
	virtual ~Rva003D6790() { m_whereToRestore = m_valueToRestore; }

protected:
	int m_valueToRestore;
	int &m_whereToRestore;
};

class Pathfinder
{
public:
	bool moveAlliesRva003EBA30(Object *obj, Path *path, bool force);
	bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);

protected:
	void getRadiusAndCenter(const Object *, int &, bool &);

private:
	__forceinline PathfindCell *getCell(PathfindLayerEnum layer, int cellX, int cellY)
	{
		if (cellX >= m_extent.lo.x && cellX <= m_extent.hi.x &&
			cellY >= m_extent.lo.y && cellY <= m_extent.hi.y)
		{
			if (layer > 1 && layer <= 15)
			{
				PathfindCell *cell = m_layers[layer].getCell(cellX, cellY);
				if (cell)
					return cell;
			}
			return &m_map[cellX][cellY];
		}
		return 0;
	}

	char m_unmodelled00[0x10];
	PathfindCell **m_map;							///< this+0x10
	struct
	{
		ICoord2D lo;
		ICoord2D hi;
	} m_extent;										///< this+0x14
	char m_unmodelled24[0x85c - 0x24];
	PathfindLayer m_layers[16];						///< this+0x85c
	char m_unmodelledC9C[0x246fc - 0xc9c];
	int m_moveAlliesDepth;							///< this+0x246fc
};

inline __declspec(noinline) bool Pathfinder::worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex)
{
	cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x/10);
	cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y/10);
	bool overflow = false;
	if (cellIndex->x < m_extent.lo.x) {overflow = true; cellIndex->x = m_extent.lo.x;}
	if (cellIndex->y < m_extent.lo.y) {overflow = true; cellIndex->y = m_extent.lo.y;}
	if (cellIndex->x > m_extent.hi.x) {overflow = true; cellIndex->x = m_extent.hi.x;}
	if (cellIndex->y > m_extent.hi.y) {overflow = true; cellIndex->y = m_extent.hi.y;}
	return overflow;
}

inline __declspec(noinline) void Pathfinder::getRadiusAndCenter(const Object *obj, int &radius, bool &centerInCell)
{
	int maxRadius = 2;
	if (obj->getTemplate()->isKindOf(KINDOF_BFME_0A) || obj->getTemplate()->isKindOf(KINDOF_BFME_INFANTRY))
		maxRadius = 4;

	float diameter = obj->getBoundingCircleRadius() * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < 20.0f)
		diameter = 20.0f;
	if (obj->getTemplate()->getPathfindDiameter() > 0.0f)
		diameter = obj->getTemplate()->getPathfindDiameter();

	radius = REAL_TO_INT_FLOOR(diameter / 10.0f + g_Rva01095F98);
	centerInCell = false;
	if (radius == 0)
		radius++;
	if (radius & 1)
		centerInCell = true;
	radius /= 2;
	if (radius > maxRadius)
	{
		radius = maxRadius;
		centerInCell = true;
	}
}

bool Pathfinder::moveAlliesRva003EBA30(Object *obj, Path *path, bool force)
{
	bool harvester = obj->isHarvester();
	if (!obj->getTemplate()->isKindOf(KINDOF_BFME_0E) && !obj->getTemplate()->isKindOf(KINDOF_BFME_10) && !harvester)
	{
		if (!path->getBlockedByAlly())
			return false;
	}
	Rva003D6790 recursiveDepth(m_moveAlliesDepth, m_moveAlliesDepth + 1);
	if (m_moveAlliesDepth > 2)
		return false;

	int radius;
	bool centerInCell;
	getRadiusAndCenter(obj, radius, centerInCell);
	int numCellsAbove = radius;
	if (centerInCell)
		numCellsAbove++;
	ObjectID ignoreId = 0;
	if (obj->getAI())
		ignoreId = obj->getAI()->getIgnoredObstacleID();
	for (PathNode *node = path->getLastNode(); node && node != path->getFirstNode(); node = node->getPrevious())
	{
		if (!node->getPrevious())
			break;
		ICoord2D curCell, nextCell;
		worldToCell(node->getPosition(), &curCell);
		worldToCell(node->getPrevious()->getPosition(), &nextCell);
		int dx = nextCell.x - curCell.x;
		int xSize = abs(dx);
		int dy = nextCell.y - curCell.y;
		int ySize = abs(dy);
		int numSteps = xSize > ySize ? xSize : ySize;
		for (int step = 0; step < numSteps; step++)
		{
			int x = curCell.x + dx * step / numSteps;
			int y = curCell.y + dy * step / numSteps;
			for (int i = x - radius; i < x + numCellsAbove; i++)
			{
				for (int j = y - radius; j < y + numCellsAbove; j++)
				{
					PathfindCell *cell = getCell(node->getLayer(), i, j);
					if (cell)
					{
						if (cell->getPosUnit() == 0)
							continue;
						if (cell->getPosUnit() == obj->getID())
							continue;
						if (cell->getPosUnit() == ignoreId)
							continue;
						Object *other = TheGameLogic->findObjectByID(cell->getPosUnit());
						if (!other)
							continue;
						if (obj->getTemplate()->isKindOf(KINDOF_BFME_73) && other->getTemplate()->isKindOf(KINDOF_BFME_73))
							continue;
						if (other->getTemplate()->isKindOf(KINDOF_BFME_B4))
							continue;
						if (obj->getRelationship(other) != ALLIES)
							continue;
						if (obj->getTemplate()->isKindOf(KINDOF_BFME_INFANTRY)
							&& (other->isKindOf(KINDOF_BFME_INFANTRY) || other->testStatus25()))
							continue;
						if (harvester && !other->isKindOf(KINDOF_BFME_HARVESTER))
						{
							if ((other->getAI()->isBusySlot184() || other->getAI()->isMoving()) && !force)
								continue;
							other->getAI()->getCommands()->aiMoveAwayFromUnit(obj, CMD_FROM_AI);
						}
						else if (other->getAI() && !other->getAI()->isMoving())
						{
							if (!other->getAI()->canMoveAwaySlot180() && !force)
								continue;
							other->getAI()->getCommands()->aiMoveAwayFromUnit(obj, CMD_FROM_AI);
						}
					}
				}
			}
		}
	}
	return true;
}
