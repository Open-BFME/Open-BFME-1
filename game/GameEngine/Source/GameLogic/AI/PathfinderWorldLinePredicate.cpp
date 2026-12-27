// Converts two world points to cells and reports whether the BFME cell walk
// completed without the callback reporting a hit.

#include "../../../Include/Common/ScalarTypes.h"

struct Coord3D;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
public:
	Bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);
	int bfmeWalkWorldCells(const ICoord2D &startCell, const ICoord2D &endCell,
		int layer, const Coord3D **context);
	Bool bfmeWorldLineHasNoHit(const Coord3D *startPosition, const Coord3D *endPosition);
};

extern "C" void __identifier("?iterateCellsAlongLine003D7440@Rva003D7440Pathfinder@@QAEHABUICoord2D@@0W4PathfindLayerEnum@@PAURva003D7440Struct@@@Z")();

// ?bfmeWorldLineHasNoHit@Pathfinder@@QAE_NPBUCoord3D@@0@Z
Bool Pathfinder::bfmeWorldLineHasNoHit(const Coord3D *startPosition,
	const Coord3D *endPosition)
{
	ICoord2D startCell;
	ICoord2D endCell;
	worldToCell(startPosition, &startCell);
	worldToCell(endPosition, &endCell);
	typedef int (Pathfinder::*Call)(const ICoord2D &, const ICoord2D &, int,
		const Coord3D **);
	union { void (*raw)(); Call member; } call;
	call.raw = __identifier("?iterateCellsAlongLine003D7440@Rva003D7440Pathfinder@@QAEHABUICoord2D@@0W4PathfindLayerEnum@@PAURva003D7440Struct@@@Z");
	return (this->*call.member)(startCell, endCell, 1, &startPosition) == 0;
}
