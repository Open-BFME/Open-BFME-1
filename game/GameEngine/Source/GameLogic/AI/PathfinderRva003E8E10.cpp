// cl: /DNDEBUG /MD /EHsc
// Retail 0x003E8E10 (1852 bytes): Pathfinder::rva003E8E10, called through ILT
// 0x000296B8 by the approach and melee engage states. It looks for a position
// from which the unit can reach its victim: first where the unit stands, then
// next to the victim on the side the unit comes from, then in rings of cells
// around that point, on the victim's layer and on the ground. The dump row
// named no owner; `this` is the receiver of Pathfinder's own helpers. The name
// keeps the address.
// Structure from Open-BFME-2 pathfinder.cpp, Rva002F23A6::rva002F23A6.
//
// getRadiusAndCenter, worldToCell and iterateCircular3 carry their matched
// bodies here, marked noinline: retail's frame needs the compiler to see that
// none of them keeps the address of an argument.

#include "../../../Include/Common/ScalarTypes.h"

typedef unsigned int ObjectID;
#define PATHFIND_CELL_SIZE 10

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern const float g_bfmeDirectionWeight1285;
extern const float g_Rva010977E0;
extern const float g_rva01075350;
extern float g_Rva01095F98;

// class-gate: allow Coord3D the vector steps are inline members of the canonical x/y/z layout; they decide the x87 operand order here
struct Coord3D
{
	void normalize();
	void set(const Coord3D *a)
	{
		x = a->x;
		y = a->y;
		z = a->z;
	}
	void zero()
	{
		x = 0.0f;
		y = 0.0f;
		z = 0.0f;
	}
	void add(const Coord3D *a)
	{
		x += a->x;
		y += a->y;
		z += a->z;
	}
	void sub(const Coord3D *a)
	{
		x -= a->x;
		y -= a->y;
		z -= a->z;
	}
	void scale(Real f)
	{
		x *= f;
		y *= f;
		z *= f;
	}
	void scaleY(Real f) { y *= f; }
	Real lengthSqr2D() const { return x * x + y * y; }

	Real x;
	Real y;
	Real z;
};
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D
{
	ICoord2D lo, hi;
};
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	UnsignedInt u00;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	const ThingTemplate *getFinalTemplate() const
	{
		if (m_nextOverride == 0)
			return this;
		return (const ThingTemplate *)m_nextOverride->getFinalOverride();
	}
	UnsignedInt getKindOfWord(Int bit) const { return m_kindOf[bit >> 5]; }
	UnsignedInt isKindOf(Int bit) const { return getKindOfWord(bit) & (1u << (bit & 31)); }

	unsigned char u08[0xc8 - 0x08];
	UnsignedInt m_kindOf[6]; // +0xc8
	unsigned char uE0[0x408 - 0xe0];
	Real m_level; // +0x408
	unsigned char u40C[0x444 - 0x40c];
	Int u444; // +0x444
	unsigned char u448[0x4cc - 0x448];
	Bool u4CC; // +0x4cc
};

class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *t = m_template;
		return t == 0 ? t : t->getFinalTemplate();
	}
	const Coord3D *getPosition() const { return &m_position; }

	UnsignedInt u00;
	const ThingTemplate *m_template;
	unsigned char u08[0x38 - 0x08];
	Coord3D m_position; // +0x38
};

class Module;
class BehaviorModule;

class Object : public Thing
{
public:
	Int getLayer() const;
	Bool bfmeIsComputerControlled() const;
	Module *findModule(NameKeyType key) const;

	unsigned char u44[0xbc - 0x44];
	Real m_boundingCircleRadius; // +0xbc
};

// Thing::getUnitDirectionVector2D, under the name pinned for its ILT.
class Rva00005EE3ThingDirectionIlt
{
public:
	void get(Coord3D &direction) const;
};

// The melee offset step 0x003E3B20; its receiver is the Pathfinder.
struct Object003E3B20;
class VectorAdjust003E3B20
{
public:
	void adjust(Object003E3B20 *unit, Object003E3B20 *victim, class Coord3D *offset);
};

// The matched 0x001C0010 recorded its receiver under this name.
class Rva00027BC9Object
{
public:
	void getPosition(Coord3D *position);
};

class Rva00266340
{
public:
	Bool is() const;
};

BehaviorModule *rva001F8AB0(Object *object);

class Weapon
{
public:
	Bool isGoalPosWithinAttackRange(const Object *object, const Coord3D *goalPosition, const Object *victim,
	                                const Coord3D *victimPosition, float extra) const;
};

