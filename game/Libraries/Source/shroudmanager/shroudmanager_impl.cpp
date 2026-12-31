// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stlp_nodealloc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <deque>
#include <vector>
#include <math.h>

#include "xfer_version.h"
#include "shroudmanager_impl.h"
#include "internal_cell.h"
#include "shroudmanager_impl.inl"
#include "shroud_client.h"
#include "../../../GameEngine/Source/Common/System/geometry.h"
#include "debug_release.h"
#include "../../Source/WWVegas/WWLib/ascii_string.h"
#include "../../../GameEngine/Include/Common/Enums/CellShroudStatus.h"

extern unsigned int BFMEComputeCRC( const unsigned char *data, unsigned int length, unsigned int crc );

void ShroudManagerImpl::Rva008F8C20SetUndoDelay( unsigned int delay )
{
	m_undoDelay = delay;
}

ShroudManagerImpl::ShroudManagerImpl()
	: m_undoDelay( 2 ), m_cellSize( 1.0f ), m_cellCountX( 0 ), m_cellCountY( 0 ), m_cells( 0 ), m_objects( 0 ), m_dirty( 0 ), m_frame( 0 ),
	  m_notifyPlayer( -1 ), m_enabled( true ), m_notifyCallback( 0 )
{
	{ Coord3D *lo = &m_extents.lo; lo->x = 0.0f; lo->y = 0.0f; lo->z = 0.0f; }
	{ Coord3D *hi = &m_extents.hi; hi->x = 0.0f; hi->y = 0.0f; hi->z = 0.0f; }
	_ReallocCells( m_extents, 1.0f );
}

ShroudManagerImpl::~ShroudManagerImpl()
{
	while( m_objects )
		delete m_objects;
	delete[] m_cells;
}

void ShroudManagerImpl::_ReallocCells( RegionByValue extents, float cellSize )
{
	drainPending();
	for( ShroudManager::Data *data = m_objects; data; data = data->GetNext() )
	{
		data->Rva008F7EC0RemoveFromAllCells();
		data->Rva008F7990UndoReveals();
		data->makeDirty();
	}
	processPending( false );

	if( extents.width() < 1.0f )
		extents.hi.x = extents.lo.x + 1.0f;
	if( extents.height() < 1.0f )
		extents.hi.y = extents.lo.y + 1.0f;

	float inverseCellSize = 1.0f / cellSize;
	int cellCountX = CEIL_TO_INT( extents.width() * inverseCellSize );
	if( cellCountX < 1 )
		cellCountX = 1;
	int cellCountY = CEIL_TO_INT( extents.height() * inverseCellSize );
	if( cellCountY < 1 )
		cellCountY = 1;

	ShroudManagerImpl008FBA40Element *cells = new ShroudManagerImpl008FBA40Element[cellCountX * cellCountY];
	ShroudManagerCell *cell = cells;
	for( unsigned int y = 0; y < (unsigned int)cellCountY; ++y )
	{
		int oldY = FLOOR_TO_INT( ( (float)y * cellSize + extents.lo.y - m_extents.lo.y ) * m_inverseCellSize );
		if( oldY >= 0 && oldY < m_cellCountY )
		{
			for( unsigned int x = 0; x < (unsigned int)cellCountX; ++x, ++cell )
			{
				int oldX = FLOOR_TO_INT( ( (float)x * cellSize + extents.lo.x - m_extents.lo.x ) * m_inverseCellSize );
				if( oldX >= 0 && oldX < m_cellCountX )
					cell->CopyPlayers( m_cells[oldY * m_cellCountX + oldX] );
			}
		}
		else
			cell += cellCountX;
	}

	delete[] m_cells;
	m_cells = cells;
	m_extents = extents;
	m_inverseCellSize = inverseCellSize;
	m_cellCountX = cellCountX;
	m_cellCountY = cellCountY;
	m_cellSize = cellSize;

	if( !m_objects )
		m_frame = 0;
	else
	{
		drainPending();
		notify();
	}
}

void ShroudManagerImpl::SetExtents( const Region3D &extents, float cellSize )
{
	if( cellSize <= 0.0f )
		cellSize = m_cellSize;
	DFAIL_IF( extents.width()<0.f )
		return;
	DFAIL_IF( extents.height()<0.f )
		return;
	_ReallocCells( extents, cellSize );
}

