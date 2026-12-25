// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// PathfindZoneManager::bfmeBuildProfileZones (0x00404B10, 3,209 bytes): joins
// the zones of the whole map for the twelve movement profiles, a slice of the
// work (startPercent to endPercent) at a time. The name is not proved.
//
// Profile k uses the level threshold k%3 and the two flags (k/3)&1 and
// (k/6)&1. Tables 2, 3, 1 and 4 join two zones whose cells have the same type
// and layer, where type zero counts as 1, 3, 2 and 4. Table 5 joins zones that
// agree on being of type 2, and table 0 wants the raw type to be equal and the
// layers equal or connected. Its sibling 0x00407030 does the same for one block.
//
// KEEP_USE is a test that leaves no code behind: both arms hold only a compiler
// barrier. The compiler hands out registers by how often a value is used, and
// retail's choice needs one more use of k at the end of the loop. What the
// original source did there is not known.
#include <map>

extern "C" void __cdecl _ReadWriteBarrier(void);
#define KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

typedef unsigned short U16;
typedef U16 zoneStorageType;

struct BfmeZoneRegion
{
	int loX, loY, hiX, hiY;
};

struct BfmeZoneCell
{
	char pad00[10];
	U16 zone;
	unsigned type : 3, pad03 : 3, layer : 6, connect : 6, pad18 : 2, bit20 : 1, bit21 : 1, bits22 : 2;
	bool b20() const { return bit20; }
	bool b21() const { return bit21; }
	unsigned getZone() const { return zone; }
	int getConnect() const { return connect; }
	int getLayer() const { return layer; }
	int getType() const { return type; }
};

struct BfmeZoneLayer
{
	char pad00[0x30];
	U16 zone;
	char tail[0x12];
};

void bfmeResolveZones(int sourceZone, int targetZone,
	zoneStorageType *zoneEquivalency, zoneStorageType *zoneListHeads,
	zoneStorageType *zoneListNext);
// The callee's matched definition takes five arguments; these callers also push
// the zone count (24 bytes of cleanup), so the call goes through a six-argument type.
typedef void (__cdecl *BfmeResolveZonesSized)(int, int, unsigned short *, unsigned short *, unsigned short *, int);
#define BFME_RESOLVE_ZONES ((BfmeResolveZonesSized)bfmeResolveZones)
bool zonePairsFromMapCells = true;

struct Record
{
	U16 type;
	int layer;
	int connect;
	bool bit20, bit21;
	U16 bits22;
};


struct Pair
{
	Record a, b;
};

typedef _STL::map<unsigned, Pair> PairMap;
class PathfindZoneManager
{
public:
	void bfmeBuildProfileZones(BfmeZoneCell **map, BfmeZoneLayer *layers, const BfmeZoneRegion &bounds, int startPercent, int endPercent);
private:
	unsigned char pad[0x23298];
	int m_maxZone;
	zoneStorageType *m_zoneEquivalency[12][6];
	zoneStorageType *m_zoneListHeads[12][6];
	zoneStorageType *m_zoneListNext[12][6];
	PairMap m_pairs;
	PairMap::iterator m_current;
};
#define RESOLVE(a, b, t) BFME_RESOLVE_ZONES(a, b, m_zoneEquivalency[k][t], \
	m_zoneListHeads[k][t], m_zoneListNext[k][t], m_maxZone)

static __forceinline bool compatible(const BfmeZoneCell &a, const BfmeZoneCell &b, int n, bool p, bool q)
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
		if (a.b20() != b.b20())
			ok = false;
	}
	if (q)
	{
		if (a.b21() != b.b21())
			ok = false;
	}
	return ok;
}

static __forceinline bool compatible(const Record &a, const Record &b, int n, bool p, bool q)
{
	if (n > 0 && ((int)a.bits22 > n) != ((int)b.bits22 > n))
		return false;
	if (p && a.bit20 != b.bit20)
		return false;
	if (q && a.bit21 != b.bit21)
		return false;
	return true;
}

template<class T> static __forceinline bool same(const T &a, const T &b, int f)
{
	int x = a.type == 0 ? f : a.type;
	int y = b.type == 0 ? f : b.type;
	return x == y && a.layer == b.layer;
}

static __forceinline bool same(const BfmeZoneCell &a, const BfmeZoneCell &b, int f)
{
	int x = a.type == 0 ? f : a.type;
	int y = b.getType() == 0 ? f : b.getType();
	return x == y && a.getLayer() == b.getLayer();
}

template<class T> static __forceinline bool joined(const T &a, const T &b)
{
	return a.type == b.type && (a.layer == b.layer || a.layer == b.connect || a.connect == b.layer || (a.connect == 16 && b.connect == 16));
}

