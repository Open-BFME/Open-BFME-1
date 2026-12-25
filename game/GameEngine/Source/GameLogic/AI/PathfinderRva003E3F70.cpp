// Pathfinder method, retail 0x003E3F70, 424 bytes. Zero Hour calls it removePos; the
// thunk table contradicts that spelling, so the member keeps its address.
// Zero Hour's body on BFME's layouts: the current cell sits in the Object, the
// second lookup reads the ground map directly for the layers 2 to 15, and the
// cell coordinates are an 8-byte aligned local.
// getRadiusAndCenter (0x003DEE30) is restated below because the compiler has to
// see that it keeps neither reference, as in PathfinderRva003DF250.cpp.
// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

typedef unsigned int ObjectID;
const ObjectID INVALID_ID = 0;

struct IRegion2D { ICoord2D lo, hi; };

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

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))

extern const float g_bfmeDirectionWeight1285;
// ?g_Rva010977E0@@3MB: retail readonly VA 0x010977E0 is 20.0f.
// Retail readonly VA 0x01075350 is 0.0f (existing matched data row).
extern float g_Rva01095F98;

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride( void );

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

class Object
{
public:
	Int getLayer() const;
	BfmeOverridable *getTemplate( void ) const { return m_template; }
	ObjectID getID( void ) const { return m_id; }

	Int kindOfImmobile( void ) const
	{
		BfmeOverridable *found = m_template;
		if (found && found->m_override)
			found = found->m_override->friend_getFinalOverride();
		return found->m_flagsC8 & 4;
	}

	Int m_unknown00;
	BfmeOverridable *m_template;
	unsigned char m_pad08[0x74 - 0x08];
	ObjectID m_id;
	unsigned char m_pad78[0xa4 - 0x78];
	ICoord2D m_curPathfindCell;
	unsigned char m_padAC[0xbc - 0xac];
	Real m_boundingCircleRadius;
	unsigned char m_padC0[0x204 - 0xc0];
	void *m_ai;
};

struct PathfindCellInfo
{
	unsigned char m_pad00[0x14];
	ObjectID m_goalUnitID;
	ObjectID m_posUnitID;
};

class PathfindCell
{
public:
	void setPosUnit( ObjectID unitID, const ICoord2D &pos );
	ObjectID getPosUnit( void ) const { return m_info ? m_info->m_posUnitID : INVALID_ID; }

private:
	PathfindCellInfo *m_info;
	unsigned char m_pad04[0x10 - 0x04];
};

class Pathfinder
{
public:
	PathfindCell *getCell( PathfindLayerEnum layer, Int x, Int y );
	void rva003E3F70( Object *object );

protected:
	void getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell );

	PathfindCell *getMapCell( Int x, Int y )
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x && y >= m_extent.lo.y && y <= m_extent.hi.y)
			return &m_map[x][y];
		return 0;
	}

private:
	unsigned char m_pad00[0x08];
	Bool m_isMapReady;
	unsigned char m_pad09[0x10 - 0x09];
	PathfindCell **m_map;
	IRegion2D m_extent;
};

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
	if (diameter > g_bfmeDirectionWeight1285 && diameter < 20.0f) {
		diameter = 20.0f;
	}

	if ((object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level > 0.0f) {
		diameter = (object->getTemplate() == 0 ? object->getTemplate() :
		object->getTemplate()->getFinalOverride())->m_level;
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

// ?rva003E3F70@Pathfinder@@QAEXPAVObject@@@Z
void Pathfinder::rva003E3F70( Object *object )
{
	if (object->kindOfImmobile())
		return;
	if (!m_isMapReady)
		return;
	if (!object->m_ai)
		return;

	ICoord2D curCell = object->m_curPathfindCell;
	Bool centerInCell;
	Int radius;
	getRadiusAndCenter( object, radius, centerInCell );
	Int numCellsAbove = radius;
	if (centerInCell)
		numCellsAbove++;
	PathfindLayerEnum layer = (PathfindLayerEnum)object->getLayer();

	ICoord2D newCell;
	newCell.x = newCell.y = -1;
	object->m_curPathfindCell = newCell;

	Int i, j;
	__declspec(align(8)) ICoord2D cellNdx;
	if (curCell.x >= 0 && curCell.y >= 0)
	{
		for (i = curCell.x - radius; i < curCell.x + numCellsAbove; i++)
		{
			for (j = curCell.y - radius; j < curCell.y + numCellsAbove; j++)
			{
				cellNdx.x = i;
				cellNdx.y = j;
				PathfindCell *cell = getCell( layer, i, j );
				if (cell)
				{
					if (cell->getPosUnit() == object->getID())
						cell->setPosUnit( INVALID_ID, cellNdx );
				}
				if (layer != LAYER_GROUND && layer < LAYER_LAST + 1)
				{
					// Remove from the ground, if present.
					cell = getMapCell( i, j );
					if (cell)
					{
						if (cell->getPosUnit() == object->getID())
							cell->setPosUnit( INVALID_ID, cellNdx );
					}
				}
			}
		}
	}
}
