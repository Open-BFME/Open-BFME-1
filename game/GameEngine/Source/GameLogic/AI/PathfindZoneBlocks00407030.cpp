// cl: /DNDEBUG /MD /O2 /Iinputs/reference/shims/pathfind
// stlport

// Rva00407030::process (0x00407030, 3,949 bytes): builds the zone equivalency
// tables of one block of pathfinding cells.
//
// It finds the block's lowest and highest zone, then fills twelve rows of five
// tables. Row k uses the level threshold k%3 and the two flags (k/3)&1 and
// (k/6)&1. Within a row, tables 1, 2 and 0 join two zones whose cells have the
// same type and layer, where type zero counts as 1, 3 and 2. Table 3 joins
// zones that agree on being of type 2, and table 4 wants the raw type and layer
// to be equal. Joining replaces the higher of the two numbers by the lower one.
//
// The flag at VA 0x012B4D2C chooses where the pairs come from: the manager's
// map of zone pairs, or the neighbouring cells to the left and above.
//
// KEEP_USE is a test that leaves no code behind: both arms hold only a compiler
// barrier. The compiler hands out registers by how often a value is used, and
// retail's choice needs one more use of these values. What the original source
// did there is not known.
#include "GameLogic/AIPathfind.h"
#include <map>

void __cdecl operator delete[](void *);
void *__cdecl operator new[](unsigned int);
extern "C" void __cdecl _ReadWriteBarrier(void);
#define KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

class PathfindZoneManager;
typedef unsigned short U16;

struct Cell00406EC0
{
	char pad00[10];
	U16 zone;
	unsigned type : 3, pad03 : 3, layer : 6, connect : 6, pad18 : 2, bit20 : 1, bit21 : 1, bits22 : 2;

	bool b20() const { return bit20; }
	bool b21() const { return bit21; }
	unsigned getZone() const { return zone; }
};

struct Rva00407030Record
{
	U16 type;
	int layer;
	int connect;
	bool bit20, bit21;
	U16 bits22;
};

struct Rva00407030Pair
{
	Rva00407030Record a, b;
};

class PairMerge00406EC0
{
public:
	void merge(const PathfindCell *, const PathfindCell *);

	const Rva00407030Pair *lookup(U16 za, U16 zb)
	{
		if (zb == za)
			return 0;
		if (za > zb)
		{
			U16 t = za;
			za = zb;
			zb = t;
		}
		unsigned key = (unsigned(za) << 16) | zb;
		_STL::map<unsigned, Rva00407030Pair>::const_iterator it = pairs.find(key);
		if (it == pairs.end())
			return 0;
		return &it->second;
	}

	char pad00[0x235FC];
	_STL::map<unsigned, Rva00407030Pair> pairs;
};

extern "C" bool __identifier("?zonePairsFromMapCells@@3_NA");
#define g_Va012B4D2C __identifier("?zonePairsFromMapCells@@3_NA")

class Rva00407030
{
public:
	void process(PathfindCell **map, const IRegion2D &bounds, const IRegion2D &globalBounds, PathfindZoneManager *owner);

	char pad00[0x130];
	U16 first, count;
	U16 *tables[12][5];
	char tail[4];
};

static __forceinline void resolveBlockZones(int srcZone, int targetZone, U16 *ze, int count)
{
	if (targetZone < srcZone)
	{
		for (int i = 0; i < count; ++i)
			if (ze[i] == srcZone)
				ze[i] = targetZone;
	}
	else
	{
		for (int i = 0; i < count; ++i)
			if (ze[i] == targetZone)
				ze[i] = srcZone;
	}
}

static __forceinline void applyBlockZone(U16 target, U16 source, U16 *ze, int firstZone, int count)
{
	U16 srcZone = ze[source - firstZone];
	U16 targetZone = ze[target - firstZone];
	if (targetZone == srcZone)
		return;
	resolveBlockZones(srcZone, targetZone, ze, count);
}

