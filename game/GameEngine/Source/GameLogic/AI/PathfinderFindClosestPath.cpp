// ?findClosestPath@Pathfinder@@EAEPAVPath@@PAVObject@@ABVLocomotorSet@@PBUCoord3D@@PAU5@_NM4@Z
// cl: /DNDEBUG /MD
// stlport
//
// Retail 0x003F3460: Pathfinder::findClosestPath, the Zero Hour twin at
// AIPathfind.cpp (GeneralsMD) -- "find a short, valid path between the FROM
// location and a location NEAR the to location".  Identity: the named lift
// row this body replaces, the Zero Hour call sequence (getRadiusAndCenter,
// clip, getLayerForDestination, the ignore-obstacle airfield test,
// findClosestHierarchicalPath, startPathfind, buildActualPath) and the
// seven-argument __thiscall frame (ret 0x1c).
//
// BFME reworked the body:
//  - before anything else the destination is pulled back toward `from` in up
//    to five 30-unit steps until slowDoesPathExist accepts it;
//  - cells are found with worldToCell + getCell rather than getClippedCell;
//  - the start-cell validity test is the BFME movement-info check
//    (0x003D4F90) built from the template's +0x444/+0x4cc fields and the
//    computer-controlled flag, and TCheckMovementInfo grew trailing fields;
//  - the open list is a 512-entry bucket queue (+0x34, cursor at +0x834)
//    keyed by the info's total cost >> 7;
//  - the closest-cell score adds a per-waypoint penalty (the 12-byte vector
//    at +0x2470c, cleared on entry) and the screen-distance skip is a
//    threshold that grows with the best screen distance seen.
//
// Helper names below that carry an address token or an opaque class are the
// ledger's own names for those bodies (their thunks are what retail calls).
// Layouts are local to this file, like the other Pathfind*.cpp bodies.
#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <math.h>
#include <stdlib.h>

