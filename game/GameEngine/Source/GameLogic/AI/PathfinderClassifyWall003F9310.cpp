// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Pathfinder wall classification at RVA 0x003F9310: adds an object's bridge and wall areas to the
// path map, or takes them out again and reclassifies the walls that shared their cells.
#include <set>
#include <vector>
#include <hash_map>
#include "ascii_string.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

struct IRegion2D { ICoord2D lo, hi; };

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" __declspec(dllimport) double __cdecl ceil(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

__forceinline Real fast_float_floor(Real f) { return (Real)floor((double)f); }
__forceinline Real fast_float_ceil(Real f) { return (Real)ceil((double)f); }
__forceinline long fast_float2long_round(Real f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round(fast_float_floor(x)))
#define REAL_TO_INT_CEIL(x) (fast_float2long_round(fast_float_ceil(x)))

enum Rva000EEC50Key { RVA_000EEC50_KEY_ZERO = 0 };

class Dict;


class BridgeInfo
{
public:
	BridgeInfo();

	Coord3D from, to;
	Real bridgeWidth;
	Coord3D fromLeft, fromRight, toLeft, toRight;
	Int bridgeIndex;
	Int curDamageState;
	Int bridgeObjectID;
	Int towerObjectID[4];
	Bool damageStateChanged;
};

struct BfmeVec4CMB { int words[4]; };
class BfmeThingCMB
{
public:
	virtual void *destroy(unsigned int flags);
	void bfmeGoCMB(BfmeVec4CMB *bounds);
};
class PolygonTrigger : public BfmeThingCMB
{
public:
	void getBounds(IRegion2D *bounds) { bfmeGoCMB((BfmeVec4CMB *)bounds); }
};

class Bridge
{
public:
	Bridge(BridgeInfo &info, Dict *props, AsciiString name, int area);
	virtual ~Bridge();

	void setNext(Bridge *next) { m_next = next; }

	Bridge *m_next;
	char m_pad08[0x90 - 8];
};

class BfmeArg1158;
class BfmeOwner1158
{
public:
	int bfmeSubHAny1158(BfmeArg1158 *height);
	int bfmeSubGAny1158(BfmeArg1158 *height);
};
class Rva00413770 { public: char anyAccepts(void *first, void *second, void *third); };
class Rva004137E0 { public: char anyAccepts(void *first, void *second, void *third); };

class Drawable
{
public:
	PolygonTrigger *getBridgeArea(Real *height) { return (PolygonTrigger *)((BfmeOwner1158 *)this)->bfmeSubHAny1158((BfmeArg1158 *)height); }
	PolygonTrigger *getWallArea(Real *height) { return (PolygonTrigger *)((BfmeOwner1158 *)this)->bfmeSubGAny1158((BfmeArg1158 *)height); }
	bool getFirstBridge(BridgeInfo *info, PolygonTrigger **area) { return ((Rva00413770 *)this)->anyAccepts(info, area, 0) != 0; }
	bool getSecondBridge(BridgeInfo *info, PolygonTrigger **area) { return ((Rva004137E0 *)this)->anyAccepts(info, area, 0) != 0; }
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	char m_pad00[4];
	Overridable *m_override;
};

class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName() const { return m_name; }

	char m_pad08[0x20 - 8];
	AsciiString m_name;
};

class Object
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24();
	virtual Drawable *getDrawable();

	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *t = m_template;
		if (t != 0 && t->m_override != 0)
			t = (const ThingTemplate *)t->m_override->getFinalOverride();
		return t;
	}
	Rva000EEC50Key getID() const { return m_id; }

	ThingTemplate *m_template;
	char m_pad08[0x74 - 8];
	Rva000EEC50Key m_id;
	char m_pad78[0x90 - 0x78];
	unsigned char m_status;
};

typedef _STL::hash_map<Int, Object *> ObjectPtrHash;
class GameLogic
{
public:
	Object *findObjectByID(Int id)
	{
		if (id == 0)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}

	char m_pad00[0xb0];
	ObjectPtrHash m_objHash;
};
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class Gen_003F68B0 { public: void bfmeSetMode(unsigned int mode); };

class PathfindCell
{
public:
	Int getLayer() const { return (Int)((m_packed >> 6) & 0x3f); }
	Int getType() const { return (Int)(m_packed & 7); }
	bool getPinched() const { return (m_packed >> 18) & 1; }
	void setPinched(bool pinched) { if (pinched) m_packed |= 0x40000; else m_packed &= ~0x40000; }
	void setType(Int type) { ((Gen_003F68B0 *)this)->bfmeSetMode(type); }

	void *m_info;
	Int m_at04;
	Int m_at08;
	unsigned int m_packed;
};

