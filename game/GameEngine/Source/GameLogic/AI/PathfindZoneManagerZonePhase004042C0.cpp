// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /O2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// RVA 0x004042C0: the dirty-region version of the initial zone pass at 0x00405E80.
// The dispatcher at 0x00408CD0 calls it in its first state when the manager's list of
// dirty regions (+0x23618) is not empty. It hands out new zone numbers above the
// zones already in use (+0x23634) to the cells of every 16x16 block that a dirty
// region touches, and joins a cell with its left and upper neighbours when they match.
#include <vector>
#include "region.h"

typedef unsigned char Byte;
typedef unsigned short UShort;

class PathfindCell
{
public:
	char opaque00[0x08];
	UShort previousZone;
	UShort zone;
	union { unsigned int properties; struct {
 unsigned type:3, unused03:3, layer06:6, layer12:6, unused18:2, flag20:1, flag21:1, field22:2;
}; };
};

struct Rva004042C0ZoneBlock
{
	char opaque00[0x224];
	Byte interactsWithBridge;
	char opaque225[3];
};

class Rva004042C0DebugReport
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual Rva004042C0DebugReport *addMessage(const char *text);
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void finish(int severity);
};

struct Rva00889690Obj
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void beginReport();
	virtual void slot64(); virtual void slot68();
	virtual Rva004042C0DebugReport *startReport(void *a, void *b);
};

// Retail 0x01336E5C is ?g_Rva00F36E5C@@3PAXA (data_rows.csv,
// debug/Rva00F36E5C.cpp); g_rva00889690 was only a pin.
extern void *g_Rva00F36E5C;
#define g_rva00889690 ( *(Rva00889690Obj **)&g_Rva00F36E5C )
extern void __cdecl _bfme_debugRecordCallsite(int kind);
extern void __cdecl bfmeResolveZones(int sourceZone, int targetZone,
	UShort *zoneEquivalency18, UShort *zoneListHeadsBB98, UShort *zoneListNext17718);
// The callee's matched definition takes five arguments; these callers also push
// the zone count (24 bytes of cleanup), so the call goes through a six-argument type.
typedef void (__cdecl *BfmeResolveZonesSized)(int, int, unsigned short *, unsigned short *, unsigned short *, int);
#define BFME_RESOLVE_ZONES ((BfmeResolveZonesSized)bfmeResolveZones)

class PathfindZoneManager
{
private:
	char opaque00000[0x18];
	UShort zoneEquivalency18[24000];
	UShort zoneListHeadsBB98[24000];
	UShort zoneListNext17718[24000];
	unsigned maxZone;
	char opaque2329C[0x37c];
	_STL::vector<IRegion2D> dirtyRegions;
	char opaque23624[4];
	Rva004042C0ZoneBlock **zoneBlocks;
	char opaque2362C[8];
	unsigned zonesInUse;

    static __forceinline bool compatible(const PathfindCell &a, const PathfindCell &b)
    {
        return a.type == b.type &&
            (a.layer06 == b.layer06 || a.layer06 == b.layer12 ||
             a.layer12 == b.layer06 || (a.layer12 == 16 && b.layer12 == 16)) &&
            (bool)a.flag20 == (bool)b.flag20 && (bool)a.flag21 == (bool)b.flag21 && a.field22 == b.field22;
    }

	static __forceinline void applyZone(PathfindCell &target, const PathfindCell &source,
        UShort *zoneEquivalency18, UShort *zoneListHeadsBB98, UShort *zoneListNext17718, unsigned maxZone)
	{
		int sourceZone = source.zone;
		int targetZone = target.zone;
		if (targetZone == 0)
		{
			target.zone = (UShort)sourceZone;
			return;
		}
		BFME_RESOLVE_ZONES(sourceZone, targetZone, zoneEquivalency18, zoneListHeadsBB98,
				zoneListNext17718, maxZone);
	}

	void bfmeZonePhase004042C0(PathfindCell **map, const IRegion2D &globalBounds);
};

void PathfindZoneManager::bfmeZonePhase004042C0(PathfindCell **map, const IRegion2D &globalBounds)
{
	maxZone = zonesInUse;
	for (unsigned zone = 0; zone < maxZone; ++zone)
		zoneEquivalency18[zone] = (UShort)zone;
	zoneListNext17718[0] = 0xFFFF;
	zoneListHeadsBB98[0] = 0xFFFF;

	for (unsigned region = 0; region < dirtyRegions.size(); ++region)
	{
		const IRegion2D &dirty = dirtyRegions[region];
		IRegion2D blocks;
		blocks.x_min = dirty.x_min / 16;
		blocks.y_min = dirty.y_min / 16;
		blocks.x_max = dirty.x_max / 16;
		blocks.y_max = dirty.y_max / 16;
		for (int yBlock = blocks.y_min; yBlock <= blocks.y_max; ++yBlock)
		{
			for (int xBlock = blocks.x_min; xBlock <= blocks.x_max; ++xBlock)
			{
				IRegion2D bounds;
				bounds.x_max = bounds.x_min = 0;	// dead stores, but they settle the reload order after the error report
				bounds.x_min = globalBounds.x_min + xBlock * 16;
				bounds.y_min = globalBounds.y_min + yBlock * 16;
				if (map[bounds.x_min][bounds.y_min].zone >= zonesInUse)
					continue;
				bounds.x_max = bounds.x_min + 15;
				bounds.y_max = bounds.y_min + 15;
				if (bounds.x_max > globalBounds.x_max)
					bounds.x_max = globalBounds.x_max;
				if (bounds.y_max > globalBounds.y_max)
					bounds.y_max = globalBounds.y_max;

				zoneBlocks[xBlock][yBlock].interactsWithBridge = 0;
				for (int y = bounds.y_min; y <= bounds.y_max; ++y)
				{
					for (int x = bounds.x_min; x <= bounds.x_max; ++x)
					{
						PathfindCell &cell = map[x][y];
						cell.zone = 0;
						zoneEquivalency18[cell.previousZone] = 0;
						if (x > bounds.x_min && compatible(cell, map[x - 1][y]))
							applyZone(cell, map[x - 1][y], zoneEquivalency18, zoneListHeadsBB98, zoneListNext17718, maxZone);
						if (y > bounds.y_min && compatible(cell, map[x][y - 1]))
							applyZone(cell, map[x][y - 1], zoneEquivalency18, zoneListHeadsBB98, zoneListNext17718, maxZone);
						if (cell.zone == 0)
						{
							cell.zone = (UShort)maxZone;
							zoneEquivalency18[maxZone] = (UShort)maxZone;
							zoneListHeadsBB98[maxZone] = (UShort)maxZone;
							zoneListNext17718[maxZone] = 0xFFFF;
							++maxZone;
							if (maxZone >= 24000)
							{
								_bfme_debugRecordCallsite(1);
								g_rva00889690->beginReport();
								Rva004042C0DebugReport *report =
									g_rva00889690->startReport(0, 0);
								report->addMessage("Ran out of pathfind zones.  SERIOUS ERROR! jba.")->finish(1);
								break;
							}
						}

						unsigned int connectLayer = (cell.properties >> 12) & 0x3F;
						if (connectLayer != 0 && connectLayer != 1 && (int)connectLayer < 16)
							zoneBlocks[xBlock][yBlock].interactsWithBridge = 1;
					}
				}
			}
		}
	}
}
