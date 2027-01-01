// cl: /DNDEBUG /MD
// stlport
//
// Retail 0x003E6EE0 (2308 bytes, ret 0x24): the open-list step
// of every BFME cell search. Zero Hour's eight-neighbour walk with BFME's changes:
// the line walk only starts from cells on a 4 by 4 grid and aims at the last
// recorded point when there is one, layers must connect, cells that cannot be
// entered go to the closed list, blocked cells add cost instead of rejecting the
// cell for kind 0x6c, and cell bit 24 halves the cost.
//
// Zero Hour calls this examineNeighboringCells. The name carries the address because
// retail's thunk table rejects the plain spelling.
//
// The movement tests, the line walk and the cell-info acquire have visible
// bodies, as in retail's pathfinder TU: only then does VC7.1 let the movement
// record share its stack slot with the line walk's context. newCellCoord also
// carries the end cell of that line walk, which fixes the operand order of the
// tunneling layer test.
#include <stdlib.h>
#include <math.h>
#pragma intrinsic(abs, fabs)
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D { ICoord2D lo, hi; };
#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
enum KindOfType { KINDOF_INVALID = 0 };
enum Relationship { ENEMIES = 0, NEUTRAL = 1, ALLIES = 2 };

#include "../../../Include/Common/Enums/CrushSquishTestType.h"
extern Int g_Va012B49FC[];
extern "C" void __identifier("?m@Gen_0026f940@@QAEHXZ")();

class Rva003E6EE0Call {};
template<class P> __forceinline P rva003E6EE0Pmf(void (*f)())
{
	union { void (*raw)(); P member; } u;
	u.raw = f;
	return u.member;
}
#define RVA003E6EE0_CALL(T,obj,fn) (((Rva003E6EE0Call*)(obj))->*rva003E6EE0Pmf<T>(fn))

class Rva003E6EE0AI
{
public:
	Bool canPathThroughUnits() const { return m_canPathThroughUnits; }
	unsigned char m_pad[0x328];
	Bool m_canPathThroughUnits;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
	Int m_unknown00;
	Overridable *m_nextOverride;
};
class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0x444 - 8];
	Int m_layerPriority;
	unsigned char m_pad448[0x4cc - 0x448];
	Bool m_flag4CC;
};

class Thing
{
public:
	Bool isKindOf(KindOfType kind) const;
	void *m_vtable;
	ThingTemplate *m_template;
};

class Object : public Thing
{
public:
	Relationship getRelationship(const Object *that) const;
	bool bfmeIsComputerControlled() const;
	const ThingTemplate *getTemplate() const
	{
		if (m_template == 0) return 0;
		if (m_template->m_nextOverride == 0) return m_template;
		return (const ThingTemplate *)m_template->m_nextOverride->getFinalOverride();
	}
	Rva003E6EE0AI *getAI() const { return m_ai; }
	Bool canCrushOrSquish(Object *other, CrushSquishTestType test) const;
	unsigned char m_pad08[0x74 - 8];
	Int m_id;
	unsigned char m_pad78[0x204 - 0x78];
	Rva003E6EE0AI *m_ai;
};
typedef Int (Rva003E6EE0Call::*Rva0026F940)();

// Retail compiled bfmeStepE0930 with the lookup body visible.
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../Common/Thing/GameLogicObjectLookup.h"
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class TerrainLogic
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2();
	virtual void slot3(); virtual void slot4(); virtual void slot5();
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal = 0) const;
};
extern TerrainLogic *TheTerrainLogic;

class LocomotorSet
{
public:
	Int getValidSurfaces() const { return m_validLocomotorSurfaces; }
	Bool isDownhillOnly() const { return m_downhillOnly; }
	unsigned char m_pad[0x10];
	Int m_validLocomotorSurfaces;
	Bool m_downhillOnly;
};

struct BfmeNodeNO;
class BfmeThingNO
{
public:
	void bfmeMoveNO(BfmeNodeNO **list);
};

