// ?iterateCellsAlongLine@Pathfinder@@QAEHABUICoord2D@@0W4PathfindLayerEnum@@PAURva003E3650Struct@@@Z
// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB 
// stlport
// ?iterateCellsAlongLine@Pathfinder@@QAEHABUICoord2D@@0W4PathfindLayerEnum@@PAURva003E3650Struct@@@Z
// Retail 0x003E3650: cell-space Bresenham walk with the BFME obstacle
// predicate. Evidence: identity_evidence/003e3650-visible-lookup.md.
// The real noinline GameLogic lookup exposes its read-only effects and fixes
// the bank's EBX/EBP mirror. Object uses the shared BFME layout header.
//
// ?rva003ECC70@Pathfinder@@QAE_NPBVPathNode@@PAV2@HPAUCoord3D@@22@Z
// Retail 0x003ECC70 (640 bytes): Zero Hour's segmentIntersectsTallBuilding, the
// detour around a tall building between two path nodes. It is in this unit
// because the walk's visible body tells the compiler that info does not escape,
// which decides the registers. The static radial offset helper at 0x003D60E0
// has no other caller, and only a static function gets its register convention.

#include "../../../Include/Common/ScalarTypes.h"
typedef int ObjectID;

extern "C" int __cdecl abs( Int n );
extern "C" double __cdecl sqrt( double x );
#pragma intrinsic(abs, sqrt)

#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"

// class-gate: allow Coord3D the inline member-wise copy constructor decides the frame of both detour functions
struct Coord3D
{
	Real x, y, z;
	Coord3D() {}
	Coord3D(const Coord3D &o) : x(o.x), y(o.y), z(o.z) {}
};
#define BFME_HAVE_COORD3D

// Zero Hour's Coord2D arithmetic, inlined by retail.
struct Vector2D : public Coord2D
{
	Real length() const { return (Real)sqrt(x * x + y * y); }
	void normalize()
	{
		Real len = length();
		if (len != 0.0f)
		{
			Real inv = 1.0f / len;
			x *= inv;
			y *= inv;
		}
	}
};

struct IRegion2D
{
	ICoord2D lo;
	ICoord2D hi;
};

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"





class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_unmodelled_008[0xc0];
	// Third word at +0xD0 is tested below; full mask starts at +0xC8.
	unsigned int m_kindOf[6];
};

#define OBJECT_TU_MEMBERS \
	const Coord3D *getPosition() const { return (const Coord3D *)&m_cachedPos; } \
	Real getBoundingCircleRadius() const { return *(const Real *)&m_geometryInfo[4]; } // +0xBC
#include "../Object/object.h"

#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../Common/Thing/GameLogicObjectLookup.h"

extern GameLogic *TheGameLogic; // GameLogic.cpp, VA 012F0898

class PathfindCellInfo
{
public:
	unsigned char m_unmodelled_000[0x20];
	ObjectID m_obstacleID;
};

class PathfindCell
{
public:
	PathfindCellInfo *m_info;
	Int m_unmodelled_004;
	Int m_unmodelled_008;
	unsigned int m_packed;

	Int getRawType() const { return m_packed & 0x7; }
	ObjectID getObstacleID() const;
};

inline ObjectID PathfindCell::getObstacleID() const
{
	PathfindCellInfo *info = m_info;
	if (info != 0)
		return info->m_obstacleID;
	return 0;
}

class PathfindLayer
{
public:
	PathfindCell *getCell( Int x, Int y );

private:
	unsigned char m_unmodelled_000[0x44];
};

struct Rva003E3650Struct
{
	Object *m_found;
	ObjectID m_ignoreID;
};

static ThingTemplate *resolveObstacleTemplate( Object *object )
{
	ThingTemplate *thing = object->m_template;
	if (thing == 0)
		return 0;
	if (thing->m_nextOverride == 0)
		return (ThingTemplate *)thing;
	return (ThingTemplate *)thing->m_nextOverride->getFinalOverride();
}

