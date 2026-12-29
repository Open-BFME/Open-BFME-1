// ?linePassableCallback@LinePassableStruct@@QAEHPAVPathfindCell@@0HH@Z
// cl: /DNDEBUG /MD
// Open-BFME: retail 0x003E5950. The callback answers whether the line of
// sight may pass from one pathfind cell to the next.
//
// Retail keeps two copies of the twelve-byte 'return 1' epilogue, and the
// third return-one site jumps back into the first copy. MSVC 7.1 cross-jumps
// identical tails into one. Two DIFFERENT barrier intrinsics, one per copy,
// keep both, and a third site takes the same intrinsic as the copy retail
// merges it into. Neither intrinsic emits an instruction or a relocation.

extern "C" void _WriteBarrier(void);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
#pragma intrinsic(_ReadWriteBarrier)

#include "../../../Include/Common/ScalarTypes.h"



class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathfindCell
{
public:
	Int getLayer() const { return (m_bits >> 6) & 0x3f; }
	Int getType() const { return m_bits & 7; }

	Int			m_head[3];
	UnsignedInt	m_bits;
};

enum
{
	LAYER_WALL_START = 2,
	LAYER_LAST = 15,
	CELL_CLEAR = 0
};

struct TCheckMovementInfo
{
	ICoord2D	currentCell;
	Int			layer;
	Int			m_rest[8];
	Bool		m_limited;
};

struct Rva003E0930Struct
{
	ICoord2D	queryCell;
};

struct Rva003D4F90Struct
{
	Int			m_parms[3];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
public:
	// Address-derived names already pinned in targets/game/reverse/symbols.csv at the
	// incremental-link thunks 0x00024299, 0x0004A980 and 0x0002B9E0.
	Bool bfmeStepE0930( Object *object, ICoord2D *currentCell, ICoord2D *queryCell );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00024299@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStepE0930@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@1@Z=?j_00024299@@YAXXZ")
	Bool bfmeStepE05B0( Object *object, ICoord2D *currentCell );
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004a980@@YAXXZ. The
	// stub jumps to a matched body under another name, so bind that body.
	#pragma comment(linker, "/alternatename:?bfmeStepE05B0@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@@Z=?bfmeStepE05B0_003E05B0@Pathfinder@@QAE_NPAVObject@@PAUICoord2D@@@Z")
	Bool bfmeStepD4F90( void *parms, PathfindCell *cell );
};

class LinePassableStruct
{
public:
	Int linePassableCallback( PathfindCell *previousCell, PathfindCell *currentCell,
		Int cellX, Int cellY );

	Pathfinder			*m_pathfinder;
	Object				*m_object;
	TCheckMovementInfo	m_info;
	Int					m_allyFixedCount;
	Rva003D4F90Struct	m_valid;
	Rva003E0930Struct	m_query;
};

Int LinePassableStruct::linePassableCallback( PathfindCell *previousCell, PathfindCell *currentCell,
	Int cellX, Int cellY )
{
	m_info.currentCell.x = cellX;
	m_info.currentCell.y = cellY;
	m_info.layer = currentCell->getLayer();

	if (previousCell) {
		if (!m_pathfinder->bfmeStepE0930( m_object, &m_info.currentCell, &m_query.queryCell )) {
			_WriteBarrier();
			return 1;
		}
	} else {
		if (!m_pathfinder->bfmeStepE05B0( m_object, &m_info.currentCell )) {
			_ReadWriteBarrier();
			return 1;
		}
	}

	if (m_allyFixedCount) {
		_WriteBarrier();
		return 1;
	}

	m_query.queryCell.x = cellX;
	m_query.queryCell.y = cellY;

	if (previousCell) {
		Int layer = currentCell->getLayer();
		if (layer >= LAYER_WALL_START && layer <= LAYER_LAST &&
				previousCell->getLayer() == layer && currentCell->getType() == CELL_CLEAR) {
			return 0;
		}
	}

	return !m_pathfinder->bfmeStepD4F90( &m_valid, currentCell );
}
