// cl: /DNDEBUG /MD
//
// Retail 0x003E6300 (1462 bytes, ret 0xc): the spiral search that moves a melee
// attacker's destination to the nearest reachable cell that is closer to the
// target point than the attacker is now.  Its caller is the melee approach at
// 0x002705D0 through ILT 0x0002F3C9, on the object AI's pathfinder.
//
// The body is Zero Hour's Pathfinder::adjustToPossibleDestination
// (AIPathfind.cpp) on BFME's compact movement profile, like the matched twin at
// 0x003EAC80, with one more test: a candidate counts only when its distance from
// the object is below the distance of the original destination.  Zero Hour has no
// such function and the ILT order rules out BFME 2's name for it, so the method
// keeps the descriptive name of the earlier draft.
//
// Code generation: worldToCell and getRadiusAndCenter need their bodies here.
// Knowing them, the compiler shares the stack slots and picks the registers the
// way retail does.  They are marked noinline, so the calls still go to the
// matched bodies.  This copy of getRadiusAndCenter has the same logic as the
// matched one but not the same registers, because it sees the override walk.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ScalarTypes/Source/zoneStorageType.h"

#define PATHFIND_CELL_SIZE 10
#define PATHFIND_CELL_SIZE_F 10.0f

extern "C" __declspec(dllimport) double __cdecl floor( double );

// BFME's REAL_TO_INT_FLOOR, as in inputs/reference/shims/pathfind/GameLogic/AIPathfind.h.
__forceinline Real fast_float_floor( Real f )
{
	return (Real)floor( (double)f );
}

__forceinline long fast_float2long_round( Real f )
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round(fast_float_floor(x)))
#define REAL_TO_INT_FLOOR_D(x) (fast_float2long_round((Real)floor((double)(x))))

extern const float g_bfmeDirectionWeight1285;	// 10.0f
extern float g_Rva01095F98;

#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
// Coord3D with the two vector steps this search takes inline.
struct SearchPoint : public Coord3D
{
	SearchPoint() {}
	SearchPoint( const Coord3D &o ) { x = o.x; y = o.y; z = o.z; }
	SearchPoint( const SearchPoint &o ) { x = o.x; y = o.y; z = o.z; }
	void sub( const Coord3D *o ) { x -= o->x; y -= o->y; z -= o->z; }
	Real lengthSqr() const { return x*x + y*y + z*z; }
};

struct IRegion2D { ICoord2D lo, hi; };

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

// Layout of the profile PathfindZoneManager::getEffectiveZone reads
// (PathfindZoneTerrain.cpp).
struct PathfindMovementProfile
{
	int acceptableSurfaces;
	Bool crusher;
	Bool terrainOnly;
	unsigned char padding[2];
	int layer;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vptr;
	const Overridable *m_nextOverride;
};

// The same template as getRadiusAndCenter reads it.  Its walk to the last
// override (retail 0x00087A80) has its body here, so the compiler can see that
// getRadiusAndCenter calls nothing unknown.
class BfmeOverridable
{
public:
	inline __declspec(noinline) BfmeOverridable *friend_getFinalOverride( void )
	{
		if (m_override)
			return m_override->friend_getFinalOverride();
		return this;
	}

	BfmeOverridable *getFinalOverride( void )
	{
		if (m_override == 0) return this;
		return m_override->friend_getFinalOverride();
	}

	Int m_unknown00;
	BfmeOverridable *m_override;
	unsigned char m_pad08[0xc8 - 0x08];
	Int m_flagsC8;
	unsigned char m_padCC[0xd4 - 0xcc];
	Int m_flagsD4;
	unsigned char m_padD8[0x408 - 0xd8];
	Real m_level;
};

// Template fields as Pathfinder::validMovementPosition (0x003DB520) reads them.
class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0x444 - 8];
	Int m_pathfindMaxLayer;
	unsigned char m_pad448[0x4cc - 0x448];
	unsigned char m_aircraftGoalFlag;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Bool bfmeIsComputerControlled() const;
	Int getLayer() const;
	const ThingTemplate *getTemplate() const
	{
		// The second test is dropped by the compiler, but it decides the registers.
		const ThingTemplate *d = m_template;
		if (d == 0)
			return d;
		if (d) {
			const Overridable *n = d->m_nextOverride;
			if (n)
				n = n->getFinalOverride();
			else
				n = d;
			d = (const ThingTemplate *)n;
		}
		return d;
	}
	const Coord3D *getPosition() const { return &m_position; }
	BfmeOverridable *getOverridable() const { return (BfmeOverridable *)m_template; }
	Real getBoundingCircleRadius() const { return m_boundingCircleRadius; }

