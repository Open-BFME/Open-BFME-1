// cl: /DNDEBUG /MD
// Retail 0x003EEB90 (4849 bytes, ret 0x1C): the hierarchical path search,
// Zero Hour's Pathfinder::internal_findHierarchicalPath (AIPathfind.cpp).
// BFME adds the object argument, the movement profile, the open-list buckets,
// the swapped bridge ends and the waypoint links. The matched
// callers 0x003F0EC0 and 0x003F2160 reach it through ILT 0x0001FA14.
// tools/ilt_oracle.py contradicts the Zero Hour spelling for this signature, so
// the member keeps an address-derived name; other rva names are derived the
// same way.
//
// clip, worldToCell, the cell info acquire and processHierarchicalCell are
// visible, never-inlined bodies, as in retail's pathfinder file: only then
// does VC7.1 know that the coordinates, the profile and the cell count do not
// escape. Each emitted copy matches its own retail body.
#include "../../../Include/Common/ScalarTypes.h"

// class-gate: allow Coord3D BFME's user copy constructor, absent from the canonical header, decides the opening register allocation here as in PathfinderFindGroundPath.cpp
struct Coord3D
{
	Coord3D() {}
	Coord3D(const Coord3D &c) : x(c.x), y(c.y), z(c.z) {}

	Real x;
	Real y;
	Real z;
};

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct IRegion2D
{
	ICoord2D lo;
	ICoord2D hi;
};

#include "../../../Include/Common/ScalarTypes/Source/zoneStorageType.h"
extern Bool ClipLine2D(ICoord2D *p1, ICoord2D *p2, ICoord2D *c1, ICoord2D *c2, IRegion2D *clipRegion);

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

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

class PathfindCell;
class Object;

extern "C" int __cdecl abs(int n);
#pragma intrinsic(abs)
class Path;
class Waypoint;

enum
{
	ZONE_BLOCK_SIZE = 16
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
extern int g_rva012F1098;

// Retail 0x003D7DB0 (PathfindCellInfoAcquire.cpp).  Visible so the caller
// knows the cell position is only read.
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

class Rva003F69C0Object
{
public:
	void set(int *source, int value);
};

extern "C" void __identifier("?bfmeMoveNO@BfmeThingNO@@QAEXPAPAUBfmeNodeNO@@@Z")() throw(...);
extern "C" void __identifier("?finishReset@Rva003F7380State@@QAEXXZ")() throw(...);
class PathfindCell
{
public:
	Bool startPathfind(PathfindCell *goalCell);
	UnsignedInt costToHierGoal(PathfindCell *goal);
	__forceinline void rva003F6F10()
	{
		union { void (*symbol)(); void (PathfindCell::*member)(); } call;
		call.symbol = &__identifier("?finishReset@Rva003F7380State@@QAEXXZ");
		(this->*call.member)();
	}
	__forceinline void rva003F6C30(PathfindCellInfo **head)
	{
		union { void (*symbol)(); void (PathfindCell::*member)(PathfindCellInfo **); } call;
		call.symbol = &__identifier("?bfmeMoveNO@BfmeThingNO@@QAEXPAPAUBfmeNodeNO@@@Z");
		(this->*call.member)(head);
	}

	__forceinline void allocateInfo(const ICoord2D &pos)
	{
		if (m_info == 0)
		{
			if (g_rva012F1094 == 0)
				PathfindCellInfo::allocateCellInfos();
			m_info = bfmeAcquirePathfindCellInfo(reinterpret_cast<PathfindCellInfo **>(&g_rva012F1094), this,
			                                     &pos);
		}
		else
		{
			m_info->m_prevOpen = 0;
		}
	}
	Bool hasInfo() const { return m_info != 0; }
	// The open and closed flags, retail 0x003D49E0 and 0x003D4A00. The bodies
	// stay visible: retail inlines some of the tests and calls the others.
	Bool rva003D49E0() { return m_info ? (m_info->m_flags >> 3) & 1 : 0; }
	Bool rva003D4A00() { return m_info ? (m_info->m_flags >> 4) & 1 : 0; }
	UnsignedShort getXIndex() const { return (UnsignedShort)m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return (UnsignedShort)m_info->m_pos.y; }
	UnsignedShort getCostSoFar() const { return m_info->m_costSoFar; }
	void setCostSoFar(Int cost) { m_info->m_costSoFar = (UnsignedShort)cost; }
	void setTotalCost(Int cost) { m_info->m_totalCost = (UnsignedShort)cost; }
	Int getType() const { return m_bits & 7; }
	Int getLayer() const { return (m_bits >> 6) & 0x3f; }
	zoneStorageType getZone() const { return m_zone; }
	Bool getPinched() const { return ((m_bits >> 18) & 1) != 0; }
	void setParentCellHierarchical(PathfindCell *parent, Waypoint *way = 0)
	{
		((Rva003F69C0Object *)this)->set((int *)parent, (int)way);
	}

