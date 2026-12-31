// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stlp_nodealloc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include "shroudmanager_data.h"
#include "internal_cell.h"
#include "shroudmanager_impl.h"
#include "shroudmanager_impl.inl"
#include "shroud_client.h"
#include "shroud_math.h"
#include "../../Include/Lib/trig.h"
#include "../../../GameEngine/Source/Common/System/geometry.h"
#include "debug_release.h"
#include "../../Source/WWVegas/WWLib/ascii_string.h"

void ShroudManagerCOI::AddToCell( ShroudManagerCell *cell )
{
	DASSERT( cell );
	DASSERT( !m_cell );
	m_cell = cell;
	m_next = cell->m_firstCOI;
	if( m_next )
		m_next->m_prevLink = &m_next;
	m_prevLink = &cell->m_firstCOI;
	cell->m_firstCOI = this;
}

void ShroudManagerCOI::RemoveFromCell()
{
	DASSERT( m_cell );
	m_cell = 0;
	if( m_next )
		m_next->m_prevLink = m_prevLink;
	*m_prevLink = m_next;
}

__forceinline Debug &operator<<( Debug &debug, const AsciiString &str )
{
	debug << str.str();
	return debug;
}

ShroudManager::Data::Data( ShroudObjectClient *owningObj, ShroudManagerImpl *manager, Data **prevEntry )
	: m_owningObj( owningObj ), m_manager( manager ), m_ghostObj( 0 ), m_prevDirty( 0 ), m_nextDirty( 0 ), m_COI( 0 ), m_numTotalCOI( 0 ),
	  m_lastCellX( 0xdeadbeef ), m_lastCellY( 0x0badf00d ), m_lookerRadius( -1 ), m_lookerMask( 0 ), m_forceUpdate( false )
{
	DASSERT( owningObj );
	DASSERT( prevEntry );
	m_prev = prevEntry;
	m_next = *prevEntry;
	if( m_next )
		m_next->m_prev = &m_next;
	*prevEntry = this;

	unsigned int i;
	for( i = 0; i < MAX_PLAYER; ++i )
	{
		m_shroudednessPrevious[i] = 0;
		m_shroudedness[i] = 0;
		m_everSeen[i] = 0;
	}
	for( i = 0; i < MAX_VALUES; ++i )
		m_valueRadius[i] = -1;

	DASSERT( !m_owningObj->ShroudGetData() );
	m_owningObj->ShroudSetData( this );
	m_ghostObj = m_owningObj->ShroudCreateGhost();
	if( m_ghostObj )
		m_ghostObj->ShroudSetData( this );
}

ShroudManager::Data::~Data()
{
	Rva008F7990UndoReveals();
	if( m_owningObj )
	{
		DASSERT( m_owningObj->ShroudGetData()==this );
		m_owningObj->ShroudSetData( 0 );
	}
	if( m_ghostObj )
	{
		DASSERT( m_ghostObj->ShroudGetData()==this );
		m_ghostObj->ShroudSetData( 0 );
		m_ghostObj->detach();
		m_ghostObj = 0;
	}
	Rva008F7EC0RemoveFromAllCells();
	delete[] m_COI;
	if( m_prevDirty )
		RemoveFromDirtyList();
	if( m_next )
		m_next->m_prev = m_prev;
	*m_prev = m_next;
}

void ShroudManager::Data::Rva008F7990UndoReveals()
{
	if( m_lookerRadius >= 0 )
	{
		m_manager->QueueUndoShroudReveal( m_lastCellX, m_lastCellY, m_lookerRadius, m_lookerMask );
		m_lookerRadius = -1;
	}
	for( unsigned int i = 0; i < MAX_VALUES; i++ )
	{
		if( m_valueRadius[i] >= 0 && m_value[i] > 0 )
		{
			m_manager->ChangeValue( m_lastCellX, m_lastCellY, m_valueRadius[i], i, -(int)m_value[i], m_valueMask[i] );
			m_valueRadius[i] = -1;
		}
	}
}

bool ShroudManager::Data::KeepAsGhost()
{
	Rva008F7990UndoReveals();
	if( !m_ghostObj )
		return false;
	unsigned int i;
	for( i = 0; i < MAX_PLAYER; ++i )
		if( m_everSeen[i] && m_shroudedness[i] == OBJECTSHROUD_FOGGED )
			break;
	if( i == MAX_PLAYER )
		return false;
	DASSERT( m_owningObj );
	m_owningObj->ShroudSetData( 0 );
	m_owningObj = 0;
	m_ghostObj->reset();
	return true;
}

void ShroudManager::Data::makeDirty()
{
	maybePrepend();
	m_forceUpdate = true;
}

