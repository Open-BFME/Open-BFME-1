#pragma once

// The shroud manager's implementation. EA's names: worldbuilder.exe names the class, its
// functions in capitals, m_cellSize, m_cellCountX and m_cellCountY. The other members'
// names describe their use.

#include <deque>
#include "shroudmanager_data.h"
#include "shroud_math.h"
#include "coord.h"

class GeometryShape;
class ShroudManagerImpl008FBA40Element;
class Xfer;

enum CellShroudStatus;

// Retail copies and destroys the region _ReallocCells takes by value: its Region3D has a copy
// constructor and a destructor, which coord.h's does not.
struct RegionByValue : public Region3D
{
	RegionByValue( const Region3D &other )
	{
		lo.x = other.lo.x;
		lo.y = other.lo.y;
		lo.z = other.lo.z;
		hi.x = other.hi.x;
		hi.y = other.hi.y;
		hi.z = other.hi.z;
	}
	RegionByValue( const RegionByValue &other )
	{
		lo.x = other.lo.x;
		lo.y = other.lo.y;
		lo.z = other.lo.z;
		hi.x = other.hi.x;
		hi.y = other.hi.y;
		hi.z = other.hi.z;
	}
	~RegionByValue() {}
};

class ShroudManagerImpl
{
public:
	typedef void (__cdecl *NotifyCallback)( int x, int y, int status );

	ShroudManagerImpl();
	~ShroudManagerImpl();

	void SetExtents( const Region3D &extents, float cellSize );
	void Reset();
	void Rva008FB0B0DoXfer( Xfer &xfer );
	void drainPending();
	void RegisterObject( ShroudObjectClient *obj );
	void RegisterGhostForObject( ShroudObjectClient *obj, ShroudGhostClient *ghost );
	void UnRegisterObject( ShroudObjectClient *obj );
	void RevealMapForPlayer( int playerIndex );
	void RevealMapForPlayerPermanently( int playerIndex );
	void UndoRevealMapForPlayerPermanently( int playerIndex );
	void ShroudMapForPlayer( int playerIndex );
	void notify();
	void Rva008F8C30SetNotify( int playerIndex, NotifyCallback callback );
	void Rva008F8DF0SetEnabled( bool enabled );
	void Rva008F8C20SetUndoDelay( unsigned int delay );
	CellShroudStatus GetShroudStatusForPlayer( int playerIndex, int cellX, int cellY ) const;
	CellShroudStatus GetShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const;
	ObjectShroudStatus GetPropShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const;
	void DoShroudReveal( int cellX, int cellY, int radius, unsigned int mask );
	void UndoShroudReveal( int cellX, int cellY, int radius, unsigned int mask );
	void QueueUndoShroudReveal( int cellX, int cellY, int radius, unsigned int mask );
	void ChangeValue( int cellX, int cellY, int radius, int valueIndex, int delta, unsigned int mask );
	void GetMostValuableLocation( unsigned int mask, int valueIndex, Coord3D *location ) const;
	bool GetNearestGroupWithValue( const Coord3D *source, unsigned int mask, int valueIndex, int valueRequired, Coord3D *location ) const;
	int GetValue( const Coord3D *position, int valueIndex, unsigned int mask ) const;
	int Rva008FA4B0CalcMaxCOIForGeometry( ShroudObjectClient *obj );
	int CalcMaxCOIForGeometryNoSmall( const GeometryShape *shape );

	void AppendToDirtyList( ShroudManager::Data *data );
	void Rva008FC250NotifyCell( int playerIndex, int status, ShroudManagerCell *cell );

	float Rva008F7C30GetCellSize() const { return m_cellSize; }
	float Rva008F7C20GetInverseCellSize() const { return m_inverseCellSize; }
	int Rva008F7480CellX( float x ) const;
	int Rva008F74B0CellY( float y ) const;
	int Rva008F74E0CellDist( float distance ) const;
	ShroudManagerCell *GetCell( float x, float y ) const;
	ShroudManagerCell *GetCell( int cellX, int cellY ) const;
	void getCellRange( ShroudManagerCell **first, ShroudManagerCell **last, int x1, int x2, int y ) const;

private:
	friend class ShroudManager::Data;

	struct UndoReveal
	{
		unsigned int m_frame;
		int m_cellX;
		int m_cellY;
		int m_radius;
		unsigned int m_mask;
	};

	void _ReallocCells( RegionByValue extents, float cellSize );
	void processPending( bool considerFrame );

	unsigned int m_undoDelay;			// +0x00
	Region3D m_extents;				// +0x04
	float m_cellSize;				// +0x1c
	float m_inverseCellSize;			// +0x20
	int m_cellCountX;				// +0x24
	int m_cellCountY;				// +0x28
	ShroudManagerImpl008FBA40Element *m_cells;			// +0x2c
	ShroudManager::Data *m_objects;			// +0x30
	ShroudManager::Data *m_dirty;			// +0x34
	unsigned int m_frame;				// +0x38
	_STL::deque<UndoReveal> m_undoQueue;		// +0x3c
	int m_notifyPlayer;				// +0x64
	bool m_enabled;					// +0x68
	NotifyCallback m_notifyCallback;		// +0x6c
};

inline int ShroudManagerImpl::Rva008F7480CellX( float x ) const { return FLOOR_TO_INT( ( x - m_extents.lo.x ) * m_inverseCellSize ); }
inline int ShroudManagerImpl::Rva008F74B0CellY( float y ) const { return FLOOR_TO_INT( ( y - m_extents.lo.y ) * m_inverseCellSize ); }
inline int ShroudManagerImpl::Rva008F74E0CellDist( float distance ) const { return CEIL_TO_INT( distance * m_inverseCellSize ); }