void PathfindZoneManager::bfmeBuildProfileZones(BfmeZoneCell **map, BfmeZoneLayer *layers, const BfmeZoneRegion &bounds, int startPercent, int endPercent)
{
	int j, i, k;
	if (startPercent == 0)
	{
		for (int i = 0; i < 6; ++i)
			for (j = 0; j < 12; ++j)
				for (unsigned z = 0; z < m_maxZone; ++z)
				{
					m_zoneEquivalency[j][i][z] = z;
					m_zoneListHeads[j][i][z] = z;
					m_zoneListNext[j][i][z] = 0xffff;
				}
		m_current = m_pairs.begin();
	}
	int firstObject = m_pairs.size() * startPercent / 100;
	int lastObject = m_pairs.size() * endPercent / 100;
	int width = bounds.hiY - bounds.loY + 1;
	int firstY = bounds.loY + width * startPercent / 100;
	int lastY = bounds.loY + width * endPercent / 100;
	for (k = 0; k < 12; ++k)
	{
		unsigned f = k / 3;
		int n = k % 3;
		bool p = f & 1, q = (f >> 1) & 1;
		if (zonePairsFromMapCells)
		{
			for (int j = firstY; j < lastY; ++j)
				for (i = bounds.loX; i <= bounds.hiX; ++i)
			{
				const BfmeZoneCell &cell = map[i][j];
				int connect = cell.getConnect();
				if (connect >= 2 && connect <= 15 && cell.type == 0)
					RESOLVE(cell.zone, layers[connect].zone, 0);
			}
			PairMap::iterator it = m_current;
			for (i = firstObject; i < lastObject; ++i)
			{
				unsigned key = it->first;
				U16 za = key >> 16, zb = key & 0xffff;
				const Pair *pr = &it->second;
				if (compatible(pr->a, pr->b, n, p, q))
				{
					if (same(it->second.a, it->second.b, 1))
						RESOLVE(za, zb, 2);
					if (same(pr->a, pr->b, 3))
						RESOLVE(za, zb, 3);
					if (same(pr->a, pr->b, 2))
						RESOLVE(za, zb, 1);
					if (same(it->second.a, it->second.b, 4))
						RESOLVE(za, zb, 4);
					if ((it->second.a.type == 2) == (it->second.b.type == 2))
						RESOLVE(za, zb, 5);
					if (joined(pr->a, pr->b))
						RESOLVE(za, zb, 0);
				}
				++it;
			}
			if (k == 11) m_current = it;
		}
		else
		{
			for (int j = firstY; j < lastY; ++j)
				for (int i = bounds.loX; i <= bounds.hiX; ++i)
			{
				const BfmeZoneCell &cell = map[i][j];
				int connect = cell.getConnect();
				if (connect >= 2 && connect <= 15 && cell.type == 0)
					RESOLVE(cell.zone, layers[connect].zone, 0);
				unsigned cz = cell.zone;
				if (i > bounds.loX)
				{
					unsigned oz = map[i - 1][j].zone;
					if (cz != oz && compatible(cell, map[i - 1][j], n, p, q))
					{
						if (same(cell, map[i - 1][j], 1))
							RESOLVE(cz, oz, 2);
						if (same(cell, map[i - 1][j], 3))
							RESOLVE(cz, oz, 3);
						if (same(cell, map[i - 1][j], 2))
							RESOLVE(cz, oz, 1);
						if (same(cell, map[i - 1][j], 4))
							RESOLVE(cz, oz, 4);
						if ((cell.type == 2) == (map[i - 1][j].type == 2))
							RESOLVE(cz, oz, 5);
						if (joined(cell, map[i - 1][j]))
							RESOLVE(cz, oz, 0);
					}
				}
				if (j > bounds.loY)
				{
					int lz = map[i][j - 1].getZone();
					if (cz != lz && compatible(cell, map[i][j - 1], n, p, q))
					{
						if (same(cell, map[i][j - 1], 1))
							RESOLVE(cz, lz, 2);
						if (same(cell, map[i][j - 1], 3))
							RESOLVE(cz, lz, 3);
						if (same(cell, map[i][j - 1], 2))
							RESOLVE(cz, lz, 1);
						if (same(cell, map[i][j - 1], 4))
							RESOLVE(cz, lz, 4);
						if ((cell.type == 2) == (map[i][j - 1].type == 2))
							RESOLVE(cz, lz, 5);
						if (joined(cell, map[i][j - 1]))
							RESOLVE(cz, lz, 0);
					}
				}
			}
		}
		KEEP_USE(k)
	}
}