void ShroudManager::Data::maybePrepend()
{
	if( !m_prevDirty )
		m_manager->AppendToDirtyList( this );
}

void ShroudManager::Data::RemoveFromDirtyList()
{
	DASSERT( m_prevDirty );
	*m_prevDirty = m_nextDirty;
	if( m_nextDirty )
		m_nextDirty->m_prevDirty = m_prevDirty;
	m_prevDirty = 0;
}

void ShroudManager::Data::AllocCOI( int count )
{
	DASSERT( !m_COI );
	DASSERT( count>=4 );
	m_numTotalCOI = count;
	m_COI = new Element[count];
	for( ShroudManagerCOI *coi = m_COI, *end = m_COI + m_numTotalCOI; coi != end; ++coi )
	{
		coi->m_cell = 0;
		coi->m_owningObj = this;
	}
}

bool ShroudManager::Data::AddToSingleCell( ShroudManagerCOI *coi, ShroudManagerCell *cell )
{
	DASSERT( cell );
	DASSERT_MSG( !(coi>=m_COI+m_numTotalCOI), "shroudmanager ran out of COI cells for object, please tell [mh]." );
	coi->AddToCell( cell );
	return true;
}

// The number of the last rectangle fill. Its name is not known.
int g_Va0133F408 = 0;

bool ShroudManager::Data::DoRectFill( float centerX, float centerY, float halfsizeX, float halfsizeY, float angle )
{
	DASSERT( m_COI->m_cell==NULL );
	float c = Cos( angle );
	float s = Sin( angle );
	float xdx = c * m_manager->Rva008F7C30GetCellSize() * 0.5f;
	float xdy = s * m_manager->Rva008F7C30GetCellSize() * 0.5f;
	float ydx = s * m_manager->Rva008F7C30GetCellSize() * 0.5f;
	float ydy = c * m_manager->Rva008F7C30GetCellSize() * -0.5f;
	int numStepsX = CEIL_TO_INT( m_manager->Rva008F7C20GetInverseCellSize() * halfsizeX * 4.0f );
	int numStepsY = CEIL_TO_INT( m_manager->Rva008F7C20GetInverseCellSize() * halfsizeY * 4.0f );
	ShroudManagerCOI *coi = m_COI;
	++g_Va0133F408;
	float tl_x = centerX - halfsizeX * c - halfsizeY * s;
	float tl_y = centerY + halfsizeY * c - halfsizeX * s;
	for( int iy = 0; iy < numStepsY; ++iy, tl_x += ydx, tl_y += ydy )
	{
		float x = tl_x;
		float y = tl_y;
		for( int ix = 0; ix < numStepsX; ++ix, x += xdx, y += xdy )
		{
			ShroudManagerCell *cell = m_manager->GetCell( x, y );
			if( cell && cell->Rva008F7BA0SetMark( g_Va0133F408 ) )
				AddToSingleCell( coi++, cell );
		}
	}
	return true;
}

namespace
{
	class AddToCellHelper
	{
	public:
		AddToCellHelper( ShroudManagerImpl *manager, ShroudManagerCOI *coi, ShroudManagerCOI *end ) : m_manager( manager ), m_coi( coi ), m_end( end ) {}

		bool HLine( int x1, int x2, int y )
		{
			ShroudManagerCell *first, *last;
			m_manager->getCellRange( &first, &last, x1, x2, y );
			while( first != last )
			{
				DFAIL_IF_MSG( m_coi>=m_end, "shroudmanager ran out of COI cells for object, please tell [mh]." )
					return false;
				( m_coi++ )->AddToCell( first++ );
			}
			return true;
		}

	private:
		ShroudManagerImpl *m_manager;
		ShroudManagerCOI *m_coi;
		ShroudManagerCOI *m_end;
	};
}

bool ShroudManager::Data::DoCircleFill( float centerX, float centerY, float radius )
{
	DASSERT( m_COI->m_cell==NULL );
	int cellX = FLOOR_TO_INT( ( centerX - m_manager->m_extents.lo.x ) * m_manager->m_inverseCellSize );
	int cellY = FLOOR_TO_INT( ( centerY - m_manager->m_extents.lo.y ) * m_manager->m_inverseCellSize );
	int cellRadius = CEIL_TO_INT( radius * m_manager->m_inverseCellSize );
	--cellRadius;
	if( cellRadius < 1 )
	{
		ShroudManagerCell *cell = m_manager->GetCell( cellX, cellY );
		if( cell )
			AddToSingleCell( m_COI, cell );
	}
	else if( !FillCircle( cellX, cellY, cellRadius, AddToCellHelper( m_manager, m_COI, m_COI + m_numTotalCOI ) ) )
		return false;
	return true;
}