private:
	void *m_vptr;
	const ThingTemplate *m_template;
	unsigned char m_pad08[0x38 - 0x08];
	Coord3D m_position;						// +0x038
	unsigned char m_pad44[0xbc - 0x44];
	Real m_boundingCircleRadius;			// +0x0BC
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Locomotor.h
class LocomotorSet
{
public:
	Int getValidSurfaces() const { return m_validLocomotorSurfaces; }

private:
	unsigned char m_pad[0x10];
	Int m_validLocomotorSurfaces;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination( Object *object, const Coord3D *position );
};

extern TerrainLogic *TheTerrainLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathfindCell
{
public:
	enum CellType { CELL_OBSTACLE = 4 };
	zoneStorageType getZone() const { return m_zone; }
	CellType getType() const { return (CellType)(m_packed & 7); }

private:
	void *m_info;
	Int m_unused04;
	zoneStorageType m_zone;
	unsigned short m_unused0A;
	unsigned int m_packed;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class PathfindZoneManager
{
public:
	zoneStorageType getEffectiveZone(
		const PathfindMovementProfile &profile, zoneStorageType zone ) const;
	zoneStorageType bfmeEffectiveTerrainZone(
		const PathfindMovementProfile &profile, zoneStorageType zone ) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
public:
	Bool findReachableCellNear003E6300( Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest );
	Bool worldToCell( const Coord3D *worldPosition, ICoord2D *cellIndex );
	PathfindCell *getCell( PathfindLayerEnum layer, Int cellX, Int cellY );
	PathfindCell *getClippedCell( PathfindLayerEnum layer, const Coord3D *pos )
	{
		ICoord2D cell;
		worldToCell( pos, &cell );
		return getCell( layer, cell.x, cell.y );
	}
	Bool checkForPossible( const PathfindMovementProfile &profile, Int fromZone, Bool center,
		Int cellX, Int cellY, PathfindLayerEnum layer, Coord3D *dest, Bool startingInObstacle );
	Bool checkDestination( const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer,
		Int radius, Bool centerInCell );

protected:
	void getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell );

private:
	unsigned char m_prefix[0x14];			// +0x000 opaque
	IRegion2D m_extent;						// +0x014
	unsigned char m_mid[0xc9c - 0x24];		// +0x024 opaque
	PathfindZoneManager m_zoneManager;		// +0xC9C
};

// Retail 0x003D7EC0; logic of pathfind_getcell.cpp.
inline __declspec(noinline) Bool Pathfinder::worldToCell( const Coord3D *worldPosition, ICoord2D *cellIndex )
{
	cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x/PATHFIND_CELL_SIZE);
	cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y/PATHFIND_CELL_SIZE);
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
	BfmeOverridable *t1 = object->getOverridable();
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		BfmeOverridable *t2 = object->getOverridable();
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = object->getBoundingCircleRadius() * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < 20.0f) {
		diameter = 20.0f;
	}

	if ((object->getOverridable() == 0 ? object->getOverridable() :
		object->getOverridable()->getFinalOverride())->m_level > 0.0f) {
		diameter = (object->getOverridable() == 0 ? object->getOverridable() :
			object->getOverridable()->getFinalOverride())->m_level;
	}

	radius = REAL_TO_INT_FLOOR_D( diameter / 10.0f + g_Rva01095F98 );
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