// This inline view has no retail body under that name.
#define setPosition setPosition_LocalView
class PathNode
{
public:
	const Coord3D *getPosition() const { return &m_pos; }
	void setPosition(const Coord3D *pos) { m_pos = *pos; }

private:
	unsigned char m_beforePosition[0x0c];
	Coord3D m_pos; // +0x0C
};

class Pathfinder
{
public:
	Bool worldToCell( const Coord3D *pos, ICoord2D *cell );
	Bool rva003ECC70( const PathNode *curNode, PathNode *nextNode, ObjectID ignoreBuilding,
		Coord3D *insertPos1, Coord3D *insertPos2, Coord3D *insertPos3 );
	Int iterateCellsAlongLine( const ICoord2D &start, const ICoord2D &end,
		PathfindLayerEnum layer, Rva003E3650Struct *info );
	Int iterateCellsAlongLine( const Coord3D &start, const Coord3D &end,
		PathfindLayerEnum layer, Rva003E3650Struct *info );
	PathfindCell *getCell( PathfindLayerEnum layer, Int x, Int y );

private:
	unsigned char m_unmodelled_000[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	unsigned char m_unmodelled_024[0x85c - 0x24];
	PathfindLayer m_layers[16];
};

// World-space form, 0x003E7F20 out of line.
inline Int Pathfinder::iterateCellsAlongLine( const Coord3D &start,
	const Coord3D &end, PathfindLayerEnum layer, Rva003E3650Struct *info )
{
	ICoord2D startCell, endCell;
	worldToCell( &start, &startCell );
	worldToCell( &end, &endCell );
	return iterateCellsAlongLine( startCell, endCell, layer, info );
}

inline PathfindCell *Pathfinder::getCell( PathfindLayerEnum layer,
	Int x, Int y )
{
	if (x >= m_extent.lo.x && x <= m_extent.hi.x &&
		y >= m_extent.lo.y && y <= m_extent.hi.y)
	{
		if (layer > 1 && layer <= 15)
		{
			PathfindCell *cell = m_layers[layer].getCell( x, y );
			if (cell)
				return cell;
		}
		return &m_map[x][y];
	}
	return 0;
}

// ?iterateCellsAlongLine@Pathfinder@@QAEHABUICoord2D@@0W4PathfindLayerEnum@@PAURva003E3650Struct@@@Z
Int Pathfinder::iterateCellsAlongLine( const ICoord2D &start,
	const ICoord2D &end, PathfindLayerEnum layer,
	Rva003E3650Struct *info )
{
	Int delta_x = abs( end.x - start.x );
	Int delta_y = abs( end.y - start.y );

	Int xinc2, yinc1, xinc1, numpixels, numadd, den;
	Int yinc2, num;

	if (delta_x >= delta_y)
	{
		numpixels = delta_x + 1;
		num = 2 * delta_y - delta_x;
		numadd = delta_y << 1;
		den = 2 * (delta_y - delta_x);
		xinc2 = 1;
		yinc2 = 0;
		yinc1 = 1;
		xinc1 = 1;
	}
	else
	{
		numpixels = delta_y + 1;
		num = 2 * delta_x - delta_y;
		numadd = delta_x << 1;
		den = 2 * (delta_x - delta_y);
		yinc2 = 1;
		xinc2 = 0;
		yinc1 = 1;
		xinc1 = 1;
	}

	if (start.x > end.x)
	{
		xinc2 = -xinc2;
		xinc1 = -1;
	}
	if (start.y > end.y)
	{
		yinc2 = -yinc2;
		yinc1 = -1;
	}

	Int x = start.x;
	Int y = start.y;
	for (Int curpixel = 0; curpixel < numpixels; curpixel++)
	{
		PathfindCell *cell = getCell( layer, x, y );
		if (cell == 0)
			return 0;

		if (cell->getRawType() == 4)
		{
			Object *object = TheGameLogic->findObjectByID(
				cell->getObstacleID());
			if (object)
			{
				ThingTemplate *objectTemplate = resolveObstacleTemplate( object );
				if (objectTemplate->m_kindOf[2] & 2)
				{
					if (object->m_id != info->m_ignoreID)
					{
						info->m_found = object;
						return 1;
					}
				}
			}
		}

		if (num < 0)
		{
			num += numadd;
			x += xinc2;
			y += yinc2;
		}
		else
		{
			num += den;
			x += xinc1;
			y += yinc1;
		}
	}

	return 0;
}

// Zero Hour's computeNormalRadialOffset: the point beside obj, on the side the
// segment from..to already passes, radius away from its centre.
// ?rva003d60e0RadialOffset@@YAXABUCoord3D@@AAU1@0PAVObject@@M@Z
static void rva003d60e0RadialOffset(const Coord3D &from, Coord3D &insert, const Coord3D &to, Object *obj, Real radius)
{
	Real dx = to.x - from.x;
	Real dy = to.y - from.y;
	Coord3D objPos = *obj->getPosition();
	Real objDx = objPos.x - from.x;
	Real objDy = objPos.y - from.y;
	Real cross = dx * objDy - dy * objDx;
	Vector2D normal;
	if (cross > 0.0f)
	{
		normal.x = dy;
		normal.y = -dx;
	}
	else
	{
		normal.x = -dy;
		normal.y = dx;
	}
	normal.normalize();
	insert = *obj->getPosition();
	insert.x += normal.x * radius;
	insert.y += normal.y * radius;
}

// If the straight line between two nodes meets a tall building, either moves the
// next node or the start out of its radius, or returns the three detour points.
// ?rva003ECC70@Pathfinder@@QAE_NPBVPathNode@@PAV2@HPAUCoord3D@@22@Z
// Select-any COMDAT: PathfinderAircraftPath003EDC50.cpp needs a visible inline copy.
inline __declspec(noinline) Bool Pathfinder::rva003ECC70(const PathNode *curNode, PathNode *nextNode, ObjectID ignoreBuilding,
	Coord3D *insertPos1, Coord3D *insertPos2, Coord3D *insertPos3)
{
	Rva003E3650Struct info;
	info.m_found = 0;
	info.m_ignoreID = ignoreBuilding;
	Coord3D fromPos = *curNode->getPosition();
	Coord3D toPos = *nextNode->getPosition();

	for (Int i = 0; i < 2; ++i)
	{
		Int ret = iterateCellsAlongLine(fromPos, toPos, (PathfindLayerEnum)1, &info);
		if (ret != 0 && info.m_found)
		{
			Coord3D bldgPos = *info.m_found->getPosition();
			Real radius = info.m_found->getBoundingCircleRadius() + 20.0f;
			Vector2D delta;
			delta.x = toPos.x - bldgPos.x;
			delta.y = toPos.y - bldgPos.y;
			if (delta.length() <= radius * 0.98)
			{
				if (delta.length() < 0.1)
					delta.x = 1.0f;
				delta.normalize();
				delta.x *= radius;
				delta.y *= radius;
				toPos.x = bldgPos.x + delta.x;
				toPos.y = bldgPos.y + delta.y;
				nextNode->setPosition(&toPos);
				continue;
			}
			delta.x = fromPos.x - bldgPos.x;
			delta.y = fromPos.y - bldgPos.y;
			if (delta.length() <= radius * 0.98)
			{
				if (delta.length() < 0.1)
					delta.x = 1.0f;
				delta.normalize();
				delta.x *= radius;
				delta.y *= radius;
				fromPos.x = bldgPos.x + delta.x;
				fromPos.y = bldgPos.y + delta.y;
			}
			rva003d60e0RadialOffset(fromPos, *insertPos2, toPos, info.m_found, radius);
			rva003d60e0RadialOffset(fromPos, *insertPos1, *insertPos2, info.m_found, radius);
			rva003d60e0RadialOffset(*insertPos2, *insertPos3, toPos, info.m_found, radius);
			return true;
		}
	}
	return false;
}

// ?forceRva003ECC70@@YAPAXXZ absent-from-retail
void *forceRva003ECC70()
{
	Bool (Pathfinder::*function)(const PathNode *, PathNode *, ObjectID,
		Coord3D *, Coord3D *, Coord3D *) = &Pathfinder::rva003ECC70;
	return *(void **)&function;
}