int ShroudManagerImpl::CalcMaxCOIForGeometryNoSmall( const GeometryShape *shape )
{
	int across;
	switch( shape->m_type )
	{
	case GEOMETRY_SPHERE:
	case GEOMETRY_CYLINDER:
		across = CEIL_TO_INT( ( shape->m_majorRadius + shape->m_majorRadius ) * m_inverseCellSize );
		break;
	case GEOMETRY_BOX:
	{
		float diagonal = (float)sqrt( (double)( shape->m_majorRadius * shape->m_majorRadius + shape->m_minorRadius * shape->m_minorRadius ) );
		across = CEIL_TO_INT( ( diagonal + diagonal ) * m_inverseCellSize );
		break;
	}
	default:
		return 4;
	}
	++across;
	if( across > 100 )
		across = 100;
	return across * across;
}

// The game exports this one under its real name.
template <class CharT> Debug &operator<<( Debug &debug, const StringBase<CharT> &str );

int ShroudManagerImpl::Rva008FA4B0CalcMaxCOIForGeometry( ShroudObjectClient *obj )
{
	const GeometryInfo *geometry = obj->ShroudGetGeometryInfo();
	GeometryShape shape( GEOMETRY_SPHERE, 1.0f, 1.0f, 1.0f );
	geometry->rva0087E190( shape );
	if( geometry->getIsSmall() )
	{
		unsigned int count = CalcMaxCOIForGeometryNoSmall( &shape );
		if( count >= 10000 )
		{
			DCRASH_RELEASE( "Geometry for " << static_cast<const StringBase<char> &>( obj->ShroudGetName() ) << " is too large - INI error?\n" );
		}
		else if( count > 4 )
		{
			switch( shape.m_type )
			{
			case GEOMETRY_SPHERE:
			case GEOMETRY_CYLINDER:
				DCRASH_RELEASE( "Geometry for " << static_cast<const StringBase<char> &>( obj->ShroudGetName() ) << " is too large for a small object.\nReduce major radius to a value less than " << ( 1.0f / ( m_inverseCellSize + m_inverseCellSize ) ) << " or make the geometry non-small.\n" );
				break;
			case GEOMETRY_BOX:
				DCRASH_RELEASE( "Geometry for " << static_cast<const StringBase<char> &>( obj->ShroudGetName() ) << " is too large for a small object.\nReduce the length of the diagonal of the box to a value less than " << ( 1.0f / ( m_inverseCellSize + m_inverseCellSize ) ) << " or make the geometry non-small.\nThe diagonal is calculated as SquareRoot( MajorRad*MajorRad + MinorRad*MinorRad ).\n" );
				break;
			}
		}
		return 4;
	}
	else
	{
		unsigned int count = CalcMaxCOIForGeometryNoSmall( &shape );
		if( count >= 10000 )
		{
			DCRASH_RELEASE( "Geometry for " << static_cast<const StringBase<char> &>( obj->ShroudGetName() ) << " is too large - INI error?\n" );
		}
		return count;
	}
}

void ShroudManagerImpl::Rva008F8C30SetNotify( int playerIndex, NotifyCallback callback )
{
	m_notifyPlayer = playerIndex;
	m_notifyCallback = callback;
}

void ShroudManagerImpl::AppendToDirtyList( ShroudManager::Data *data )
{
	DASSERT( data );
	DASSERT( !data->m_prevDirty );
	data->m_nextDirty = m_dirty;
	if( data->m_nextDirty )
		data->m_nextDirty->m_prevDirty = &data->m_nextDirty;
	data->m_prevDirty = &m_dirty;
	m_dirty = data;
}

void ShroudManagerImpl::Reset()
{
	Region3D extents;
	{ Coord3D *lo = &extents.lo; lo->x = 0.0f; lo->y = 0.0f; lo->z = 0.0f; }
	{ Coord3D *hi = &extents.hi; hi->x = 0.0f; hi->y = 0.0f; hi->z = 0.0f; }
	SetExtents( extents, 0.0f );
	DASSERT( m_cellCountX*m_cellCountY==1 );
	delete[] m_cells;
	m_cells = new ShroudManagerImpl008FBA40Element[1];
}