Bool Pathfinder::findReachableCellNear003E6300( Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest )
{
	Int radius;
	Bool center;
	getRadiusAndCenter( obj, radius, center );
	Int limit;
	Int i, j;
	SearchPoint d;
	PathfindLayerEnum destinationLayer;

	ICoord2D goalCellNdx;
	{
		Coord3D adjustDest;
		adjustDest.x = dest->x;
		adjustDest.y = dest->y;
		adjustDest.z = dest->z;
		if (!center) {
			adjustDest.x += PATHFIND_CELL_SIZE_F/2;
			adjustDest.y += PATHFIND_CELL_SIZE_F/2;
		}
		if (worldToCell( &adjustDest, &goalCellNdx )) {
			return false; // outside of bounds.
		}
	}

	// determine goal cell
	PathfindCell *goalCell;
	destinationLayer = TheTerrainLogic->getLayerForDestination( obj, dest );
	goalCell = getCell( destinationLayer, goalCellNdx.x, goalCellNdx.y );

	// a candidate has to be closer to the object than this
	Real bestDist;
	SearchPoint from = *obj->getPosition();
	SearchPoint d0 = from;
	d0.sub( dest );
	bestDist = d0.lengthSqr();

	// determine start cell
	ICoord2D startCellNdx;
	worldToCell( &from, &startCellNdx );
	PathfindLayerEnum layer = (PathfindLayerEnum)obj->getLayer();
	PathfindCell *parentCell = getClippedCell( layer, &from );
	if (parentCell == 0) {
		return false;
	}

	Int maxLayer = obj->getTemplate()->m_pathfindMaxLayer;
	unsigned char aircraftGoalFlag = obj->getTemplate()->m_aircraftGoalFlag;
	Bool computerControlled = obj->bfmeIsComputerControlled();
	PathfindMovementProfile profile;
	profile.acceptableSurfaces = locomotorSet.getValidSurfaces();
	profile.crusher = !aircraftGoalFlag;
	profile.terrainOnly = computerControlled;
	profile.layer = maxLayer - 1;

	Int zone2;
	Int zone1 = m_zoneManager.getEffectiveZone( profile, parentCell->getZone() );
	Bool isObstacle = false;
	if (parentCell->getType() == PathfindCell::CELL_OBSTACLE) {
		isObstacle = true;
	}
	if (isObstacle) {
		zone1 = m_zoneManager.bfmeEffectiveTerrainZone( profile, zone1 );
		zone1 = m_zoneManager.getEffectiveZone( profile, zone1 );
	}

	zone2 = m_zoneManager.getEffectiveZone( profile, goalCell->getZone() );

	if (zone1 == zone2) {
		if (checkDestination( obj, goalCellNdx.x, goalCellNdx.y, destinationLayer, radius, center )) {
			return true;
		}
	}

	enum { MAX_CELLS_TO_TRY = 400 };
	limit = MAX_CELLS_TO_TRY;
	i = goalCellNdx.x;
	j = goalCellNdx.y;
	Int delta = 1;
	Int count;
	while (limit>0) {
		for (count = delta; count>0; count--) {
			i++;
			limit--;
			if (checkForPossible( profile, zone1, center, i, j, destinationLayer, dest, isObstacle )) {
				d = from;
				d.sub( dest );
				if (d.lengthSqr() < bestDist &&
					checkDestination( obj, i, j, destinationLayer, radius, center )) {
					return true;
				}
			}
		}
		for (count = delta; count>0; count--) {
			j++;
			limit--;
			if (checkForPossible( profile, zone1, center, i, j, destinationLayer, dest, isObstacle )) {
				d = from;
				d.sub( dest );
				if (d.lengthSqr() < bestDist &&
					checkDestination( obj, i, j, destinationLayer, radius, center )) {
					return true;
				}
			}
		}
		delta++;
		for (count = delta; count>0; count--) {
			i--;
			limit--;
			if (checkForPossible( profile, zone1, center, i, j, destinationLayer, dest, isObstacle )) {
				d = from;
				d.sub( dest );
				if (d.lengthSqr() < bestDist &&
					checkDestination( obj, i, j, destinationLayer, radius, center )) {
					return true;
				}
			}
		}
		for (count = delta; count>0; count--) {
			j--;
			limit--;
			if (checkForPossible( profile, zone1, center, i, j, destinationLayer, dest, isObstacle )) {
				d = from;
				d.sub( dest );
				if (d.lengthSqr() < bestDist &&
					checkDestination( obj, i, j, destinationLayer, radius, center )) {
					return true;
				}
			}
		}
		delta++;
	}
	return false;
}