struct Region2D;
struct BfmeClipZZ;
struct Rva003FB9F0Node;
class Rva003FB9F0List { public: void push(Rva003FB9F0Node *node); };
class BfmeThingZZ { public: unsigned char bfmeStartZZ(BfmeClipZZ *area, int layer); };

class PathfindLayer
{
public:
	bool isUsed();
	bool bfmeContainsRegion(const Region2D *region);
	void bfmeReset();
	void bfmeAllocateCells(const IRegion2D *extent);

	Int getHeight() const { return m_height; }

	char m_pad00[0x3c];
	PolygonTrigger *m_triggers;
	Int m_height;
};

class PathfindZoneManager
{
public:
	void markZonesDirty(const IRegion2D *bounds, bool force);
	char m_pad[0x243f4 - 0xc9c];
};

class BfmeAwakenLog
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual BfmeAwakenLog &v20(float value);
	virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30();
	virtual BfmeAwakenLog &v34(int value);
	virtual BfmeAwakenLog &v38(const char *message);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48();
	virtual void v4c(int value);

};

class BfmeAwakenDebug
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
	virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
	virtual void v60(); virtual void v64(); virtual void v68();
	virtual BfmeAwakenLog &v6c(int first, int second);
};
extern "C" BfmeAwakenDebug *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheBfmeAwakenDebug __identifier("?g_Rva00F36E5C@@3PAXA")
extern bool _bfme_debugReportingEnabled(void);
extern void _bfme_debugRecordCallsite(int kind);

#define Rva01336E50EmptyString AsciiString::TheEmptyString
extern int g_Va012F10A8;
extern bool g_Va012F10A4;

typedef _STL::set<Rva000EEC50Key> WallIDSet;
// Out-of-line view of the set's tree find: retail calls it through ILT 0x00016C70 and it
// writes the found node through its first argument.
class BfmeNodeNY;
class BfmeTableNY { public: void bfmeFindNY(BfmeNodeNY **found, void **key); };

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)
#define WALL_HEIGHT_TOLERANCE 3.5f

class Pathfinder
{
private:
	void ClassifyWall(Object *obj, bool insert);

public:
	bool rva003F8070(int cellX, int cellY, PathfindCell *cell, PolygonTrigger *area, int layer, bool insert);
	void rva003F8820(Bridge *bridge, bool keep);

	Real &heightForLayer(int layer) { return m_wallHeights[layer - 17]; }
	AsciiString &nameForLayer(int layer) { return m_wallNames[layer - 17]; }

	char m_pad00[0xc];
	Int m_allocated;
	PathfindCell **m_map;
	IRegion2D m_extent;
	char m_pad24[0x858 - 0x24];
	Bridge *m_bridges;
	PathfindLayer m_layers[16];
	PathfindZoneManager m_zones;
	bool m_changedWall;
	Int m_wallHeightCount;
	Real m_wallHeights[64];
	AsciiString m_wallNames[64];
	char m_pad245fc[0x24700 - 0x245fc];
	WallIDSet m_wallIDs;
};