class PathfindCell;
class PathfindCellInfo
{
public:
	static void allocateCellInfos();
	ICoord2D m_pos;
	PathfindCellInfo *m_nextOpen;
	PathfindCellInfo *m_prevOpen;
	UnsignedShort m_totalCost;
	UnsignedShort m_costSoFar;
	UnsignedInt m_pathParent;
	Int m_goalUnitID;
	UnsignedInt m_posUnitID;
	Int m_obstacleID;
	UnsignedInt m_flags;
	PathfindCell *m_cell;
	PathfindCellInfo *m_freeNext;
	PathfindCellInfo **m_freePrevLink;
};
extern void *g_rva012F1094;	// free-list head of PathfindCellInfo
PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(PathfindCellInfo **, PathfindCell *, const ICoord2D *);

class PathfindCell
{
public:
	__forceinline void allocateInfo(const ICoord2D *pos)
	{
		if (!m_info)
		{
			if (!g_rva012F1094)
				PathfindCellInfo::allocateCellInfos();
			m_info = bfmeAcquirePathfindCellInfo((PathfindCellInfo **)&g_rva012F1094, this, pos);
		}
		else
			m_info->m_prevOpen = (PathfindCellInfo *)0;
	}
	UnsignedShort getXIndex() const { return (UnsignedShort)m_info->m_pos.x; }
	UnsignedShort getYIndex() const { return (UnsignedShort)m_info->m_pos.y; }
	Int getType() const { return m_bits & 7; }
	Int getOccupancy() const { return (m_bits >> 3) & 7; }
	Int getGoalUnit() const { return m_info ? m_info->m_goalUnitID : 0; }
	Int getLayer() const { return (m_bits >> 6) & 0x3f; }
	Int getConnectLayer() const { return (m_bits >> 12) & 0x3f; }
	Int getObstacleID() const { return m_info ? m_info->m_obstacleID : 0; }
	Bool hasInfo() const { return m_info != 0; }
	Bool getClosed() const { return m_info ? (m_info->m_flags >> 4) & 1 : false; }
	Bool getOpen() const { return m_info ? (m_info->m_flags >> 3) & 1 : false; }
	Bool getPinched() const { return (unsigned char)(m_bits >> 18) & 1; }
	Bool getBit24() const { return (unsigned char)(m_bits >> 24) & 1; }
	void setBlockedByAlly(Bool b) { if (b) m_info->m_flags |= 1; else m_info->m_flags &= ~1; }
	UnsignedInt costSoFar(PathfindCell *parent);
	void putOnClosedList(PathfindCellInfo **list) { ((BfmeThingNO *)this)->bfmeMoveNO((BfmeNodeNO **)list); }
	void setParentCell(PathfindCell *parent);

	PathfindCellInfo *m_info;
	Int m_unused04;
	Int m_unused08;
	union { UnsignedInt m_bits; struct { UnsignedInt m_b0 : 24; UnsignedInt m_b24 : 1; }; };
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int x, Int y);
private:
	unsigned char m_body[0x44];
};

class BfmeGridAL
{
public:
	unsigned char bfmeNearAL(int, int) const;
};

struct BfmeMovementPositionInfo
{
	BfmeMovementPositionInfo() {}
	__forceinline BfmeMovementPositionInfo(Int surfaces, char aircraftGoalFlag, Bool computer, Int maxLayer)
	{
		m_surfaces = surfaces;
		m_allowAircraftGoal = aircraftGoalFlag == 0;
		m_computerControlled = computer;
		m_maxLayer = maxLayer - 1;
	}
	Int m_surfaces;
	Bool m_allowAircraftGoal;
	Bool m_computerControlled;
	unsigned char m_pad06[2];
	Int m_maxLayer;
};

struct TCheckMovementInfo
{
	__forceinline TCheckMovementInfo()
	{
		cell.x = 0; cell.y = 0;
		allyFixedCount = 0;
		allyMoving = 0; allyGoal = 0; enemyFixed = 0;
		blockedCells = 0;
	}
	ICoord2D cell;
	Int layer;
	Int radius;
	Bool centerInCell;
	Bool considerTransient;
	Int options;
	Int ignoreID;
	BfmeMovementPositionInfo movement;
	Int allyFixedCount;
	Bool enemyFixed;
	Bool allyMoving;
	Bool allyGoal;
	Int blockedCells;
};

