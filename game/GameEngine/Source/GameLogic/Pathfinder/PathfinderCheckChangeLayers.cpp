// cl: /DNDEBUG /MD
// stlport
//
// Retail 0x003DAE40 (633 bytes): Pathfinder::rva003DAE40, the layer-change step
// of the path search. BFME 2 calls it Pathfinder::CheckChangeLayers; the thunk
// table does not confirm that name here, so the address-derived pin stays.
// It opens the cell on the connected layer (connection bits 12..17 of the cell
// flags) and, when the cell carries a waypoint valid for the unit, the ground
// cells at the waypoint's links.
//
// Both getCell calls for the ground layer are the inline Zero Hour getCell with
// a constant layer; the layered call goes to the shared body at 0x003D4E80.
// worldToCell and the cell-info acquire are visible never-inlined copies, as in
// PathfinderInternalFindPath.cpp, so VC7.1 knows the coordinates do not escape.
// The allocator definition below independently matches 104 bytes at 0x003D7DB0.
// Its visibility recovers the original coordinate-load/store scheduling.

#include <vector>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

class Object;
class PathfindCell;

class PathfindCellInfo
{
public:
	static void allocateCellInfos();

	ICoord2D m_pos;						// +0x00
	PathfindCellInfo *m_nextOpen;		// +0x08
	PathfindCellInfo *m_prevOpen;		// +0x0C
	UnsignedShort m_totalCost;			// +0x10
	UnsignedShort m_costSoFar;			// +0x12
	UnsignedInt m_pathParent;			// +0x14
	UnsignedInt m_goalUnitID;			// +0x18
	UnsignedInt m_posUnitID;			// +0x1C
	UnsignedInt m_goalAircraftID;		// +0x20
	UnsignedInt m_flags0 : 3;			// +0x24
	UnsignedInt m_open : 1;
	UnsignedInt m_closed : 1;
	UnsignedInt m_rest : 27;
	PathfindCell *m_cell;				// +0x28
	PathfindCellInfo *m_freeNext;		// +0x2C
	PathfindCellInfo **m_freePrevLink;	// +0x30
};

extern "C" PathfindCellInfo *__identifier("?g_rva012F1094@@3PAXA");
#define g_bfmePathfindFreeList __identifier("?g_rva012F1094@@3PAXA")
extern Int g_bfmePathfindInfoIssued;

inline __declspec(noinline) PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(
	PathfindCellInfo **freeListHead, PathfindCell *cell, const ICoord2D *position)
{
	PathfindCellInfo *record = *freeListHead;
	if (record->m_freePrevLink)
	{
		*record->m_freePrevLink = record->m_freeNext;
		if (record->m_freeNext)
			record->m_freeNext->m_freePrevLink = record->m_freePrevLink;
		record->m_freePrevLink = 0;
		record->m_freeNext = 0;
	}
	record->m_cell = cell;
	record->m_pos = *position;
	record->m_nextOpen = 0;
	record->m_prevOpen = 0;
	record->m_totalCost = 0;
	record->m_costSoFar = 0;
	record->m_pathParent = 0;
	record->m_goalUnitID = 0;
	record->m_posUnitID = 0;
	record->m_goalAircraftID = 0;
	record->m_flags0 = 0;
	record->m_open = 0;
	record->m_closed = 0;
	++g_bfmePathfindInfoIssued;
	return record;
}

class Waypoint
{
public:
	Bool isValidUnitType(const Object *obj) const;

	Int getID() const { return m_id; }
	const Coord3D *getLocation() const { return &m_location; }
	Int getNumLinks() const { return m_numLinks; }
	Waypoint *getLink(Int ndx) const { return (ndx >= 0 && ndx < 8) ? m_links[ndx] : 0; }

private:
	void *m_vtbl;						// +0x00
	Int m_id;							// +0x04
	void *m_pad08;						// +0x08
	Coord3D m_location;					// +0x0C
	unsigned char m_pad18[8];			// +0x18
	Waypoint *m_links[8];				// +0x20
	unsigned char m_pad40[0xC];			// +0x40
	Int m_numLinks;						// +0x4C
};

// The matched waypoint-parent setter at 0x003F69C0 keeps its address-derived class.
class Rva003F69C0Object
{
public:
	void set(int *parent, int waypoint);
};

class PathfindCell
{
public:
	void setParentCellHierarchical(PathfindCell *parent);

	void setWaypointParent(PathfindCell *parent, Waypoint *waypoint)
	{
		((Rva003F69C0Object *)this)->set((int *)parent, (int)waypoint);
	}

	UnsignedShort getXIndex() const { return m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return m_info->m_pos.y; }
	Int getConnectLayer() const { return (m_packed >> 12) & 63; }
	Waypoint *getWaypoint() const { return m_waypoint; }
	Bool getOpen() const { return m_info ? m_info->m_open : false; }
	Bool getClosed() const { return m_info ? m_info->m_closed : false; }

	__forceinline void copyCosts(const PathfindCell *from)
	{
		m_info->m_costSoFar = from->m_info->m_costSoFar;
		m_info->m_totalCost = from->m_info->m_totalCost;
	}

