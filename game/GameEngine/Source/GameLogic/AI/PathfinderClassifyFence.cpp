// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/ScalarTypes.h"



#define PATHFIND_CELL_SIZE_F 10.0f

extern "C" float __cdecl cosf(float);
extern "C" float __cdecl sinf(float);
extern "C" __declspec(dllimport) double floor(double x);
extern "C" __declspec(dllimport) double ceil(double x);

#include "../../../../Libraries/Source/math/MathCoord3D.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct IRegion2D
{
	Int loX, loY, hiX, hiY;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	char m_pad00[4];
	Overridable *m_override;
};

class ThingTemplateFence : public Overridable
{
public:
	char m_pad08[0x398 - 8];
	float m_fenceWidth;
	float m_fenceXOffset;
};

class Object
{
public:
	char m_pad00[4];
	ThingTemplateFence *m_template;
	char m_pad08[0x38 - 8];
	Coord3D m_position;
	float m_orientation;
	char m_pad48[0x74 - 0x48];
	unsigned int m_id;
};

struct Rva003F7380Argument
{
	unsigned char m_padding[0x74];
	int m_value;
};

class Rva003F7380State
{
public:
	void resetIfMatching(const Rva003F7380Argument *argument);
};

class PathfindCell
{
public:
	void setTypeAsObstacle(Object *obstacle, Bool isFence, const ICoord2D &cellPosition);

private:
	char m_pad[16];
};

class PathfindZoneManager
{
public:
	void markZonesDirtyIlt(const IRegion2D *bounds, Bool force);

private:
	Bool m_bfmeDirty;
};

// Retail calls ILT 0x00015307, which the ledger defines as ?j_00015307@@YAXXZ.
extern "C" void __identifier("?markZonesDirty@PathfindZoneManager@@QAEX_N0@Z")() throw(...);
typedef void (PathfindZoneManager::*MarkZonesDirtyIlt)(const IRegion2D *bounds, Bool force);
template<class T> T iltMemberCall(void (*p)()) { union { void (*plain)(); T member; } call; call.plain = p; return call.member; }

static int RealToIntFloor(float v)
{
	float t = (float)floor((double)v);
	int i;
	__asm fld t
	__asm fistp i
	return i;
}

static int RealToIntCeil(float v)
{
	float t = (float)ceil((double)v);
	int i;
	__asm fld t
	__asm fistp i
	return i;
}

class Pathfinder
{
public:
	void classifyFence(Object *fenceObject, Bool insertFence);

private:
	char m_pad00[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	char m_pad24[0xc9c - 0x24];
	PathfindZoneManager m_zoneManager;
};

// ?classifyFence@Pathfinder@@QAEXPAVObject@@_N@Z
void Pathfinder::classifyFence(Object *fenceObject, Bool insertFence)
{
	const Coord3D *fencePosition = &fenceObject->m_position;
	Real angle = fenceObject->m_orientation;

	ThingTemplateFence *widthTempl = fenceObject->m_template;
	if (widthTempl != 0 && widthTempl->m_override != 0)
		widthTempl = (ThingTemplateFence *)widthTempl->m_override->getFinalOverride();
	Real halfsizeX = widthTempl->m_fenceWidth * 0.5f;

	Real halfsizeY = PATHFIND_CELL_SIZE_F / 10.0f;

	ThingTemplateFence *offsetTempl = fenceObject->m_template;
	if (offsetTempl != 0 && offsetTempl->m_override != 0)
		offsetTempl = (ThingTemplateFence *)offsetTempl->m_override->getFinalOverride();
	Real fenceOffset = offsetTempl->m_fenceXOffset;

	Real c = cosf(angle);
	Real s = sinf(angle);

	const Real STEP_SIZE = PATHFIND_CELL_SIZE_F * 0.5f;
	Real ydx = s * STEP_SIZE;
	Real ydy = -c * STEP_SIZE;
	Real xdx = c * STEP_SIZE;
	Real xdy = s * STEP_SIZE;

	Int numStepsX = RealToIntCeil(2.0f * halfsizeX / STEP_SIZE);
	Int numStepsY = RealToIntCeil(2.0f * halfsizeY / STEP_SIZE);

	Real tl_x = fencePosition->x - fenceOffset * c - halfsizeY * s;
	Real tl_y = fencePosition->y + halfsizeY * c - fenceOffset * s;

	IRegion2D cellBounds;
	cellBounds.loY = 0x7fffffff;
	cellBounds.loX = 0x7fffffff;
	cellBounds.hiY = -1;
	cellBounds.hiX = -1;

	for (Int iy = numStepsY; iy > 0; --iy, tl_x += ydx, tl_y += ydy)
	{
		Real x = tl_x;
		Real y = tl_y;
		for (Int ix = numStepsX; ix > 0; --ix, x += xdx, y += xdy)
		{
			Int cx = RealToIntFloor((x + 0.5f) / PATHFIND_CELL_SIZE_F);
			Int cy = RealToIntFloor((y + 0.5f) / PATHFIND_CELL_SIZE_F);

			if (cx >= 0 && cy >= 0 && cx < m_extent.hiX && cy < m_extent.hiY)
			{
				if (insertFence)
				{
					ICoord2D cellPos;
					cellPos.x = cx;
					cellPos.y = cy;
					m_map[cx][cy].setTypeAsObstacle(fenceObject, true, cellPos);
				}
				else
				{
					((Rva003F7380State *)&m_map[cx][cy])->resetIfMatching(
						(const Rva003F7380Argument *)fenceObject);
				}

				if (cx < cellBounds.loX) cellBounds.loX = cx;
				if (cy < cellBounds.loY) cellBounds.loY = cy;
				cellBounds.hiX = (cx > cellBounds.hiX) ? cx : cellBounds.hiX;
				cellBounds.hiY = (cy > cellBounds.hiX) ? cy : cellBounds.hiY;
			}
		}
	}

	if (cellBounds.hiX != -1)
	{
		(m_zoneManager.*iltMemberCall<MarkZonesDirtyIlt>(__identifier("?markZonesDirty@PathfindZoneManager@@QAEX_N0@Z")))(&cellBounds, false);
	}
}
