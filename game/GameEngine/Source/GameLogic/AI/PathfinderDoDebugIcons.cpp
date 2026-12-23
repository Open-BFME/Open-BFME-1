// ?DoDebugIcons@Pathfinder@@AAEXXZ
// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// Retail RVA 0x003DCE70: 1856 bytes of code, then the six jump table entries of
// the cell type switch, 1880 bytes in all.
//
// Pathfinder::DoDebugIcons: with DebugAI set to a cell or waypoint mode, shows
// the waypoints, or every ground cell's type and state, as debug icons. The
// thunk at 0x0003D6C7 confirms the name. Structure from Zero Hour's
// doDebugIcons and Open-BFME-2 rva002EFB3A.
//
// Two forms decide the bytes: the slope grade is read again for the color
// instead of being kept in a local, and normalize() reads z back from memory
// before scaling it (written as a volatile read; the original source form that
// causes this is not known).

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <math.h>
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

extern const float BfmeBoundaryZero3D;
extern float g_bfmeDefaultBU;

static __forceinline void normalize(Coord3D &v)
{
	float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	if (len != BfmeBoundaryZero3D)
	{
		float scale = g_bfmeDefaultBU / len;
		v.x *= scale;
		v.y *= scale;
		v.z = *(volatile float *)&v.z * scale;
	}
}

static __forceinline void subtract(Coord3D &v, const Coord3D &other)
{
	v.x -= other.x;
	v.y -= other.y;
	v.z -= other.z;
}

static __forceinline void add(Coord3D &v, const Coord3D &other)
{
	v.x += other.x;
	v.y += other.y;
	v.z += other.z;
}

struct Rva006E6E50Triple
{
	float first, second, third;
};
void rva006E6E50(const Coord3D *, float, int, Rva006E6E50Triple);

struct IRegion2D
{
	ICoord2D lo, hi;
};

class GlobalData
{
public:
	char pad_0000[0xa88];
	int m_debugAI;
};
extern GlobalData *TheWritableGlobalData;

// Layout independently witnessed by GameLogicFindObjectByID.cpp and object loads in this body.
class Object
{
public:
	char pad_0000[0x38];
	Coord3D m_position;
};

typedef _STL::hash_map<int, Object *, _STL::hash<int>, _STL::equal_to<int> > ObjectPtrHash;

class GameLogic
{
public:
	char pad_0000[0xb0];
	ObjectPtrHash m_objHash;
	__declspec(noinline) Object *findObjectByID(int id)
	{
		if (!id)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}
	__forceinline Object *findObjectByIDInline(int id)
	{
		if (!id)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}
};
extern GameLogic *TheGameLogic;

struct Waypoint
{
	char pad_0000[0xc];
	Coord3D m_location;
	int field_0018;
	Waypoint *m_next;
	char pad_0020[0x24];
	int field_0044;
	bool field_0048;
	char pad_0049[0x17];
	int field_0060;
};

class TerrainLogic
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual float getGroundHeight(float, float, Coord3D *);
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual Waypoint *getFirstWaypoint();
};
extern TerrainLogic *TheTerrainLogic;

class PathfindCellInfo
{
public:
	char pad_0000[0x14];
	int m_goalUnit;
	int m_posUnit;
};

class PathfindCell
{
public:
	PathfindCellInfo *m_info;
	int field_0004, field_0008;
	unsigned m_packed;
	int getType() const { return m_packed & 7; }
	int getUnitFlags() const { return (m_packed >> 3) & 7; }
	int getLayer() const { return (m_packed >> 6) & 63; }
	int getConnectLayer() const { return (m_packed >> 12) & 63; }
	bool getPinched() const { return ((unsigned char)(m_packed >> 18) & 1) != 0; }
	bool getFlag19() const { return ((unsigned char)(m_packed >> 19) & 1) != 0; }
	bool getFlag20() const { return ((unsigned char)(m_packed >> 20) & 1) != 0; }
	bool getFlag21() const { return ((unsigned char)(m_packed >> 21) & 1) != 0; }
	int getSlopeGrade() const { return (m_packed >> 22) & 3; }
	bool getFlag24() const { return ((unsigned char)(m_packed >> 24) & 1) != 0; }
	int getGoalUnit() const { return m_info ? m_info->m_goalUnit : 0; }
	int getPosUnit() const { return m_info ? m_info->m_posUnit : 0; }
};

class PathfindLayer
{
public:
	void debug003FBBB0();
	char pad_0000[0x44];
};

// The matched one-byte body behind that call has an address-derived owner.
class Rva003FBBB0
{
public:
	void run();
};

__forceinline void PathfindLayer::debug003FBBB0()
{
	((Rva003FBBB0 *)this)->run();
}

