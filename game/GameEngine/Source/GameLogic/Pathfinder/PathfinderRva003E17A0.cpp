// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x003E17A0 (1514 bytes): a Pathfinder search from a unit to a
// destination that gives up after about 200 examined cells. The body is the one
// Open-BFME-2 calls Pathfinder::GetHordeUnitPath (pathfinder.cpp); the thunk table
// contradicts that spelling and getAircraftPath (tools/ilt_oracle.py), so the name
// keeps the address. The cost loop follows the matched checkPathCost
// (PathfinderStepD4F90.cpp).

#include <stdlib.h>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

#include "../../../../GameEngine/Include/Common/Enums/PathfindLayerEnum.h"

// Retail uses the Pathfinder itself for the bucket array (+0x34) and
// closed list (+0x838). Both cell helpers follow m_info at offset zero.
class PathfindCellInfoPool
{
public:
	void reset();
};

class BfmeThingBRE;
class Gen_003D6400
{
public:
	void bfmeCopyIndexed(BfmeThingBRE *destination);
};

struct BfmeNodeNO;
class BfmeThingNO
{
public:
	void bfmeMoveNO(BfmeNodeNO **head);
};

class Rva003F7380State
{
public:
	void finishReset();
};

class PathfindCell;
class Object;
class Path
{
public:
	Path();
	Int m_unmodelled00;
	void *m_first;
	Int m_u8;
	Bool m_complete;
	unsigned char m_padd[0x24 - 0xd];
};
struct PathfindMovementProfile
{
	Int surfaces;
	Bool crusher;
	Bool human;
	Int width;
};

struct PathfindCellInfo
{
	static void allocateCellInfos();

	ICoord2D m_pos;
	PathfindCellInfo *m_nextOpen;
	PathfindCellInfo *m_prevOpen;
	UnsignedShort m_totalCost;
	UnsignedShort m_costSoFar;
	UnsignedInt m_pathParent;
	UnsignedInt m_goalUnitID;
	UnsignedInt m_posUnitID;
	UnsignedInt m_goalAircraftID;
	UnsignedInt m_flags;
	PathfindCell *m_cell;
	PathfindCellInfo *m_freeNext;
	PathfindCellInfo **m_freePrevLink;
};
extern void *g_rva012F1094;
PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(PathfindCellInfo **freeList, PathfindCell *cell,
                                                      const ICoord2D *pos);

class PathfindCell
{
public:
	Bool startPathfind(PathfindCell *goalCell);

	__forceinline void allocateInfo(const ICoord2D *pos)
	{
		if (m_info == 0)
		{
			if (g_rva012F1094 == 0)
				PathfindCellInfo::allocateCellInfos();
			m_info =
			    bfmeAcquirePathfindCellInfo(reinterpret_cast<PathfindCellInfo **>(&g_rva012F1094), this, pos);
		}
		else
		{
			m_info->m_prevOpen = 0;
		}
	}
	Bool hasInfo() const { return m_info != 0; }
	Bool getOpen() const { return m_info ? ((m_info->m_flags >> 3) & 1) : false; }
	Bool getClosed() const { return m_info ? ((m_info->m_flags >> 4) & 1) : false; }
	UnsignedInt getType() const { return m_type; }
	PathfindLayerEnum getConnectLayer() const { return (PathfindLayerEnum)((m_bits >> 12) & 0x3f); }
	Bool getBit18() const { return (m_bits >> 18) & 1; }
	UnsignedInt costSoFar(PathfindCell *parent);
	void setParentCell(PathfindCell *parent);
	UnsignedShort getXIndex() const { return (UnsignedShort)m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return (UnsignedShort)m_info->m_pos.y; }
	PathfindLayerEnum getLayer() const { return (PathfindLayerEnum)((m_bits >> 6) & 0x3f); }

	PathfindCellInfo *m_info;
	Int m_zone;
	Int m_unused08;
	union
	{
		UnsignedInt m_bits;
		UnsignedInt m_type : 3;
	};
};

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

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))

extern const float g_bfmeDirectionWeight1285;
extern const float g_Rva010977E0;
extern const float g_rva01075350;
extern float g_Rva01095F98;

// Template view from PathfindGetRadiusAndCenterE30.cpp.
struct IRegion2D
{
	ICoord2D lo, hi;
};
class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;
class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride(void);

	BfmeOverridable *getFinalOverride(void)
	{
		if (m_override == 0)
			return this;
		return m_override->friend_getFinalOverride();
	}

	Int m_unknown00;
	BfmeOverridable *m_override;
	unsigned char m_pad08[0xc8 - 0x08];
	Int m_flagsC8;
	unsigned char m_padCC[0xd4 - 0xcc];
	Int m_flagsD4;
	unsigned char m_padD8[0x408 - 0xd8];
	Real m_level;
	unsigned char m_pad40c[0x444 - 0x40c];
	Int m_int444;
	unsigned char m_pad448[0x4cc - 0x448];
	Bool m_bool4CC;
};