extern "C" void __cdecl _ReadWriteBarrier( void );
extern "C" void __cdecl _WriteBarrier( void );
#pragma intrinsic(_ReadWriteBarrier, _WriteBarrier)
// Extra uses of a value: no code, only register weight.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }
#define KEEP_USE_W(v) { if (v) _WriteBarrier(); else _WriteBarrier(); }
typedef int Int;
typedef bool Bool;
typedef float Real;
typedef unsigned short UnsignedShort;
typedef unsigned int UnsignedInt;
enum ObjectID { INVALID_ID = 0 };
enum PathfindLayerEnum { LAYER_INVALID = 0 };
enum KindOfType { KINDOF_FS_AIRFIELD = 0x23 };
enum PlayerType { PLAYER_HUMAN, PLAYER_COMPUTER };
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// Coord3D::Normalize (0x000FE9E0) through its ILT entry; the shared header
// declares no members.
extern void j_0001e0ba();
class Rva003F3460Calls {};
static __forceinline Real normalizeCoord( Coord3D &d )
{
	union { void (*raw)(); Real (Rva003F3460Calls::*typed)( void ); } call;
	call.raw = j_0001e0ba;
	return (((Rva003F3460Calls *)&d)->*call.typed)();
}
static __forceinline void setCoord( Coord3D &d, const Coord3D *a ) { d.x = a->x; d.y = a->y; d.z = a->z; }
static __forceinline void scaleCoord( Coord3D &d, Real f ) { d.x *= f; d.y *= f; d.z *= f; }
class Player
{
public:
	PlayerType getPlayerType( void ) const { return m_playerType; }
private:
	unsigned char m_prefix[0x2c];
	PlayerType m_playerType;				// +0x2c
};
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
class Overridable
{
public:
	const Overridable *getFinalOverride( void ) const;
	const Overridable *resolve( void ) const { return m_nextOverride ? m_nextOverride->getFinalOverride() : this; }
	void *m_vtable;
	Overridable *m_nextOverride;			// +0x04
};
class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad008[0xc8 - 0x08];
	UnsignedInt m_flagsC8;					// +0xc8
	unsigned char m_pad0cc[0xd4 - 0xcc];
	UnsignedInt m_flagsD4;					// +0xd4
	unsigned char m_pad0d8[0x408 - 0xd8];
	Real m_level;							// +0x408
	unsigned char m_pad40c[0x444 - 0x40c];
	Int m_bfme444;							// +0x444
	unsigned char m_pad448[0x4cc - 0x448];
	Bool m_bfme4cc;							// +0x4cc
};
class AIUpdateInterface
{
public:
	Int getIgnoredObstacleID( void );
	Bool canPathThroughUnits( void ) const { return m_canPathThroughUnits; }
private:
	unsigned char m_prefix[0x328];
	Bool m_canPathThroughUnits;				// +0x328
};
class Thing
{
public:
	Bool isKindOf( KindOfType t ) const;
};
class Object : public Thing
{
public:
	Player *getControllingPlayer( void ) const;
	Int getLayer( void ) const;
	Bool bfmeIsComputerControlled( void ) const;
	const Coord3D *getPosition( void ) const { return &m_position; }
	AIUpdateInterface *getAIUpdateInterface( void ) const { return m_ai; }
	const ThingTemplate *getTemplate( void ) const
	{
		const ThingTemplate *t = m_template;
		if (t && t->m_nextOverride)
			t = (const ThingTemplate *)t->m_nextOverride->getFinalOverride();
		return t;
	}
	const Overridable *getRawTemplate( void ) const { return m_template; }
	void *m_vtable;
	const ThingTemplate *m_template;		// +0x04
	unsigned char m_pad008[0x38 - 0x08];
	Coord3D m_position;						// +0x38
	unsigned char m_pad044[0xbc - 0x44];
	Real m_boundingCircleRadius;			// +0xbc
	unsigned char m_pad0c0[0x204 - 0xc0];
	AIUpdateInterface *m_ai;				// +0x204
};
class LocomotorSet
{
public:
	Int getValidSurfaces( void ) const { return m_validLocomotorSurfaces; }
private:
	unsigned char m_prefix[0x10];
	Int m_validLocomotorSurfaces;			// +0x10
};
class GameLogic
{
public:
	Object *findObjectByID( Int id );
};
extern GameLogic *TheGameLogic;
class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination( Object *obj, const Coord3D *pos );
};
extern TerrainLogic *TheTerrainLogic;
class Path
{
public:
	~Path();								// protected virtual in ZH; called directly
};
class PathfindCell;
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathfindCellInfo
{
public:
	static void allocateCellInfos( void );
	UnsignedShort m_x;						// +0x00
	unsigned char m_pad02[0x04 - 0x02];
	UnsignedShort m_y;						// +0x04
	unsigned char m_pad06[0x08 - 0x06];
	unsigned char m_pad08[0x0c - 0x08];
	Int m_bfme0c;							// +0x0c
	UnsignedShort m_totalCost;				// +0x10
	UnsignedShort m_costSoFar;				// +0x12
	unsigned char m_pad14[0x20 - 0x14];
	ObjectID m_obstacleID;					// +0x20
	unsigned char m_pad24[0x28 - 0x24];
	PathfindCell *m_cell;					// +0x28
};
extern "C" PathfindCellInfo *__identifier("?g_rva012F1094@@3PAXA");
#define g_bfmePathfindFreeList __identifier("?g_rva012F1094@@3PAXA")
PathfindCellInfo *bfmeAcquirePathfindCellInfo( PathfindCellInfo **freeList,
	PathfindCell *cell, const ICoord2D *pos );