	PathfindCellInfo *m_info;
	Int m_unused04;
	zoneStorageType m_zone;
	UnsignedShort m_pad0a;
	UnsignedInt m_bits;
};

struct PathfindMovementProfile
{
	__forceinline void init(Int surfaces, Bool crush, Int lay, Bool terrain)
	{
		acceptableSurfaces = surfaces;
		crusher = crush;
		terrainOnly = terrain;
		layer = lay;
	}
	Int acceptableSurfaces;
	Bool crusher;
	Bool terrainOnly;
	unsigned char padding[2];
	Int layer;
};

class Object;
class Waypoint
{
public:
	Bool isValidUnitType(const Object *) const;
	Waypoint *getLink(Int i) const
	{
		if (i >= 0 && i < 8)
			return m_links[i];
		return 0;
	}
	char m_pad00[12];
	Coord3D m_location; // +0x0C
	char m_pad18[8];
	Waypoint *m_links[8]; // +0x20
	char m_pad40[12];
	Int m_numLinks; // +0x4C
};

class PathfindZoneManager
{
public:
	zoneStorageType getEffectiveZone(const PathfindMovementProfile &, zoneStorageType) const;
	zoneStorageType bfmeEffectiveTerrainZone(const PathfindMovementProfile &, zoneStorageType) const;
	zoneStorageType bfmeGetBlockZone(const PathfindMovementProfile &, Int, Int, PathfindCell **) const;
	Bool bfmeInteractsWithBridge(Int, Int) const;
	Bool bfmeHasWaypoints(Int, Int) const;
	Waypoint *bfmeGetWaypoint(Int, Int, UnsignedInt) const;
	void getExtent(ICoord2D &extent) const { extent = m_zoneBlockExtent; }

	unsigned char m_pad00[0x2362c];
	ICoord2D m_zoneBlockExtent; // +0x2362C
};

class PathfindLayer
{
public:
	Bool isUsed();
	Bool isDestroyed() const { return m_destroyed; }
	Int getZone() const { return m_zone; }
	void getStartCellIndex(ICoord2D *start) { *start = m_startCell; }
	void getEndCellIndex(ICoord2D *end) { *end = m_endCell; }