struct ExamineCellsStruct
{
	Int cellCallback(PathfindCell *previousCell, PathfindCell *currentCell, Int cellX, Int cellY);
	unsigned char m_payload[0x30];
};
class Rva003DB760Config;
// The line walk hands this context to the callback as its this pointer.
class Rva003DB820Context : public ExamineCellsStruct
{
public:
	Rva003DB820Context(void *a, Rva003DB760Config *c, char d, int e, Object *o,
		char f, int g, int h);
};

struct Rva003E6EE0Point { Int m_unknown00; ICoord2D m_pos; };
struct Rva003E6EE0Points
{
	Rva003E6EE0Point *m_begin;
	Rva003E6EE0Point *m_end;
	Rva003E6EE0Point *m_capacity;
	Bool empty() const { return m_begin == m_end; }
	const Rva003E6EE0Point &back() const { return *(m_end - 1); }
};

// The matched owner of 0x003D6400, PathfindIndexedSlotCopy.cpp.
class BfmeThingBRE;
class Gen_003D6400
{
public:
	void bfmeCopyIndexed(BfmeThingBRE *cell);
};

class Pathfinder
{
public:
	Int examineNeighboringCellsRva003E6EE0(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet,
		Bool isHuman, Bool centerInCell, Int radius, const ICoord2D &startCellNdx, const Object *obj, Int attackDistance);
	Int iterateCellsAlongLine(const ICoord2D &startCell, const ICoord2D &destinationCell,
		PathfindLayerEnum layer, ExamineCellsStruct *callbackInfo);
	Bool bfmeStepD4F90(void *movementInfo, PathfindCell *cell);
	Bool bfmeStepE0930(Object *obj, ICoord2D *info, ICoord2D *start);
	Bool bfmeStepE05B0_003E05B0(Object *obj, ICoord2D *info);
	UnsignedInt rva003DB900(PathfindCell *cell, PathfindCell *goalCell);

	__forceinline PathfindCell *getCell(Int layer, Int x, Int y)
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x &&
			y >= m_extent.lo.y && y <= m_extent.hi.y)
		{
			if (layer > 1 && layer <= 15)
			{
				PathfindCell *cell = m_layers[layer].getCell(x, y);
				if (cell) return cell;
			}
			return &m_map[x][y];
		}
		return 0;
	}

	unsigned char m_prefix[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	IRegion2D m_logicalExtent;
	PathfindCellInfo *m_bucketHeads[512];
	Int m_lowestBucket;
	PathfindCellInfo *m_closedList;
	Bool m_isTunneling;
	unsigned char m_pad83d[0x844 - 0x83d];
	Int m_ignoreObstacleID;
	unsigned char m_pad848[0x85c - 0x848];
	PathfindLayer m_layers[16];
	BfmeGridAL m_zoneManager;
	unsigned char m_padC9D[0x2470c - 0xc9d];
	Rva003E6EE0Points m_points;
};

__declspec(noinline) inline Int Pathfinder::iterateCellsAlongLine(const ICoord2D &startCell, const ICoord2D &destinationCell,
	PathfindLayerEnum layer, ExamineCellsStruct *callbackInfo)
{
	Int horizontalDelta = abs( destinationCell.x - startCell.x );
	Int verticalDelta = abs( destinationCell.y - startCell.y );

	Int majorAxisXIncrement, diagonalYIncrement, diagonalXIncrement;
	Int totalCellsToVisit, errorIncrement, diagonalErrorCorrection;
	Int majorAxisYIncrement, errorTerm;
	if (horizontalDelta >= verticalDelta)
	{
		totalCellsToVisit = horizontalDelta + 1;
		errorTerm = 2 * verticalDelta - horizontalDelta;
		errorIncrement = verticalDelta << 1;
		diagonalErrorCorrection = 2 * (verticalDelta - horizontalDelta);
		majorAxisXIncrement = 1;
		majorAxisYIncrement = 0;
		diagonalYIncrement = 1;
		diagonalXIncrement = 1;
	}
	else
	{
		totalCellsToVisit = verticalDelta + 1;
		errorTerm = 2 * horizontalDelta - verticalDelta;
		errorIncrement = horizontalDelta << 1;
		diagonalErrorCorrection = 2 * (horizontalDelta - verticalDelta);
		majorAxisYIncrement = 1;
		majorAxisXIncrement = 0;
		diagonalYIncrement = 1;
		diagonalXIncrement = 1;
	}

	if (startCell.x > destinationCell.x)
	{
		majorAxisXIncrement = -majorAxisXIncrement;
		diagonalXIncrement = -1;
	}
	if (startCell.y > destinationCell.y)
	{
		majorAxisYIncrement = -majorAxisYIncrement;
		diagonalYIncrement = -1;
	}

	Int currentCellX = startCell.x;
	Int currentCellY = startCell.y;
	PathfindCell *previousCell = 0;
	for (Int cellIndex = 0; cellIndex < totalCellsToVisit; cellIndex++)
	{
		PathfindCell *currentCell = getCell( layer, currentCellX, currentCellY );
		if (currentCell == 0)
			return 0;

		Int callbackResult = callbackInfo->cellCallback( previousCell, currentCell,
			currentCellX, currentCellY );
		if (callbackResult != 0)
			return callbackResult;
		previousCell = currentCell;

		if (errorTerm < 0)
		{
			errorTerm += errorIncrement;
			currentCellX += majorAxisXIncrement;
			currentCellY += majorAxisYIncrement;
		}
		else
		{
			errorTerm += diagonalErrorCorrection;
			currentCellX += diagonalXIncrement;
			currentCellY += diagonalYIncrement;
		}
	}

	return 0;
}


