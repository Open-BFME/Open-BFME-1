// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail RVA 0x003EB1F0, 1678 bytes, ret 8 at +0x68B.
//
// Pathfinder::SnapClosestGoalPosition: moves a goal onto the nearest cell the
// object may stand on. The ten diagnostic strings name the method. The address
// stays in the name because tools/ilt_oracle.py confirms no spelling tried.
// Structure from Zero Hour's AIPathfind.cpp and Open-BFME-2 e2e9995 pathfinder.cpp.
//
// The matched bodies of worldToCell, adjustCoordToCell and getRadiusAndCenter
// stay visible, so VC7.1 knows they keep no pointer to the locals.
// Retail inlines adjustCoordToCell only in the last two loops.
// PathfindLayer::getCell must stay opaque, or pos moves from EBX to EDI.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ObjectID.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct IRegion2D
{
	ICoord2D lo, hi;
};

extern "C" __declspec(dllimport) double __cdecl floor(double);
__forceinline long fast_float2long_round(Real f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))
#define PATHFIND_CELL_SIZE 10

#define PATHFIND_CELL_SIZE_F 10.0f

class CRCParameterCheck;
extern Bool Glo012F0239;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *check, const char *format, ...);

// 10.0f at 0x01075C74 and the rounding bias at 0x01095F98.
extern const float g_bfmeDirectionWeight1285;
extern float g_Rva01095F98;

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride(void);

	BfmeOverridable *getFinalOverride(void)
	{
		if (m_override == 0)
			return this;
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
	ObjectID getID(void) const { return m_id; }
	BfmeOverridable *getTemplate(void) const { return m_template; }

	Int m_unknown00;
	BfmeOverridable *m_template;
	unsigned char m_pad08[0x74 - 0x08];
	ObjectID m_id;
	unsigned char m_pad78[0xbc - 0x78];
	Real m_boundingCircleRadius;
};

class TerrainLogic
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void slot05(void);
	virtual void slot06(void);
	virtual Real getLayerHeight(Real x, Real y, PathfindLayerEnum layer, Coord3D *normal = 0,
	                            Bool clip = true) const;
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
};
extern TerrainLogic *TheTerrainLogic;

class PathfindCellInfo
{
public:
	unsigned char m_pad00[0x14];
	ObjectID m_goalUnitID;
};

class PathfindCell
{
public:
	ObjectID getGoalUnit(void) const { return m_info ? m_info->m_goalUnitID : INVALID_ID; }
	Int getType(void) const { return m_packed & 7; }
	Int getFlags(void) const { return (m_packed >> 3) & 7; }

private:
	PathfindCellInfo *m_info;
	unsigned char m_pad04[8];
	unsigned int m_packed;
};

class PathfindLayer
{
public:
	PathfindCell *getCell(Int cellX, Int cellY);

private:
	void *m_blockOfMapCells;
	PathfindCell **m_layerCells;
	Int m_width;
	Int m_height;
	Int m_xOrigin;
	Int m_yOrigin;
	unsigned char m_tail[0x44 - 0x18];
};

class Pathfinder
{
public:
	void snapClosestGoalPositionRva003EB1F0(Object *obj, Coord3D *pos);
	inline __declspec(noinline) Bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex)
	{
		cellIndex->x = REAL_TO_INT_FLOOR(worldPosition->x / PATHFIND_CELL_SIZE);
		cellIndex->y = REAL_TO_INT_FLOOR(worldPosition->y / PATHFIND_CELL_SIZE);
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
	Bool rva003DF580(Object *obj, Int x, Int y, PathfindLayerEnum layer, Int radius, Bool center,
	                 void **options, Int a8);

	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y)
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x && y >= m_extent.lo.y && y <= m_extent.hi.y)
		{
			PathfindCell *cell = 0;
			if (layer > LAYER_GROUND && layer <= LAYER_LAST)
			{
				cell = m_layers[layer].getCell(x, y);
				if (cell)
					return cell;
			}
			return &m_map[x][y];
		}
		return 0;
	}