void ShroudManagerImpl::RegisterObject( ShroudObjectClient *obj )
{
	DFAIL_IF( !obj )
		return;
	DFAIL_IF( obj->ShroudGetData() )
		return;
	ShroudManager::Data *data = new ShroudManager::Data( obj, this, &m_objects );
	data->AllocCOI( Rva008FA4B0CalcMaxCOIForGeometry( obj ) );
	AppendToDirtyList( data );
}

void ShroudManagerImpl::RegisterGhostForObject( ShroudObjectClient *obj, ShroudGhostClient *ghost )
{
	DFAIL_IF( !obj )
		return;
	DFAIL_IF( !obj->ShroudGetData() )
		return;
	DFAIL_IF( !ghost )
		return;
	DFAIL_IF( ghost->ShroudGetData() )
		return;
	ShroudManager::Data *data = obj->ShroudGetData();
	if( data->m_ghostObj )
	{
		DASSERT( data->m_ghostObj->ShroudGetData()==data );
		data->m_ghostObj->ShroudSetData( 0 );
		data->m_ghostObj->detach();
	}
	data->m_ghostObj = ghost;
	ghost->ShroudSetData( data );
}

void ShroudManagerImpl::UnRegisterObject( ShroudObjectClient *obj )
{
	DFAIL_IF( !obj )
		return;
	DFAIL_IF( !obj->ShroudGetData() )
		return;
	ShroudManager::Data *data = obj->ShroudGetData();
	DFAIL_IF( data->m_owningObj!=obj )
		return;
	if( !data->KeepAsGhost() )
		delete data;
}

void ShroudManagerImpl::RevealMapForPlayer( int playerIndex )
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return;
	ShroudManagerCell *end = m_cells + m_cellCountX * m_cellCountY;
	for( ShroudManagerCell *cell = m_cells; cell != end; ++cell )
	{
		cell->AddLooker( this, playerIndex );
		cell->RemoveLooker( this, playerIndex );
	}
}

void ShroudManagerImpl::RevealMapForPlayerPermanently( int playerIndex )
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return;
	ShroudManagerCell *end = m_cells + m_cellCountX * m_cellCountY;
	for( ShroudManagerCell *cell = m_cells; cell != end; ++cell )
		cell->AddLooker( this, playerIndex );
}

void ShroudManagerImpl::UndoRevealMapForPlayerPermanently( int playerIndex )
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return;
	processPending( false );
	ShroudManagerCell *end = m_cells + m_cellCountX * m_cellCountY;
	for( ShroudManagerCell *cell = m_cells; cell != end; ++cell )
		cell->RemoveLooker( this, playerIndex );
}

void ShroudManagerImpl::ShroudMapForPlayer( int playerIndex )
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return;
	processPending( false );
	ShroudManagerCell *end = m_cells + m_cellCountX * m_cellCountY;
	for( ShroudManagerCell *cell = m_cells; cell != end; ++cell )
		cell->ShroudIfFogged( this, playerIndex );
}

void ShroudManagerImpl::Rva008F8DF0SetEnabled( bool enabled )
{
	m_enabled = enabled;
}

void ShroudManagerImpl::notify()
{
	if( m_notifyPlayer < 0 || m_notifyPlayer >= ShroudManager::MAX_PLAYER )
		return;
	ShroudManagerCell *cell = m_cells;
	ShroudManagerCell *end = cell + m_cellCountX * m_cellCountY;
	int y = 0;
	int x = 0;
	while( cell != end )
	{
		m_notifyCallback( x, y, cell->GetShroudStatusForPlayer( m_notifyPlayer ) );
		++x;
		if( x == m_cellCountX )
		{
			x = 0;
			++y;
		}
		++cell;
	}
	for( ShroudManager::Data *data = m_objects; data; data = data->GetNext() )
		data->InvalidateShroudedStatusForPlayer( m_notifyPlayer );
}

CellShroudStatus ShroudManagerImpl::GetShroudStatusForPlayer( int playerIndex, int cellX, int cellY ) const
{
	DASSERT( playerIndex>=0&&playerIndex<ShroudManager::MAX_PLAYER );
	ShroudManagerCell *cell = GetCell( cellX, cellY );
	CellShroudStatus status = cell ? (CellShroudStatus)cell->GetShroudStatusForPlayer( playerIndex ) : CELLSHROUD_SHROUDED;
	if( status == CELLSHROUD_FOGGED && !m_enabled )
		status = CELLSHROUD_CLEAR;
	return status;
}