class LocomotorSet
{
public:
	unsigned char u00[0x10];
	Int m_validSurfaces;
};

class TerrainLogic
{
public:
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};
extern TerrainLogic *TheTerrainLogic;

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class CRCParameterCheck;
extern bool Glo012F0239;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *check, const char *format, ...);

class PathfindCell
{
public:
	UnsignedShort getZone() const { return m_zone; }
	UnsignedInt getType() const { return m_type; }

	void *m_info;
	Int u04;
	UnsignedShort m_zone;
	UnsignedShort m_unmodelled0A;
	UnsignedInt m_type : 3;
	UnsignedInt m_unmodelledBits : 29;
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int cellX, Int cellY);

private:
	unsigned char m_body[0x44];
};

struct PathfindMovementProfile
{
	Int acceptableSurfaces;
	Bool crusher;
	Bool terrainOnly;
	Int layer;
};

class PathfindZoneManager
{
public:
	UnsignedShort getEffectiveZone(const PathfindMovementProfile &profile, UnsignedShort zone) const;
	UnsignedShort bfmeEffectiveTerrainZone(const PathfindMovementProfile &profile, UnsignedShort zone) const;
};

class Pathfinder;

// The record iterateCircular3 hands to its cell test (0x003DEAB0). The
// constructor is retail 0x003D5670; retail inlines the first use.
class Rva003DEAB0Struct
{
public:
	Rva003DEAB0Struct(Pathfinder *pathfinder, const PathfindMovementProfile *profile, Object *target,
	                  Object *victim, const Weapon *weapon, Int radius, Bool centerInCell,
	                  Bool startingInObstacle, UnsignedInt fromZone, PathfindLayerEnum layer,
	                  Coord3D *destination, Bool retryOnTargetLayer)
	{
		m_pathfinder = pathfinder;
		m_profile = profile;
		m_fromZone = fromZone;
		m_centerInCell = centerInCell;
		m_layer = layer;
		m_candidatePosition.x = destination->x;
		m_candidatePosition.y = destination->y;
		m_candidatePosition.z = destination->z;
		m_startingInObstacle = startingInObstacle;
		m_weapon = weapon;
		m_target = target;
		m_victim = victim;
		m_radius = radius;
		m_destination = destination;
		m_retryOnTargetLayer = retryOnTargetLayer;
	}
	Bool checkCell(Int cellX, Int cellY);
	__forceinline Bool checkCellCopy(ICoord2D cell)
	{
		typedef Bool (Rva003DEAB0Struct::*CellCopyCheck)(ICoord2D);
		return (this->*reinterpret_cast<CellCopyCheck>(&Rva003DEAB0Struct::checkCell))(cell);
	}

	Pathfinder *m_pathfinder;
	const PathfindMovementProfile *m_profile;
	UnsignedInt m_fromZone;
	Bool m_centerInCell;
	Int m_layer;
	Coord3D m_candidatePosition;
	Bool m_startingInObstacle;
	const Weapon *m_weapon;
	Object *m_target;
	Object *m_victim;
	Int m_radius;
	Coord3D *m_destination;
	Bool m_retryOnTargetLayer;
};

// The same record under the name of its matched constructor, 0x003D5670. Retail
// calls it for the second search.
class BfmeTripleRC;
class Gen_003D5670
{
public:
	Gen_003D5670(Int pathfinder, Int profile, Int target, Int victim, Int weapon, Int radius,
	             UnsignedByte centerInCell, UnsignedByte startingInObstacle, Int fromZone, Int layer,
	             BfmeTripleRC *destination, UnsignedByte retryOnTargetLayer);

private:
	Int m_fields[15];
};

class Pathfinder
{
public:
	Bool rva003E8E10(Object *unit, const Weapon *weapon, const LocomotorSet *locomotorSet, Coord3D *dest,
	                 Object *victim);
	Bool rva003E5E40(Object *object);
	Bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);
	Bool iterateCircular3(const ICoord2D *searchCenterCell, Int maxCells, ICoord2D *foundCell,
	                      void *callbackData, Int iterationsAfterHit);
	Bool rva003DF580(Object *object, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius,
	                 Bool centerInCell, void **blocker, Int flag);

protected:
	void getRadiusAndCenter(const Object *object, Int &radius, Bool &centerInCell);