	__forceinline void allocateInfo(const ICoord2D *pos)
	{
		if (!m_info)
		{
			if (!g_bfmePathfindFreeList)
				PathfindCellInfo::allocateCellInfos();
			m_info = bfmeAcquirePathfindCellInfo(&g_bfmePathfindFreeList, this, pos);
		}
		else
			m_info->m_prevOpen = 0;
	}

private:
	PathfindCellInfo *m_info;			// +0x00
	Waypoint *m_waypoint;				// +0x04
	UnsignedInt m_dword8;				// +0x08
	UnsignedInt m_packed;				// +0x0C
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int x, Int y);

private:
	unsigned char m_pad[0x44];
};

struct Rva0002470CHop
{
	Int m_zone;
	Int m_cellX;
	Int m_cellY;
};

inline Bool isGroundOrWallLayer(Int layer)
{
	return layer == 1 || layer >= 16;
}

extern "C" void __identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z")() throw(...);
class Pathfinder
{
public:
	void rva003DAE40(PathfindCell *parentCell, Object *obj);

	PathfindCell *getCell(PathfindLayerEnum layer, Int cellX, Int cellY);
	Bool worldToCell(const Coord3D *pos, ICoord2D *cell);
	__forceinline void rva003D6400(PathfindCell *cell)
	{
		union { void (*symbol)(); void (Pathfinder::*member)(PathfindCell *); } call;
		call.symbol = &__identifier("?bfmeCopyIndexed@Gen_003D6400@@QAEXPAVBfmeThingBRE@@@Z");
		(this->*call.member)(cell);
	}

	inline PathfindCell *getCellInline(PathfindLayerEnum layer, Int cellX, Int cellY)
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

	__forceinline PathfindCell *getCellInline(PathfindLayerEnum layer, const Coord3D *pos)
	{
		ICoord2D cell;
		Bool overflow = worldToCell(pos, &cell);
		if (overflow)
			return 0;
		return getCellInline(layer, cell.x, cell.y);
	}

private:
	unsigned char m_pad00[0x10];
	PathfindCell **m_map;							// +0x10
	struct
	{
		ICoord2D lo;
		ICoord2D hi;
	} m_extent;										// +0x14
	unsigned char m_pad24[0x85C - 0x24];
	PathfindLayer m_layers[16];						// +0x85C
	unsigned char m_padC9C[0x2470C - 0xC9C];
	std::vector<Rva0002470CHop> m_hops;				// +0x2470C
};

__forceinline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((float)floor((double)(x))))

inline __declspec(noinline) Bool Pathfinder::worldToCell(const Coord3D *pos, ICoord2D *cell)
{
	cell->x = REAL_TO_INT_FLOOR(pos->x / 10);
	cell->y = REAL_TO_INT_FLOOR(pos->y / 10);
	Bool overflow = false;
	if (cell->x < m_extent.lo.x) { overflow = true; cell->x = m_extent.lo.x; }
	if (cell->y < m_extent.lo.y) { overflow = true; cell->y = m_extent.lo.y; }
	if (cell->x > m_extent.hi.x) { overflow = true; cell->x = m_extent.hi.x; }
	if (cell->y > m_extent.hi.y) { overflow = true; cell->y = m_extent.hi.y; }
	return overflow;
}

// ?rva003DAE40@Pathfinder@@QAEXPAVPathfindCell@@PAVObject@@@Z
void Pathfinder::rva003DAE40(PathfindCell *parentCell, Object *obj)
{
	if (parentCell->getConnectLayer())
	{
		ICoord2D pos;
		pos.x = parentCell->getXIndex();
		pos.y = parentCell->getYIndex();
		PathfindCell *cell;
		if (isGroundOrWallLayer(parentCell->getConnectLayer()))
			cell = getCellInline(LAYER_GROUND, pos.x, pos.y);
		else
			cell = getCell((PathfindLayerEnum)parentCell->getConnectLayer(), pos.x, pos.y);
		if (cell && !cell->getOpen() && !cell->getClosed())
		{
			cell->allocateInfo(&pos);
			cell->setParentCellHierarchical(parentCell);
			cell->copyCosts(parentCell);
			rva003D6400(cell);
		}
	}

	Waypoint *waypoint = parentCell->getWaypoint();
	if (waypoint && obj && waypoint->isValidUnitType(obj))
	{
		if (!m_hops.empty() && m_hops.back().m_zone == waypoint->getID())
			m_hops.pop_back();
		for (Int i = 0; i < waypoint->getNumLinks(); i++)
		{
			Waypoint *link = waypoint->getLink(i);
			if (!link)
				continue;
			PathfindCell *cell = getCellInline(LAYER_GROUND, link->getLocation());
			if (!cell)
				continue;
			if (cell->getOpen() || cell->getClosed())
				continue;
			ICoord2D pos;
			worldToCell(link->getLocation(), &pos);
			cell->allocateInfo(&pos);
			cell->setWaypointParent(parentCell, waypoint);
			cell->copyCosts(parentCell);
			rva003D6400(cell);
		}
	}
}
