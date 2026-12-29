// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ?phase004085F0@PathfindZoneManager@@AAEXPAPAVPathfindCell@@ABUIRegion2D@@@Z, retail 0x004085F0
// (990 bytes, ret 8). The matched dirty-region dispatcher 0x00408CD0 calls it in its third state
// with this ABI; the name is address-derived.
//
// The first pass rebuilds every zone block that a dirty region touches and is not done yet. The
// second pass joins each region to the column of blocks right of it and the row of blocks above
// it, merging the zones of the cell pairs along the shared edge.
#include <vector>

#include "../../../../Libraries/Include/Lib/ICoord2D.h"
struct IRegion2D { ICoord2D lo; ICoord2D hi; };

class PathfindCell { public: unsigned char m_bytes[ 0x10 ]; };
class PathfindZoneManager;

enum { ZONE_BLOCK_SIZE = 16 };

class Rva00407030
{
public:
	// 0x00407030, ret 10h
	void process( PathfindCell **map, const IRegion2D &bounds, const IRegion2D &globalBounds, PathfindZoneManager *manager );
	unsigned char m_unmodelled_00[ 5 ];
	bool m_done;									// +0x05
	unsigned char m_unmodelled_06[ 0x228 - 6 ];
};

// ILT to the cell-pair merge 0x00406EC0. Its matched unit spells PathfindCell as a struct.
extern "C" void __identifier("?merge@PairMerge00406EC0@@QAEXPBUPathfindCell@@0@Z")() throw(...);

class PathfindZoneManager
{
	void phase004085F0( PathfindCell **map, const IRegion2D &globalBounds );
	__forceinline void merge( const PathfindCell *a, const PathfindCell *b )
	{
		typedef void (PathfindZoneManager::*Merge)( const PathfindCell *, const PathfindCell * );
		union { void (*raw)(); Merge member; } call;
		call.raw = __identifier("?merge@PairMerge00406EC0@@QAEXPBUPathfindCell@@0@Z");
		(this->*call.member)( a, b );
	}

	unsigned char m_unmodelled_00[ 0x23618 ];
	_STL::vector<IRegion2D> m_dirtyRegions;			// +0x23618
	void *m_blockOfZoneBlocks;
	Rva00407030 **m_zoneBlocks;						// +0x23628
};

void PathfindZoneManager::phase004085F0( PathfindCell **map, const IRegion2D &globalBounds )
{
	unsigned int i;
	for( i = 0; i < m_dirtyRegions.size(); ++i )
	{
		IRegion2D blocks;
		const IRegion2D &dirty = m_dirtyRegions[ i ];
		blocks.lo.x = dirty.lo.x / ZONE_BLOCK_SIZE;
		blocks.lo.y = dirty.lo.y / ZONE_BLOCK_SIZE;
		blocks.hi.x = dirty.hi.x / ZONE_BLOCK_SIZE;
		blocks.hi.y = dirty.hi.y / ZONE_BLOCK_SIZE;
		for( int y = blocks.lo.y; y <= blocks.hi.y; ++y )
		{
			for( int x = blocks.lo.x; x <= blocks.hi.x; ++x )
			{
				IRegion2D bounds;
				bounds.lo.x = globalBounds.lo.x + x * ZONE_BLOCK_SIZE;
				bounds.lo.y = globalBounds.lo.y + y * ZONE_BLOCK_SIZE;
				bounds.hi.x = bounds.lo.x + ZONE_BLOCK_SIZE - 1;
				bounds.hi.y = bounds.lo.y + ZONE_BLOCK_SIZE - 1;
				if( bounds.hi.x > globalBounds.hi.x )
					bounds.hi.x = globalBounds.hi.x;
				if( bounds.hi.y > globalBounds.hi.y )
					bounds.hi.y = globalBounds.hi.y;
				Rva00407030 *block = &m_zoneBlocks[ x ][ y ];
				if( !block->m_done )
				{
					block->process( map, bounds, globalBounds, this );
					block->m_done = true;
				}
			}
		}
	}

	for( i = 0; i < m_dirtyRegions.size(); ++i )
	{
		IRegion2D blocks;
		const IRegion2D &dirty = m_dirtyRegions[ i ];
		blocks.lo.x = dirty.lo.x / ZONE_BLOCK_SIZE;
		blocks.lo.y = dirty.lo.y / ZONE_BLOCK_SIZE;
		blocks.hi.x = dirty.hi.x / ZONE_BLOCK_SIZE;
		blocks.hi.y = dirty.hi.y / ZONE_BLOCK_SIZE;

		IRegion2D bounds;
		int nx = blocks.hi.x + 1;
		bounds.lo.x = globalBounds.lo.x + nx * ZONE_BLOCK_SIZE;
		if( bounds.lo.x <= globalBounds.hi.x )
		{
			for( int by = blocks.lo.y; by <= blocks.hi.y; ++by )
			{
				bounds.lo.y = globalBounds.lo.y + by * ZONE_BLOCK_SIZE;
				bounds.hi.y = bounds.lo.y + ZONE_BLOCK_SIZE - 1;
				if( bounds.hi.y > globalBounds.hi.y )
					bounds.hi.y = globalBounds.hi.y;
				Rva00407030 *block = &m_zoneBlocks[ nx ][ by ];
				if( !block->m_done )
				{
					if( bounds.lo.x > globalBounds.lo.x )
						for( int j = bounds.lo.y; j <= bounds.hi.y; ++j )
							merge( &map[ bounds.lo.x ][ j ], &map[ bounds.lo.x - 1 ][ j ] );
					block->m_done = true;
				}
			}
		}

		int ny = blocks.hi.y + 1;
		bounds.lo.y = globalBounds.lo.y + ny * ZONE_BLOCK_SIZE;
		if( bounds.lo.y <= globalBounds.hi.y )
		{
			for( int bx = blocks.lo.x; bx <= blocks.hi.x; ++bx )
			{
				bounds.lo.x = globalBounds.lo.x + bx * ZONE_BLOCK_SIZE;
				bounds.hi.x = bounds.lo.x + ZONE_BLOCK_SIZE - 1;
				if( bounds.hi.x > globalBounds.hi.x )
					bounds.hi.x = globalBounds.hi.x;
				Rva00407030 *block = &m_zoneBlocks[ bx ][ ny ];
				if( !block->m_done )
				{
					if( bounds.lo.y > globalBounds.lo.y )
						for( int j = bounds.lo.x; j <= bounds.hi.x; ++j )
							merge( &map[ j ][ bounds.lo.y ], &map[ j ][ bounds.lo.y - 1 ] );
					block->m_done = true;
				}
			}
		}
	}
}