private:
	// The matched wrapper 0x003E6E90, inlined.
	Bool isCellFree(Object *object, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius,
	                Bool centerInCell)
	{
		void *blocker;
		if (!rva003DF580(object, cellX, cellY, layer, radius, centerInCell, &blocker, 0))
			return false;
		return blocker == 0;
	}
	PathfindCell *getCell(PathfindLayerEnum layer, Int cellX, Int cellY)
	{
		if (cellX >= m_extent.lo.x && cellX <= m_extent.hi.x && cellY >= m_extent.lo.y &&
		    cellY <= m_extent.hi.y)
		{
			if (layer > 1 && layer <= 15)
			{
				PathfindCell *cell = m_layers[layer].getCell(cellX, cellY);
				if (cell)
					return cell;
			}
			return &m_map[cellX][cellY];
		}
		return 0;
	}
	PathfindCell *getCell(PathfindLayerEnum layer, const Coord3D *position)
	{
		ICoord2D cell;
		worldToCell(position, &cell);
		return getCell(layer, cell.x, cell.y);
	}

	unsigned char m_prefix[0x10];
	PathfindCell **m_map; // +0x010
	IRegion2D m_extent;   // +0x014
	unsigned char m_mid[0x85c - 0x24];
	PathfindLayer m_layers[16];        // +0x85c
	PathfindZoneManager m_zoneManager; // +0xc9c
};

// Retail rounds the floored value with fld/fistp, as the matched owner does.
static __forceinline Int worldToCellFloor(Real f)
{
	Real floored = (Real)floor((double)f);
	Int i;
	__asm {
		fld [floored]
		fistp [i]
	}
	return i;
}

// Retail 0x003DEE30; logic of PathfindGetRadiusAndCenterE30.cpp.
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter(const Object *object, Int &radius,
                                                                Bool &centerInCell)
{
	Real diameter;
	Int maxRadius = 2;
	const ThingTemplate *t1 = object->getTemplate();
	if (t1->isKindOf(10))
	{
		maxRadius = 4;
	}
	else
	{
		const ThingTemplate *t2 = object->getTemplate();
		if (t2->isKindOf(108))
		{
			maxRadius = 4;
		}
	}

	diameter = object->m_boundingCircleRadius * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < g_Rva010977E0)
	{
		diameter = 20.0f;
	}

	if (object->getTemplate()->m_level > g_rva01075350)
	{
		diameter = object->getTemplate()->m_level;
	}

	radius = worldToCellFloor(diameter / 10.0f + g_Rva01095F98);
	centerInCell = false;
	if (radius == 0)
		radius++;
	if (radius & 1)
	{
		centerInCell = true;
	}
	radius /= 2;
	if (radius > maxRadius)
	{
		radius = maxRadius;
		centerInCell = true;
	}
}

// Retail 0x003D7EC0; logic of PathfinderRva003D84A0.cpp.
inline __declspec(noinline) Bool Pathfinder::worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex)
{
	cellIndex->x = worldToCellFloor(worldPosition->x / PATHFIND_CELL_SIZE);
	cellIndex->y = worldToCellFloor(worldPosition->y / PATHFIND_CELL_SIZE);
	Bool overflow = false;
	if (cellIndex->x < m_extent.lo.x)
	{
		overflow = true;
		cellIndex->x = m_extent.lo.x;
	}
	if (cellIndex->y < m_extent.lo.y)
	{
		overflow = true;
		cellIndex->y = m_extent.lo.y;
	}
	if (cellIndex->x > m_extent.hi.x)
	{
		overflow = true;
		cellIndex->x = m_extent.hi.x;
	}
	if (cellIndex->y > m_extent.hi.y)
	{
		overflow = true;
		cellIndex->y = m_extent.hi.y;
	}
	return overflow;
}