class LocomotorSet
{
public:
	const LocomotorSet &getSelf() const { return *this; }
	Int getValidSurfaces() const { return m_validLocomotorSurfaces; }

	unsigned char m_pad[0x10];
	Int m_validLocomotorSurfaces;
};
class AIUpdateInterface
{
public:
	const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }
	Int getIgnoredObstacleID();
	unsigned char m_pad[0x1a8];
	LocomotorSet m_locomotorSet;
};
class Object
{
public:
	Bool bfmeIsComputerControlled() const;
	const BfmeOverridable *getFinalTemplate() const
	{
		return m_template == 0 ? m_template : m_template->getFinalOverride();
	}
	Int getLayer() const;
	const Coord3D *getPosition() const { return &m_cachedPos; }
	AIUpdateInterface *getAIUpdateInterface() const { return m_ai; }
	BfmeOverridable *getTemplate(void) const { return m_template; }

	Int m_unknown00;
	BfmeOverridable *m_template;
	unsigned char m_pad08[0x38 - 0x08];
	Coord3D m_cachedPos;
	unsigned char m_pad44[0xbc - 0x44];
	Real m_boundingCircleRadius;
	unsigned char m_padC0[0x204 - 0xc0];
	AIUpdateInterface *m_ai;
};

class Pathfinder
{
public:
	Bool worldToCell(const Coord3D *pos, ICoord2D *cell);
	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y);
	Bool bfmeStepD4F90(void *movementInfo, PathfindCell *cell);
	PathfindCell *rva003D6490();
	UnsignedInt rva003DB900(PathfindCell *a, PathfindCell *b);
	void prependCells(Path *path, const Coord3D *from, PathfindCell *goal, Bool center);
	PathfindCell *getClippedCell(PathfindLayerEnum layer, const Coord3D *pos);
	Path *rva003E17A0(Object *obj, const Coord3D *destination);
	void rva003DAE40(PathfindCell *cell, Object *obj);

protected:
	__declspec(noinline) void getRadiusAndCenter(const Object *obj, Int &radius, Bool &center);

private:
	virtual void unmodelledSlot0();

	unsigned char m_opaque04[8 - 4];
	Bool m_isMapReady; // +0x08
	unsigned char m_opaque09[0x14 - 9];
	IRegion2D m_extent; // +0x14
	unsigned char m_opaque24[0x34 - 0x24];
	PathfindCellInfo *m_bfme0034[512]; // +0x34: open-list buckets
	Int m_bfme0834;                    // +0x834: first bucket cursor
	PathfindCellInfo *m_closedList;    // +0x838
	Bool m_isTunneling;                // +0x83C
	unsigned char m_pad83d[0x844 - 0x83d];
	Int m_ignoreObstacleID;
};

// The bodies below are matched elsewhere. They are visible here because retail
// shares the stack slots of the locals passed to them.

// Retail 0x003DEE30, matched in PathfindGetRadiusAndCenterE30.cpp.
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter(const Object *object, Int &radius,
                                                                Bool &centerInCell)
{
	Real diameter;
	Int maxRadius = 2;
	BfmeOverridable *t1 = object->getTemplate();
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400)
	{
		maxRadius = 4;
	}
	else
	{
		BfmeOverridable *t2 = object->getTemplate();
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000)
		{
			maxRadius = 4;
		}
	}

	diameter = object->m_boundingCircleRadius * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < g_Rva010977E0)
	{
		diameter = 20.0f;
	}

	if ((object->getTemplate() == 0 ? object->getTemplate() : object->getTemplate()->getFinalOverride())
	        ->m_level > g_rva01075350)
	{
		diameter =
		    (object->getTemplate() == 0 ? object->getTemplate() : object->getTemplate()->getFinalOverride())
		        ->m_level;
	}

	radius = REAL_TO_INT_FLOOR(diameter / 10.0f + g_Rva01095F98);
	centerInCell = false;
	if (radius == 0)
		radius++;
	if (radius & 1)
	{
		centerInCell = true;
	}
	radius /= 2;
	if (radius > maxRadius)
	{
		radius = maxRadius;
		centerInCell = true;
	}
}
extern int g_rva012F1098;
// Matched in AI/PathfindCellInfoAcquire.cpp.
inline __declspec(noinline) PathfindCellInfo *__cdecl
bfmeAcquirePathfindCellInfo(PathfindCellInfo **freeListHead, PathfindCell *pathfindCell,
                            const ICoord2D *cellPosition)
{
	PathfindCellInfo *cellInfoRecord = *freeListHead;
	if (cellInfoRecord->m_freePrevLink != 0)
	{
		*cellInfoRecord->m_freePrevLink = cellInfoRecord->m_freeNext;
		if (cellInfoRecord->m_freeNext != 0)
			cellInfoRecord->m_freeNext->m_freePrevLink = cellInfoRecord->m_freePrevLink;
		cellInfoRecord->m_freePrevLink = 0;
		cellInfoRecord->m_freeNext = 0;
	}

	cellInfoRecord->m_cell = pathfindCell;
	cellInfoRecord->m_pos = *cellPosition;
	cellInfoRecord->m_nextOpen = 0;
	cellInfoRecord->m_prevOpen = 0;
	cellInfoRecord->m_totalCost = 0;
	cellInfoRecord->m_costSoFar = 0;
	cellInfoRecord->m_pathParent = 0;
	cellInfoRecord->m_goalUnitID = 0;
	cellInfoRecord->m_posUnitID = 0;
	cellInfoRecord->m_goalAircraftID = 0;
	cellInfoRecord->m_flags &= 0xffffffe0;
	++g_rva012F1098;
	return cellInfoRecord;
}

