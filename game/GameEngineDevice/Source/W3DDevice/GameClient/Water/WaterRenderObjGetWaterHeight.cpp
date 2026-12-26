// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// WaterRenderObjClass::getWaterHeight: height of the water at a map position, from the
// water polygons first and then from the water grids; 0 when there is none.
#include <list>

extern "C" __declspec(dllimport) double __cdecl floor(double value);

typedef float Real;
typedef int Int;
typedef bool Bool;

__forceinline long bfme_fistp(Real value)
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}

struct ICoord3D
{
	Int x;
	Int y;
	Int z;
};

struct BfmeWaterHeightPoint
{
	Int x;
	Int y;
	Int z;
};

class WaterHandle;

class PolygonTrigger
{
public:
	void *m_vtable;
	PolygonTrigger *m_next;
	char m_beforePoints[8];
	BfmeWaterHeightPoint *m_points;
	Int m_numPoints;
	char m_beforeWaterFlag[0x1a];
	Bool m_isWaterArea;
	char m_beforeHandle[9];
	WaterHandle *m_waterHandle;

	Bool pointInTrigger(ICoord3D &point) const;
	const WaterHandle *getWaterHandle(void) const;
	const BfmeWaterHeightPoint *getPoint(Int index) const
	{
		if (index < 0)
			index = 0;
		if (index >= m_numPoints)
			index = m_numPoints - 1;
		return m_points + index;
	}
};

class WaterHandle
{
	public:
	PolygonTrigger *m_polygon;
};

struct Rva0079E560Point2
{
	Real x;
	Real y;
};

struct Rva0079E560Point3
{
	Real x;
	Real y;
	Real z;
};
class Rva0079E560Polygon
{
public:
	Bool containsPoint(const Rva0079E560Point2 *point);
	const Rva0079E560Point3 &getPoint(Int i) const { return m_points[i]; }

	char m_beforePoints[0x54];
	Rva0079E560Point3 *m_points;
	Int m_numPoints;
};

struct BfmePolygonTriggerTable
{
	PolygonTrigger *m_head;
};

extern int *g_rva0018EC80; // Retail 0x012ACB50, defined in Rva0018EC80Get.cpp

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Ends the scheduling block after a use of the value; no code of its own.
#define BFME_KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

typedef _STL::_List_node_base GridNode;
typedef _STL::list<Rva0079E560Polygon *> GridList;
class WaterRenderObjClass
{
public:
	Real getWaterHeight(Real x, Real y);

private:
	char m_beforeWaterGridList[0x2ac];
	GridList m_waterGrids;
};

Real WaterRenderObjClass::getWaterHeight(Real x, Real y)
{
	const WaterHandle *waterHandle = 0;
	Real waterZ = 0.0f;
	ICoord3D iLoc;
	iLoc.x = (Int)bfme_fistp((Real)floor((double)(x + 0.5f)));
	iLoc.y = (Int)bfme_fistp((Real)floor((double)(y + 0.5f)));
	iLoc.z = 0;

	for (PolygonTrigger *trigger = reinterpret_cast<BfmePolygonTriggerTable *>(g_rva0018EC80)->m_head;
		trigger != 0; trigger = trigger->m_next) {
		if (!trigger->m_isWaterArea)
			continue;
		if (!trigger->pointInTrigger(iLoc))
			continue;

		if (waterZ <= (Real)trigger->getPoint(0)->z) {
			waterZ = (Real)trigger->getPoint(0)->z;
			waterHandle = trigger->getWaterHandle();
		}
	}

	if (waterHandle != 0) {
		PolygonTrigger *polygon = waterHandle->m_polygon;
		Int pointIndex = 0;
		if (polygon->m_numPoints <= 0)
			pointIndex = polygon->m_numPoints - 1;
		waterZ = (Real)polygon->m_points[pointIndex].z;
	} else {
		waterZ = 0.0f;
	}

	Rva0079E560Point3 loc;
	BFME_KEEP_USE(*(Int *)&y)
	GridNode *head = *(GridNode **)&m_waterGrids;
	Int xBits = *(Int *)&x;
	BFME_KEEP_USE(xBits)
	loc.y = y;
	GridNode *node = head->_M_next;
	*(Int *)&loc.x = xBits;
	loc.z = 0.0f;
	while (node != head)
		node = node->_M_next;

	for (GridList::iterator it = m_waterGrids.begin(), en = m_waterGrids.end(); it != en; ++it)
	{
		Rva0079E560Polygon *grid = *it;
		if (grid->containsPoint((Rva0079E560Point2 *)&loc))
		{
			if (waterZ == grid->getPoint(0).z)
				return waterZ - 0.01f;
			return waterZ;
		}
	}
	return waterZ;
}