bool ShroudManager::Data::DoSmallFill( float centerX, float centerY, float radius )
{
	DASSERT( m_COI->m_cell==NULL );
	float cellSize = m_manager->m_cellSize;
	if( radius > cellSize * 0.5f )
	{
		DCRASH_RELEASE( "Object " << ( m_owningObj ? m_owningObj->ShroudGetName() : AsciiString( "*unknown*" ) )
			<< " is too large for 'small' geometry.\nRadius given is " << radius
			<< " but maximum radius for small geometry is " << m_manager->m_cellSize * 0.5f
			<< "; truncating.\n\nIn order to fix this problem either set the geometry of the given object\nto non-small or reduce the geometry major radius.\n" );
		radius = m_manager->m_cellSize * 0.5f;
	}

	ShroudManagerCOI *coi = m_COI;
	int x1 = FLOOR_TO_INT( ( centerX - radius - m_manager->m_extents.lo.x ) * m_manager->m_inverseCellSize );
	int x2 = FLOOR_TO_INT( ( centerX + radius - m_manager->m_extents.lo.x ) * m_manager->m_inverseCellSize );
	int y1 = FLOOR_TO_INT( ( centerY - radius - m_manager->m_extents.lo.y ) * m_manager->m_inverseCellSize );
	int y2 = FLOOR_TO_INT( ( centerY + radius - m_manager->m_extents.lo.y ) * m_manager->m_inverseCellSize );
	while( y1 <= y2 )
	{
		ShroudManagerCell *last, *first;
		m_manager->getCellRange( &first, &last, x1, x2, y1++ );
		while( first != last )
		{
			ShroudManagerCell *cell = first;
			ShroudManagerCOI *current = coi++;
			++first;
			current->AddToCell( cell );
		}
	}
	return true;
}

void ShroudManager::Data::UpdateCellsTouched()
{
	DFAIL_IF( !m_owningObj&&!m_ghostObj )
		return;
	ShroudClient *client = m_owningObj ? (ShroudClient *)m_owningObj : (ShroudClient *)m_ghostObj;
	const GeometryInfo *geometry = client->ShroudGetGeometryInfo();
	const Coord3D *pos = client->ShroudGetPosition();

	Rva008F7EC0RemoveFromAllCells();

	GeometryShape shape( GEOMETRY_SPHERE, 1.0f, 1.0f, 1.0f );
	geometry->rva0087E190( shape );
	if( !geometry->getIsSmall() )
	{
		int count = m_manager->CalcMaxCOIForGeometryNoSmall( &shape );
		if( count != m_numTotalCOI )
		{
			delete[] m_COI;
			m_COI = 0;
			AllocCOI( count );
		}
	}
	bool failed = false;
	bool isSmall = geometry->getIsSmall();
	if( isSmall )
		failed = !DoSmallFill( pos->x, pos->y, shape.m_majorRadius );
	else
	{
		switch( shape.m_type )
		{
		case GEOMETRY_SPHERE:
		case GEOMETRY_CYLINDER:
			failed = !DoCircleFill( pos->x, pos->y, shape.m_majorRadius );
			break;
		case GEOMETRY_BOX:
		{
			float minorRadius = shape.m_minorRadius;
			float majorRadius = shape.m_majorRadius;
			failed = !DoRectFill( pos->x, pos->y, majorRadius, minorRadius, client->ShroudGetOrientation() );
			break;
		}
		}
	}
	DASSERT_MSG( !failed, "failed to fill COI areas for object " );

	if( m_owningObj != 0 )
	{
		int cellX = FLOOR_TO_INT( ( pos->x - m_manager->m_extents.lo.x ) * m_manager->m_inverseCellSize );
		int cellY = FLOOR_TO_INT( ( pos->y - m_manager->m_extents.lo.y ) * m_manager->m_inverseCellSize );
		if( cellX != m_lastCellX || cellY != m_lastCellY || m_forceUpdate )
		{
			if( m_lookerRadius >= 0 )
				m_manager->QueueUndoShroudReveal( m_lastCellX, m_lastCellY, m_lookerRadius, m_lookerMask );
			int i;
			for( i = 0; i < MAX_VALUES; ++i )
				if( m_valueRadius[i] >= 0 && m_value[i] > 0 )
					m_manager->ChangeValue( m_lastCellX, m_lastCellY, m_valueRadius[i], i, -(int)m_value[i], m_valueMask[i] );

			float range = m_owningObj->ShroudGetLookerRangeAndMask( &m_lookerMask );
			m_lookerRadius = range < 0.0f ? -1 : m_manager->Rva008F74E0CellDist( range );
			if( m_lookerRadius >= 0 )
				m_manager->DoShroudReveal( cellX, cellY, m_lookerRadius, m_lookerMask );
			for( i = 0; i < MAX_VALUES; ++i )
			{
				float valueRange = m_owningObj->ShroudGetValueRangeAndMask( i, &m_value[i], &m_valueMask[i] );
				m_valueRadius[i] = valueRange < 0.0f ? -1 : m_manager->Rva008F74E0CellDist( valueRange );
				if( m_valueRadius[i] >= 0 && m_value[i] > 0 )
				{
					if( m_valueMask[i] == 0 )
						m_valueMask[i] = m_lookerMask;
					m_manager->ChangeValue( cellX, cellY, m_valueRadius[i], i, m_value[i], m_valueMask[i] );
				}
			}
			m_lastCellX = cellX;
			m_lastCellY = cellY;
			m_owningObj->ShroudCellChanged();
		}
	}
	for( int player = 0; player < MAX_PLAYER; ++player )
		InvalidateShroudedStatusForPlayer( player );
}