// Retail 0x003D7EC0.
inline __declspec(noinline) Bool Pathfinder::worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex)
{
	cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x / 10);
	cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y / 10);
	Bool overflow = false;
	if (cellIndex->x < m_extent.lo.x)
	{
		overflow = true;
		cellIndex->x = m_extent.lo.x;
	}
	if (cellIndex->y < m_extent.lo.y)
	{
		overflow = true;
		cellIndex->y = m_extent.lo.y;
	}
	if (cellIndex->x > m_extent.hi.x)
	{
		overflow = true;
		cellIndex->x = m_extent.hi.x;
	}
	if (cellIndex->y > m_extent.hi.y)
	{
		overflow = true;
		cellIndex->y = m_extent.hi.y;
	}
	return overflow;
}

// Retail 0x003D8050: the cell of a world position.
inline __declspec(noinline) PathfindCell *Pathfinder::getClippedCell(PathfindLayerEnum layer, const Coord3D *pos)
{
	ICoord2D cell;
	worldToCell(pos, &cell);
	return getCell(layer, cell.x, cell.y);
}

extern Int g_Va012B49FC[];
// Retail 0x003D4F90, matched in PathfinderStepD4F90.cpp.
inline __declspec(noinline) bool Pathfinder::bfmeStepD4F90(void *movementInfo, PathfindCell *pathfindCell)
{
	const PathfindCell *toCell = pathfindCell;
	register PathfindMovementProfile *info = (PathfindMovementProfile *)movementInfo;
	if (toCell == 0)
		return false;

	unsigned int word = toCell->m_bits;
	if (((unsigned char)(word >> 21) & 1) != 0 && info->human != 0)
		return false;

	Int type = word & 7;
	switch (type)
	{
	case 3:
		goto typeThree;

	case 4:
		break;

	default:
		goto common;
	}

	{
		Int obstacleID = toCell->m_info != 0 ? toCell->m_info->m_goalAircraftID : 0;
		if (obstacleID != m_ignoreObstacleID)
			goto common;
		goto passable;
	}

common:
	if ((g_Va012B49FC[type] & info->surfaces) == 0)
		return false;

	if (info->crusher != 0 && ((unsigned char)(word >> 20) & 1) != 0)
		return false;

	if (info->width < 0)
		goto passable;

	if ((Int)((word >> 22) & 3) > info->width)
		return false;

passable:
	return true;

typeThree:
	if ((word & 0xfc0) != 0x40)
		return false;

	goto common;
}