class Pathfinder
{
public:
	float getLayerHeight(PathfindLayerEnum, const Coord3D *, Coord3D *);
	char pad_0000[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	char pad_0024[0x85c - 0x24];
	PathfindLayer m_layers[16];
	PathfindCell *getGroundCell(int x, int y)
	{
		if (x >= m_extent.lo.x && x <= m_extent.hi.x && y >= m_extent.lo.y && y <= m_extent.hi.y)
			return &m_map[x][y];
		return 0;
	}

private:
	void DoDebugIcons();
};

class AI
{
public:
	char pad_0000[0xc];
	Pathfinder *m_pathfinder;
};

extern AI *TheAI;

void Pathfinder::DoDebugIcons()
{
	if (TheWritableGlobalData->m_debugAI != 3 && TheWritableGlobalData->m_debugAI != 2 &&
	    TheWritableGlobalData->m_debugAI != 7 && TheWritableGlobalData->m_debugAI != 5)
		return;
	Rva006E6E50Triple color;
	color.first = color.second = color.third = 0;
	rva006E6E50(0, 0, 0, color);
	if (TheWritableGlobalData->m_debugAI == 7)
	{
		for (Waypoint *w = TheTerrainLogic->getFirstWaypoint(); w; w = w->m_next)
		{
			color.first = color.second = color.third = 0;
			if (w->field_0048 && (w->field_0060 == 1 || w->field_0060 == 2 || w->field_0060 == 3 || w->field_0060 == 4))
				color.second = 1;
			else if (w->field_0044)
				color.third = 1;
			else
				color.first = 1;
			rva006E6E50(&w->m_location, 5, 15, color);
		}
		return;
	}
	Coord3D topLeftCorner;
	bool showCells = TheWritableGlobalData->m_debugAI == 3 || TheWritableGlobalData->m_debugAI == 5;
	for (int layer = 0; layer < 16; layer++)
		m_layers[layer].debug003FBBB0();
	for (int i = 0; i < m_extent.hi.x; i++)
	{
		for (int j = 0; j < m_extent.hi.y; j++)
		{
			topLeftCorner.x = (float)i * 10.0f;
			topLeftCorner.y = (float)j * 10.0f;
			color.first = color.second = color.third = 0;
			bool empty = true;
			const PathfindCell *cell = TheAI->m_pathfinder->getGroundCell(i, j);
			if (cell)
			{
				switch (cell->getType())
				{
				case 1:
					color.third = 1;
					empty = false;
					break;
				case 6:
					color.third = color.first = 1;
					empty = false;
					break;
				case 5:
					color.second = 1;
					empty = false;
					break;
				case 3:
					color.first = 1;
					color.second = 0.5f;
					empty = false;
					break;
				case 4:
					color.first = color.second = 1;
					empty = false;
					break;
				case 2:
					color.first = 1;
					empty = false;
					break;
				default:
					if (cell->getPinched())
					{
						color.third = color.second = 0.7f;
						empty = false;
					}
					if (cell->getLayer() == 16)
					{
						color.third = 0.5f;
						empty = false;
					}
					else if (cell->getLayer() != 1 || cell->getConnectLayer() == 16)
					{
						color.first = color.third = 0.7f;
						empty = false;
					}
					break;
				}
			}
			if (empty && cell->getFlag21())
			{
				color.first = 0.3f;
				empty = false;
			}
			Coord3D loc;
			loc.x = topLeftCorner.x + 5.0f;
			loc.y = topLeftCorner.y + 5.0f;
			loc.z = 0;
			if (cell->getLayer() != 1)
				loc.z = getLayerHeight((PathfindLayerEnum)cell->getLayer(), &loc, 0);
			else
				loc.z = TheTerrainLogic->getGroundHeight(loc.x, loc.y, 0);
			if (showCells)
			{
				empty = true;
				color.first = color.second = color.third = 0;
				if (cell->getUnitFlags() != 0)
				{
					empty = false;
					Object *obj = 0;
					if (cell->getUnitFlags() == 1)
					{
						color.first = 1;
						obj = TheGameLogic->findObjectByIDInline(cell->getGoalUnit());
					}
					else if (cell->getUnitFlags() == 3)
					{
						color.second = color.third = color.first = 1;
						obj = TheGameLogic->findObjectByID(cell->getGoalUnit());
					}
					else if (cell->getUnitFlags() == 2)
					{
						color.second = 1;
						obj = TheGameLogic->findObjectByID(cell->getPosUnit());
					}
					else
					{
						color.second = color.first = 1;
					}
					if (obj)
					{
						Coord3D delta;
						delta.x = obj->m_position.x;
						delta.y = obj->m_position.y;
						delta.z = obj->m_position.z;
						delta.x = (float)floor((delta.x + 5.0f) * 0.1f) * 10.0f;
						delta.y = (float)floor((delta.y + 5.0f) * 0.1f) * 10.0f;
						subtract(delta, loc);
						normalize(delta);
						delta.x *= 1.5f;
						delta.y *= 1.5f;
						add(loc, delta);
						loc.z = obj->m_position.z;
					}
				}
				if (cell->getFlag19())
				{
					empty = false;
					color.first = 0;
					color.second = color.third = 1;
				}
				if (empty && cell->getFlag20())
				{
					empty = false;
					color.first = color.second = color.third = 0;
				}
			}
			if (!empty)
			{
				rva006E6E50(&loc, 8, 14, color);
				if (cell->getConnectLayer())
				{
					color.first = 1;
					color.second = 1;
					color.third = 1;
					rva006E6E50(&loc, 3, 14, color);
				}
			}
			if (cell->getFlag20())
			{
				color.first = 0;
				color.second = 0;
				color.third = 0;
				rva006E6E50(&loc, 3, 14, color);
			}
			if (cell->getSlopeGrade() > 0)
			{
				color.first = cell->getSlopeGrade() * 0.5f;
				color.second = 0;
				color.third = 0;
				rva006E6E50(&loc, 1.5f, 14, color);
			}
			if (cell->getFlag24())
			{
				color.first = 0;
				color.second = 0.5f;
				color.third = 0;
				rva006E6E50(&loc, 10, 14, color);
			}
		}
	}
}
