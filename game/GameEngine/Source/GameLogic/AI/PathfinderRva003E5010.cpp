// cl: /DNDEBUG /MD
//
// Retail 0x003E5010: Pathfinder::rva003E5010, an address-named destination
// search.  A matched caller (0x0024E310) proves the four arguments and the
// Pathfinder owner; no string, vtable slot or caller names the method.
//
// It finds the cell under the target object, snaps the requested destination to
// its cell and scans it with the 0x003D86E0 work record.  When that fails (or
// the object has a non-zero average) it walks from the destination towards the
// target in 1/32 steps, scans each new cell, records how far it had to move in
// the object's eight-entry history, blends the result by average/128 and stores
// the terrain height.  When nothing fits it records 0x80 and adjusts the
// destination to the target's own cell.
//
// getRadiusAndCenter carries its matched body here, marked noinline: retail's
// frame reuses the dead radius slot, which needs the compiler to see that the
// address does not escape.  The target cell and the step state sit in one local
// record; retail places them after the last scanned cell in that order.

#include "../../../Include/Common/ScalarTypes.h"

typedef unsigned int ObjectID;

const ObjectID INVALID_ID = 0;

#define PATHFIND_CELL_SIZE 10
#define PATHFIND_CELL_SIZE_F 10.0f

extern "C" __declspec(dllimport) double __cdecl floor( double );

// The matched bodies round with fld/fistp; a C++ conversion of the already
// floored value computes the same result, and only the bodies' side effects
// matter to this TU.
#define REAL_TO_INT_FLOOR(x) ((Int)floor((double)(x)))

extern const float g_bfmeDirectionWeight1285;
extern const float g_Rva010977E0;
extern const float g_Va010EEB2C;	// 1/32, the step along the way to the target
extern const float g_rva01075350;
extern float g_Rva01095F98;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"
static __forceinline void copyCoord3D(Coord3D &point, const Coord3D *other)
{ point.x=other->x; point.y=other->y; point.z=other->z; }

#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D { ICoord2D lo, hi; };

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride( void );

	BfmeOverridable *getFinalOverride( void )
	{
		if (m_override == 0) return this;
		return m_override->friend_getFinalOverride();
	}

	void *m_vtable;
	BfmeOverridable *m_override;
	unsigned char m_pad08[0xc8 - 0x08];
	Int m_flagsC8;
	unsigned char m_padCC[0xd4 - 0xcc];
	Int m_flagsD4;
	unsigned char m_padD8[0x408 - 0xd8];
	Real m_level;
	unsigned char m_pad40c[0x444 - 0x40c];
	Int m_offset444;
	unsigned char m_pad448[0x4cc - 0x448];
	unsigned char m_offset4cc;
};

// Eight-entry ring of how far past destination searches had to move.
struct AdjustHistory
{
	__forceinline void add( unsigned char sample )
	{
		m_samples[m_index] = sample;
		if (++m_index == 8) m_index = 0;
	}

	unsigned char m_samples[8];
	Int m_index;
};

class AIUpdateInterface
{
public:
	unsigned char m_pad000[0x1b8];
	unsigned int m_validSurfaces;		// +0x1b8
};

class Object
{
public:
	BfmeOverridable *getTemplate( void ) const { return m_template; }
	const Coord3D *getPosition( void ) const { return &m_position; }
	ObjectID getID( void ) const { return m_id; }
	Bool bfmeIsComputerControlled( void ) const;
	Int getLayer( void ) const;

	void *m_vtable;					// +0x00
	BfmeOverridable *m_template;		// +0x04
	unsigned char u00[0x38 - 0x08];
	Coord3D m_position;					// +0x38
	unsigned char u44[0x74 - 0x44];
	ObjectID m_id;						// +0x74
	unsigned char m_pad78[0xbc - 0x78];
	Real m_boundingCircleRadius;		// +0xbc
	unsigned char m_padc0[0x204 - 0xc0];
	AIUpdateInterface *m_ai;			// +0x204
	unsigned char m_pad208[0x390 - 0x208];
	AdjustHistory m_adjustHistory;		// +0x390
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class TerrainLogic
{
public:
	virtual void slot00( void ); virtual void slot04( void ); virtual void slot08( void ); virtual void slot0c( void );
	virtual void slot10( void ); virtual void slot14( void ); virtual void slot18( void );
	virtual Real getLayerHeight( Real x, Real y, PathfindLayerEnum layer, Coord3D *normal, Bool clip );
	PathfindLayerEnum getLayerForDestination( Object *object, const Coord3D *position );
};

extern TerrainLogic *TheTerrainLogic;

class PathfindCell;
class Pathfinder
{
public:
	void rva003E5010( Object *source, Coord3D *destination, Object *target, Bool unused );

protected:
	void getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell );

private:
	unsigned char m_prefix[0x844];
	Int m_ignoreObstacleID;				// +0x844
};

class Rva003D86E0Scanner
{
public:
	char scan( Int cellX, Int cellY );

	Pathfinder *m_pathfinder;
	void *m_stepState;
	Int m_resultCellX, m_resultCellY;
	PathfindLayerEnum m_scanLayer;
	Int m_requestedLayer;
	Int m_cachedCellX, m_cachedCellY;
	Int m_lowerCellOffset, m_upperCellOffset;
};

