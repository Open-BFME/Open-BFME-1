// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x003E10F0: Pathfinder::buildActualPath.
//
class Object;
class PathfindCell;

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/ScalarTypes/Source/LocomotorSurfaceTypeMask.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Path
{
public:
	Path();
	void optimize( const Object *object, LocomotorSurfaceTypeMask acceptableSurfaces, Bool blocked );
	void bfmeOptimizeDirRva00401070( const Object *object, const Coord3D *unitDirection,
		LocomotorSurfaceTypeMask acceptableSurfaces, Bool blocked );
// Nothing defines this name; its pin is the five-byte ILT ?j_00049deb@@YAXXZ
// (game/gen_small/thunks_035.cpp, matched gen-thunk, target 0x00801070), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeOptimizeDirRva00401070@Path@@QAEXPBVObject@@PBUCoord3D@@H_N@Z=?j_00049deb@@YAXXZ")


	Int m_pad[9];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
public:
	Path *buildActualPath( const Object *object, LocomotorSurfaceTypeMask acceptableSurfaces,
		const Coord3D *startPosition, PathfindCell *goalCell, Bool centerInCell, Bool blocked );

	void prependCells( Path *path, const Coord3D *startPosition, PathfindCell *goalCell, Bool centerInCell );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
#define THING_TU_MEMBERS \
public: const Coord3D *getUnitDirectionVector2D( void ) const;
#include "../../Common/Thing/thing.h"
#undef THING_TU_MEMBERS

Path *Pathfinder::buildActualPath( const Object *object, LocomotorSurfaceTypeMask acceptableSurfaces,
	const Coord3D *startPosition, PathfindCell *goalCell, Bool centerInCell, Bool blocked )
{
	Path *path = new Path;

	prependCells( path, startPosition, goalCell, centerInCell );

	path->optimize( object, acceptableSurfaces, blocked );

	Coord3D dir = *((const Thing *)object)->getUnitDirectionVector2D();

	path->bfmeOptimizeDirRva00401070( object, &dir, acceptableSurfaces, blocked );

	return path;
}