// Retail 0x003E29F0; logic of PathfinderIterateCircular3.cpp.
inline __declspec(noinline) Bool Pathfinder::iterateCircular3(const ICoord2D *searchCenterCell, Int maxCells,
                                                              ICoord2D *foundCell, void *callbackData,
                                                              Int iterationsAfterHit)
{
	Bool found = false;
	Real best = 0.0f;
	Int remaining = 10000;

	if (Glo012F0239 && TheCRCParameterCheck)
	{
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
		                           "\t\tIterateCircular3 called with center=%d,%d, maxCells=%d",
		                           searchCenterCell->x, searchCenterCell->y, maxCells);
	}

	Rva003DEAB0Struct *info = (Rva003DEAB0Struct *)callbackData;
	if (info->checkCellCopy(*searchCenterCell))
	{
		foundCell->x = searchCenterCell->x;
		foundCell->y = searchCenterCell->y;
		Real dx = (Real)(searchCenterCell->x * 10) - info->m_target->getPosition()->x;
		Real dy = (Real)(searchCenterCell->y * 10) - info->m_target->getPosition()->y;
		found = true;
		best = dx * dx + dy * dy;
		remaining = iterationsAfterHit;
	}

	Int x = 0;
	Int y = 0;
	for (Int side = 1; maxCells > 0; side += 2)
	{
		if (--remaining <= 0)
			return found;
		maxCells -= 4 * side + 2;

		for (Int i = 0; i < side; ++i)
		{
			Int cellX = searchCenterCell->x;
			++x;
			cellX += x;
			Real dx = (Real)(cellX * 10) - info->m_target->getPosition()->x;
			Real dy = (Real)((searchCenterCell->y + y) * 10) - info->m_target->getPosition()->y;
			Real distance = dx * dx + dy * dy;
			if ((!found || !(distance >= best)) && info->checkCell(cellX, searchCenterCell->y + y))
			{
				foundCell->x = searchCenterCell->x + x;
				foundCell->y = searchCenterCell->y + y;
				found = true;
				best = distance;
				remaining = iterationsAfterHit;
			}
		}

		for (Int j = 0; j < side; ++j)
		{
			++y;
			Real dx = (Real)((searchCenterCell->x + x) * 10) - info->m_target->getPosition()->x;
			Real dy = (Real)((searchCenterCell->y + y) * 10) - info->m_target->getPosition()->y;
			Real distance = dx * dx + dy * dy;
			if ((!found || !(distance >= best)) &&
			    info->checkCell(searchCenterCell->x + x, searchCenterCell->y + y))
			{
				foundCell->x = searchCenterCell->x + x;
				foundCell->y = searchCenterCell->y + y;
				found = true;
				best = distance;
				remaining = iterationsAfterHit;
			}
		}

		for (Int k = 0; k <= side; ++k)
		{
			--x;
			Real dx = (Real)((searchCenterCell->x + x) * 10) - info->m_target->getPosition()->x;
			Real dy = (Real)((searchCenterCell->y + y) * 10) - info->m_target->getPosition()->y;
			Real distance = dx * dx + dy * dy;
			if ((!found || !(distance >= best)) &&
			    info->checkCell(searchCenterCell->x + x, searchCenterCell->y + y))
			{
				foundCell->x = searchCenterCell->x + x;
				foundCell->y = searchCenterCell->y + y;
				found = true;
				best = distance;
				remaining = iterationsAfterHit;
			}
		}

		for (Int n = 0; n <= side; ++n)
		{
			--y;
			Real dx = (Real)((searchCenterCell->x + x) * 10) - info->m_target->getPosition()->x;
			Real dy = (Real)((searchCenterCell->y + y) * 10) - info->m_target->getPosition()->y;
			Real distance = dx * dx + dy * dy;
			if ((!found || !(distance >= best)) &&
			    info->checkCell(searchCenterCell->x + x, searchCenterCell->y + y))
			{
				foundCell->x = searchCenterCell->x + x;
				foundCell->y = searchCenterCell->y + y;
				found = true;
				best = distance;
				remaining = iterationsAfterHit;
			}
		}
	}

	return found;
}

// The KindOf bits read here, by index in the 192-bit mask.
enum
{
	KINDOF_BIT_7 = 7,
	KINDOF_BIT_59 = 59,
	KINDOF_BIT_92 = 92,
	KINDOF_BIT_149 = 149
};