struct Rva003E5010State
{
	unsigned int m_validSurfaces;
	Bool m_offset04;
	Bool m_offset05;
	Int m_offset08;
};

class Rva003E5010Calls {};
template<class F> static __forceinline F rva003E5010Call( void (*raw)() )
{
	union { void (*raw)(); F typed; } call;
	call.raw = raw;
	return call.typed;
}
extern void j_00049c56();
extern void j_00047703();
extern void j_000411d2();
#define CALL(T, p, j) (((Rva003E5010Calls *)(p))->*rva003E5010Call<T>(j))
typedef PathfindCell *(Rva003E5010Calls::*ObjectCellCall)( Object *, ICoord2D * );
typedef Int (Rva003E5010Calls::*AverageCall)();
typedef void (Rva003E5010Calls::*AdjustCall)( Int, Int, Bool, Coord3D *, Int );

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
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell )
{
	Real diameter;
	Int maxRadius = 2;
	BfmeOverridable *t1 = object->getTemplate();
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		BfmeOverridable *t2 = object->getTemplate();
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = object->m_boundingCircleRadius * 2.0f;
	if (diameter > g_bfmeDirectionWeight1285 && diameter < g_Rva010977E0) {
		diameter = 20.0f;
	}

	if ((object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level > g_rva01075350) {
		diameter = (object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level;
	}

	radius = worldToCellFloor( diameter / 10.0f + g_Rva01095F98 );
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

static __forceinline BfmeOverridable *finalTemplate( Object *object )
{
	BfmeOverridable *t = object->m_template;
	if (t && t->m_override) return t->m_override->friend_getFinalOverride();
	return t;
}

// The cell of one world coordinate; objects that do not centre in a cell are
// rounded to the nearest cell corner.
#define CELL_OF(centered, v) \
	((centered) ? worldToCellFloor((v)*0.1f) : worldToCellFloor((v)*0.1f + 0.5f))

void Pathfinder::rva003E5010( Object *source, Coord3D *destination, Object *target, Bool )
{
	struct
	{
		ICoord2D targetCell;
		Rva003E5010State state;
	} work;

	m_ignoreObstacleID = 0;
	if (!CALL(ObjectCellCall, this, j_00049c56)(target, &work.targetCell))
		return;

	Int radius;
	Bool center;
	getRadiusAndCenter(source, radius, center);

	Int maxLayer = finalTemplate(source)->m_offset444;
	unsigned char flag4cc = finalTemplate(source)->m_offset4cc;
	unsigned int surfaces = source->m_ai->m_validSurfaces;
	Bool isComputer = source->bfmeIsComputerControlled();
	work.state.m_validSurfaces = surfaces;
	work.state.m_offset04 = flag4cc == 0;
	work.state.m_offset05 = isComputer;
	work.state.m_offset08 = maxLayer - 1;

	Int cellX, cellY;
	{
		// Retail reads the flag once into BL here and reloads it everywhere else.
		Bool centered = *(volatile Bool *)&center;
		cellX = CELL_OF(centered, destination->x);
		cellY = CELL_OF(centered, destination->y);
	}

	Int average = CALL(AverageCall, source, j_00047703)();
	Int targetLayer = target->getLayer();

	Rva003D86E0Scanner scanner;
	scanner.m_pathfinder = this;
	scanner.m_stepState = &work.state;
	scanner.m_scanLayer = (PathfindLayerEnum)source->getLayer();
	scanner.m_requestedLayer = targetLayer;
	scanner.m_cachedCellX = work.targetCell.x;
	scanner.m_cachedCellY = work.targetCell.y;
	scanner.m_lowerCellOffset = radius;
	scanner.m_upperCellOffset = radius + (center != 0);
	if (average == 0 && scanner.scan(cellX, cellY))
		return;

	ICoord2D last;
	last.x = last.y = -1;
	Real t;
	for (t = 0.0f; t <= 1.0f; t += g_Va010EEB2C)
	{
		Real x = (1.0f - t) * destination->x + t * target->m_position.x;
		Real y = (1.0f - t) * destination->y + t * target->m_position.y;
		Int stepX = CELL_OF(center, x);
		Int stepY = CELL_OF(center, y);
		if (stepX != last.x || stepY != last.y)
		{
			last.x = stepX;
			last.y = stepY;
			if (scanner.scan(stepX, stepY))
			{
				destination->x = x;
				destination->y = y;
				source->m_adjustHistory.add((unsigned char)(Int)(t * 128.0f));

				t = average * (1.0f/128.0f);
				x = (1.0f - t) * destination->x + t * target->m_position.x;
				y = (1.0f - t) * destination->y + t * target->m_position.y;
				stepX = CELL_OF(center, x);
				stepY = CELL_OF(center, y);
				scanner.m_lowerCellOffset = 0;
				scanner.m_upperCellOffset = 1;
				if (scanner.scan(stepX, stepY))
				{
					destination->x = x;
					destination->y = y;
				}
				destination->z = TheTerrainLogic->getLayerHeight(destination->x, destination->y,
					TheTerrainLogic->getLayerForDestination(source, destination), 0, true);
				return;
			}
		}
	}

	source->m_adjustHistory.add(0x80);
	CALL(AdjustCall, this, j_000411d2)(work.targetCell.x, work.targetCell.y, center,
		destination, target->getLayer());
}