void Pathfinder::ClassifyWall(Object *obj, bool insert)
{
	Int i, j;
	Drawable *drawable = obj->getDrawable();
	if (!drawable)
		return;

	BridgeInfo info;
	PolygonTrigger *poly;
	if (insert)
	{
		Real h;
		poly = drawable->getBridgeArea(&h);
		if (poly)
		{
			Int layer = 2;
			IRegion2D bounds;
			poly->getBounds(&bounds);
			for (; layer <= 15; ++layer)
			{
				if (m_layers[layer].isUsed() && m_layers[layer].m_triggers &&
					m_layers[layer].bfmeContainsRegion((Region2D *)&bounds) &&
					(Real)fabs(m_layers[layer].getHeight() - h) < WALL_HEIGHT_TOLERANCE)
				{
					if (m_allocated)
						m_layers[layer].bfmeReset();
					((Rva003FB9F0List *)&m_layers[layer])->push((Rva003FB9F0Node *)poly);
					if (m_allocated)
						m_layers[layer].bfmeAllocateCells(&m_extent);
					poly = 0;
					goto merged;
				}
			}
			for (layer = 2; layer <= 15; ++layer)
			{
				if (!m_layers[layer].isUsed())
				{
					if (((BfmeThingZZ *)&m_layers[layer])->bfmeStartZZ((BfmeClipZZ *)poly, layer))
					{
						if (m_allocated)
							m_layers[layer].bfmeAllocateCells(&m_extent);
					}
					break;
				}
			}
		}
merged:
		if (drawable->getFirstBridge(&info, &poly))
		{
			Bridge *b = new Bridge(info, 0, Rva01336E50EmptyString, (int)poly);
			b->setNext(m_bridges);
			m_bridges = b;
			m_zones.markZonesDirty(0, true);
			m_changedWall = true;
		}
		if (drawable->getSecondBridge(&info, &poly))
		{
			Bridge *b = new Bridge(info, 0, Rva01336E50EmptyString, (int)poly);
			b->setNext(m_bridges);
			m_bridges = b;
			m_zones.markZonesDirty(0, true);
			m_changedWall = true;
		}
	}
	else
	{
		if (drawable->getFirstBridge(&info, &poly))
		{
			Bridge *b = new Bridge(info, 0, Rva01336E50EmptyString, (int)poly);
			rva003F8820(b, false);
			delete b;
			m_zones.markZonesDirty(0, true);
		}
		if (drawable->getSecondBridge(&info, &poly))
		{
			Bridge *b = new Bridge(info, 0, Rva01336E50EmptyString, (int)poly);
			rva003F8820(b, false);
			delete b;
			m_zones.markZonesDirty(0, true);
		}
	}

	Real height;
	PolygonTrigger *area = drawable->getWallArea(&height);
	if (!area)
		return;

	Real closest = 1000000.0f;
	Int layer = 1;
	for (i = 0; i < m_wallHeightCount; ++i)
	{
		Real distance = (Real)fabs(height - m_wallHeights[i]);
		if (distance < closest)
		{
			closest = distance;
			layer = i + 17;
		}
	}
	if (closest > WALL_HEIGHT_TOLERANCE)
	{
		if (closest < 9.9f && g_Va012F10A8 < 10)
		{
			++g_Va012F10A8;
			if (_bfme_debugReportingEnabled())
			{
				_bfme_debugRecordCallsite(1);
				TheBfmeAwakenDebug->v60();
				TheBfmeAwakenDebug->v6c(0, 0).v38(obj->getTemplate()->getName().str())
					.v38(" has a wall height of ").v20(height)
					.v38(" but there's already a wall with a height\nof ").v20(heightForLayer(layer))
					.v38(" defined by ").v38(nameForLayer(layer).str())
					.v38(" - maximum delta for considering two walls to\nbe equal is ").v20(WALL_HEIGHT_TOLERANCE)
					.v38("; needs to be fixed /").v34(layer).v4c(2);
			}
		}
		if (m_wallHeightCount < 64)
		{
			m_wallHeights[m_wallHeightCount] = height;
			m_wallNames[m_wallHeightCount] = obj->getTemplate()->getName();
			layer = m_wallHeightCount + 17;
			++m_wallHeightCount;
		}
		else if (!g_Va012F10A4)
		{
			g_Va012F10A4 = true;
			if (_bfme_debugReportingEnabled())
			{
				_bfme_debugRecordCallsite(1);
				TheBfmeAwakenDebug->v60();
				TheBfmeAwakenDebug->v6c(0, 0)
					.v38("Ran out of wall entries; too many walls with different heights on map").v4c(2);
			}
		}
	}
	if (height > heightForLayer(layer))
	{
		heightForLayer(layer) = height;
		nameForLayer(layer) = obj->getTemplate()->getName();
	}

	IRegion2D world;
	area->getBounds(&world);
	IRegion2D cellBounds;
	cellBounds.lo.x = REAL_TO_INT_FLOOR(world.lo.x / 10) - 2;
	cellBounds.lo.y = REAL_TO_INT_FLOOR(world.lo.y / 10) - 2;
	cellBounds.hi.x = REAL_TO_INT_CEIL(world.hi.x / 10) + 2;
	cellBounds.hi.y = REAL_TO_INT_CEIL(world.hi.y / 10) + 2;
	const IRegion2D &extent = m_extent;
	Int loX = extent.lo.x;
	_WriteBarrier();
	if (cellBounds.lo.x < loX)
		cellBounds.lo.x = extent.lo.x;
	if (cellBounds.lo.y < extent.lo.y)
		cellBounds.lo.y = extent.lo.y;
	if (cellBounds.hi.x > extent.hi.x)
		cellBounds.hi.x = extent.hi.x;
	if (cellBounds.hi.y > extent.hi.y)
		cellBounds.hi.y = extent.hi.y;
	m_zones.markZonesDirty(&cellBounds, false);

	if (insert)
	{
		m_wallIDs.insert(obj->getID());
		_STL::vector<ICoord2D> changed;
		for (j = cellBounds.lo.y; j <= cellBounds.hi.y; ++j)
		{
			for (i = cellBounds.lo.x; i <= cellBounds.hi.x; ++i)
			{
				if (rva003F8070(i, j, &m_map[i][j], area, layer, insert))
				{
					ICoord2D cell = { i, j };
					changed.push_back(cell);
				}
			}
		}
		for (j = cellBounds.lo.y; j <= cellBounds.hi.y; ++j)
		{
			for (i = cellBounds.lo.x; i <= cellBounds.hi.x; ++i)
			{
				Int current = m_map[i][j].getLayer();
				if (current == layer)
					m_map[i][j].setPinched(false);
				if (m_map[i][j].getType() == 0)
				{
					Int count = 0;
					for (Int k = i - 1; k < i + 2; ++k)
					{
						if (k < m_extent.lo.x || k > m_extent.hi.x)
							continue;
						for (Int l = j - 1; l < j + 2; ++l)
						{
							if (l < m_extent.lo.y || l > m_extent.hi.y)
								continue;
							if (k == i && j == l)
								continue;
							if (m_map[k][l].getLayer() != current)
								++count;
						}
					}
					if (count > 1)
						m_map[i][j].setPinched(true);
				}
			}
		}
		for (_STL::vector<ICoord2D>::iterator p = changed.begin(); p != changed.end(); ++p)
		{
			Int x = p->x;
			Int y = p->y;
			if (m_map[x][y].getPinched() && m_map[x][y].getType() == 0)
				m_map[x][y].setType(5);
			m_map[x][y].setPinched(false);
		}
	}
	else
	{
		{
			Rva000EEC50Key id = obj->getID();
			_STL::_Rb_tree_node_base *found;
			((BfmeTableNY &)m_wallIDs).bfmeFindNY((BfmeNodeNY **)&found, (void **)&id);
			if (found != m_wallIDs.end()._M_node)
				m_wallIDs.erase(WallIDSet::iterator((_STL::_Rb_tree_node<Rva000EEC50Key> *)found));
		}
		Int row = cellBounds.lo.y;
		if (row <= cellBounds.hi.y)
		{
			for (j = row; j <= cellBounds.hi.y; ++j)
			{
				for (i = cellBounds.lo.x; i <= cellBounds.hi.x; ++i)
				{
					if (m_map[i][j].getPinched())
					{
						Int current = m_map[i][j].getLayer();
						Int count = 0;
						for (Int k = i - 1; k < i + 2; ++k)
						{
							if (k < m_extent.lo.x || k > m_extent.hi.x)
								continue;
							for (Int l = j - 1; l < j + 2; ++l)
							{
								if (l < m_extent.lo.y || l > m_extent.hi.y)
									continue;
								if (k == i && j == l)
									continue;
								if (m_map[k][l].getLayer() != current)
									++count;
							}
						}
						if (count > 1)
							m_map[i][j].setPinched(false);
					}
				}
			}
			row = *(volatile Int *)&cellBounds.lo.y;
		}
		for (j = row; j <= cellBounds.hi.y; ++j)
		{
			for (i = cellBounds.lo.x; i <= cellBounds.hi.x; ++i)
			{
				PathfindCell *cell = &m_map[i][j];
				if (cell->getLayer() == layer)
				{
					cell->setType(0);
					cell->m_packed = (cell->m_packed & 0xffe8007f) | 0x40;
				}
			}
		}
		for (WallIDSet::iterator it = m_wallIDs.begin(); it != m_wallIDs.end(); ++it)
		{
			Object *other = TheBfmeGameLogic->findObjectByID(*it);
			if (!other || (other->m_status & 1))
				continue;
			Drawable *otherDrawable = other->getDrawable();
			if (!otherDrawable)
				continue;
			Real otherHeight;
			PolygonTrigger *otherArea = otherDrawable->getWallArea(&otherHeight);
			if (!otherArea)
				continue;
			IRegion2D otherWorld;
			otherArea->getBounds(&otherWorld);
			IRegion2D otherCells;
			otherCells.lo.x = REAL_TO_INT_FLOOR(otherWorld.lo.x / 10) - 2;
			otherCells.lo.y = REAL_TO_INT_FLOOR(otherWorld.lo.y / 10) - 2;
			otherCells.hi.x = REAL_TO_INT_CEIL(otherWorld.hi.x / 10) + 2;
			otherCells.hi.y = REAL_TO_INT_CEIL(otherWorld.hi.y / 10) + 2;
			if (otherCells.lo.x <= cellBounds.hi.x && otherCells.hi.x >= cellBounds.lo.x &&
				otherCells.lo.y <= cellBounds.hi.y && otherCells.hi.y >= cellBounds.lo.y)
			{
				ClassifyWall(other, true);
				otherArea->destroy(1);
			}
		}
	}
	area->destroy(1);
}
