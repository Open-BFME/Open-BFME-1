// cl: /DNDEBUG /MD
// stlport
//
// Retail 0x003E86A0 (1521 bytes): a Pathfinder search for a cell in which a unit
// is out of the way of another unit and of one or two paths. Zero Hour calls it
// Pathfinder::getMoveAwayFromPath; the thunk table contradicts that spelling
// (tools/ilt_oracle.py), so the name keeps the address. BFME adds the overlap
// tests against both units, which Zero Hour has commented out.
// Structure from Zero Hour AIPathfind.cpp and Open-BFME-2 pathfinder.cpp. The
// views and visible callee bodies follow the matched findSafePath
// (PathfinderFindSafePathBfme.cpp).

#include <vector>

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

enum PlayerType
{
	PLAYER_HUMAN,
	PLAYER_COMPUTER
};

#include "../../../../Libraries/Include/Lib/Coord2D.h"
struct Region2D
{
	Coord2D lo, hi;
};
class PathfindCell;
class PathNode
{
public:
	PathNode *getNextOptimized() const { return m_nextOptimized; }
	const Coord3D *getPosition() const { return &m_pos; }
	PathNode *m_unmodelled00;
	Int m_id;
	PathNode *m_nextOptimized;
	Coord3D m_pos;
};
class Path
{
public:
	PathNode *getFirstNode() const { return m_first; }
	void *m_unmodelled00;
	PathNode *m_first;
};
Bool LineInRegion(const Coord2D *, const Coord2D *, const Region2D *);
// The fields bfmeStepE05B0 (0x003E05B0) reads; its declared argument is the cell
// they start with. Zero Hour calls it TCheckMovementInfo; the name is the one of its
// matched constructor.
class Rva003D54E0
{
public:
	Rva003D54E0();

	ICoord2D cell;
	PathfindLayerEnum layer;
	Int radius;
	Bool centerInCell;
	Bool considerTransient;
	Int acceptableSurfaces;
	Int ignoreObstacleID;
	unsigned char m_unmodelled1C[0x34 - 0x1c];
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
	unsigned char m_pad10[0x28 - 0x10];
	PathfindCell *m_cell;
};
extern void *g_rva012F1094;
PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(PathfindCellInfo **freeList, PathfindCell *cell,
                                                      const ICoord2D *pos);

// The open-list removal 0x003F69E0 of PathfindCell, under its matched name.
class Gen_003F69E0
{
public:
	void bfmeDetach();
};

class PathfindCell
{
public:
	Bool startPathfind(PathfindCell *goalCell);
	void rva003F6F10();
	void rva003F6C30(PathfindCellInfo **head);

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
	UnsignedShort getXIndex() const { return (UnsignedShort)m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return (UnsignedShort)m_info->m_pos.y; }
	PathfindLayerEnum getLayer() const { return (PathfindLayerEnum)((m_bits >> 6) & 0x3f); }

	PathfindCellInfo *m_info;
	Int m_zone;
	Int m_unused08;
	UnsignedInt m_bits;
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

class Player
{
public:
	PlayerType getPlayerType() const { return m_playerType; }

	unsigned char m_pad[0x2c];
	PlayerType m_playerType;
};

class LocomotorSet
{
public:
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
	Player *getControllingPlayer() const;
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

// Retail 0x00403140, reached through ILT 0x00010FA5 on this+0xC9C.
class BfmeGridAL
{
public:
	void bfmeFillAL();
};

class Pathfinder
{
public:
	Bool worldToCell(const Coord3D *pos, ICoord2D *cell);
	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y);
	Bool bfmeStepD4F90(void *movementInfo, PathfindCell *cell);
	Bool bfmeStepE05B0(Object *obj, ICoord2D *info);
	Path *rva003E86A0(Object *obj, Object *otherObj, Path *pathToAvoid, Object *otherObj2,
	                  Path *pathToAvoid2);
	void rva003D6400(PathfindCell *cell);
	// The matched 0x003D6490, inlined.
	__forceinline PathfindCell *rva003D6490()
	{
		while (m_bfme0834 < 512)
		{
			if (m_bfme0034[m_bfme0834] != 0)
			{
				PathfindCell *payload = m_bfme0034[m_bfme0834]->m_cell;
				((Gen_003F69E0 *)payload)->bfmeDetach();
				return payload;
			}
			++m_bfme0834;
		}
		return 0;
	}
	void rva003DAE40(PathfindCell *cell, Object *obj);
	void rva003D5FC0();
	Int rva003E6EE0(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet,
	                Bool isHuman, Bool centerInCell, Int radius, const ICoord2D &startCellNdx,
	                const Object *obj, Int attackDistance);
	Bool rva003DF580(Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius,
	                 Bool centerInCell, void **blocker, Int flags);
	Path *buildActualPath(const Object *obj, Int surfaces, const Coord3D *fromPos, PathfindCell *goalCell,
	                      Bool center, Bool blocked);

protected:
	__declspec(noinline) void getRadiusAndCenter(const Object *obj, Int &radius, Bool &center);
	void adjustCoordToCell(Int cellX, Int cellY, Bool centerInCell, Coord3D &pos, PathfindLayerEnum layer);