static __forceinline void setCell(ICoord2D &c, Int x, Int y) { c.x = x; c.y = y; }
extern int g_rva012F1098;
inline __declspec(noinline) PathfindCellInfo *__cdecl bfmeAcquirePathfindCellInfo(
	PathfindCellInfo **freeListHead, PathfindCell *pathfindCell, const ICoord2D *cellPosition)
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
	cellInfoRecord->m_obstacleID = 0;
	cellInfoRecord->m_flags &= 0xffffffe0;
	++g_rva012F1098;
	return cellInfoRecord;
}

__declspec(noinline) inline bool Pathfinder::bfmeStepD4F90( void *movementInfo, PathfindCell *pathfindCell )
{
	const PathfindCell *toCell = pathfindCell;
	register BfmeMovementPositionInfo *info = (BfmeMovementPositionInfo *)movementInfo;
	if (toCell == 0)
		return false;

	unsigned int word = toCell->m_bits;
	if (((unsigned char)(word >> 21) & 1) != 0 &&
		info->m_computerControlled != 0)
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
		Int obstacleID = toCell->m_info != 0 ?
			toCell->m_info->m_obstacleID : 0;
		if (obstacleID != m_ignoreObstacleID)
			goto common;
		goto passable;
	}

common:
	if ((g_Va012B49FC[type] & info->m_surfaces) == 0)
		return false;

	if (info->m_allowAircraftGoal != 0 && ((unsigned char)(word >> 20) & 1) != 0)
		return false;

	if (info->m_maxLayer < 0)
		goto passable;

	if ((Int)((word >> 22) & 3) > info->m_maxLayer)
		return false;

passable:
	return true;

typeThree:
	if ((word & 0xfc0) != 0x40)
		return false;

	goto common;
}

static __forceinline void checkCellFlags(Pathfinder *self, Object *object, PathfindCell *cell,
                                         TCheckMovementInfo *state)
{
	if (cell->getType() == 5)
		++state->blockedCells;
	if (((unsigned char)(cell->m_bits >> 21) & 1) != 0 && object->bfmeIsComputerControlled())
		++state->blockedCells;
	if ((state->options & 8) != 0)
	{
		Int requestedLayer = state->layer;
		Int cellLayer = cell->getLayer();
		if (requestedLayer != cellLayer &&
		    ((requestedLayer == 1 && cellLayer != 16) ||
		     (requestedLayer >= 17 && requestedLayer <= 64 && cellLayer != 16)))
			++state->blockedCells;
	}
	if ((state->options & 4) != 0 && !self->bfmeStepD4F90(&state->movement, cell))
		++state->blockedCells;
}

static __forceinline Bool canPassThrough(Object *object, Object *unit, Bool isAlly)
{
	if (isAlly && object->isKindOf((KindOfType)0x73) && unit->isKindOf((KindOfType)0x73))
		return true;
	if (object->isKindOf((KindOfType)0x7c) && unit->isKindOf((KindOfType)0x08))
		return true;
	return false;
}