CellShroudStatus ShroudManagerImpl::GetShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return CELLSHROUD_SHROUDED;
	ShroudManagerCell *cell = GetCell( position->x, position->y );
	if( !cell )
		return CELLSHROUD_SHROUDED;
	return (CellShroudStatus)cell->GetShroudStatusForPlayer( playerIndex );
}

ObjectShroudStatus ShroudManagerImpl::GetPropShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return OBJECTSHROUD_SHROUDED;
	int x = FLOOR_TO_INT( ( position->x - m_cellSize * 0.5f - m_extents.lo.x ) * m_inverseCellSize );
	int y = FLOOR_TO_INT( ( position->y - m_cellSize * 0.5f - m_extents.lo.y ) * m_inverseCellSize );
	CellShroudStatus status = GetShroudStatusForPlayer( playerIndex, x, y );
	if( status != GetShroudStatusForPlayer( playerIndex, x + 1, y ) )
		return OBJECTSHROUD_PARTIAL_CLEAR;
	if( status != GetShroudStatusForPlayer( playerIndex, x, y + 1 ) )
		return OBJECTSHROUD_PARTIAL_CLEAR;
	if( status != GetShroudStatusForPlayer( playerIndex, x + 1, y + 1 ) )
		return OBJECTSHROUD_PARTIAL_CLEAR;
	switch( status )
	{
	case CELLSHROUD_CLEAR:
		return OBJECTSHROUD_CLEAR;
	case CELLSHROUD_SHROUDED:
		return OBJECTSHROUD_SHROUDED;
	default:
		return OBJECTSHROUD_FOGGED;
	}
}

namespace
{
	class Rva008F96B0AddLookerHelper
	{
	public:
		Rva008F96B0AddLookerHelper( ShroudManagerImpl *manager, unsigned int mask ) : m_manager( manager ), m_mask( mask ) {}

		bool HLine( int x1, int x2, int y )
		{
			ShroudManagerCell *first, *last;
			m_manager->getCellRange( &first, &last, x1, x2, y );
			unsigned int mask = m_mask;
			int player = 0;
			while( mask )
			{
				if( mask & 1 )
					for( ShroudManagerCell *cell = first; cell != last; ++cell )
						cell->AddLooker( m_manager, player );
				mask >>= 1;
				++player;
			}
			return true;
		}

	private:
		ShroudManagerImpl *m_manager;
		unsigned int m_mask;
	};

	class Rva008F9720RemoveLookerHelper
	{
	public:
		Rva008F9720RemoveLookerHelper( ShroudManagerImpl *manager, unsigned int mask ) : m_manager( manager ), m_mask( mask ) {}

		bool HLine( int x1, int x2, int y )
		{
			ShroudManagerCell *first, *last;
			m_manager->getCellRange( &first, &last, x1, x2, y );
			unsigned int mask = m_mask;
			int player = 0;
			while( mask )
			{
				if( mask & 1 )
					for( ShroudManagerCell *cell = first; cell != last; ++cell )
						cell->RemoveLooker( m_manager, player );
				mask >>= 1;
				++player;
			}
			return true;
		}

	private:
		ShroudManagerImpl *m_manager;
		unsigned int m_mask;
	};

	class Rva008F9790ChangeValueHelper
	{
	public:
		Rva008F9790ChangeValueHelper( ShroudManagerImpl *manager, int valueIndex, int delta, unsigned int mask )
			: m_manager( manager ), m_mask( mask ), m_valueIndex( valueIndex ), m_delta( delta ) {}

		bool HLine( int x1, int x2, int y )
		{
			ShroudManagerCell *first, *last;
			m_manager->getCellRange( &first, &last, x1, x2, y );
			unsigned int mask = m_mask;
			int player = 0;
			while( mask )
			{
				if( mask & 1 )
					for( ShroudManagerCell *cell = first; cell != last; ++cell )
						cell->ChangeValue( player, m_valueIndex, m_delta );
				mask >>= 1;
				++player;
			}
			return true;
		}

	private:
		ShroudManagerImpl *m_manager;
		unsigned int m_mask;
		int m_valueIndex;
		int m_delta;
	};
}

