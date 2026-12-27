// ?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z
// partial score=1.0 date=2026-12-14
// cl: /DNDEBUG /MD
// Retail 0x003EDF90 (631 bytes): exact bank from issue #210, now landed under
// the address-qualified descriptive alias after retiring the two ILT-contradicted
// pins. The token keeps the old method words plus the contradicting address so
// ilt_guard treats it as an honest placeholder and name regression preserves the
// descriptive spelling.
//
// Retail 0x003EDF90 (631 bytes, ret 0x10 at +0x274, INT3 at +0x277):
// Address-derived Pathfinder::slowDoesPathExistRva003EDF90.  Callers in ScriptConditionsPathfinding
// and pins at ILT 0x0004A327 suggest Pathfinder::slowDoesPathExist, but
// tools/ilt_oracle.py contradicts that and every nearby decoration (2026-12-07),
// so the name keeps the address.  BFME replaced Zero Hour's findPath-based body
// with the clientSafeQuickDoesPathExist zone test (ZH AIPathfind.cpp) on BFME's
// compact PathfindMovementProfile, built from the object's template the way
// PathfinderAdjustToPossibleDestination.cpp (0x003EAC80) builds it.  The fourth
// argument keeps the ObjectID ABI of the callers, but retail reads it as an
// optional LocomotorSet pointer (default: AIUpdateInterface +0x1A8), and
// passes it on to the final zone-transition query at ILT 0x0002F798.
//
// Frame: worldToCell carries its body (noinline, ANY-COMDAT, retail
// 0x003D7EC0) so VC7.1 knows the cell does not escape; the goal zone then
// reuses the dead cell slot and the frame is retail's 0x20.  With a
// declaration-only worldToCell the frame grows to 0x24.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ScalarTypes/Source/zoneStorageType.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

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

struct IRegion2D { ICoord2D lo, hi; };

enum ObjectID { INVALID_ID = 0, FORCE_OBJECTID_TO_LONG_SIZE = 0x7fffffff };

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

class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0x444 - 8];
	Int m_pathfindMaxLayer;
	unsigned char m_pad448[0x4cc - 0x448];
	unsigned char m_aircraftGoalFlag;
};

class LocomotorSet
{
public:
	Int getValidSurfaces() const { return m_validLocomotorSurfaces; }

private:
	unsigned char m_pad[0x10];
	Int m_validLocomotorSurfaces;
};

class AIUpdateInterface
{
public:
	const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }

private:
	unsigned char m_pad[0x1a8];
	LocomotorSet m_locomotorSet;
};

class Rva001BF140ByteField
{
public:
	unsigned char get() const;
};

class Object
{
public:
	Bool bfmeIsComputerControlled() const;
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *d = m_template;
		if (d == 0)
			return d;
		return (const ThingTemplate *)(d->m_nextOverride ? d->m_nextOverride->getFinalOverride() : d);
	}
	AIUpdateInterface *getAI() { return m_ai; }
	unsigned char bf140() const { return ((const Rva001BF140ByteField *)this)->get(); }

private:
	void *m_vptr;
	const ThingTemplate *m_template;
	unsigned char m_pad08[0x204 - 0x08];
	AIUpdateInterface *m_ai;
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination( Object *object, const Coord3D *position );
};

extern TerrainLogic *TheTerrainLogic;

class PathfindCell
{
public:
	enum CellType { CELL_CLIFF = 2, CELL_OBSTACLE = 4 };
	zoneStorageType getZone() const { return m_zone; }
	CellType getType() const { return (CellType)(m_packed & 7); }

private:
	void *m_info;
	Int m_unused04;
	zoneStorageType m_zone;
	unsigned short m_unused0A;
	unsigned int m_packed;
};

class PathfindZoneManager
{
public:
	enum { UNINITIALIZED_ZONE = 0 };
	zoneStorageType getEffectiveZone(
		const PathfindMovementProfile &profile, zoneStorageType zone ) const;
	zoneStorageType bfmeEffectiveTerrainZone(
		const PathfindMovementProfile &profile, zoneStorageType zone ) const;
};