static __forceinline Bool checkCellUnits(Object *object, PathfindCell *cell, TCheckMovementInfo *state,
                                         Int &lastID)
{
	Int occupancy = cell->getOccupancy();
	if (occupancy == 0)
		return true; // Nobody is here, so it's ok.
	if (occupancy == 1 || occupancy == 4)
		state->allyGoal = 1;
	Int id = cell->getGoalUnit();
	if (id == object->m_id || id == state->ignoreID || id == lastID)
		return true;
	lastID = id;
	Object *unit = TheBfmeGameLogic->findObjectByID(id);
	if (unit == 0)
		return true;

	Bool consider = false;
	Bool isAlly;
	if (occupancy == 2 || occupancy == 4)
	{
		isAlly = object->getRelationship(unit) == ALLIES;
		if (isAlly)
			state->allyMoving = 1;
		if (state->considerTransient)
			consider = true;
	}
	if (occupancy == 3)
		isAlly = object->getRelationship(unit) == ALLIES;
	else if (!consider)
		return true;

	if (canPassThrough(object, unit, isAlly))
		return true;
	if (isAlly)
	{
		if (*(Int *)((char *)unit + 0x204) == 0 || (state->options & 2) != 0)
			return false; // can't path through not-idle units.
		state->allyFixedCount = 1;
		return true;
	}
	if (object->canCrushOrSquish(unit, (CrushSquishTestType)2))
		return true;
	if ((state->options & 1) != 0)
		return false;
	state->enemyFixed = 1;
	return true;
}

// ?bfmeStepE0930@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@1@Z
// PathfinderStepE0930.cpp owns retail 0x003E0930. This equal copy, from Open-BFME-2's
// PathfinderCheckMovementOverlap.cpp, shows the caller what the call touches.
__declspec(noinline) inline Bool Pathfinder::bfmeStepE0930(Object *object, ICoord2D *stateView, ICoord2D *otherCell)
{
	TCheckMovementInfo *state = (TCheckMovementInfo *)stateView;
	state->allyFixedCount = 0;
	state->allyMoving = 0;
	state->allyGoal = 0;
	state->enemyFixed = 0;
	state->blockedCells = 0;

	Int adjustedSpan = state->radius;
	if (state->centerInCell)
		++adjustedSpan;

	Int lastID = 0;
	for (Int x = state->cell.x - state->radius; x < state->cell.x + adjustedSpan; ++x)
	{
		Bool inOtherX = x >= otherCell->x - state->radius && x < otherCell->x + adjustedSpan;
		for (Int y = state->cell.y - state->radius; y < state->cell.y + adjustedSpan; ++y)
		{
			PathfindCell *cell = getCell(state->layer, x, y);
			if (cell == 0)
				return false; // off the map, so can't place here.
			if (inOtherX && y >= otherCell->y - state->radius && y < otherCell->y + adjustedSpan)
			{
				checkCellFlags(this, object, cell, state);
			}
			else
			{
				checkCellFlags(this, object, cell, state);
				if (!checkCellUnits(object, cell, state, lastID))
					return false;
			}
		}
	}
	return true;
}

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")();

// Retail compiled bfmeStepE05B0 without the lookup body, so this call goes
// through the ILT thunk of findObjectByID.
static __forceinline Object *findObjectViaThunk(GameLogic *logic, Int id)
{
	typedef Object *(GameLogic::*Function)(Int);
	union
	{
		void (*asRaw)();
		Function asMember;
	} cast;
	cast.asRaw = __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
	return (logic->*cast.asMember)(id);
}