void ShroudManagerImpl::DoShroudReveal( int cellX, int cellY, int rad, unsigned int mask )
{
	DFAIL_IF( !mask )
		return;
	DFAIL_IF( rad<0 )
		return;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	FillCircle( cellX, cellY, rad, Rva008F96B0AddLookerHelper( this, mask ) );
}

void ShroudManagerImpl::UndoShroudReveal( int cellX, int cellY, int rad, unsigned int mask )
{
	DFAIL_IF( !mask )
		return;
	DFAIL_IF( rad<0 )
		return;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	FillCircle( cellX, cellY, rad, Rva008F9720RemoveLookerHelper( this, mask ) );
}

void ShroudManagerImpl::QueueUndoShroudReveal( int cellX, int cellY, int rad, unsigned int mask )
{
	DFAIL_IF( !mask )
		return;
	DFAIL_IF( rad<0 )
		return;
	UndoReveal undo;
	undo.m_cellX = cellX;
	undo.m_cellY = cellY;
	undo.m_radius = rad;
	undo.m_mask = mask & 0xffff;
	undo.m_frame = m_undoDelay + m_frame;
	m_undoQueue.push_back( undo );
}

void ShroudManagerImpl::processPending( bool considerFrame )
{
	unsigned int frame = considerFrame ? m_frame : 0xffffffff;
	while( !m_undoQueue.empty() && m_undoQueue.front().m_frame < frame )
	{
		UndoShroudReveal( m_undoQueue.front().m_cellX, m_undoQueue.front().m_cellY, m_undoQueue.front().m_radius, m_undoQueue.front().m_mask );
		m_undoQueue.pop_front();
	}
}

void ShroudManagerImpl::drainPending()
{
	++m_frame;
	while( m_dirty )
	{
		ShroudManager::Data *data = m_dirty;
		data->RemoveFromDirtyList();
		data->UpdateCellsTouched();
	}
	processPending( true );
}

void ShroudManagerImpl::ChangeValue( int cellX, int cellY, int rad, int valueIndex, int delta, unsigned int mask )
{
	DFAIL_IF( !mask )
		return;
	DFAIL_IF( rad<0 )
		return;
	DFAIL_IF( valueIndex<0||valueIndex>=ShroudManager::MAX_VALUES )
		return;
	if( !delta )
		return;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	FillCircle( cellX, cellY, rad, Rva008F9790ChangeValueHelper( this, valueIndex, delta, mask ) );
}

void ShroudManagerImpl::GetMostValuableLocation( unsigned int mask, int valueIndex, Coord3D *location ) const
{
	DFAIL_IF( !mask )
		return;
	DFAIL_IF( valueIndex<0||valueIndex>=ShroudManager::MAX_VALUES )
		return;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	const ShroudManagerCell *best = m_cells;
	unsigned int bestValue = 0;
	const ShroudManagerCell *end = m_cells + m_cellCountY * m_cellCountX;
	for( const ShroudManagerCell *cell = m_cells; cell != end; ++cell )
	{
		unsigned int value = cell->SumValue( valueIndex, mask );
		if( value > bestValue )
		{
			best = cell;
			bestValue = value;
		}
	}
	unsigned int index = best - m_cells;
	location->x = (float)( index % (unsigned int)m_cellCountX ) * m_cellSize;
	location->y = (float)( index / (unsigned int)m_cellCountX ) * m_cellSize;
	location->z = 0.0f;
}