// Ledger names of the cell-list helpers (all __thiscall on the cell).
struct BfmeNodeNO;
class BfmeThingBRE { public: void bfmeGoBRE( void *bucket ); };
class BfmeThingNO { public: void bfmeMoveNO( BfmeNodeNO **list ); };
class Gen_003F69E0 { public: void bfmeDetach( void ); };
class Rva003F7380State { public: void finishReset( void ); };
class PathfindCell
{
public:
	Bool startPathfind( PathfindCell *goalCell );
	UnsignedShort getXIndex( void ) const { return m_info->m_x; }
	UnsignedShort getYIndex( void ) const { return m_info->m_y; }
	UnsignedInt getLayer( void ) const { return (m_packed >> 6) & 0x3f; }
	ObjectID getObstacleID( void ) const
	{
		if (m_info)
			return m_info->m_obstacleID;
		return INVALID_ID;
	}
	__forceinline void allocateInfo( const ICoord2D &pos )
	{
		if (m_info == 0)
		{
			if (g_bfmePathfindFreeList == 0)
				PathfindCellInfo::allocateCellInfos();
			m_info = bfmeAcquirePathfindCellInfo( &g_bfmePathfindFreeList, this, &pos );
		}
		else
		{
			m_info->m_bfme0c = 0;
		}
	}
	void putInBucket( void *bucket ) { ((BfmeThingBRE *)this)->bfmeGoBRE( bucket ); }
	void detachFromBucket( void ) { ((Gen_003F69E0 *)this)->bfmeDetach(); }
	void putOnClosedList( BfmeNodeNO **list ) { ((BfmeThingNO *)this)->bfmeMoveNO( list ); }
	PathfindCellInfo *m_info;				// +0x00
	unsigned char m_pad04[0x0c - 0x04];
	UnsignedInt m_packed;					// +0x0c
};
// TCheckMovementInfo as BFME extended it: the constructor clears the fields
// Zero Hour left to the callee.
struct TCheckMovementInfo
{
	ICoord2D cell;							// +0x00
	PathfindLayerEnum layer;				// +0x08
	Int radius;								// +0x0c
	Bool centerInCell;						// +0x10
	Bool considerTransient;					// +0x11
	Int bfme14;								// +0x14
	Int ignoredObstacle;					// +0x18
	Int bfme1c;								// +0x1c
	Bool bfme20;							// +0x20
	Bool bfme21;							// +0x21
	Int bfme24;								// +0x24
	Int bfme28;								// +0x28
	Bool bfme2c;							// +0x2c
	Bool bfme2d;							// +0x2d
	Bool bfme2e;							// +0x2e
	Int bfme30;								// +0x30
	TCheckMovementInfo() { bfme1c = 0; bfme20 = false; bfme21 = false; bfme24 = -1; bfme28 = 0;
		bfme2d = false; bfme2e = false; bfme2c = false; bfme30 = 0; }
};
// Argument of the BFME movement check at 0x003D4F90.
struct BfmeMoveCheckInfo
{
	Int surfaces;							// +0x00
	Bool notFlag4cc;						// +0x04
	Bool isComputer;						// +0x05
	Int limit444;							// +0x08
	__forceinline BfmeMoveCheckInfo( const LocomotorSet &locos, Bool a, Int l, Bool c )
	{
		surfaces = locos.getValidSurfaces(); notFlag4cc = a; limit444 = l; isComputer = c;
	}
};
class BfmeGridAL
{
public:
	void bfmeClearAL( void );
	void bfmeFillAL( void );
};
// The hierarchical path search at 0x003EEB90, under the name its callers use.
class Rva003F0EC0Owner
{
public:
	Int bfmeInnerEQC( Bool isHuman, UnsignedInt surfaces, void *obj, const void *from, const void *to, UnsignedInt blocked, Bool flag );
};
class PathfindCellInfoPool { public: void reset( void ); };
class Pathfinder
{
private:
	virtual Path *findClosestPath( Object *obj, const LocomotorSet& locomotorSet, const Coord3D *from,
		Coord3D *rawTo, Bool blocked, Real pathCostMultiplier, Bool moveAllies );
public:
	Bool worldToCell( const Coord3D *pos, ICoord2D *cell );
	PathfindCell *getCell( PathfindLayerEnum layer, Int x, Int y );
	PathfindCell *getClippedCell( PathfindLayerEnum layer, const Coord3D *pos );
	void clip( Coord3D *from, Coord3D *to );
protected:
	void getRadiusAndCenter( const Object *obj, Int &iRadius, Bool &center );
public:
	Bool slowDoesPathExistRva003EDF90( Object *obj, const Coord3D *from, const Coord3D *to, ObjectID ignoreObject );
	Bool bfmeStepD4F90( void *info, PathfindCell *cell );
	Bool bfmeStepE05B0( Object *obj, ICoord2D *info );
	Int rva003db900( PathfindCell *cell, PathfindCell *goal );
	Bool rva003DF580( Object *obj, Int x, Int y, PathfindLayerEnum layer, Int radius, Bool center, void **blocking, Int unused );
	__forceinline Bool checkDestination( Object *obj, int x, int y, PathfindLayerEnum layer, int radius, Bool center )
	{
		void *blocking;
		if (!rva003DF580( obj, x, y, layer, radius, center, &blocking, 0 ))
			return false;
		return blocking == 0;
	}
	__forceinline void setReal( Real &a, Real b ) { a = b; }
	__forceinline PathfindCell *popOpenCell( void )
	{
		for (; m_openBucket < 0x200; ++m_openBucket)
		{
			if (m_openBuckets[m_openBucket])
			{
				PathfindCell *cell = m_openBuckets[m_openBucket]->m_cell;
				cell->detachFromBucket();
				return cell;
			}
		}
		return 0;
	}
protected:
	void adjustCoordToCell( Int cellX, Int cellY, Bool centerInCell, Coord3D &pos, PathfindLayerEnum layer );
public:
	Bool Rva003DF250( Object *obj, Coord3D *pos );
	void rva003DAE40( PathfindCell *cell, Object *obj );
	Int rva003E6EE0( PathfindCell *parentCell, PathfindCell *goalCell,
		const LocomotorSet& locomotorSet, Bool isHumanPlayer, Bool centerInCell, Int radius,
		const ICoord2D &startCellNdx, const Object *obj, Int attackDistance );
	Path *buildActualPath( const Object *obj, Int surfaces, const Coord3D *fromPos,
		PathfindCell *goalCell, Bool center, Bool blocked );
	PathfindCell *getCell( PathfindLayerEnum layer, const Coord3D *pos )
	{
		ICoord2D cell;
		worldToCell( pos, &cell );
		return getCell( layer, cell.x, cell.y );
	}
private:
	unsigned char m_pad004[0x08 - 0x04];
	Bool m_isMapReady;						// +0x008
	unsigned char m_pad009[0x14 - 0x09];
	struct { ICoord2D lo; ICoord2D hi; } m_extent;
	unsigned char m_pad024[0x34 - 0x24];
	PathfindCellInfo *m_openBuckets[0x200];	// +0x034
	Int m_openBucket;						// +0x834
	BfmeNodeNO *m_closedList;				// +0x838
	Bool m_isTunneling;						// +0x83c
	unsigned char m_pad83d[0x844 - 0x83d];
	ObjectID m_ignoreObstacleID;			// +0x844
	unsigned char m_pad848[0xc9c - 0x848];
	BfmeGridAL m_zoneManager;				// +0xc9c
	unsigned char m_padc9d[0x2470c - 0xc9d];
	_STL::vector<Coord3D> m_bfmeWaypoints;	// +0x2470c
};
// Zero Hour's PathfindCell::releaseInfo and Pathfinder::cleanOpenAndClosedLists.
// They are static here because AIPathfind.cpp still defines the member names.
static __forceinline void releaseCellInfo( PathfindCell *cell ) { ((Rva003F7380State *)cell)->finishReset(); }
static __forceinline void cleanCellLists( Pathfinder *pathfinder ) { ((PathfindCellInfoPool *)pathfinder)->reset(); }