__declspec(noinline) inline Bool Pathfinder::bfmeStepE05B0_003E05B0(Object *object, ICoord2D *stateView)
{
	TCheckMovementInfo *state = (TCheckMovementInfo *)stateView;
	state->allyFixedCount = 0;
	state->allyMoving = 0;
	state->allyGoal = 0;
	state->enemyFixed = 0;
	state->blockedCells = 0;

	Int adjustedSpan = state->radius;
	if (state->centerInCell != 0)
		++adjustedSpan;

	Int lastID = 0;
	Int x = state->cell.x - state->radius;

	for (; x < state->cell.x + adjustedSpan; ++x)
	{
		Int y = state->cell.y - state->radius;
		for (; y < state->cell.y + adjustedSpan; ++y)
		{
			PathfindCell *cell = getCell(state->layer, x, y);
			if (cell == 0)
				return false; // off the map, so can't place here.

			if ((cell->m_bits & 7) == 5)
				++state->blockedCells;

			if (((unsigned char)(cell->m_bits >> 21) & 1) != 0 && object->bfmeIsComputerControlled())
				++state->blockedCells;

			const UnsignedInt stateFlags = state->options;
			if ((stateFlags & 8) != 0)
			{
				const Int cellLayer = (cell->m_bits >> 6) & 0x3f;
				const Int requestedLayer = state->layer;
				if (requestedLayer != cellLayer &&
					((requestedLayer == 1 && cellLayer != 16) || (requestedLayer >= 17 && requestedLayer <= 64 && cellLayer != 16)))
					++state->blockedCells;
			}

			if ((stateFlags & 4) != 0 && !bfmeStepD4F90(&state->movement, cell))
				++state->blockedCells;

			const Int cellSubType = (cell->m_bits >> 3) & 7;
			if (cellSubType == 0)
				continue;  // Nobody is here, so it's ok.
			if (cellSubType == 1)
				state->allyGoal = 1;
			else if (cellSubType == 4)
				state->allyGoal = 1;

			PathfindCellInfo *cellInfo = cell->m_info;
			const Int id = cellInfo ? cellInfo->m_goalUnitID : 0;
			if (id == object->m_id || // we got it.
				id == state->ignoreID || // we are ignoring this one.
				id == lastID)
				continue;

			lastID = id;
			Object *found = findObjectViaThunk(TheBfmeGameLogic, id);
			if (found == 0)
				continue;

			Bool specialKind = false;
			Bool relIsTwo;
			if (cellSubType == 2 || cellSubType == 4)
			{
				// order matters: we want to know if I consider it to be an ally, not vice versa
				relIsTwo = object->getRelationship(found) == ALLIES;
				if (relIsTwo)
					state->allyMoving = 1;
				if (state->considerTransient != 0)
					specialKind = true;
			}
			if (cellSubType == 3)
				relIsTwo = object->getRelationship(found) == ALLIES;
			else if (!specialKind)
				continue;

			if (relIsTwo && object->isKindOf((KindOfType)0x73) &&
				found->isKindOf((KindOfType)0x73))
				continue;
			// Infantry can run through infantry.
			if (object->isKindOf((KindOfType)0x7c) &&
				found->isKindOf((KindOfType)0x08))
				continue;

			// See if it is an ally.
			// order matters: we want to know if I consider it to be an ally, not vice versa
			if (relIsTwo)
			{
				if (*(Int *)((char *)found + 0x204) == 0 || (state->options & 2) != 0)
					return false; // can't path through not-idle units.
				state->allyFixedCount = 1;
				continue;
			}

			if (object->canCrushOrSquish(found, (CrushSquishTestType)2))
				continue;
			if ((state->options & 1) != 0)
				return false;
			state->enemyFixed = 1;
		}
	}
	return true;
}

