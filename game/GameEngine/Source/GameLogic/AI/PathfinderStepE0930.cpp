// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/pathfind /Igame/GameEngine/Source/GameLogic/Object /Igame/GameEngine/Source/Common/Thing /Igame/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail RVA 0x003E0930, 938 bytes, ret 0xC. Second-footprint sibling of
// bfmeStepE05B0 (PathfinderStepE05B0.cpp): cells that otherCell's footprint also
// covers add only their terrain flags. The EA method name is not known.
// Structure from Open-BFME-2 e2e9995 PathfinderCheckMovementOverlap.cpp.
//
// canPassThrough is a separate inline, which makes VC7.1 keep the moving object
// in EBX for the tail of the unit test. findObjectByID must stay visible.
#include "../../../Include/Common/ScalarTypes.h"

enum KindOfType
{
	KINDOF_INVALID = 0
};
enum Relationship
{
	RELATIONSHIP_INVALID = 0
};
#include "../../../Include/Common/Enums/CrushSquishTestType.h"

#define THING_TU_MEMBERS Bool isKindOf(KindOfType kind) const;
#include "thing.h"

#define OBJECT_TU_MEMBERS                                                                                    \
	Bool bfmeIsComputerControlled() const;                                                                   \
	Bool canCrushOrSquish(Object *other, CrushSquishTestType test) const;                                    \
	Relationship getRelationship(const Object *other) const;
#include "object.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct CellInfoView
{
	unsigned char opaque[0x18];
	Int objectID;
};

class PathfindCell
{
public:
	CellInfoView *info;
	Int opaque04[2];
	UnsignedInt bits;
	Int type() const { return bits & 7; }
	Int occupancy() const { return (bits >> 3) & 7; }
	Int layer() const { return (bits >> 6) & 0x3f; }
	Int goalID() const { return info ? info->objectID : 0; }
};

class PathfindLayer
{
public:
	PathfindLayer() {}
	PathfindCell *getCell(Int x, Int y);

private:
	unsigned char opaque[0x44];
};

class Pathfinder
{
public:
	Bool bfmeStepE0930(Object *object, ICoord2D *stateView, ICoord2D *otherCell);
	__forceinline PathfindCell *getCell(Int layer, Int x, Int y);
	Bool bfmeStepD4F90(void *state, PathfindCell *cell);

private:
	unsigned char prefix[0x10];
	PathfindCell **map;
	Int extentLoX, extentLoY, extentHiX, extentHiY;
	unsigned char opaque[0x85c - 0x24];
	PathfindLayer layers[16];
};

#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../Common/Thing/GameLogicObjectLookup.h"
extern GameLogic *TheGameLogic;

// ?getCell@Pathfinder@@QAEPAVPathfindCell@@HHH@Z absent-from-retail
__forceinline PathfindCell *Pathfinder::getCell(Int layer, Int x, Int y)
{
	if (x >= extentLoX && x <= extentHiX && y >= extentLoY && y <= extentHiY)
	{
		if (layer > 1 && layer <= 15)
		{
			PathfindCell *cell = layers[layer].getCell(x, y);
			if (cell)
				return cell;
		}
		return &map[x][y];
	}
	return 0;
}

// The callback record keeps the witnessed BFME input and output offsets.
struct Rva003E0930State
{
	// Input
	ICoord2D cell;
	Int layer;
	Int radius;
	Bool centerInCell;
	Bool considerTransient;
	unsigned char opaque12[2];
	UnsignedInt field14;
	Int field18;
	unsigned char field1c[12];
	// Output
	Int allyFixedCount;
	Bool enemyFixed;
	Bool allyMoving;
	Bool allyGoal;
	unsigned char opaque2f;
	Int field30;
};

static __forceinline void checkCellFlags(Pathfinder *self, Object *object, PathfindCell *cell,
                                         Rva003E0930State *state)
{
	if (cell->type() == 5)
		++state->field30;
	if (((unsigned char)(cell->bits >> 21) & 1) != 0 && object->bfmeIsComputerControlled())
		++state->field30;
	if ((state->field14 & 8) != 0)
	{
		Int requestedLayer = state->layer;
		Int cellLayer = cell->layer();
		if (requestedLayer != cellLayer &&
		    ((requestedLayer == 1 && cellLayer != 16) ||
		     (requestedLayer >= 17 && requestedLayer <= 64 && cellLayer != 16)))
			++state->field30;
	}
	if ((state->field14 & 4) != 0 && !self->bfmeStepD4F90(state->field1c, cell))
		++state->field30;
}

static __forceinline Bool canPassThrough(Object *object, Object *unit, Bool isAlly)
{
	if (isAlly && object->isKindOf((KindOfType)0x73) && unit->isKindOf((KindOfType)0x73))
		return true;
	if (object->isKindOf((KindOfType)0x7c) && unit->isKindOf((KindOfType)0x08))
		return true;
	return false;
}

static __forceinline Bool checkCellUnits(Object *object, PathfindCell *cell, Rva003E0930State *state,
                                         Int &lastID)
{
	Int occupancy = cell->occupancy();
	if (occupancy == 0)
		return true; // Nobody is here, so it's ok.
	if (occupancy == 1 || occupancy == 4)
		state->allyGoal = 1;
	Int id = cell->goalID();
	if (id == object->m_id || id == state->field18 || id == lastID)
		return true;
	lastID = id;
	Object *unit = TheGameLogic->findObjectByID(id);
	if (unit == 0)
		return true;

	Bool consider = false;
	Bool isAlly;
	if (occupancy == 2 || occupancy == 4)
	{
		isAlly = object->getRelationship(unit) == (Relationship)2;
		if (isAlly)
			state->allyMoving = 1;
		if (state->considerTransient)
			consider = true;
	}
	if (occupancy == 3)
		isAlly = object->getRelationship(unit) == (Relationship)2;
	else if (!consider)
		return true;

	if (canPassThrough(object, unit, isAlly))
		return true;
	if (isAlly)
	{
		if (*(Int *)((char *)unit + 0x204) == 0 || (state->field14 & 2) != 0)
			return false; // can't path through not-idle units.
		state->allyFixedCount = 1;
		return true;
	}
	if (object->canCrushOrSquish(unit, (CrushSquishTestType)2))
		return true;
	if ((state->field14 & 1) != 0)
		return false;
	state->enemyFixed = 1;
	return true;
}

// Pick-any like the copy that PathfinderFindAttackPath.cpp compiles for its own use.
// ?bfmeStepE0930@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@1@Z
inline __declspec(noinline) Bool Pathfinder::bfmeStepE0930(Object *object, ICoord2D *stateView, ICoord2D *otherCell)
{
	Rva003E0930State *state = (Rva003E0930State *)stateView;
	state->allyFixedCount = 0;
	state->allyMoving = 0;
	state->allyGoal = 0;
	state->enemyFixed = 0;
	state->field30 = 0;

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

// ?forcePathfinderStepE0930@@YAPAXXZ absent-from-retail
// Emits the pick-any body above for the link.
void *forcePathfinderStepE0930() { Bool (Pathfinder::*f)(Object *, ICoord2D *, ICoord2D *) = &Pathfinder::bfmeStepE0930; return *(void **)&f; }