static __forceinline void applyBlockZone(const Cell00406EC0 &target, const Cell00406EC0 &source, U16 *ze, int firstZone, int count)
{
	int srcZone = ze[source.getZone() - firstZone];
	int targetZone = ze[target.getZone() - firstZone];
	if (targetZone == srcZone)
		return;
	resolveBlockZones(srcZone, targetZone, ze, count);
}

// The same join with the zone numbers passed by value.
static __forceinline void applyBlockZoneIds(int target, int source, U16 *ze, int firstZone, int count)
{
	int srcZone = ze[source - firstZone];
	int targetZone = ze[target - firstZone];
	if (targetZone == srcZone)
		return;
	resolveBlockZones(srcZone, targetZone, ze, count);
}

// The first join of a pair from the map.
static __forceinline void applyFirstPair(U16 target, U16 source, U16 *ze, int firstZone, int count)
{
	U16 srcZone = ze[source - firstZone];
	U16 targetZone = ze[target - firstZone];
	if (targetZone == srcZone)
		return;
	KEEP_USE(source)
	int from = srcZone;
	const int to = targetZone;
	if (to < from)
	{
		for (int i = 0; i < count; ++i)
			if (ze[i] == from)
				ze[i] = to;
	}
	else
	{
		for (int i = 0; i < count; ++i)
		{
			int z = ze[i];
			if (z == to)
				ze[i] = from;
		}
	}
}

static __forceinline bool compatible(const Cell00406EC0 &a, const Cell00406EC0 &b, int n, bool p, bool q)
{
	bool ok;
	ok = true;
	if (n > 0)
	{
		if (((int)a.bits22 > n) != ((int)b.bits22 > n))
			ok = false;
	}
	if (p)
	{
		if (b.b20() != a.b20())
			ok = false;
	}
	if (q)
	{
		if (b.b21() != a.b21())
			ok = false;
	}
	return ok;
}

static __forceinline bool compatible(const Rva00407030Record &a, const Rva00407030Record &b, int n, bool p, bool q)
{
	if (n > 0 && ((int)a.bits22 > n) != ((int)b.bits22 > n))
		return false;
	if (p && a.bit20 != b.bit20)
		return false;
	if (q && a.bit21 != b.bit21)
		return false;
	return true;
}

template<class T> static __forceinline bool same(const T &a, const T &b, int fallback)
{
	int x = a.type == 0 ? fallback : a.type;
	int y = b.type == 0 ? fallback : b.type;
	return x == y && a.layer == b.layer;
}

static __forceinline bool same(const Cell00406EC0 &a, const Cell00406EC0 &b, int fallback)
{
	int x = a.type == 0 ? fallback : a.type;
	int y = b.type == 0 ? fallback : b.type;
	return x == y && b.layer == a.layer;
}

static __forceinline bool plain(const Cell00406EC0 &a, const Cell00406EC0 &b)
{
	return a.type == b.type && a.layer == b.layer;
}

