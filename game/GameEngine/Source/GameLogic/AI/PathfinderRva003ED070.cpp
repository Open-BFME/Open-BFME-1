// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x003ED070: Pathfinder::rva003ED070, an address-named zone test.  The
// matched candidate search at 0x003EE2B0 calls it through ILT 0x0002F798 with
// an object, a start zone, a goal zone and an optional locomotor set.
//
// It answers whether the object can get from the start zone to the goal zone
// by way of map waypoints.  First it finds the zone of every usable waypoint,
// then it searches breadth first over the waypoint links until the goal zone
// comes out of the queue.
#define _STLP_NO_EXCEPTIONS 1
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <deque>
#include <map>
#include <set>

typedef int Int;
typedef bool Bool;
typedef unsigned short zoneStorageType;
typedef unsigned short UnsignedShort;

#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

enum PathfindLayerEnum { LAYER_INVALID = 0, LAYER_GROUND = 1 };

struct PathfindMovementProfile
{
	Int acceptableSurfaces;
	Bool terrainOnly;
	Bool crusher;
	Int layer;
};

class PathfindCell
{
public:
	UnsignedShort getZone() const { return m_zone; }
	void *m_info;
	Int m_field04;
	UnsignedShort m_zone;
};

class PathfindZoneManager
{
public:
	UnsignedShort getEffectiveZone(const PathfindMovementProfile &profile, UnsignedShort zone) const;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
	void *m_vtable;
	Overridable *m_next;
	unsigned char m_pad08[0x444 - 8];
	Int m_maxLayer;
	unsigned char m_pad448[0x4cc - 0x448];
	Bool m_flag4cc;
};
struct TemplateRef
{
	const Overridable *operator->() const
	{
		if (!m_p) return 0;
		if (m_p->m_next) return m_p->m_next->getFinalOverride();
		return m_p;
	}
	Overridable *m_p;
};

class Rva001BF140ByteField { public: unsigned char get() const; };

class LocomotorSet { public: Int getValidSurfaces() const { return m_validSurfaces; } unsigned char m_pad[0x10]; Int m_validSurfaces; };
class AIUpdateInterface { public: unsigned char m_pad[0x1a8]; LocomotorSet m_set; };
class Object
{
public:
	Bool bfmeIsComputerControlled() const;
	AIUpdateInterface *getAI() const { return m_ai; }
	void *m_vtable;
	TemplateRef m_template;
	unsigned char m_pad08[0x204 - 8];
	AIUpdateInterface *m_ai;
};

class Waypoint
{
public:
	Bool isValidUnitType(const Object *object) const;
	const Coord3D *getLocation() const { return &m_location; }
	Waypoint *getNext() const { return m_next; }
	Int getNumLinks() const { return m_numLinks; }
	Waypoint *getLink(Int i) const { if (i >= 0 && i < 8) return m_links[i]; return 0; }
	unsigned char m_pad00[0xc];
	Coord3D m_location;
	unsigned char m_pad18[4];
	Waypoint *m_next;
	Waypoint *m_links[8];
	unsigned char m_pad40[8];
	Bool m_flag48;
	unsigned char m_pad49[3];
	Int m_numLinks;
	unsigned char m_pad50[0x10];
	Int m_kind;
};
class TerrainLogic
{
public:
	virtual void _slot00() = 0;
	virtual void _slot04() = 0;
	virtual void _slot08() = 0;
	virtual void _slot0c() = 0;
	virtual void _slot10() = 0;
	virtual void _slot14() = 0;
	virtual void _slot18() = 0;
	virtual void _slot1c() = 0;
	virtual void _slot20() = 0;
	virtual void _slot24() = 0;
	virtual void _slot28() = 0;
	virtual void _slot2c() = 0;
	virtual void _slot30() = 0;
	virtual void _slot34() = 0;
	virtual void _slot38() = 0;
	virtual void _slot3c() = 0;
	virtual void _slot40() = 0;
	virtual void _slot44() = 0;
	virtual void _slot48() = 0;
	virtual void _slot4c() = 0;
	virtual void _slot50() = 0;
	virtual void _slot54() = 0;
	virtual void _slot58() = 0;
	virtual void _slot5c() = 0;
	virtual void _slot60() = 0;
	virtual void _slot64() = 0;
	virtual void _slot68() = 0;
	virtual void _slot6c() = 0;
	virtual void _slot70() = 0;
	virtual void _slot74() = 0;
	virtual Waypoint *getFirstWaypoint() = 0;
	virtual void _slot7c() = 0;
	PathfindLayerEnum getLayerForDestination(Object *object, const Coord3D *position);
};