bool ShroudManagerImpl::GetNearestGroupWithValue( const Coord3D *source, unsigned int mask, int valueIndex, int valueRequired, Coord3D *location ) const
{
	DFAIL_IF( !mask )
		return false;
	DFAIL_IF( valueIndex<0||valueIndex>=ShroudManager::MAX_VALUES )
		return false;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	int startX = Rva008F7480CellX( source->x );
	int startY = Rva008F74B0CellY( source->y );
	if( startX < 0 ) startX = 0; else if( startX >= m_cellCountX ) startX = m_cellCountX - 1;
	if( startY < 0 ) startY = 0; else if( startY >= m_cellCountY ) startY = m_cellCountY - 1;

	_STL::vector<bool> seen( m_cellCountX * m_cellCountY, false );
	_STL::deque< _STL::pair<unsigned int, unsigned int> > places;
	places.push_back( _STL::make_pair( (unsigned int)startX, (unsigned int)startY ) );
	while( !places.empty() )
	{
		unsigned int x = places.front().first;
		unsigned int y = places.front().second;
		unsigned int index = y * m_cellCountX + x;
		places.pop_front();

		if( x > 0 && !seen[index - 1] )
		{
			seen[index - 1] = true;
			places.push_back( _STL::make_pair( x - 1, y ) );
		}
		if( x < (unsigned int)m_cellCountX - 1 && !seen[index + 1] )
		{
			seen[index + 1] = true;
			places.push_back( _STL::make_pair( x + 1, y ) );
		}
		if( y > 0 && !seen[index - m_cellCountX] )
		{
			seen[index - m_cellCountX] = true;
			places.push_back( _STL::make_pair( x, y - 1 ) );
		}
		if( y < (unsigned int)m_cellCountY - 1 && !seen[index + m_cellCountX] )
		{
			seen[index + m_cellCountX] = true;
			places.push_back( _STL::make_pair( x, y + 1 ) );
		}

		const ShroudManagerCell &cell = m_cells[index];
		unsigned int value = 0;
		unsigned int players = mask;
		for( int player = 0; players; players >>= 1, ++player )
			if( players & 1 )
				value += cell.GetValue( player, valueIndex );
		if( value >= (unsigned int)valueRequired )
		{
			location->x = (float)( index % (unsigned int)m_cellCountX ) * m_cellSize;
			location->y = (float)( index / (unsigned int)m_cellCountX ) * m_cellSize;
			location->z = 0.0f;
			return true;
		}
	}
	return false;
}

int ShroudManagerImpl::GetValue( const Coord3D *position, int valueIndex, unsigned int mask ) const
{
	DFAIL_IF( !mask )
		return 0;
	DFAIL_IF( valueIndex<0||valueIndex>=ShroudManager::MAX_VALUES )
		return 0;
	DASSERT( (mask&(0xffffffff<<ShroudManager::MAX_PLAYER))==0 );
	mask &= 0xffff;
	ShroudManagerCell *cell = GetCell( Rva008F7480CellX( position->x ), Rva008F74B0CellY( position->y ) );
	if( !cell )
		return 0;
	int sum = 0;
	for( int player = 0; mask; mask >>= 1, ++player )
		if( mask & 1 )
			sum += cell->GetValue( player, valueIndex );
	return sum;
}

void ShroudManagerImpl::Rva008FB0B0DoXfer( Xfer &xfer )
{
	if( !xfer.IsLightCRC() )
	{
		drainPending();
		for( ShroudManager::Data *data = m_objects; data; data = data->GetNext() )
		{
			data->Rva008F7EC0RemoveFromAllCells();
			data->Rva008F7990UndoReveals();
			data->makeDirty();
		}
		processPending( false );

		XferVersionPair version( 1, 1 );
		xfer == version;
		xfer == m_undoDelay;
		xfer == m_extents;
		xfer == m_cellSize;
		xfer == m_inverseCellSize;
		xfer == m_cellCountX;
		xfer == m_cellCountY;
		xfer == m_frame;
		if( !xfer.IsCRC() )
			xfer == m_notifyPlayer;
		xfer == m_enabled;

		if( xfer.IsLoading() )
		{
			delete[] m_cells;
			m_cells = new ShroudManagerImpl008FBA40Element[m_cellCountX * m_cellCountY];
		}
		ShroudManagerCell *cell = m_cells;
		for( unsigned int y = 0; y < (unsigned int)m_cellCountY; ++y )
			for( unsigned int x = 0; x < (unsigned int)m_cellCountX; ++x, ++cell )
				cell->Rva008FC290DoXfer( xfer );

		if( xfer.IsLoading() )
			notify();
		else
			drainPending();
	}
	else
	{
		unsigned int crc = 0;
		ShroudManagerCell *cell = m_cells;
		for( unsigned int y = 0; y < (unsigned int)m_cellCountY; ++y )
			for( unsigned int x = 0; x < (unsigned int)m_cellCountX; ++x, ++cell )
				crc += BFMEComputeCRC( (const unsigned char *)cell->m_player, sizeof( cell->m_player ), 0 ) + cell->m_mark;
		xfer == crc;
	}
}
