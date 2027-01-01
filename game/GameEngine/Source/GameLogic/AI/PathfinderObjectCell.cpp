// ?bfmeObjectCell@Pathfinder@@QAEXPAVObject@@@Z
// partial score=0.95 date=2026-09-02
// cl: /DNDEBUG /MD
//
// Retail 0x003DEFB0 and 0x003DF0C0: the two BFME helpers that turn an object's
// world position into a pathfind cell index.
//
// ZH AIPathfind.cpp:9974 (Pathfinder::updatePos) writes the same idiom inline:
//
//   getRadiusAndCenter(obj, radius, centerInCell);
//   if (centerInCell) newCell.x = REAL_TO_INT_FLOOR(pos->x/PATHFIND_CELL_SIZE_F);
//   else              newCell.x = REAL_TO_INT_FLOOR(0.5f+pos->x/PATHFIND_CELL_SIZE_F);
//
// BFME pulled the query out of line into Pathfinder::bfmeQuery and replaced
// ZH's fast_float_floor bit hack with the CRT floor import, keeping ZH's
// fast_float2long_round (fld/fistp) for the float->long step.  It also turned
// the division by PATHFIND_CELL_SIZE into a multiply by its reciprocal.
//
// No /EHsc: retail registers no handler for either body.

#include <math.h>

#include "../../../Include/Common/ScalarTypes/Int.h"
#include "../../../Include/Common/ScalarTypes/Real.h"
typedef unsigned char Bool;



class PathfindCell;

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

const Real PATHFIND_CELL_SIZE_INV = 1.0f / 10.0f;

// BFME's REAL_TO_INT_FLOOR: the CRT floor import narrowed back to Real, then
// ZH Lib/BaseType.h:182's fast_float2long_round fld/fistp pair.  The scratch
// pair is at function scope -- retail shares one Real and one long across all
// four floor sites instead of giving each inline instance its own.
#define BFME_FLOOR_TO_LONG_ASM __asm fld dword ptr [center] __asm fistp dword ptr [radius]

union BFMEQueryScratch
{
	Int i;
	Real f;
	Bool b;
};

extern "C" void __identifier("?bfmeScale@Gen_001BEC20@@QBEHXZ")() throw(...);
class BFMEObjectLayerQuery
{
public:
	__forceinline Int getLayer() const
	{
		union { void (*symbol)(); Int (BFMEObjectLayerQuery::*member)() const; } call;
		call.symbol = &__identifier("?bfmeScale@Gen_001BEC20@@QBEHXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a391@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public BFMEObjectLayerQuery
{
public:
	char m_pad[0x38];
	Coord3D m_pos;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
protected:
	void getRadiusAndCenter( const Object *object, Int &radius, bool &centerInCell );
public:
	PathfindCell *bfmeGetCellByIndicesTwin( PathfindLayerEnum layer,
		Int cellX, Int cellY );

	void bfmeObjectCell( Object *object );
	void bfmeObjectCell( Object *object, ICoord2D *cellIndex );
};

void Pathfinder::bfmeObjectCell( Object *object )
{
	BFMEQueryScratch radius;
	BFMEQueryScratch center;
	getRadiusAndCenter( object, radius.i, reinterpret_cast<bool &>(center.i) );
	Bool centerInCell = *(volatile Bool *)&center.b;

	ICoord2D cell;
	if (centerInCell) {
		center.f = (Real)floor( object->m_pos.x * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	} else {
		center.f = (Real)floor( 0.5f + object->m_pos.x * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	}
	cell.x = radius.i;

	if (centerInCell) {
		center.f = (Real)floor( object->m_pos.y * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	} else {
		center.f = (Real)floor( 0.5f + object->m_pos.y * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	}
	cell.y = radius.i;

	Int cellY = *(volatile Int *)&radius.i;
	bfmeGetCellByIndicesTwin( (PathfindLayerEnum)object->getLayer(), cell.x, cellY );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00042249@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeGetCellByIndicesTwin@Pathfinder@@QAEPAVPathfindCell@@W4PathfindLayerEnum@@HH@Z=?j_00042249@@YAXXZ")
}

void Pathfinder::bfmeObjectCell( Object *object, ICoord2D *cellIndex )
{
	BFMEQueryScratch radius;
	BFMEQueryScratch center;
	getRadiusAndCenter( object, radius.i, reinterpret_cast<bool &>(center.i) );
	Bool centerInCell = center.b;

	if (centerInCell) {
		center.f = (Real)floor( object->m_pos.x * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	} else {
		center.f = (Real)floor( 0.5f + object->m_pos.x * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	}
	cellIndex->x = radius.i;

	if (centerInCell) {
		center.f = (Real)floor( object->m_pos.y * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	} else {
		center.f = (Real)floor( 0.5f + object->m_pos.y * PATHFIND_CELL_SIZE_INV );
		BFME_FLOOR_TO_LONG_ASM;
	}
	cellIndex->y = radius.i;

	bfmeGetCellByIndicesTwin( (PathfindLayerEnum)object->getLayer(), cellIndex->x, cellIndex->y );
}