extern TerrainLogic *TheTerrainLogic;

extern "C" void __cdecl _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
// Emits no code.  It adds one use of a variable, which decides the register the
// compiler gives it.
#define KEEP_USE(v) { if (v) _WriteBarrier(); else _WriteBarrier(); }

typedef _STL::multimap<Int, Waypoint *> ZoneWaypoints;
typedef _STL::map<Waypoint *, Int> WaypointZones;
// Retail calls the deque<void *> helpers here, not the deque<int> ones.
typedef _STL::deque<void *> ZoneQueue;

class Pathfinder
{
public:
	Bool worldToCell(const Coord3D *position, ICoord2D *cell);
	PathfindCell *getCell(PathfindLayerEnum layer, Int x, Int y);
	PathfindCell *cellAt(PathfindLayerEnum layer, const Coord3D *pos)
	{
		ICoord2D cell;
		if (worldToCell(pos, &cell))
			return 0;
		return getCell(layer, cell.x, cell.y);
	}
	Bool rva003ED070(Object *object, Int startZone, Int goalZone, LocomotorSet *locoSet);
	unsigned char m_prefix[0xc9c];
	PathfindZoneManager m_zoneManager;
};

Bool Pathfinder::rva003ED070(Object *object, Int startZone, Int goalZone, LocomotorSet *locoSet)
{
	if (((Rva001BF140ByteField *)object)->get())
		return false;
	AIUpdateInterface *ai = object->getAI();
	if (ai == 0 && locoSet == 0)
		return false;
	Int surfaces = locoSet ? locoSet->getValidSurfaces() : ai->m_set.getValidSurfaces();
	Int maxLayer = object->m_template->m_maxLayer;
	Bool flag = object->m_template->m_flag4cc;
	Bool computer = object->bfmeIsComputerControlled();
	PathfindMovementProfile profile;
	profile.terrainOnly = !flag;
	profile.crusher = computer;
	profile.acceptableSurfaces = surfaces;
	profile.layer = --maxLayer;

	ZoneWaypoints zoneWaypoints;
	WaypointZones waypointZones;

	Waypoint *wp = TheTerrainLogic->getFirstWaypoint();
	for (; wp; wp = wp->getNext())
	{
		if (!wp->m_flag48)
			continue;
		if (wp->m_kind != 1 && wp->m_kind != 2 && wp->m_kind != 3 && wp->m_kind != 4)
			continue;
		if (!wp->isValidUnitType(object))
			continue;

		TerrainLogic *terrain = TheTerrainLogic;
		const Coord3D *location = wp->getLocation();
		KEEP_USE(terrain)
		PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(0, location);
		PathfindCell *cell = cellAt(layer, wp->getLocation());
		if (!cell)
			continue;

		Int zone = m_zoneManager.getEffectiveZone(profile, cell->getZone());
		zoneWaypoints.insert(ZoneWaypoints::value_type(zone, wp));
		waypointZones[wp] = zone;
	}

	ZoneQueue queue;
	_STL::set<Int> visited;
	queue.push_back((void *const &)startZone);
	visited.insert(startZone);
	while (!queue.empty())
	{
		Int zone = (Int)queue.front();
		queue.pop_front();
		if (zone == goalZone)
			return true;
		_STL::pair<ZoneWaypoints::iterator, ZoneWaypoints::iterator> range = zoneWaypoints.equal_range(zone);
		ZoneWaypoints::iterator &it = range.first;
		while (it != range.second)
		{
			Waypoint *wp = (*it).second;
			++it;
			for (Int i = 0; i < wp->getNumLinks(); ++i)
			{
				Waypoint *link = wp->getLink(i);
				WaypointZones::iterator found = waypointZones.find(link);
				if (found != waypointZones.end())
				{
					Int linkZone = (*found).second;
					if (visited.find(linkZone) == visited.end())
					{
						visited.insert(linkZone);
						queue.push_back((void *const &)linkZone);
					}
				}
			}
		}
	}
	return false;
}
