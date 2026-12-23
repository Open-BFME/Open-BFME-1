// cl: /DNDEBUG /MD /Igame/GameEngine/Source/GameLogic/Object /Igame/Libraries/Source/WWVegas/WWMath
// ?rva003E4DA0@Pathfinder@@QAE_NPBVObject@@PBUCoord3D@@@Z
// Retail 003E4DA0: 488 bytes, ret 8 at +0x1D9 and +0x1E5, INT3 at +0x1E8.
// Its one caller, Pathfinder::isAttackViewBlockedByObstacle (0x003EA570, ILT
// 0x00037196), gives the receiver and both argument types; the name stays
// address-derived. The body finds the object's cell footprint with
// getRadiusAndCenter (0x003DEE30, ILT 0x000461FF), then walks the ring of cells
// one step outside it. It returns true when a ring cell has type 5 and a layer
// field of 17 to 64 that differs from the centre cell's.
// PathfindCell's packed word at +0x0C holds the type in bits 0-2 and the layer
// field in bits 6-11 (retail +0x11A and +0x197). Those member names are
// inferred from use; retail records none.

#include "../../../Include/Common/ScalarTypes.h"


typedef unsigned int ObjectID;

extern "C" __declspec(dllimport) double __cdecl floor(double);

#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D { ICoord2D lo, hi; };

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

inline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

inline float fast_float_floor(float f)
{
	return (float)floor(f);
}

#define REAL_TO_INT_FLOOR(x) (fast_float2long_round(fast_float_floor(x)))

// Retail 0x01075C74 is ?g_bfmeDirectionWeight1285@@3MB (data_rows.csv,
// AI/PathfinderDirectionWeight1285.cpp); g_pathfindCellSize was only a pin.
extern const float g_bfmeDirectionWeight1285;
#define g_pathfindCellSize g_bfmeDirectionWeight1285
// Retail 0x010977E0 is ?g_Rva010977E0@@3MB (data_rows.csv,
// AI/PathfinderCellConstants.cpp); g_pathfindDoubleCellSize was only a pin.
extern const float g_Rva010977E0;
#define g_pathfindDoubleCellSize g_Rva010977E0
extern const float g_rva01075350;
// Retail 0x01095F98 is ?g_Rva01095F98@@3MA (data_rows.csv,
// AI/PathfinderCellConstants.cpp); g_pathfindCellCenterBias was only a pin.
extern float g_Rva01095F98;
#define g_pathfindCellCenterBias g_Rva01095F98

// Template view read by getRadiusAndCenter (PathfindGetRadiusAndCenterE30.cpp).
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


#define BFME_HAVE_OBJECTID
#define OBJECT_TU_MEMBERS ObjectID getID() const { return m_id; }
#include "object.h"

class PathfindCellInfo;

class PathfindCell
{
public:

	Int getLayer( void ) const { return m_layer; }
	unsigned int getType( void ) const { return m_type; }

	PathfindCellInfo *m_info;
	Int m_unused1;
	Int m_unused2;
	unsigned int m_type:3;
	unsigned int m_flags:3;
	unsigned int m_layer:6;
	unsigned int m_rest:20;
};

class Pathfinder
{
public:
	Bool rva003E4DA0( const Object *obj, const Coord3D *pos );
	PathfindCell *getCell( Int x, Int y )
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x &&
			y >= m_extent.lo.y && y <= m_extent.hi.y)
			return &m_map[x][y];
		return 0;
	}

protected:
	void getRadiusAndCenter( const Object *obj, Int &iRadius, Bool &center );

private:
	unsigned char m_prefix[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
};

// The authentic 297-byte radius helper (0x003DEE30) stays visible, as in
// PathfinderRva003E49F0.cpp; its visibility sets the caller's frame.
inline __declspec(noinline) void Pathfinder::getRadiusAndCenter( const Object *object, Int &radius, Bool &centerInCell )
{
	Real diameter;
	Int maxRadius = 2;
	BfmeOverridable *t1 = ((BfmeOverridable *)object->m_template);
	if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400) {
		maxRadius = 4;
	} else {
		BfmeOverridable *t2 = ((BfmeOverridable *)object->m_template);
		if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000) {
			maxRadius = 4;
		}
	}

	diameter = (*(const Real *)&object->m_geometryInfo[4]) * 2.0f;
	if (diameter > g_pathfindCellSize && diameter < g_pathfindDoubleCellSize) {
		diameter = 20.0f;
	}

	if ((((BfmeOverridable *)object->m_template) == 0 ? ((BfmeOverridable *)object->m_template) :
		((BfmeOverridable *)object->m_template)->getFinalOverride())->m_level > g_rva01075350) {
		diameter = (((BfmeOverridable *)object->m_template) == 0 ? ((BfmeOverridable *)object->m_template) :
		((BfmeOverridable *)object->m_template)->getFinalOverride())->m_level;
	}

	radius = REAL_TO_INT_FLOOR( diameter / 10.0f + g_pathfindCellCenterBias );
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

Bool Pathfinder::rva003E4DA0( const Object *obj, const Coord3D *pos )
{
	Int radius;
	Bool center;
	getRadiusAndCenter( obj, radius, center );
	Int above = radius;
	ICoord2D cell;
	if (center) {
		above++;
		cell.x = REAL_TO_INT_FLOOR( pos->x / 10.0f );
		cell.y = REAL_TO_INT_FLOOR( pos->y / 10.0f );
	} else {
		cell.x = REAL_TO_INT_FLOOR( pos->x / 10.0f + 0.5f );
		cell.y = REAL_TO_INT_FLOOR( pos->y / 10.0f + 0.5f );
	}
	Int myLayer = LAYER_GROUND;
	PathfindCell *centerCell = getCell( cell.x, cell.y );
	if (centerCell)
		myLayer = centerCell->getLayer();
	Int i, j;
	for (i = cell.x - radius - 1; i < cell.x + above + 1; i++) {
		for (j = cell.y - radius - 1; j < cell.y + above + 1; j++) {
			if (i == cell.x - radius - 1 || j == cell.y - radius - 1 || i == cell.x + above || j == cell.y + above) {
				PathfindCell *c = getCell( i, j );
				if (c) {
					Int layer = c->getLayer();
					if (myLayer != layer && layer >= 17 && layer <= 64 && c->getType() == 5)
						return true;
				}
			}
		}
	}
	return false;
}