extern "C" void __identifier("?rva003ED070@Pathfinder@@QAE_NPAVObject@@HHPAVLocomotorSet@@@Z")() throw(...);
class BfmeAttackQuery
{
public:
	__forceinline bool validMovement(Int layer, Int fromZone, zoneStorageType toZone, const void *extra)
	{
		union { void (*symbol)(); bool (BfmeAttackQuery::*member)(Int, Int, zoneStorageType, const void *); } call;
		call.symbol = &__identifier("?rva003ED070@Pathfinder@@QAE_NPAVObject@@HHPAVLocomotorSet@@@Z");
		return (this->*call.member)(layer, fromZone, toZone, extra);
	}
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0002f798@@YAXXZ.

class Pathfinder
{
public:
	Bool slowDoesPathExistRva003EDF90( Object *obj, const Coord3D *from, const Coord3D *to, ObjectID ignoreObject );
	Bool worldToCell( const Coord3D *worldPosition, ICoord2D *cellIndex );
	PathfindCell *getCell( PathfindLayerEnum layer, Int cellX, Int cellY );
	PathfindCell *getClippedCell( PathfindLayerEnum layer, const Coord3D *pos )
	{
		ICoord2D cell;
		worldToCell( pos, &cell );
		return getCell( layer, cell.x, cell.y );
	}
	Bool validMovementPosition( const Coord3D *position, PathfindLayerEnum layer,
		UnsignedInt acceptableSurfaces, Object *object );

private:
	unsigned char m_prefix[0x14];
	IRegion2D m_extent;
	unsigned char m_mid[0xc9c - 0x24];
	PathfindZoneManager m_zoneManager;		// +0xC9C
};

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

Bool Pathfinder::slowDoesPathExistRva003EDF90( Object *obj, const Coord3D *from, const Coord3D *to,
	ObjectID ignoreObject )
{
	if (obj->bf140() == 1)
		return true;
	AIUpdateInterface *ai = obj->getAI();
	const LocomotorSet *set = (const LocomotorSet *)ignoreObject;
	if (ai == 0 && set == 0)
		return false;
	const LocomotorSet &locoSet = set ? *set : ai->getLocomotorSet();
	if ((locoSet.getValidSurfaces() & 0xf) == 0)
		return false;

	PathfindLayerEnum destinationLayer = TheTerrainLogic->getLayerForDestination( obj, to );
	PathfindLayerEnum fromLayer = TheTerrainLogic->getLayerForDestination( obj, from );
	PathfindCell *parentCell = getClippedCell( fromLayer, from );
	PathfindCell *goalCell = getClippedCell( destinationLayer, to );
	if (goalCell->getType() == PathfindCell::CELL_CLIFF)
		return false;

	Bool doingTerrainZone = false;
	Int maxLayer = obj->getTemplate()->m_pathfindMaxLayer;
	unsigned char aircraftGoalFlag = obj->getTemplate()->m_aircraftGoalFlag;
	Bool computerControlled = obj->bfmeIsComputerControlled();
	PathfindMovementProfile profile;
	profile.acceptableSurfaces = locoSet.getValidSurfaces();
	profile.crusher = aircraftGoalFlag == 0;
	profile.terrainOnly = computerControlled;
	profile.layer = maxLayer - 1;

	Int zone1, zone2;
	zone1 = m_zoneManager.getEffectiveZone( profile, parentCell->getZone() );
	if (parentCell->getType() == PathfindCell::CELL_OBSTACLE) {
		doingTerrainZone = true;
		if (zone1 == PathfindZoneManager::UNINITIALIZED_ZONE)
			return true;
	}
	zone2 = m_zoneManager.getEffectiveZone( profile, goalCell->getZone() );
	if (goalCell->getType() == PathfindCell::CELL_OBSTACLE)
		doingTerrainZone = true;
	if (doingTerrainZone) {
		zone1 = parentCell->getZone();
		zone1 = m_zoneManager.bfmeEffectiveTerrainZone( profile, zone1 );
		zone1 = m_zoneManager.getEffectiveZone( profile, zone1 );
		zone1 = m_zoneManager.bfmeEffectiveTerrainZone( profile, zone1 );
		zone2 = goalCell->getZone();
		zone2 = m_zoneManager.bfmeEffectiveTerrainZone( profile, zone2 );
		zone2 = m_zoneManager.getEffectiveZone( profile, zone2 );
		zone2 = m_zoneManager.bfmeEffectiveTerrainZone( profile, zone2 );
	}
	if (!validMovementPosition( to, destinationLayer, locoSet.getValidSurfaces(), obj ))
		return false;
	if (zone1 == zone2)
		return true;
	return ((BfmeAttackQuery *)this)->validMovement( (Int)obj, zone1, zone2,
		(const void *)ignoreObject );
}