	char m_pad00[0x18];
	ICoord2D m_startCell; // +0x18
	ICoord2D m_endCell;   // +0x20
	Int m_unknown28;
	Int m_zone; // +0x2C
	Int m_unknown30;
	Bool m_destroyed; // +0x34
	char m_pad35[0x44 - 0x35];
};

class Rva003DB4F0
{
public:
	Int value() const;
};

class Rva003DB4C0
{
public:
	bool field() const;
};

class Object
{
public:
	Bool bfmeIsComputerControlled() const;
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

extern "C" void __identifier("?rva003ED070@Pathfinder@@QAE_NPAVObject@@HHPAVLocomotorSet@@@Z")();
extern "C" void __identifier("?clear@?$vector@UGen_t_003dde30_p12pod@@V?$allocator@UGen_t_003dde30_p12pod@@@_STL@@@_STL@@QAEXXZ")();

class Gen_003F69E0
{
public:
	void bfmeDetach(void);
};

bool rva3d5120(Int layer);

// The same predicate, written out: the main loop inlines it.
__forceinline bool isGroundOrBridgeLayer(Int layer)
{
	return layer == 1 || layer >= 16;
}

class Points
{
public:
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

extern "C" void __identifier("?reset@PathfindCellInfoPool@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z")() throw(...);
class Pathfinder
{
public:
	Path *rva003EEB90(Bool isHuman, Int locomotorSurface, Object *obj, const Coord3D *from,
	                  const Coord3D *rawTo, Bool crusher, Bool closestOK);
	__declspec(noinline) void clip(Coord3D *startPosition, Coord3D *endPosition);
	__declspec(noinline) Bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);
	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y);
	__forceinline PathfindCell *getClippedCell(PathfindLayerEnum layer, const Coord3D *pos)
	{
		ICoord2D cell;
		worldToCell(pos, &cell);
		return getCell(layer, cell.x, cell.y);
	}
	__forceinline PathfindCell *getGroundCell(Int x, Int y)
	{
		if (x < m_extent.lo.x || x > m_extent.hi.x || y < m_extent.lo.y || y > m_extent.hi.y)
			return 0;
		return &m_map[x][y];
	}
	__forceinline void rva003D6400(PathfindCell *cell)
	{
		union { void (*symbol)(); void (Pathfinder::*member)(PathfindCell *); } call;
		call.symbol = &__identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z");
		(this->*call.member)(cell);
	}
	PathfindCell *rva003D6490();
	__forceinline PathfindCell *takeFirstOpenCell()
	{
		while (m_lowestBucket834 < 512)
		{
			if (m_bucketHeads034[m_lowestBucket834] != 0)
			{
				PathfindCell *cell = m_bucketHeads034[m_lowestBucket834]->m_cell;
				((Gen_003F69E0 *)cell)->bfmeDetach();
				return cell;
			}
			++m_lowestBucket834;
		}
		return 0;
	}
	__forceinline void rva003D5FC0()
	{
		union { void (*symbol)(); void (Pathfinder::*member)(); } call;
		call.symbol = &__identifier("?reset@PathfindCellInfoPool@@QAEXXZ");
		(this->*call.member)();
	}
	// Retail 0x003ED070 has no recovered name yet.
	__forceinline Bool checkZones(Object *obj, Int zone1, Int zone2, void *extra)
	{
		typedef Bool (Pathfinder::*Method)(Object *, Int, Int, void *);
		union
		{
			void (*raw)();
			Method method;
		} call = {__identifier("?rva003ED070@Pathfinder@@QAE_NPAVObject@@HHPAVLocomotorSet@@@Z")};
		return (this->*call.method)(obj, zone1, zone2, extra);
	}
	// Retail 0x003DDE30: clears the point vector.
	__forceinline void clearPoints()
	{
		typedef void (Points::*Method)();
		union
		{
			void (*raw)();
			Method method;
		} call = {__identifier("?clear@?$vector@UGen_t_003dde30_p12pod@@V?$allocator@UGen_t_003dde30_p12pod@@@_STL@@@_STL@@QAEXXZ")};
		(m_points2470C.*call.method)();
	}
	UnsignedInt rva003DB900(PathfindCell *cell, PathfindCell *goalCell);

protected:
	Path *buildHierachicalPath(const Coord3D *from, PathfindCell *goalCell);
	__declspec(noinline) void processHierarchicalCell(const ICoord2D &scanCell, const ICoord2D &delta,
	                                                  PathfindCell *parentCell, PathfindCell *goalCell,
	                                                  zoneStorageType parentZone,
	                                                  zoneStorageType *examinedZones, Int &numExZones,
	                                                  const PathfindMovementProfile &profile, Int &cellCount);

