// cl: /DNDEBUG /MD

typedef unsigned char Bool;

// Retail calls the ILT thunk at 0x00049F3F, which gen_small/thunks_035.cpp owns
// as ?j_00049f3f@@YAXXZ; it forwards to 0x003DF580. The wrapper's own bytes set
// up eight stack arguments and never touch ecx, so the call is emitted through
// a member-call shape (which is the only one MSVC 7.1 gives callee-cleanup
// argument pushes without preloading the first two arguments into ecx/edx)
// while the referenced name stays the ledger's address-derived thunk.
extern "C" void __cdecl __identifier("?rva003DF580@Pathfinder@@QAE_NPBVObject@@HHW4PathfindLayerEnum@@H_NPAH2@Z")() throw(...);

class Inner39Query
{
public:
	Bool query(void *a1, void *a2, void *a3, void *a4, void *a5, void *a6,
		void **a7, int a8);
};
typedef Bool (Inner39Query::*Inner39QueryCall)(void *a1, void *a2, void *a3,
	void *a4, void *a5, void *a6, void **a7, int a8);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Object;
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

class Pathfinder
{
public:
	Bool bfmeWrapE6E90(void *a1, void *a2, void *a3, void *a4, void *a5,
		void *a6);
	bool bfmeWrapE6E90( Object *object, int cellX, int cellY, PathfindLayerEnum layer,
		int radius, bool centerInCell );
};

// ?bfmeWrapE6E90@Pathfinder@@QAEEPAX00000@Z
Bool Pathfinder::bfmeWrapE6E90(void *a1, void *a2, void *a3, void *a4, void *a5,
	void *a6)
{
	union
	{
		void (*raw)(void);
		Inner39QueryCall member;
	} call;
	call.raw = __identifier("?rva003DF580@Pathfinder@@QAE_NPBVObject@@HHW4PathfindLayerEnum@@H_NPAH2@Z");

	if (!(reinterpret_cast<Inner39Query *>(this)->*call.member)(
			a1, a2, a3, a4, a5, a6, &a6, 0))
		return 0;
	int result = 0;
	void *p = a6;
	return (Bool)(result + (p == 0));
}// PathfinderFindAttackPath.cpp declares the parameters with their real types.
class MatchedBodyView {};
extern "C" void __identifier( "?bfmeWrapE6E90@Pathfinder@@QAEEPAX00000@Z" )() throw( ... );

// ?bfmeWrapE6E90@Pathfinder@@QAE_NPAVObject@@HHW4PathfindLayerEnum@@H_N@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool Pathfinder::bfmeWrapE6E90( Object *object, int cellX, int cellY, PathfindLayerEnum layer,
	int radius, bool centerInCell )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( Object *, int, int, PathfindLayerEnum, int, bool ); } call;
	call.symbol = &__identifier( "?bfmeWrapE6E90@Pathfinder@@QAEEPAX00000@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( object, cellX, cellY, layer, radius, centerInCell );
}
// PathfindZoneBlockQueries.cpp has PathfindCell as a struct, the searches as a class.
struct PathfindMovementProfile;
class PathfindCell;
extern "C" void __identifier( "?bfmeGetBlockZone@PathfindZoneManager@@QBEGABUPathfindMovementProfile@@HHPAPAUPathfindCell@@@Z" )() throw( ... );

class PathfindZoneManager
{
public:
	unsigned short bfmeGetBlockZone( const PathfindMovementProfile &profile, int cellX, int cellY,
		PathfindCell **map ) const;
};

// ?bfmeGetBlockZone@PathfindZoneManager@@QBEGABUPathfindMovementProfile@@HHPAPAVPathfindCell@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
unsigned short PathfindZoneManager::bfmeGetBlockZone( const PathfindMovementProfile &profile,
	int cellX, int cellY, PathfindCell **map ) const
{
	union { void ( *symbol )(); unsigned short ( MatchedBodyView::*member )( const PathfindMovementProfile &, int, int, PathfindCell ** ); } call;
	call.symbol = &__identifier( "?bfmeGetBlockZone@PathfindZoneManager@@QBEGABUPathfindMovementProfile@@HHPAPAUPathfindCell@@@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( profile, cellX, cellY, map );
}
