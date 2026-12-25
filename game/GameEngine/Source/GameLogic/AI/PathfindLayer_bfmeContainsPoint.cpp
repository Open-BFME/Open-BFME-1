// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: BFME-only PathfindLayer point-in-trigger-list query, retail
// 0x003FC300. The second layer owner at +0x3C is a PolygonTrigger chain;
// each point component is truncated to an integer before the chain is tested.

#include "../../../Include/Common/ScalarTypes.h"



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct ICoord3D
{
	Int x;
	Int y;
	Int z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PolygonTrigger.h
class PolygonTrigger
{
public:
	Bool pointInTrigger(ICoord3D &point) const;
	PolygonTrigger *getNext(void) const { return m_next; }

private:
	char m_bfmeHead[4];
	PolygonTrigger *m_next;
};

class Bridge;

#define PATHFIND_CELL_SIZE_F 10.0f

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
// The ledger name of the cell type setter at 0x003F68B0.
class Gen_003F68B0 { public: void bfmeSetMode(unsigned int); };

class PathfindCell
{
public:
	enum CellType
	{
		CELL_CLEAR = 0,
		CELL_IMPASSABLE = 5,
		CELL_BRIDGE_IMPASSABLE = 6
	};

	void reset(void);
	// Not the ILT entry 0x003F68B0 itself, which carries the plain name.
	// ?setType_LocalView@PathfindCell@@QAEXW4CellType@1@@Z absent-from-retail
	void setType_LocalView(CellType type) { ((Gen_003F68B0 *)this)->bfmeSetMode((unsigned int)type); }
	void setLayer(Int layer) { m_layer = layer; }
	void setConnectLayer(Int layer) { m_connectsToLayer = layer; }

private:
	char m_bfmeHead[0x0C];
	UnsignedInt m_type : 3;
	UnsignedInt m_unitFlags : 3;
	UnsignedInt m_layer : 6;
	UnsignedInt m_connectsToLayer : 6;
	UnsignedInt m_unused : 14;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathfindLayer
{
public:
	Bool bfmeContainsPoint(const Coord3D *point);
	Bool isUsed(void);
	void ClassifyWallCells(void);

private:
	__forceinline void classifyWallMapCell(Int i, Int j, PathfindCell *cell)
	{
		Coord3D topLeftCorner, bottomRightCorner;
		topLeftCorner.y = (Real)j * PATHFIND_CELL_SIZE_F;
		bottomRightCorner.y = topLeftCorner.y + PATHFIND_CELL_SIZE_F;
		topLeftCorner.x = (Real)i * PATHFIND_CELL_SIZE_F;
		bottomRightCorner.x = topLeftCorner.x + PATHFIND_CELL_SIZE_F;

		Int cornersInside = 0;
		Coord3D corner;
		if (bfmeContainsPoint(&topLeftCorner))
			cornersInside++;
		corner = topLeftCorner;
		corner.y = bottomRightCorner.y;
		if (bfmeContainsPoint(&corner))
			cornersInside++;
		if (bfmeContainsPoint(&bottomRightCorner))
			cornersInside++;
		corner = topLeftCorner;
		corner.x = bottomRightCorner.x;
		if (bfmeContainsPoint(&corner))
			cornersInside++;

		cell->reset();
		cell->setLayer(m_layer);
		cell->setType_LocalView(PathfindCell::CELL_IMPASSABLE);
		if (cornersInside > 0)
			cell->setType_LocalView(PathfindCell::CELL_CLEAR);
		else if (cornersInside != 0)
			cell->setType_LocalView(PathfindCell::CELL_BRIDGE_IMPASSABLE);
	}

	char m_bfmeHead[4];
	PathfindCell **m_layerCells;		// +0x04
	Int m_width;						// +0x08
	Int m_height;						// +0x0C
	Int m_xOrigin;						// +0x10
	Int m_yOrigin;						// +0x14
	ICoord2D m_startCell;				// +0x18
	ICoord2D m_endCell;					// +0x20
	Int m_layer;						// +0x28
	char m_unmodelled2C[0x0C];
	Bridge *m_bfmeA;
	union
	{
		PolygonTrigger *m_triggers;
		Bridge *m_bfmeB;
	};
};

// ?bfmeContainsPoint@PathfindLayer@@QAE_NPBUCoord3D@@@Z
__declspec(noinline) Bool PathfindLayer::bfmeContainsPoint(const Coord3D *point)
{
	ICoord3D cell;
	cell.x = point->x;
	cell.y = point->y;
	cell.z = point->z;

	for (PolygonTrigger *trigger = m_triggers;
		trigger != 0;
		trigger = trigger->getNext())
	{
		if (trigger->pointInTrigger(cell))
			return true;
	}

	return false;
}

// ?isUsed@PathfindLayer@@QAE_NXZ
Bool PathfindLayer::isUsed(void)
{
	return m_bfmeA != 0 || m_bfmeB != 0;
}

// ---------------------------------------------------------------------------
// Retail 0x003FC380, 430 bytes, called by setDestroyed and bfmePrepareRefresh
// for a layer without a bridge: reclassifies every cell of a wall layer by how
// many of its corners lie on the layer's triggers.  The worldbuilder names the
// Open-BFME-2 body at 0x00366B77 PathfindLayer::ClassifyWallCells, and the
// retail thunk order confirms that name here.
//
// The corners and the test above share this file on purpose: with only a
// declaration of bfmeContainsPoint the compiler reloads the corner's x around
// each call, which retail keeps in EBP.

// ?ClassifyWallCells@PathfindLayer@@QAEXXZ
void PathfindLayer::ClassifyWallCells(void)
{
	m_startCell.x = -1;
	m_startCell.y = -1;
	m_endCell.x = -1;
	m_endCell.y = -1;

	Int i, j;
	for (i = 0; i < m_width; i++)
	{
		for (j = 0; j < m_height; j++)
		{
			PathfindCell *cell = &m_layerCells[i][j];
			cell->setConnectLayer(0);
			cell->setLayer(m_layer);
			classifyWallMapCell(i + m_xOrigin, j + m_yOrigin, cell);
		}
	}
}