Bool Pathfinder::rva003E8E10(Object *unit, const Weapon *weapon, const LocomotorSet *locomotorSet,
                             Coord3D *dest, Object *victim)
{
	if (weapon->isGoalPosWithinAttackRange(unit, unit->getPosition(), victim, victim->getPosition(), 0.0f) &&
	    rva003E5E40(unit))
	{
		*dest = *unit->getPosition();
		return true;
	}

	Int radius;
	Bool center;
	getRadiusAndCenter(unit, radius, center);
	Coord3D start;
	start.set(unit->getPosition());
	Coord3D direction;
	((const Rva00005EE3ThingDirectionIlt *)unit)->get(direction);
	direction.x *= 10.0f;
	direction.scaleY(10.0f);
	start.add(&direction);
	Coord3D delta;
	delta.set(&start);
	delta.sub(dest);
	delta.z = 0.0f;
	delta.normalize();
	delta.scale(10.0f);

	if ((victim->getTemplate()->isKindOf(KINDOF_BIT_7) || victim->getTemplate()->isKindOf(KINDOF_BIT_59)) &&
	    !victim->getTemplate()->isKindOf(KINDOF_BIT_149))
		((VectorAdjust003E3B20 *)this)->adjust((Object003E3B20 *)unit, (Object003E3B20 *)victim, &delta);

	for (Int attempt = 0; attempt < 2; ++attempt)
	{
		((Rva00027BC9Object *)victim)->getPosition(dest);
		if (victim->getTemplate()->isKindOf(KINDOF_BIT_149))
			delta.zero();
		dest->add(&delta);
		if (!center)
		{
			dest->x += 5.0f;
			dest->y += 5.0f;
		}
		ICoord2D cell;
		if (worldToCell(dest, &cell))
			return false;
		PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(unit, dest);
		PathfindCell *destCell = getCell(layer, cell.x, cell.y);
		ICoord2D startCell;
		worldToCell(&start, &startCell);
		PathfindCell *originCell = getCell((PathfindLayerEnum)unit->getLayer(), &start);
		if (!originCell)
			return false;
		if (victim->getTemplate()->isKindOf(KINDOF_BIT_59) &&
		    !victim->getTemplate()->isKindOf(KINDOF_BIT_149))
			layer = (PathfindLayerEnum)1;

		Int layer444 = unit->getTemplate()->u444;
		Bool bool4CC = unit->getTemplate()->u4CC;
		Bool computer = unit->bfmeIsComputerControlled();
		PathfindMovementProfile profile;
		profile.acceptableSurfaces = locomotorSet->m_validSurfaces;
		profile.crusher = !bool4CC;
		profile.terrainOnly = computer;
		profile.layer = layer444 - 1;

		UnsignedInt zone = m_zoneManager.getEffectiveZone(profile, originCell->getZone());
		Bool startingInObstacle = false;
		if (originCell->getType() == 4)
		{
			startingInObstacle = true;
			zone = m_zoneManager.bfmeEffectiveTerrainZone(profile, zone);
			zone = m_zoneManager.getEffectiveZone(profile, zone);
		}
		UnsignedInt destZone = m_zoneManager.getEffectiveZone(profile, destCell->getZone());
		if (zone == destZone && isCellFree(unit, cell.x, cell.y, layer, radius, center) &&
		    weapon->isGoalPosWithinAttackRange(unit, unit->getPosition(), victim, dest, 0.0f))
			return true;

		Bool deployed = false;
		if (victim->getTemplate()->isKindOf(KINDOF_BIT_92))
		{
			BehaviorModule *portal = rva001F8AB0(victim);
			static NameKeyType key_Deploy = TheNameKeyGenerator->nameToKey("SiegeDeploySpecialPower");
			Module *power = victim->findModule(key_Deploy);
			if (portal && power && ((Rva00266340 *)power)->is())
				deployed = true;
		}

		ICoord2D foundCell;
		Rva003DEAB0Struct info(this, &profile, unit, victim, weapon, radius, center, startingInObstacle, zone,
		                       layer, dest, deployed);
		if (iterateCircular3(&cell, 50, &foundCell, &info, 1))
			return true;
		if (victim->getTemplate()->isKindOf(KINDOF_BIT_149) && layer != 1)
		{
			if (iterateCircular3(&cell, 100, &foundCell,
			                     &Gen_003D5670((Int)this, (Int)&profile, (Int)unit, (Int)victim, (Int)weapon,
			                                   radius, center, startingInObstacle, zone, 1,
			                                   (BfmeTripleRC *)dest, deployed),
			                     1))
				return true;
		}

		if (delta.lengthSqr2D() > 1.0f)
			delta.zero();
		else
			break;
	}
	return false;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?rva003DF580@Pathfinder@@QAE_NPAVObject@@HHW4PathfindLayerEnum@@H_NPAPAXH@Z=?rva003DF580@Pathfinder@@QAE_NPBVObject@@HHW4PathfindLayerEnum@@H_NPAH2@Z")
#pragma comment(linker, "/alternatename:?adjust@VectorAdjust003E3B20@@QAEXPAUObject003E3B20@@0PAUCoord3D@@@Z=?adjust@VectorAdjust003E3B20@@QAEXPAUObject003E3B20@@0PAVCoord3D@@@Z")
#pragma comment(linker, "/alternatename:?get@Rva00005EE3ThingDirectionIlt@@QBEXAAUCoord3D@@@Z=?getUnitDirectionVector2D@Thing@@QBEXAAUCoord3D@@@Z")