extern "C" __declspec(dllimport) double __cdecl floor( double );
__forceinline long fast_float2long_round( float value )
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((float)floor((double)(x))))
extern const float g_bfmeDirectionWeight1285;
extern const float g_Rva010977E0;
extern const float g_rva01075350;
extern float g_Rva01095F98;
float COST_TO_DISTANCE_FACTOR_SQR = 0.1f * 0.1f;	// weight of the squared path cost, writable in retail
inline __declspec(noinline) Bool Pathfinder::worldToCell( const Coord3D *worldPosition, ICoord2D *cellIndex )
{
	cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x/10);
	cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y/10);
	Bool overflow = false;
	if (cellIndex->x < m_extent.lo.x) {overflow = true; cellIndex->x = m_extent.lo.x;}
	if (cellIndex->y < m_extent.lo.y) {overflow = true; cellIndex->y = m_extent.lo.y;}
	if (cellIndex->x > m_extent.hi.x) {overflow = true; cellIndex->x = m_extent.hi.x;}
	if (cellIndex->y > m_extent.hi.y) {overflow = true; cellIndex->y = m_extent.hi.y;}
	return overflow;
}
// Retail 0x003DEE30; logic of PathfindGetRadiusAndCenterE30.cpp.
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell )
{
	Real diameter;
	Int maxRadius = 2;
	const Overridable *t1 = object->getRawTemplate();
	if (((const ThingTemplate *)(t1 == 0 ? t1 : t1->resolve()))->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		const Overridable *t2 = object->getRawTemplate();
		if (((const ThingTemplate *)(t2 == 0 ? t2 : t2->resolve()))->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = object->m_boundingCircleRadius * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < g_Rva010977E0) {
		diameter = 20.0f;
	}

	const Overridable *t3 = object->getRawTemplate();
	if (((const ThingTemplate *)(t3 == 0 ? t3 : t3->resolve()))->m_level > g_rva01075350) {
		const Overridable *t4 = object->getRawTemplate();
		diameter = ((const ThingTemplate *)(t4 == 0 ? t4 : t4->resolve()))->m_level;
	}

	radius = REAL_TO_INT_FLOOR( diameter / 10.0f + g_Rva01095F98 );
	centerInCell = false;
	if (radius == 0) radius++;
	if (radius & 1) {
		centerInCell = true;
	}
	radius /= 2;
	if (radius > maxRadius) {
		radius = maxRadius;
		centerInCell = true;
	}
}
inline float len2( const Coord3D &d ) { return sqrtf( d.x*d.x + d.y*d.y ); }
Path *Pathfinder::findClosestPath( Object *obj, const LocomotorSet& locomotorSet, const Coord3D *from,
	Coord3D *rawTo, Bool blocked, Real pathCostMultiplier, Bool moveAllies )
{
	Bool isHuman = true;
	if (obj->getControllingPlayer() && obj->getControllingPlayer()->getPlayerType() == PLAYER_COMPUTER)
		isHuman = false;
	if (locomotorSet.getValidSurfaces() == 0)
		return 0;
	if (m_isMapReady == false)
		return 0;
	m_isTunneling = false;
	Bool canPathThroughUnits = false;
	if (obj->getAIUpdateInterface())
		canPathThroughUnits = obj->getAIUpdateInterface()->canPathThroughUnits();
	Bool centerInCell;
	Int radius;
	getRadiusAndCenter( obj, radius, centerInCell );
	Coord3D adjustTo; setCoord( adjustTo, rawTo );
	if (!slowDoesPathExistRva003EDF90( obj, from, &adjustTo, INVALID_ID ))
	{
		Coord3D delta; delta.y;
		delta.x = adjustTo.x - from->x;
		delta.y = adjustTo.y - from->y;
		delta.z = 0;
		Int i;
		Int steps0 = -1 - (Int)(sqrtf( delta.y*delta.y + delta.x*delta.x ) * (-1.0f/30.0f));
		Int steps = steps0;
		if (steps > 5)
			steps = 5;
		normalizeCoord( delta );
		scaleCoord( delta, 30.0f );
		i = 0;
		for (; i < steps; i++)
		{
			adjustTo.x -= delta.x;
			adjustTo.y -= delta.y;
			adjustTo.z -= delta.z;
			if (slowDoesPathExistRva003EDF90( obj, from, &adjustTo, INVALID_ID ))
				break;
			KEEP_USE_W(i)
		}
		KEEP_USE_W(i > 5) KEEP_USE_W(i > 5) KEEP_USE_W(i > 5) KEEP_USE_W(i > 5)
	}
	Coord3D to; setCoord( to, &adjustTo );
	if (!centerInCell)
	{
		to.x = adjustTo.x + 5.0f;
		to.y = adjustTo.y + 5.0f;
	}
	Coord3D clipFrom; setCoord( clipFrom, from );
	clip( &clipFrom, &to );
	PathfindLayerEnum destinationLayer = TheTerrainLogic->getLayerForDestination( 0, &to );
{ ICoord2D startCellNdx;
	worldToCell( &to, &startCellNdx );
	PathfindCell *goalCell = getCell( destinationLayer, startCellNdx.x, startCellNdx.y );
	if (goalCell == 0)
		return 0;
	Bool goalOnObstacle = false;
	if (m_ignoreObstacleID != INVALID_ID)
	{
		Object *goalObj = TheGameLogic->findObjectByID( m_ignoreObstacleID );
		if (goalObj)
		{
			PathfindCell *ignoreCell = getClippedCell( (PathfindLayerEnum)goalObj->getLayer(), goalObj->getPosition() );
			if (goalCell->getObstacleID() == ignoreCell->getObstacleID() && goalCell->getObstacleID() != INVALID_ID)
			{
				ObjectID goalObstacle = goalCell->getObstacleID();
				Object *newObstacle = TheGameLogic->findObjectByID( goalObstacle );
				if (newObstacle != 0 && newObstacle->isKindOf( KINDOF_FS_AIRFIELD ))
				{
					m_ignoreObstacleID = goalObstacle;
					goalOnObstacle = true;
				}
				else if (m_ignoreObstacleID == goalObstacle)
				{
					goalOnObstacle = true;
				}
			}
		}
	}
	worldToCell( from, &startCellNdx );
	PathfindCell *parentCell = getCell( (PathfindLayerEnum)obj->getLayer(), &clipFrom );
	if (parentCell == 0)
		return 0;
	Int limit = obj->getTemplate()->m_bfme444;
	Bool flag = obj->getTemplate()->m_bfme4cc;
	KEEP_USE(flag) KEEP_USE(flag)
	BfmeMoveCheckInfo moveInfo( locomotorSet, !flag, limit - 1, obj->bfmeIsComputerControlled() );
	if (!bfmeStepD4F90( &moveInfo, parentCell ))
		m_isTunneling = true;
	TCheckMovementInfo info;
	info.cell = startCellNdx;
	info.layer = (PathfindLayerEnum)obj->getLayer();
	info.centerInCell = centerInCell;
	info.radius = radius;
	info.considerTransient = blocked;
	info.bfme14 = 1;
	if (obj->getAIUpdateInterface())
		info.ignoredObstacle = obj->getAIUpdateInterface()->getIgnoredObstacleID();
	else
		info.ignoredObstacle = 0;
	if (!bfmeStepE05B0( obj, (ICoord2D *)&info ))
		m_isTunneling = true;
	Bool gotHierarchicalPath = false;
	m_bfmeWaypoints.clear();
	if (m_isTunneling)
	{
		m_zoneManager.bfmeFillAL();
	}
	else
	{
		m_zoneManager.bfmeClearAL();
		Path *hPat = (Path *)((Rva003F0EC0Owner *)this)->bfmeInnerEQC( isHuman, locomotorSet.getValidSurfaces(), obj,
			from, &adjustTo, 0, true );
		if (hPat)
		{
			hPat->Path::~Path(); ::operator delete( hPat );
			gotHierarchicalPath = true;
		}
		else
		{
			m_zoneManager.bfmeFillAL();
		}
	}
	const Bool startedStuck = m_isTunneling;
	{
		ICoord2D pos2d;
		worldToCell( &to, &pos2d );
		goalCell->allocateInfo( pos2d );
		if (parentCell != goalCell)
		{
			worldToCell( &clipFrom, &pos2d );
			parentCell->allocateInfo( pos2d );
		}
	}
	parentCell->startPathfind( goalCell );
	parentCell->m_info->m_totalCost = (UnsignedShort)rva003db900( parentCell, goalCell );
	KEEP_USE_W(goalCell == parentCell)
	Int bucket = parentCell->m_info->m_totalCost >> 7;
	PathfindCell *closestCell = 0;
	Real closestDistanceSqr = 3.402823466e+38f;
	Real closestDistScreenSqr = 8.507058665e+37f;
	Real skipDistSqr = 8.507058665e+37f;
	parentCell->putInBucket( &m_openBuckets[bucket] );
	if (bucket < m_openBucket)
		m_openBucket = bucket;
	Int count = 0;
	Bool foundGoal = false;
	PathfindCell *cell;
	while ((cell = popOpenCell()) != 0)
	{
		Real dx, dy;
		if (cell == goalCell)
		{
			if (goalOnObstacle || closestCell == 0 || canPathThroughUnits ||
				checkDestination( obj, cell->getXIndex(), cell->getYIndex(),
					(PathfindLayerEnum)cell->getLayer(), radius, centerInCell ))
			{
				m_isTunneling = false;
				Path *path = buildActualPath( obj, locomotorSet.getValidSurfaces(), from, goalCell, centerInCell, blocked );
				releaseCellInfo( cell );
				releaseCellInfo( goalCell );
				cleanCellLists( this );
				return path;
			}
			foundGoal = true;
			cell->putOnClosedList( &m_closedList );
			continue;
		}
		cell->putOnClosedList( &m_closedList );
		if (!m_isTunneling &&
			checkDestination( obj, cell->getXIndex(), cell->getYIndex(),
				(PathfindLayerEnum)cell->getLayer(), radius, centerInCell ) &&
			(!startedStuck || bfmeStepD4F90( &moveInfo, cell )))
		{
			Real dx = (Real)abs( goalCell->getXIndex() - cell->getXIndex() );
			Real dy = (Real)abs( goalCell->getYIndex() - cell->getYIndex() );
			Real distSqr = dx*dx + dy*dy;
			if (distSqr < closestDistScreenSqr)
			{
				if (dx + dy > 25.0f)
				{
					Real metric = sqrtf( distSqr ) + 25.0f;
					setReal( skipDistSqr, metric * metric );
				}
				else
					skipDistSqr = 4.0f * distSqr;
				closestDistScreenSqr = distSqr;
			}
			UnsignedShort cost = cell->m_info->m_costSoFar;
			Real score = (cost * (cost * COST_TO_DISTANCE_FACTOR_SQR)) * pathCostMultiplier + distSqr;
			score += (UnsignedInt)(m_bfmeWaypoints.size() * 10000);
			if (score < closestDistanceSqr)
			{
				adjustCoordToCell( *(volatile UnsignedShort *)&cell->m_info->m_x, *(volatile UnsignedShort *)&cell->m_info->m_y, centerInCell, clipFrom, (PathfindLayerEnum)cell->getLayer() );
				if (Rva003DF250( obj, &clipFrom ))
				{
					closestCell = cell;
					closestDistanceSqr = score;
				}
			}
		}
		const PathfindCellInfo *goalInfo = goalCell->m_info;
		const PathfindCellInfo *info2 = cell->m_info;
		dx = (Real)abs( goalInfo->m_x - info2->m_x );
		dy = (Real)abs( goalInfo->m_y - info2->m_y );
		Real distSqr = dx*dx + dy*dy;
		if (distSqr > skipDistSqr)
		{
			Bool skip = false;
			if (!gotHierarchicalPath)
				skip = true;
			if (count > 2000)
				skip = true;
			if (distSqr < 100.0f)
				skip = false;
			if (skip)
				continue;
		}
		if (!foundGoal)
		{
			rva003DAE40( cell, obj );
			count += rva003E6EE0( cell, goalCell, locomotorSet, isHuman, centerInCell,
				radius, startCellNdx, obj, 0 );
		}
	}
	m_isTunneling = false;
	if (closestCell)
	{
		adjustTo.x = closestCell->getXIndex() * 10 + 5.0f;
		adjustTo.y = closestCell->getYIndex() * 10 + 5.0f;
		Path *path = buildActualPath( obj, locomotorSet.getValidSurfaces(), from, closestCell, centerInCell, blocked );
		cleanCellLists( this );
		releaseCellInfo( goalCell );
		return path;
	}
	releaseCellInfo( goalCell );
	cleanCellLists( this );
	return 0;
}
}