char ShroudManager::Data::EverSeenByPlayer( int playerIndex )
{
	DFAIL_IF( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER )
		return 0;
	return m_everSeen[playerIndex];
}

void ShroudManager::Data::Rva008F7EC0RemoveFromAllCells()
{
	ShroudManagerCOI *end = m_COI + m_numTotalCOI;
	for( ShroudManagerCOI *coi = m_COI; coi != end; ++coi )
	{
		if( !coi->m_cell )
			break;
		coi->RemoveFromCell();
	}
}

ObjectShroudStatus ShroudManager::Data::GetShroudedStatus( int playerIndex )
{
	DFAIL_IF_MSG( playerIndex<0||playerIndex>=ShroudManager::MAX_PLAYER, "ShroudManager::Data::getShroudedStatus - Invalid player index " << playerIndex )
		return OBJECTSHROUD_SHROUDED;
	if( m_shroudedness[playerIndex] == OBJECTSHROUD_INVALID )
	{
		int shrouded = 0;
		int fogged = 0;
		int total = 0;
		ShroudManagerCOI *end = m_COI + m_numTotalCOI;
		for( ShroudManagerCOI *coi = m_COI; coi != end; ++coi )
		{
			ShroudManagerCell *cell = coi->m_cell;
			if( cell )
			{
				++total;
				switch( cell->GetShroudStatusForPlayer( playerIndex ) )
				{
				case 1:
					++fogged;
					break;
				case GEOMETRY_BOX:
					++shrouded;
					break;
				}
			}
		}
		if( total == 0 || shrouded == total )
		{
			m_shroudedness[playerIndex] = OBJECTSHROUD_SHROUDED;
			m_everSeen[playerIndex] = 0;
			if( m_ghostObj && m_shroudednessPrevious[playerIndex] == OBJECTSHROUD_FOGGED )
				m_ghostObj->freeSnapShot( playerIndex );
		}
		else if( shrouded + fogged == total )
		{
			m_shroudedness[playerIndex] = OBJECTSHROUD_FOGGED;
			if( m_owningObj && m_ghostObj )
			{
				if( m_owningObj->ShroudHideIfFogged( playerIndex ) )
					m_shroudedness[playerIndex] = OBJECTSHROUD_SHROUDED;
				else if( m_shroudednessPrevious[playerIndex] < OBJECTSHROUD_FOGGED )
					m_ghostObj->snapShot( playerIndex );
			}
		}
		else if( shrouded == 0 && fogged == 0 )
		{
			m_everSeen[playerIndex] = 1;
			m_shroudedness[playerIndex] = OBJECTSHROUD_CLEAR;
			if( m_ghostObj && m_shroudednessPrevious[playerIndex] != OBJECTSHROUD_CLEAR )
				m_ghostObj->freeSnapShot( playerIndex );
		}
		else
		{
			m_everSeen[playerIndex] = 1;
			m_shroudedness[playerIndex] = OBJECTSHROUD_PARTIAL_CLEAR;
			if( m_ghostObj && m_shroudednessPrevious[playerIndex] != OBJECTSHROUD_PARTIAL_CLEAR )
				m_ghostObj->freeSnapShot( playerIndex );
		}
		if( total )
			m_shroudednessPrevious[playerIndex] = m_shroudedness[playerIndex];
	}
	return (ObjectShroudStatus)m_shroudedness[playerIndex];
}

void ShroudManager::Data::Rva008F8BC0Release()
{
	if( m_owningObj )
		m_manager->UnRegisterObject( m_owningObj );
	else
		delete this;
}

void ShroudManager::Data::friend_updateCellsTouched()
{
	if( m_prevDirty )
		RemoveFromDirtyList();
	UpdateCellsTouched();
}

void ShroudManager::Data::Rva008F7B50SnapShot( int playerIndex )
{
	if( m_ghostObj )
		m_ghostObj->snapShot( playerIndex );
}