Path *Pathfinder::rva003E17A0(Object *obj, const Coord3D *destination)
{
	m_ignoreObstacleID = 0;
	Bool centerInCell;
	Int radius;
	getRadiusAndCenter(obj, radius, centerInCell);
	const Coord3D *objPos = obj->getPosition();
	Coord3D from;
	from.x = objPos->x;
	from.y = objPos->y;
	from.z = objPos->z;
	Coord3D to;
	to.x = destination->x;
	to.y = destination->y;
	to.z = destination->z;
	if (!centerInCell)
	{
		from.x += 5.0f;
		from.y += 5.0f;
		to.x += 5.0f;
		to.y += 5.0f;
	}
	ICoord2D startCellNdx;
	worldToCell(&from, &startCellNdx);
	ICoord2D goalCellNdx;
	worldToCell(&to, &goalCellNdx);
	if (startCellNdx.x == goalCellNdx.x && startCellNdx.y == goalCellNdx.y)
		return 0;
	Int width = obj->getFinalTemplate()->m_int444;
	Bool flag = obj->getFinalTemplate()->m_bool4CC;
	AIUpdateInterface *ai = obj->getAIUpdateInterface();
	Bool human = obj->bfmeIsComputerControlled();
	PathfindMovementProfile profile;
	profile.surfaces = ai->getLocomotorSet().getValidSurfaces();
	profile.crusher = !flag;
	profile.human = human;
	profile.width = width - 1;
	PathfindLayerEnum destinationLayer = TheTerrainLogic->getLayerForDestination(obj, destination);
	PathfindCell *goalCell;
	{
		ICoord2D cell;
		if (worldToCell(&to, &cell))
			return 0;
		goalCell = getCell(destinationLayer, cell.x, cell.y);
	}
	if (!goalCell)
		return 0;
	if (!bfmeStepD4F90(&profile, goalCell))
		return 0;
	PathfindLayerEnum layer = (PathfindLayerEnum)obj->getLayer();
	PathfindCell *parentCell = getClippedCell(layer, &from);
	if (!parentCell)
		return 0;
	goalCell->allocateInfo(&goalCellNdx);
	parentCell->allocateInfo(&startCellNdx);
	parentCell->startPathfind(goalCell);
	parentCell->m_info->m_totalCost = (UnsignedShort)rva003DB900(parentCell, goalCell);
	reinterpret_cast<Gen_003D6400 *>(this)->bfmeCopyIndexed(reinterpret_cast<BfmeThingBRE *>(parentCell));
	Int cellCount = 0;
	while ((parentCell = rva003D6490()) != 0)
	{
		if (parentCell == goalCell)
		{
			Path *path = new Path;
			prependCells(path, objPos, goalCell, centerInCell);
			path->m_complete = true;
			reinterpret_cast<Rva003F7380State *>(goalCell)->finishReset();
			reinterpret_cast<PathfindCellInfoPool *>(this)->reset();
			return path;
		}
		reinterpret_cast<BfmeThingNO *>(parentCell)->bfmeMoveNO(reinterpret_cast<BfmeNodeNO **>(&m_closedList));
		if (cellCount > 200)
			break;
		rva003DAE40(parentCell, obj);
		static Int deltaX[] = {1, 0, -1, 0, 1, -1, -1, 1};
		static Int deltaY[] = {0, 1, 0, -1, 1, 1, -1, -1};
		const Int adjacent[5] = {0, 1, 2, 3, 0};
		Bool neighborFlags[8];
		for (Int i = 0; i < 8; ++i)
		{
			Bool *neighborFlag = &neighborFlags[i];
			*neighborFlag = false;
			ICoord2D newCellCoord;
			newCellCoord.x = parentCell->getXIndex() + deltaX[i];
			newCellCoord.y = parentCell->getYIndex() + deltaY[i];
			PathfindCell *newCell = getCell(parentCell->getLayer(), newCellCoord.x, newCellCoord.y);
			if (!newCell)
				continue;
			if (newCell->getClosed())
				continue;
			if (newCell->getOpen())
				continue;
			if (newCell->getLayer() != parentCell->getLayer() &&
			    newCell->getLayer() != parentCell->getConnectLayer() &&
			    newCell->getConnectLayer() != parentCell->getLayer() &&
			    !(parentCell->getConnectLayer() == 16 &&
			      newCell->getConnectLayer() == parentCell->getConnectLayer()))
				continue;
			if (i >= 4 && !neighborFlags[adjacent[i - 4]] && !neighborFlags[adjacent[i - 3]])
				continue;
			if (!bfmeStepD4F90(&profile, newCell))
			{
				newCell->allocateInfo(&newCellCoord);
				reinterpret_cast<BfmeThingNO *>(newCell)->bfmeMoveNO(reinterpret_cast<BfmeNodeNO **>(&m_closedList));
				continue;
			}
			*neighborFlag = true;
			if (!newCell->m_info)
				cellCount++;
			newCell->allocateInfo(&newCellCoord);
			Int newCostSoFar = newCell->costSoFar(parentCell);
			ICoord2D delta;
			delta.x = abs(newCellCoord.x - goalCell->getXIndex());
			delta.y = abs(newCellCoord.y - goalCell->getYIndex());

			if (newCell->getBit18() && delta.x + delta.y > 3)
				newCostSoFar += 10;
			newCell->m_info->m_flags &= ~1U;
			Int costRemaining = rva003DB900(newCell, goalCell);
			if (newCell->getType() == 4)
				newCostSoFar += 1000;
			newCell->m_info->m_costSoFar = (UnsignedShort)newCostSoFar;
			newCell->setParentCell(parentCell);
			newCell->m_info->m_totalCost = newCell->m_info->m_costSoFar + costRemaining;
			reinterpret_cast<Gen_003D6400 *>(this)->bfmeCopyIndexed(reinterpret_cast<BfmeThingBRE *>(newCell));
		}
	}
	reinterpret_cast<PathfindCellInfoPool *>(this)->reset();
	reinterpret_cast<Rva003F7380State *>(goalCell)->finishReset();
	return 0;
}