void Rva00407030::process(PathfindCell **pmap, const IRegion2D &bounds, const IRegion2D &globalBounds, PathfindZoneManager *owner)
{
	Cell00406EC0 **map = (Cell00406EC0 **)pmap;
	int i, j;
	unsigned minZone = map[bounds.lo.x][bounds.lo.y].getZone();
	unsigned maxZone = minZone;

	for (j = bounds.lo.y; j <= bounds.hi.y; j++)
		for (i = bounds.lo.x; i <= bounds.hi.x; i++)
		{
			Cell00406EC0 *cell = &map[i][j];
			unsigned zone = (U16)cell->getZone();
			if (minZone > zone)
				minZone = zone;
			KEEP_USE(owner)
			if (maxZone < zone)
				maxZone = zone;
			KEEP_USE(i)
			if (g_Va012B4D2C)
			{
				if (i > globalBounds.lo.x)
					((PairMerge00406EC0 *)owner)->merge((const PathfindCell *)cell, (const PathfindCell *)&map[i - 1][j]);
				if (j > globalBounds.lo.y)
					((PairMerge00406EC0 *)owner)->merge((const PathfindCell *)cell, (const PathfindCell *)&map[i][j - 1]);
			}
		}

	first = minZone;
	count = 1 + maxZone - minZone;
	for (i = 0; i < 5; ++i)
		for (j = 0; j < 12; ++j)
		{
			delete [] tables[j][i];
			tables[j][i] = count < 2 ? 0 : new U16[count];
		}
	if (count == 1)
		return;

	int k;
	for (k = 0; k < 12; ++k)
	{
		unsigned f = k / 3;
		int n = k % 3;
		bool p = f & 1, q = (f >> 1) & 1;

		for (i = 0; i < count; ++i)
		{
			for (j = 0; j < 5; ++j)
				tables[k][j][i] = i + first;
			KEEP_USE(i)
		}

		if (g_Va012B4D2C)
		{
			PairMerge00406EC0 *manager = (PairMerge00406EC0 *)owner;
			for (int j = 1; j < count; ++j)
				for (int i = 0; i < j; ++i)
				{
					const Rva00407030Pair *pair = manager->lookup(i + first, j + first);
					if (pair && compatible(pair->a, pair->b, n, p, q))
					{
						if (same(pair->a, pair->b, 1))
							applyFirstPair((U16)(i + first), (U16)(j + first), tables[k][1], first, count);
						if (same(pair->a, pair->b, 3))
							applyBlockZone(i + first, j + first, tables[k][2], first, count);
						if (same(pair->a, pair->b, 2))
							applyBlockZone(i + first, j + first, tables[k][0], first, count);
						if ((pair->a.type == 2) == (pair->b.type == 2))
							applyBlockZone(i + first, j + first, tables[k][3], first, count);
						if (pair->a.type == pair->b.type && pair->a.layer == pair->b.layer)
							applyBlockZone(i + first, j + first, tables[k][4], first, count);
					}
				}
		}
		else
		{
			for (int j = bounds.lo.y; j <= bounds.hi.y; ++j)
				for (i = bounds.lo.x; i <= bounds.hi.x; ++i)
				{
					const Cell00406EC0 &cell = map[i][j];
					if (i > bounds.lo.x)
					{
						if (cell.getZone() != map[i - 1][j].getZone() && compatible(cell, map[i - 1][j], n, p, q))
						{
							if (same(cell, map[i - 1][j], 1))
								applyBlockZoneIds(cell.getZone(), map[i - 1][j].getZone(), tables[k][1], first, count);
							if (same(cell, map[i - 1][j], 3))
								applyBlockZone(cell, map[i - 1][j], tables[k][2], first, count);
							if (same(cell, map[i - 1][j], 2))
								applyBlockZone(cell, map[i - 1][j], tables[k][0], first, count);
							if ((cell.type == 2) == (map[i - 1][j].type == 2))
								applyBlockZone(cell, map[i - 1][j], tables[k][3], first, count);
							if (plain(cell, map[i - 1][j]))
								applyBlockZone(cell, map[i - 1][j], tables[k][4], first, count);
						}
					}
					if (j > bounds.lo.y)
					{
						if (cell.getZone() != map[i][j - 1].getZone() && compatible(cell, map[i][j - 1], n, p, q))
						{
							if (same(cell, map[i][j - 1], 1))
								applyBlockZoneIds(cell.getZone(), map[i][j - 1].getZone(), tables[k][1], first, count);
							if (same(cell, map[i][j - 1], 3))
								applyBlockZone(cell, map[i][j - 1], tables[k][2], first, count);
							if (same(cell, map[i][j - 1], 2))
								applyBlockZone(cell, map[i][j - 1], tables[k][0], first, count);
							if ((cell.type == 2) == (map[i][j - 1].type == 2))
								applyBlockZone(cell, map[i][j - 1], tables[k][3], first, count);
							if (cell.type == map[i][j - 1].type && map[i][j - 1].layer == cell.layer)
								applyBlockZone(cell, map[i][j - 1], tables[k][4], first, count);
						}
					}
				}
		}
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?merge@PairMerge00406EC0@@QAEXPBVPathfindCell@@0@Z=?merge@PairMerge00406EC0@@QAEXPBUPathfindCell@@0@Z")

// Same byte, defined under its row name in PathfindProfileZones00404B10.cpp.