	__forceinline PathfindCell *getClippedCell(PathfindLayerEnum layer, const Coord3D *pos)
	{
		ICoord2D cell;
		worldToCell(pos, &cell);
		return getCell(layer, cell.x, cell.y);
	}

	__forceinline Bool checkDestination(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
	                                    Int radius, Bool centerInCell)
	{
		void *blocker;
		if (!rva003DF580(const_cast<Object *>(obj), cellX, cellY, layer, radius, centerInCell, &blocker, 0))
			return false;
		return blocker == 0;
	}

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
	unsigned char m_pad83d[0xc9c - 0x83d];
	BfmeGridAL m_bfme0C9C; // +0xC9C
	unsigned char m_pad0c9d[0x2470c - 0xc9d];
	_STL::vector<Coord3D> m_bfme2470C; // +0x2470C
};

// Retail 0x003DEE30 (ILT 0x000461FF), the body PathfindGetRadiusAndCenterE30.cpp
// matches.  This search needs it visible, like findSafePath: only then does VC7.1 treat the
// reference arguments as non-escaping, cache centerInCell in EBX for the search
// loop and reuse its frame slot, as retail does.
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

// Retail 0x003D7EC0; logic of PathfinderRva003D84A0.cpp. Visible because retail
// shares the stack slots of the positions passed to it.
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
Path *Pathfinder::rva003E86A0(Object *obj, Object *otherObj, Path *pathToAvoid, Object *otherObj2,
                              Path *pathToAvoid2)
{
	if (!m_isMapReady)
		return 0;
	Bool isHuman = true;
	if (obj->getControllingPlayer() && obj->getControllingPlayer()->getPlayerType() == PLAYER_COMPUTER)
		isHuman = false;
	Bool otherCenter;
	Int otherRadius;
	getRadiusAndCenter(otherObj, otherRadius, otherCenter);
	m_bfme2470C.clear();
	m_bfme0C9C.bfmeFillAL();
	Bool centerInCell;
	Int radius;
	getRadiusAndCenter(obj, radius, centerInCell);
	ICoord2D startCellNdx;
	Coord3D startPos;
	startPos.x = obj->getPosition()->x;
	startPos.y = obj->getPosition()->y;
	startPos.z = obj->getPosition()->z;
	if (!centerInCell)
	{
		startPos.x += 5.0f;
		startPos.x += 5.0f;
	}
	worldToCell(&startPos, &startCellNdx);
	PathfindCell *parentCell = getClippedCell((PathfindLayerEnum)obj->getLayer(), obj->getPosition());
	if (parentCell == 0)
		return 0;
	AIUpdateInterface *ai = obj->getAIUpdateInterface();
	if (!ai)
		return 0;
	Int width = obj->getFinalTemplate()->m_int444;
	Bool flag = obj->getFinalTemplate()->m_bool4CC;
	Bool human = obj->bfmeIsComputerControlled();
	PathfindMovementProfile profile;
	profile.surfaces = ai->getLocomotorSet().getValidSurfaces();
	profile.crusher = !flag;
	profile.human = human;
	profile.width = width - 1;
	m_isTunneling = false;
	if (!bfmeStepD4F90(&profile, parentCell))
		m_isTunneling = true;
	Rva003D54E0 info;
	info.cell = startCellNdx;
	info.layer = (PathfindLayerEnum)obj->getLayer();
	info.centerInCell = centerInCell;
	info.radius = radius;
	info.considerTransient = false;
	info.acceptableSurfaces = 1;
	info.ignoreObstacleID =
	    obj->getAIUpdateInterface() ? obj->getAIUpdateInterface()->getIgnoredObstacleID() : 0;
	if (!bfmeStepE05B0(obj, (ICoord2D *)&info))
		m_isTunneling = true;
	parentCell->allocateInfo(&startCellNdx);
	parentCell->startPathfind(0);
	rva003D6400(parentCell);
	Real boxHalfWidth = radius * 10 - 2.5f;
	if (centerInCell)
		boxHalfWidth += 5.0f;
	boxHalfWidth += otherRadius * 10;
	if (otherCenter)
		boxHalfWidth += 5.0f;
	const LocomotorSet &locomotorSet = obj->getAIUpdateInterface()->getLocomotorSet();
	while ((parentCell = rva003D6490()) != 0)
	{
		Region2D bounds;
		Coord3D cellCenter;
		adjustCoordToCell(parentCell->getXIndex(), parentCell->getYIndex(), centerInCell, cellCenter,
		                  parentCell->getLayer());
		bounds.lo.x = cellCenter.x - boxHalfWidth;
		bounds.lo.y = cellCenter.y - boxHalfWidth;
		bounds.hi.x = cellCenter.x + boxHalfWidth;
		bounds.hi.y = cellCenter.y + boxHalfWidth;
		PathNode *node;
		Bool overlap = false;
		if (bounds.lo.x < obj->getPosition()->x && bounds.hi.x > obj->getPosition()->x &&
		    bounds.lo.y < obj->getPosition()->y && bounds.hi.y > obj->getPosition()->y)
			overlap = true;
		if (pathToAvoid)
		{
			for (node = pathToAvoid->getFirstNode(); node && node->getNextOptimized();
			     node = node->getNextOptimized())
			{
				Coord2D start, end;
				start.x = node->getPosition()->x;
				start.y = node->getPosition()->y;
				end.x = node->getNextOptimized()->getPosition()->x;
				end.y = node->getNextOptimized()->getPosition()->y;
				if (LineInRegion(&start, &end, &bounds))
				{
					overlap = true;
					break;
				}
			}
		}
		if (bounds.lo.x < otherObj->getPosition()->x && bounds.hi.x > otherObj->getPosition()->x &&
		    bounds.lo.y < otherObj->getPosition()->y && bounds.hi.y > otherObj->getPosition()->y)
			overlap = true;
		if (!overlap && pathToAvoid2)
		{
			for (node = pathToAvoid2->getFirstNode(); node && node->getNextOptimized();
			     node = node->getNextOptimized())
			{
				Coord2D start, end;
				start.x = node->getPosition()->x;
				start.y = node->getPosition()->y;
				end.x = node->getNextOptimized()->getPosition()->x;
				end.y = node->getNextOptimized()->getPosition()->y;
				if (LineInRegion(&start, &end, &bounds))
				{
					overlap = true;
					break;
				}
			}
		}
		if (!overlap)
		{
			if (startCellNdx.x == parentCell->getXIndex() && startCellNdx.y == parentCell->getYIndex())
				overlap = true;
		}
		if (!overlap && checkDestination(obj, parentCell->getXIndex(), parentCell->getYIndex(),
		                                 parentCell->getLayer(), radius, centerInCell))
		{
			m_isTunneling = false;
			Path *newPath =
			    buildActualPath(obj, profile.surfaces, obj->getPosition(), parentCell, centerInCell, false);
			parentCell->rva003F6F10();
			rva003D5FC0();
			return newPath;
		}
		parentCell->rva003F6C30(&m_closedList);
		rva003DAE40(parentCell, obj);
		rva003E6EE0(parentCell, 0, locomotorSet, isHuman, centerInCell, radius, startCellNdx, obj, 0);
	}
	m_isTunneling = false;
	rva003D5FC0();
	return 0;
}
