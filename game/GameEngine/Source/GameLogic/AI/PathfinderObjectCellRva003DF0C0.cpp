// cl: /DNDEBUG /MD
//
// Retail 0x003DF0C0 (221 bytes): turns an object's position into its pathfind
// cell index, stores the index through the out parameter and returns the cell on
// the object's layer. Zero Hour's Pathfinder::updatePos writes the same rounding
// inline. The two-argument twin of 0x003DEFB0 in PathfinderObjectCell.cpp; the
// method name is not proven, so it keeps the address token.
//
// getRadiusAndCenter (0x003DEE30) is a visible never-inlined copy, as in
// PathfindGetRadiusAndCenterE30.cpp: VC7.1 then knows that radius and
// centerInCell do not escape, which decides the registers of both cell stores.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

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
	Int m_unknown00;
	BfmeOverridable *m_template;				// +0x04
	unsigned char m_pad08[0x38 - 0x08];
	Coord3D m_pos;								// +0x38
	unsigned char m_pad44[0xbc - 0x44];
	Real m_boundingCircleRadius;				// +0xBC

	BfmeOverridable *getTemplate( void ) const { return m_template; }
	const Coord3D *getPosition( void ) const { return &m_pos; }
	Int getLayer( void ) const;
};

class PathfindCell;

class Pathfinder
{
public:
	PathfindCell *bfmeGetCellByIndicesTwin( PathfindLayerEnum layer, Int x, Int y );
	PathfindCell *rva003DF0C0( Object *object, ICoord2D *cell );

protected:
	void getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell );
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

__forceinline Int worldToCellIndex( Real pos, Bool centerInCell )
{
	Int index;
	if (centerInCell) {
		index = REAL_TO_INT_FLOOR( pos / 10.0f );
	} else {
		index = REAL_TO_INT_FLOOR( 0.5f + pos / 10.0f );
	}
	return index;
}

// ?rva003DF0C0@Pathfinder@@QAEPAVPathfindCell@@PAVObject@@PAUICoord2D@@@Z
PathfindCell *Pathfinder::rva003DF0C0( Object *object, ICoord2D *cell )
{
	Int radius;
	Bool centerInCell;
	getRadiusAndCenter( object, radius, centerInCell );
	cell->x = worldToCellIndex( object->getPosition()->x, centerInCell );
	cell->y = worldToCellIndex( object->getPosition()->y, centerInCell );
	return bfmeGetCellByIndicesTwin( (PathfindLayerEnum)object->getLayer(), cell->x, cell->y );
}