Int Pathfinder::examineNeighboringCellsRva003E6EE0(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet,
	Bool isHuman, Bool centerInCell, Int radius, const ICoord2D &startCellNdx, const Object *obj, Int attackDistance)
{
	ICoord2D newCellCoord;
	Bool canPathThroughUnits = false;
	if (obj->getAI())
		canPathThroughUnits = obj->getAI()->canPathThroughUnits();
	if (!m_isTunneling && !locomotorSet.isDownhillOnly() && goalCell)
	{
		ICoord2D start;
		ICoord2D &end = newCellCoord;
		setCell(start, parentCell->getXIndex(), parentCell->getYIndex());
		if (m_points.empty())
			setCell(end, goalCell->getXIndex(), goalCell->getYIndex());
		else
			setCell(end, m_points.back().m_pos.x, m_points.back().m_pos.y);
		if (!(start.x & 3) && !(start.y & 3))
		{
			iterateCellsAlongLine(start, end, (PathfindLayerEnum)parentCell->getLayer(),
				&Rva003DB820Context(this, (Rva003DB760Config *)&locomotorSet,
					centerInCell, radius, (Object *)obj, isHuman, (Int)goalCell,
					m_points.empty() ? attackDistance : 0));
		}
	}

	Int cellCount = 0;
	// expand search to neighboring orthogonal cells
	static Int deltaX[] = { 1, 0, -1, 0, 1, -1, -1, 1 };
	static Int deltaY[] = { 0, 1, 0, -1, 1, 1, -1, -1 };
	const Int numNeighbors = 8;
	const Int firstDiagonal = 4;
	PathfindCell *newCell;
	const Int adjacent[5] = { 0, 1, 2, 3, 0 };
	Bool neighborFlags[8];

	TCheckMovementInfo info;
	info.layer = parentCell->getLayer();
	info.centerInCell = centerInCell;
	info.radius = radius;
	info.options = 12;
	info.ignoreID = obj->getAI() ? RVA003E6EE0_CALL(Rva0026F940, obj->getAI(), __identifier("?m@Gen_0026f940@@QAEHXZ"))() : 0;
	info.considerTransient = true;
	{
		const Int priority = obj->getTemplate()->m_layerPriority;
		char flag = obj->getTemplate()->m_flag4CC;
		Bool computer = obj->bfmeIsComputerControlled();
		info.movement = BfmeMovementPositionInfo(locomotorSet.getValidSurfaces(), flag, computer, priority);
	}

	for (Int i = 0; i < numNeighbors; i++)
	{
		neighborFlags[i] = false;
		// determine neighbor cell to try
		Int x = parentCell->getXIndex() + deltaX[i];
		Int y = parentCell->getYIndex() + deltaY[i];
		setCell(newCellCoord, x, y);

		// get the neighboring cell
		newCell = getCell(parentCell->getLayer(), newCellCoord.x, newCellCoord.y);
		// check if cell is on the map
		if (newCell == 0)
			continue;

		// check if this neighbor cell is already on the open (waiting to be tried)
		// or closed (already tried) lists
		if (newCell->getClosed() || newCell->getOpen())
			continue;

		if (newCell->getLayer() != parentCell->getLayer() && !(info.movement.m_surfaces & 0x40)
			&& newCell->getLayer() != parentCell->getConnectLayer()
			&& newCell->getConnectLayer() != parentCell->getLayer()
			&& (parentCell->getConnectLayer() != 16 || newCell->getConnectLayer() != parentCell->getConnectLayer()))
			continue;

		if (isHuman)
		{
			// check if new cell is in logical map. (computer can move off logical map)
			if (newCellCoord.x < m_logicalExtent.lo.x) continue;
			if (newCellCoord.y < m_logicalExtent.lo.y) continue;
			if (newCellCoord.x > m_logicalExtent.hi.x) continue;
			if (newCellCoord.y > m_logicalExtent.hi.y) continue;
		}

		if (i >= firstDiagonal)
		{
			// make sure one of the adjacent sides is open.
			if (!neighborFlags[adjacent[i - 4]] && !neighborFlags[adjacent[i - 3]])
				continue;
		}

		// do the gravity check here
		if (locomotorSet.isDownhillOnly())
		{
			Coord3D fromPos;
			fromPos.x = parentCell->getXIndex() * 10;
			fromPos.y = parentCell->getYIndex() * 10;
			fromPos.z = TheTerrainLogic->getGroundHeight(fromPos.x, fromPos.y);

			Coord3D toPos;
			toPos.x = newCellCoord.x * 10;
			toPos.y = newCellCoord.y * 10;
			toPos.z = TheTerrainLogic->getGroundHeight(toPos.x, toPos.y);

			if (fromPos.z < toPos.z)
				continue;
		}

		Bool movementValid = bfmeStepD4F90(&info.movement, newCell);
		Bool tunnelingValid = false;
		if (m_isTunneling)
			tunnelingValid = newCell->getLayer() == parentCell->getLayer();

		Bool dozerHack = false;
		if (!movementValid)
		{
			if (obj->isKindOf((KindOfType)14))
			{
				if (newCell->getType() == 4)
				{
					Object *obstacle = TheBfmeGameLogic->findObjectByID(newCell->getObstacleID());
					if (obstacle && obj->getRelationship(obstacle) != ENEMIES)
						dozerHack = true;
				}
			}
			if (!dozerHack && !tunnelingValid)
			{
				newCell->allocateInfo(&newCellCoord);
				newCell->putOnClosedList(&m_closedList);
				continue;
			}
		}
		if (!dozerHack)
			neighborFlags[i] = true;

		info.cell = newCellCoord;
		if (!bfmeStepE0930((Object *)obj, &info.cell, (ICoord2D *)&startCellNdx))
		{
			if (!tunnelingValid && !obj->isKindOf((KindOfType)0x6c))
			{
				newCell->allocateInfo(&newCellCoord);
				newCell->putOnClosedList(&m_closedList);
				continue;
			}
			++info.blockedCells;
		}
		else if (movementValid)
		{
			//Note to self - only turn off tunneling after check for movement.jba.
			m_isTunneling = false;
		}

		if (info.blockedCells > 0 && obj->isKindOf((KindOfType)0x6c))
		{
			Int savedRadius = info.radius;
			Bool savedCenter = info.centerInCell;
			info.radius = 1;
			info.centerInCell = true;
			Bool ok = bfmeStepE05B0_003E05B0((Object *)obj, &info.cell);
			info.radius = savedRadius;
			info.centerInCell = savedCenter;
			if (!ok)
				continue;
			++info.blockedCells;
		}

		if (!newCell->hasInfo())
			++cellCount;
		newCell->allocateInfo(&newCellCoord);

		UnsignedInt newCostSoFar = 0;
		PathfindCell *goal = goalCell;
		Int dx = goal ? abs(newCellCoord.x - goal->getXIndex()) : 3;
		Int dy = goal ? abs(newCellCoord.y - goal->getYIndex()) : 3;
		if (newCell->getType() == 2 && !newCell->getPinched())
		{
			Coord3D fromPos;
			fromPos.x = parentCell->getXIndex() * 10;
			fromPos.y = parentCell->getYIndex() * 10;
			fromPos.z = TheTerrainLogic->getGroundHeight(fromPos.x, fromPos.y);

			Coord3D toPos;
			toPos.x = newCellCoord.x * 10;
			toPos.y = newCellCoord.y * 10;
			toPos.z = TheTerrainLogic->getGroundHeight(toPos.x, toPos.y);

			if (fabs(fromPos.z - toPos.z) < 10.0f)
				newCostSoFar = 7 * 14;
		}
		else if (newCell->getPinched())
		{
			if (dx + dy > 3)
				newCostSoFar = 10;
		}
		newCell->setBlockedByAlly(false);
		if (info.allyFixedCount != 0)
		{
			newCostSoFar += 14;
			if (!canPathThroughUnits)
				newCell->setBlockedByAlly(true);
		}
		Int costRemaining = 0;
		if (goalCell)
		{
			costRemaining = rva003DB900(newCell, goalCell);
			if (attackDistance && info.allyGoal)
				newCostSoFar += 30;
		}
		if ((newCell->getLayer() == 1 || newCell->getLayer() >= 16)
			&& !m_zoneManager.bfmeNearAL(newCellCoord.x, newCellCoord.y)
			&& !newCell->m_b24)
			newCostSoFar += 1000;
		if (newCell->getType() == 4)
		{
			if (newCell->getObstacleID() != m_ignoreObstacleID)
				newCostSoFar += 1000;
		}
		newCostSoFar += info.blockedCells * 10;
		if (m_isTunneling && !bfmeStepD4F90(&info.movement, newCell))
			newCostSoFar += 100;
		if (newCell->getBit24())
			newCostSoFar >>= 1;
		newCostSoFar += newCell->costSoFar(parentCell);
		newCell->m_info->m_costSoFar = (UnsignedShort)newCostSoFar;
		// keep track of path we're building - point back to cell we moved here from
		newCell->setParentCell(parentCell);
		if (m_isTunneling)
			costRemaining = 0; // find the closest valid cell.
		newCell->m_info->m_totalCost = newCell->m_info->m_costSoFar + costRemaining;
		// insert newCell in the open list
		((Gen_003D6400 *)this)->bfmeCopyIndexed((BfmeThingBRE *)newCell);
	}
	return cellCount;
}