	unsigned char m_opaque00[8];
	Bool m_isMapReady; // +0x8
	unsigned char m_pad09[0x10 - 9];
	PathfindCell **m_map;                                   // +0x10
	IRegion2D m_extent;                                     // +0x14
	IRegion2D m_logicalExtent;                              // +0x24
	PathfindCellInfo *m_bucketHeads034[(0x834 - 0x34) / 4]; // +0x34: open-list buckets
	Int m_lowestBucket834;                                  // +0x834
	PathfindCellInfo *m_closedList;                         // +0x838
	Bool m_isTunneling;                                     // +0x83C
	unsigned char m_pad83d[0x85c - 0x83d];
	PathfindLayer m_layers[16];        // +0x85C
	PathfindZoneManager m_zoneManager; // +0xC9C
	unsigned char m_pad242d0[0x2470c - 0xc9c - 0x23634];
	Points m_points2470C; // +0x2470C
};

// Retail 0x003D7EC0 (PathfinderRva003D84A0.cpp).  Visible so the caller
// knows the cell index does not escape.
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

// Retail 0x003D5DE0 (pathfind_getcell.cpp).  Visible so the caller knows
// neither position escapes.
inline __declspec(noinline) void Pathfinder::clip(Coord3D *startPosition, Coord3D *endPosition)
{
	ICoord2D fromCell, toCell;
	ICoord2D clipFromCell, clipToCell;
	fromCell.x = REAL_TO_INT_FLOOR(startPosition->x / 10);
	fromCell.y = REAL_TO_INT_FLOOR(startPosition->y / 10);
	toCell.x = REAL_TO_INT_FLOOR(endPosition->x / 10);
	toCell.y = REAL_TO_INT_FLOOR(endPosition->y / 10);
	if (ClipLine2D(&fromCell, &toCell, &clipFromCell, &clipToCell, &m_extent))
	{
		if (fromCell.x != clipFromCell.x || fromCell.y != clipFromCell.y)
		{
			startPosition->x = clipFromCell.x * 10 + 0.05f;
			startPosition->y = clipFromCell.y * 10 + 0.05f;
		}
		if (toCell.x != clipToCell.x || toCell.y != clipToCell.y)
		{
			endPosition->x = clipToCell.x * 10 + 0.05f;
			endPosition->y = clipToCell.y * 10 + 0.05f;
		}
	}
}

// Retail 0x003D9970 (PathfinderProcessHierarchicalCell.cpp).
inline __declspec(noinline) void
Pathfinder::processHierarchicalCell(const ICoord2D &scanCell, const ICoord2D &delta, PathfindCell *parentCell,
                                    PathfindCell *goalCell, zoneStorageType parentZone,
                                    zoneStorageType *examinedZones, Int &numExZones,
                                    const PathfindMovementProfile &profile, Int &cellCount)
{
	if (scanCell.x < m_extent.lo.x || scanCell.x > m_extent.hi.x || scanCell.y < m_extent.lo.y ||
	    scanCell.y > m_extent.hi.y)
		return;

	if (parentZone == m_zoneManager.bfmeGetBlockZone(profile, scanCell.x, scanCell.y, m_map))
	{
		PathfindCell *newCell = getGroundCell(scanCell.x, scanCell.y);
		if (newCell->rva003D49E0() || newCell->rva003D4A00())
			return;

		ICoord2D adjacentCell = scanCell;
		adjacentCell.x += delta.x;
		adjacentCell.y += delta.y;
		if (adjacentCell.x < m_extent.lo.x || adjacentCell.x > m_extent.hi.x ||
		    adjacentCell.y < m_extent.lo.y || adjacentCell.y > m_extent.hi.y)
			return;

		PathfindCell *adjNewCell = getGroundCell(adjacentCell.x, adjacentCell.y);
		if (adjNewCell->rva003D49E0() || adjNewCell->rva003D4A00())
			return;

		zoneStorageType parentGlobalZone = m_zoneManager.getEffectiveZone(profile, parentZone);
		zoneStorageType newZone =
		    m_zoneManager.bfmeGetBlockZone(profile, adjacentCell.x, adjacentCell.y, m_map);
		zoneStorageType newGlobalZone = m_zoneManager.getEffectiveZone(profile, newZone);
		if (newGlobalZone != parentGlobalZone)
			return;

		Int j;
		Bool found = false;
		for (j = 0; j < numExZones; j++)
		{
			if (examinedZones[j] == newZone)
			{
				found = true;
				break;
			}
		}

		newCell->allocateInfo(scanCell);
		if (!newCell->rva003D4A00() && !newCell->rva003D49E0())
			newCell->rva003F6C30(&m_closedList);

		adjNewCell->allocateInfo(adjacentCell);
		cellCount++;
		Int curCost = adjNewCell->costToHierGoal(parentCell);
		Int remCost = adjNewCell->costToHierGoal(goalCell);
		if (adjNewCell->getPinched() || newCell->getPinched())
		{
			curCost += 20;
		}
		else
		{
			examinedZones[numExZones] = newZone;
			numExZones++;
		}

		if (found)
		{
			adjNewCell->rva003F6C30(&m_closedList);
			return;
		}

		adjNewCell->m_info->m_costSoFar = parentCell->m_info->m_costSoFar + curCost;
		adjNewCell->m_info->m_totalCost = adjNewCell->m_info->m_costSoFar + remCost;
		adjNewCell->setParentCellHierarchical(parentCell);
		rva003D6400(adjNewCell);
	}
}

Path *Pathfinder::rva003EEB90(Bool isHuman, Int locomotorSurface, Object *obj, const Coord3D *from,
                              const Coord3D *rawTo, Bool crusher, Bool closestOK)
{

	if (rawTo->x == 0.0f && rawTo->y == 0.0f)
		return 0;
	if (!m_isMapReady)
		return 0;
	Coord3D adjustTo = *rawTo;
	Coord3D *to = &adjustTo;
	Coord3D clipFrom = *from;
	clip(&clipFrom, &adjustTo);
	m_isTunneling = false;
	PathfindLayerEnum destinationLayer = TheTerrainLogic->getLayerForDestination(0, to);
	PathfindCell *goalCell;
	{
		ICoord2D cell;
		worldToCell(to, &cell);
		goalCell = getCell(destinationLayer, cell.x, cell.y);
		if (!goalCell)
			return 0;
		goalCell->allocateInfo(cell);
	}
	PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(0, from);
	PathfindCell *parentCell = getClippedCell(layer, &clipFrom);
	if (!parentCell)
		return 0;
	if (parentCell == goalCell)
	{
		goalCell->rva003F6F10();
		return 0;
	}
	{
		ICoord2D startCellNdx;
		worldToCell(&clipFrom, &startCellNdx);
		parentCell->allocateInfo(startCellNdx);
	}
	PathfindMovementProfile profile;
	profile.init(locomotorSurface, !((const Rva003DB4C0 *)obj)->field(),
	             ((const Rva003DB4F0 *)obj)->value() - 1, obj->bfmeIsComputerControlled());
	Int zone1 = m_zoneManager.getEffectiveZone(profile, parentCell->getZone());
	Int zone2 = m_zoneManager.getEffectiveZone(profile, goalCell->getZone());
	if (zone1 == 0)
		goto invalid_zones;
	if (goalCell->getType() == 4)
	{
		zone2 = m_zoneManager.bfmeEffectiveTerrainZone(profile, (zoneStorageType)zone2);
		zone2 = m_zoneManager.getEffectiveZone(profile, (zoneStorageType)zone2);
	}
	if (!checkZones(obj, zone1, zone2, 0))
		goto invalid_zones;
	{
		parentCell->startPathfind(goalCell);
		parentCell->setTotalCost(rva003DB900(parentCell, goalCell));
		Int cellCount = 0;
		zoneStorageType goalBlockZone;
		ICoord2D goalBlockNdx;
		if (rva3d5120(goalCell->getLayer()))
		{
			goalBlockZone =
			    m_zoneManager.bfmeGetBlockZone(profile, goalCell->getXIndex(), goalCell->getYIndex(), m_map);
			goalBlockNdx.x = goalCell->getXIndex() / ZONE_BLOCK_SIZE;
			goalBlockNdx.y = goalCell->getYIndex() / ZONE_BLOCK_SIZE;
		}
		else
		{
			goalBlockZone = goalCell->getZone();
			goalBlockNdx.x = -1;
			goalBlockNdx.y = -1;
		}
		rva003D6400(parentCell);
		Int parentLayer = parentCell->getLayer();
		if (!rva3d5120(parentLayer))
		{
			ICoord2D ndx, toNdx;
			m_layers[parentLayer].getStartCellIndex(&ndx);
			m_layers[parentLayer].getEndCellIndex(&toNdx);
			PathfindCell *cell = getGroundCell(toNdx.x, toNdx.y);
			PathfindCell *startCell = getGroundCell(ndx.x, ndx.y);
			if (cell && startCell)
			{
				rva003D6490();
				parentCell->rva003F6C30(&m_closedList);
				startCell->allocateInfo(ndx);
				startCell->setParentCellHierarchical(parentCell);
				++cellCount;
				Int curCost = startCell->costToHierGoal(parentCell);
				Int remCost = startCell->costToHierGoal(goalCell);
				startCell->setCostSoFar(curCost);
				startCell->setTotalCost(remCost);
				startCell->setParentCellHierarchical(parentCell);
				rva003D6400(startCell);
				++cellCount;
				cell->allocateInfo(toNdx);
				curCost = cell->costToHierGoal(parentCell);
				remCost = cell->costToHierGoal(goalCell);
				cell->setCostSoFar(curCost);
				cell->setTotalCost(remCost);
				cell->setParentCellHierarchical(parentCell);
				rva003D6400(cell);
			}
		}
		PathfindCell *closestCell = 0;
		Real closestDistSqr = 1.0e12f;
		while ((parentCell = takeFirstOpenCell()) != 0)
		{
			parentCell->rva003F6C30(&m_closedList);
			zoneStorageType parentZone;
			if (isGroundOrBridgeLayer(parentCell->getLayer()))
				parentZone = m_zoneManager.bfmeGetBlockZone(profile, parentCell->getXIndex(),
				                                            parentCell->getYIndex(), m_map);
			else
				parentZone = parentCell->getZone();
			Bool reachedGoal = false;
			Int blockX = parentCell->getXIndex() / ZONE_BLOCK_SIZE;
			Int blockY = parentCell->getYIndex() / ZONE_BLOCK_SIZE;
			if (parentZone == goalBlockZone &&
			    (goalBlockNdx.x == -1 || (blockX == goalBlockNdx.x && blockY == goalBlockNdx.y)))
				reachedGoal = true;
			ICoord2D zoneBlockExtent;
			m_zoneManager.getExtent(zoneBlockExtent);
			if (!reachedGoal &&
			    m_zoneManager.bfmeInteractsWithBridge(parentCell->getXIndex(), parentCell->getYIndex()))
			{
				for (Int i = 0; i <= 15; ++i)
				{
					if (!m_layers[i].isUsed() || m_layers[i].isDestroyed())
						continue;
					ICoord2D ndx, toNdx;
					m_layers[i].getStartCellIndex(&ndx);
					m_layers[i].getEndCellIndex(&toNdx);
					if (ndx.x / ZONE_BLOCK_SIZE != blockX || ndx.y / ZONE_BLOCK_SIZE != blockY)
					{
						m_layers[i].getStartCellIndex(&toNdx);
						m_layers[i].getEndCellIndex(&ndx);
					}
					if (ndx.x < 0 || ndx.y < 0 || toNdx.x < 0 || toNdx.y < 0)
						continue;
					if (ndx.x / ZONE_BLOCK_SIZE != blockX || ndx.y / ZONE_BLOCK_SIZE != blockY)
						continue;
					Int bridgeZone = m_zoneManager.bfmeGetBlockZone(profile, ndx.x, ndx.y, m_map);
					if (bridgeZone != parentZone)
					{
						if (ndx.x / ZONE_BLOCK_SIZE == toNdx.x / ZONE_BLOCK_SIZE &&
						    ndx.y / ZONE_BLOCK_SIZE == toNdx.y / ZONE_BLOCK_SIZE)
						{
							ICoord2D swap = ndx;
							ndx = toNdx;
							toNdx = swap;
							bridgeZone = m_zoneManager.bfmeGetBlockZone(profile, ndx.x, ndx.y, m_map);
						}
						if (bridgeZone != parentZone)
							continue;
					}
					if (m_layers[i].getZone() == goalBlockZone)
					{
						reachedGoal = true;
						break;
					}
					PathfindCell *cell = getGroundCell(toNdx.x, toNdx.y);
					if (!cell || cell->rva003D4A00() || cell->rva003D49E0())
						continue;
					PathfindCell *startCell = getGroundCell(ndx.x, ndx.y);
					if (!startCell || startCell == cell)
						continue;
					if (startCell != parentCell)
					{
						startCell->allocateInfo(ndx);
						startCell->setParentCellHierarchical(parentCell);
						if (!startCell->rva003D4A00() && !startCell->rva003D49E0())
							startCell->rva003F6C30(&m_closedList);
					}
					cell->allocateInfo(toNdx);
					cell->setParentCellHierarchical(startCell);
					++cellCount;
					Int curCost = cell->costToHierGoal(startCell);
					Int remCost = cell->costToHierGoal(goalCell);
					cell->setCostSoFar(startCell->getCostSoFar() + curCost);
					cell->setTotalCost(cell->getCostSoFar() + remCost);
					cell->setParentCellHierarchical(startCell);
					rva003D6400(cell);
				}
			}
			if (!reachedGoal &&
			    m_zoneManager.bfmeHasWaypoints(parentCell->getXIndex(), parentCell->getYIndex()))
			{
				for (Int i = 0; i <= 12; ++i)
				{
					Waypoint *waypoint =
					    m_zoneManager.bfmeGetWaypoint(parentCell->getXIndex(), parentCell->getYIndex(), i);
					if (!waypoint || !waypoint->isValidUnitType(obj))
						continue;
					ICoord2D ndx;
					worldToCell(&waypoint->m_location, &ndx);
					for (Int j = 0; j < waypoint->m_numLinks; ++j)
					{
						if (j < 0 || j >= 8 || !waypoint->m_links[j])
							continue;
						ICoord2D toNdx;
						worldToCell(&waypoint->m_links[j]->m_location, &toNdx);
						if (ndx.x / ZONE_BLOCK_SIZE != blockX || ndx.y / ZONE_BLOCK_SIZE != blockY)
						{
							m_layers[i].getStartCellIndex(&toNdx);
							m_layers[i].getEndCellIndex(&ndx);
						}
						if (ndx.x < 0 || ndx.y < 0 || toNdx.x < 0 || toNdx.y < 0)
							continue;
						if (ndx.x / ZONE_BLOCK_SIZE != blockX || ndx.y / ZONE_BLOCK_SIZE != blockY)
							continue;
						zoneStorageType bridgeZone =
						    m_zoneManager.bfmeGetBlockZone(profile, ndx.x, ndx.y, m_map);
						if (bridgeZone != parentZone)
							continue;
						if (m_layers[i].getZone() == goalBlockZone)
						{
							reachedGoal = true;
							break;
						}
						PathfindCell *cell = getGroundCell(toNdx.x, toNdx.y);
						if (!cell || cell->rva003D4A00() || cell->rva003D49E0())
							continue;
						PathfindCell *startCell = getGroundCell(ndx.x, ndx.y);
						if (!startCell)
							continue;
						if (startCell != parentCell)
						{
							startCell->allocateInfo(ndx);
							startCell->setParentCellHierarchical(parentCell);
							if (!startCell->rva003D4A00() && !startCell->rva003D49E0())
								startCell->rva003F6C30(&m_closedList);
						}
						cell->allocateInfo(toNdx);
						cell->setParentCellHierarchical(startCell, waypoint);
						++cellCount;
						Int curCost = cell->costToHierGoal(startCell);
						Int remCost = cell->costToHierGoal(goalCell);
						cell->setCostSoFar(startCell->getCostSoFar() + curCost);
						cell->setTotalCost(cell->getCostSoFar() + remCost);
						cell->setParentCellHierarchical(startCell, waypoint);
						rva003D6400(cell);
					}
				}
			}
			if (reachedGoal)
			{
				if (parentCell != goalCell)
					goalCell->setParentCellHierarchical(parentCell);
				m_isTunneling = false;
				Path *path = buildHierachicalPath(from, goalCell);
				if (goalCell->hasInfo() && !goalCell->rva003D4A00() && !goalCell->rva003D49E0())
					goalCell->rva003F6F10();
				// Retail releases the goal cell here, not the parent cell.
				if (parentCell->hasInfo() && !parentCell->rva003D4A00() && !parentCell->rva003D49E0())
					goalCell->rva003F6F10();
				rva003D5FC0();
				return path;
			}
			Real dx = abs((Int)goalCell->getXIndex() - (Int)parentCell->getXIndex());
			Real dy = abs((Int)goalCell->getYIndex() - (Int)parentCell->getYIndex());
			Real distSqr = dx * dx + dy * dy;
			if (distSqr < closestDistSqr)
			{
				closestCell = parentCell;
				closestDistSqr = distSqr;
			}
			Int i;
			zoneStorageType examinedZones[ZONE_BLOCK_SIZE];
			Int numExZones = 0;
			if (blockX > 0)
			{
				for (i = 1; i <= ZONE_BLOCK_SIZE; ++i)
				{
					ICoord2D scanCell;
					scanCell.x = blockX * ZONE_BLOCK_SIZE;
					scanCell.y = blockY * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE / 2;
					Int offset = i >> 1;
					if (i & 1)
						offset = -offset;
					scanCell.y += offset;
					ICoord2D delta;
					delta.x = -1;
					delta.y = 0;
					PathfindCell *cell = getGroundCell(scanCell.x, scanCell.y);
					if (!cell)
						continue;
					if (cell->rva003D4A00() || cell->rva003D49E0())
						continue;
					if (isHuman && (scanCell.x < m_logicalExtent.lo.x || scanCell.x > m_logicalExtent.hi.x ||
					                scanCell.y < m_logicalExtent.lo.y || scanCell.y > m_logicalExtent.hi.y))
						continue;
					processHierarchicalCell(scanCell, delta, parentCell, goalCell, parentZone, examinedZones,
					                        numExZones, profile, cellCount);
				}
			}
			if (blockX < zoneBlockExtent.x - 1)
			{
				numExZones = 0;
				for (i = 1; i <= ZONE_BLOCK_SIZE; ++i)
				{
					ICoord2D scanCell;
					scanCell.x = blockX * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE - 1;
					scanCell.y = blockY * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE / 2;
					Int offset = i >> 1;
					if (i & 1)
						offset = -offset;
					scanCell.y += offset;
					ICoord2D delta;
					delta.x = 1;
					delta.y = 0;
					PathfindCell *cell = getGroundCell(scanCell.x, scanCell.y);
					if (!cell)
						continue;
					if (cell->rva003D4A00() || cell->rva003D49E0())
						continue;
					if (isHuman && (scanCell.x < m_logicalExtent.lo.x || scanCell.x > m_logicalExtent.hi.x ||
					                scanCell.y < m_logicalExtent.lo.y || scanCell.y > m_logicalExtent.hi.y))
						continue;
					processHierarchicalCell(scanCell, delta, parentCell, goalCell, parentZone, examinedZones,
					                        numExZones, profile, cellCount);
				}
			}
			if (blockY > 0)
			{
				numExZones = 0;
				for (i = 1; i <= ZONE_BLOCK_SIZE; ++i)
				{
					ICoord2D scanCell;
					scanCell.y = blockY * ZONE_BLOCK_SIZE;
					scanCell.x = blockX * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE / 2;
					Int offset = i >> 1;
					if (i & 1)
						offset = -offset;
					scanCell.x += offset;
					ICoord2D delta;
					delta.x = 0;
					delta.y = -1;
					PathfindCell *cell = getGroundCell(scanCell.x, scanCell.y);
					if (!cell)
						continue;
					if (cell->rva003D4A00() || cell->rva003D49E0())
						continue;
					if (isHuman && (scanCell.x < m_logicalExtent.lo.x || scanCell.x > m_logicalExtent.hi.x ||
					                scanCell.y < m_logicalExtent.lo.y || scanCell.y > m_logicalExtent.hi.y))
						continue;
					processHierarchicalCell(scanCell, delta, parentCell, goalCell, parentZone, examinedZones,
					                        numExZones, profile, cellCount);
				}
			}
			if (blockY < zoneBlockExtent.y - 1)
			{
				numExZones = 0;
				for (i = 1; i <= ZONE_BLOCK_SIZE; ++i)
				{
					ICoord2D scanCell;
					scanCell.y = blockY * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE - 1;
					scanCell.x = blockX * ZONE_BLOCK_SIZE + ZONE_BLOCK_SIZE / 2;
					Int offset = i >> 1;
					if (i & 1)
						offset = -offset;
					scanCell.x += offset;
					ICoord2D delta;
					delta.x = 0;
					delta.y = 1;
					PathfindCell *cell = getGroundCell(scanCell.x, scanCell.y);
					if (!cell)
						continue;
					if (cell->rva003D4A00() || cell->rva003D49E0())
						continue;
					if (isHuman && (scanCell.x < m_logicalExtent.lo.x || scanCell.x > m_logicalExtent.hi.x ||
					                scanCell.y < m_logicalExtent.lo.y || scanCell.y > m_logicalExtent.hi.y))
						continue;
					processHierarchicalCell(scanCell, delta, parentCell, goalCell, parentZone, examinedZones,
					                        numExZones, profile, cellCount);
				}
			}
		}
		if (closestOK && closestCell)
		{
			m_isTunneling = false;
			Path *path = buildHierachicalPath(from, closestCell);
			if (goalCell->hasInfo() && !goalCell->rva003D4A00() && !goalCell->rva003D49E0())
				goalCell->rva003F6F10();
			rva003D5FC0();
			return path;
		}
		clearPoints();
		m_isTunneling = false;
		goalCell->rva003F6F10();
		rva003D5FC0();
		return 0;
	}
invalid_zones:
	goalCell->rva003F6F10();
	parentCell->rva003F6F10();
	return 0;
}