protected:
	inline __declspec(noinline) void getRadiusAndCenter(const Object *object, Int &radius, Bool &centerInCell)
	{
		Real diameter;
		Int maxRadius = 2;
		BfmeOverridable *t1 = object->getTemplate();
		if ((t1 == 0 ? t1 : t1->getFinalOverride())->m_flagsC8 & 0x400)
		{
			maxRadius = 4;
		}
		else
		{
			BfmeOverridable *t2 = object->getTemplate();
			if ((t2 == 0 ? t2 : t2->getFinalOverride())->m_flagsD4 & 0x1000)
			{
				maxRadius = 4;
			}
		}

		diameter = object->m_boundingCircleRadius * 2.0f;
		if (diameter > g_bfmeDirectionWeight1285 && diameter < 20.0f)
		{
			diameter = 20.0f;
		}

		if ((object->getTemplate() == 0 ? object->getTemplate() : object->getTemplate()->getFinalOverride())
		        ->m_level > 0.0f)
		{
			diameter = (object->getTemplate() == 0 ? object->getTemplate()
			                                       : object->getTemplate()->getFinalOverride())
			               ->m_level;
		}

		radius = REAL_TO_INT_FLOOR(diameter / 10.0f + g_Rva01095F98);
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
	Bool checkDestination(Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer, Int iRadius,
	                      Bool centerInCell)
	{
		void *blocker;
		if (!rva003DF580(obj, cellX, cellY, layer, iRadius, centerInCell, &blocker, 0))
			return false;
		Bool empty = (blocker == 0);
		return empty;
	}

	__forceinline void adjustCoordToCellInline(Int cellX, Int cellY, Bool centerInCell, Coord3D &position,
	                                           PathfindLayerEnum layer)
	{
		if (centerInCell)
		{
			position.x = ((Real)cellX + 0.5f) * PATHFIND_CELL_SIZE_F;
			position.y = ((Real)cellY + 0.5f) * PATHFIND_CELL_SIZE_F;
		}
		else
		{
			position.x = ((Real)cellX + 0.05) * PATHFIND_CELL_SIZE_F;
			position.y = ((Real)cellY + 0.05) * PATHFIND_CELL_SIZE_F;
		}
		position.z = TheTerrainLogic->getLayerHeight(position.x, position.y, layer);
	}

	inline __declspec(noinline) void adjustCoordToCell(Int cellX, Int cellY, Bool centerInCell,
	                                                   Coord3D &position, PathfindLayerEnum layer)
	{
		adjustCoordToCellInline(cellX, cellY, centerInCell, position, layer);
	}

private:
	unsigned char m_prefix[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	unsigned char m_mid[0x85c - 0x24];
	PathfindLayer m_layers[16];
};

#define CRITTER_DESYNC_LOG(args)                                                                             \
	if (Glo012F0239 && TheCRCParameterCheck)                                                                 \
	bfmeRetailCritterDesyncLog args

// ?snapClosestGoalPositionRva003EB1F0@Pathfinder@@QAEXPAVObject@@PAUCoord3D@@@Z
void Pathfinder::snapClosestGoalPositionRva003EB1F0(Object *obj, Coord3D *pos)
{
	CRITTER_DESYNC_LOG((TheCRCParameterCheck,
	                    "CritterDesync: Pathfinder::SnapClosestGoalPosition() called with pos=%g,%g,%g",
	                    pos->x, pos->y, pos->z));
	Int iRadius;
	Bool center;
	getRadiusAndCenter(obj, iRadius, center);
	CRITTER_DESYNC_LOG((TheCRCParameterCheck,
	                    "CritterDesync: Pathfinder::SnapClosestGoalPosition() iRadius=%d, center=%s", iRadius,
	                    center ? "TRUE" : "FALSE"));
	ICoord2D cell;
	Coord3D adjustDest;
	adjustDest.x = pos->x;
	adjustDest.y = pos->y;
	adjustDest.z = pos->z;
	if (!center)
	{
		CRITTER_DESYNC_LOG((TheCRCParameterCheck,
		                    "CritterDesync: Pathfinder::SnapClosestGoalPosition() !center, adjustDest..."));
		adjustDest.x += PATHFIND_CELL_SIZE_F / 2;
		adjustDest.y += PATHFIND_CELL_SIZE_F / 2;
	}
	PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(obj, pos);
	worldToCell(&adjustDest, &cell);
	adjustCoordToCell(cell.x, cell.y, center, *pos, LAYER_GROUND);
	CRITTER_DESYNC_LOG((
	    TheCRCParameterCheck,
	    "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination about to get called with cell=%d,%d, layer=%d, iRadius=%d, center=%s, pos=%g%g%g",
	    cell.x, cell.y, layer, iRadius, center ? "TRUE" : "FALSE", pos->x, pos->y, pos->z));
	if (checkDestination(obj, cell.x, cell.y, layer, iRadius, center))
	{
		CRITTER_DESYNC_LOG(
		    (TheCRCParameterCheck,
			 "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination succeeds, returning..."));
		return;
	}
	CRITTER_DESYNC_LOG(
	    (TheCRCParameterCheck,
		 "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination fails, continuing..."));

	Int i, j;
	for (i = cell.x - 1; i < cell.x + 2; i++)
	{
		for (j = cell.y - 1; j < cell.y + 2; j++)
		{
			if (checkDestination(obj, i, j, layer, iRadius, center))
			{
				adjustCoordToCell(i, j, center, *pos, layer);
				CRITTER_DESYNC_LOG((
				    TheCRCParameterCheck,
				    "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination2 succeeds with cell=%d,%d, layer=%d, iRadius=%d, center=%s, pos=%g%g%g",
				    cell.x, cell.y, layer, iRadius, center ? "TRUE" : "FALSE", pos->x, pos->y, pos->z));
				return;
			}
		}
	}
	if (iRadius == 0)
	{
		for (i = cell.x - 1; i < cell.x + 2; i++)
		{
			for (j = cell.y - 1; j < cell.y + 2; j++)
			{
				PathfindCell *newCell = getCell(layer, i, j);
				if (newCell)
				{
					if (newCell->getGoalUnit() == INVALID_ID || newCell->getGoalUnit() == obj->getID())
					{
						adjustCoordToCellInline(i, j, center, *pos, layer);
						CRITTER_DESYNC_LOG((
						    TheCRCParameterCheck,
						    "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination3 succeeds with cell=%d,%d, layer=%d, iRadius=%d, center=%s, pos=%g%g%g",
						    cell.x, cell.y, layer, iRadius, center ? "TRUE" : "FALSE", pos->x, pos->y,
						    pos->z));
						return;
					}
				}
			}
		}
		for (i = cell.x - 1; i < cell.x + 2; i++)
		{
			for (j = cell.y - 1; j < cell.y + 2; j++)
			{
				PathfindCell *newCell = getCell(layer, i, j);
				if (newCell)
				{
					if (newCell->getFlags() != 3)
					{
						adjustCoordToCellInline(i, j, center, *pos, layer);
						CRITTER_DESYNC_LOG((
						    TheCRCParameterCheck,
						    "CritterDesync: Pathfinder::SnapClosestGoalPosition() CheckDestination4 succeeds with cell=%d,%d, layer=%d, iRadius=%d, center=%s, pos=%g%g%g",
						    cell.x, cell.y, layer, iRadius, center ? "TRUE" : "FALSE", pos->x, pos->y,
						    pos->z));
						return;
					}
				}
			}
		}
	}
	CRITTER_DESYNC_LOG(
	    (TheCRCParameterCheck,
		 "CritterDesync: Pathfinder::SnapClosestGoalPosition() iRadius=%d>0 do nothing case, pos=%g%g%g",
		 iRadius, pos->x, pos->y, pos->z));
}
