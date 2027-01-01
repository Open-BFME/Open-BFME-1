// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stlp_nodealloc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include "internal_cell.h"
#include "shroudmanager_impl.h"
#include "shroudmanager_impl.inl"

ShroudManager::ShroudManager()
{
	m_impl = new ShroudManagerImpl;
}

ShroudManager::~ShroudManager()
{
	delete m_impl;
}

void ShroudManager::init()
{
	m_impl->Reset();
}

void ShroudManager::reset()
{
	init();
}

void ShroudManager::update()
{
	m_impl->drainPending();
}

void ShroudManager::Rva008F7370SetUndoDelay( unsigned int delay )
{
	m_impl->Rva008F8C20SetUndoDelay( delay );
}

void ShroudManager::Rva008F7380SetNotify( int playerIndex, NotifyCallback callback )
{
	m_impl->Rva008F8C30SetNotify( playerIndex, callback );
}

void ShroudManager::Rva008F7390SetExtents( const Region3D &extents, float cellSize )
{
	m_impl->SetExtents( extents, cellSize );
}

void ShroudManager::Rva008F73A0RegisterObject( ShroudObjectClient *obj )
{
	m_impl->RegisterObject( obj );
}

void ShroudManager::Rva008F73B0RegisterGhostForObject( ShroudObjectClient *obj, ShroudGhostClient *ghost )
{
	m_impl->RegisterGhostForObject( obj, ghost );
}

void ShroudManager::Rva008F73C0UnRegisterObject( ShroudObjectClient *obj )
{
	m_impl->UnRegisterObject( obj );
}

void ShroudManager::revealMapForPlayer( int playerIndex )
{
	m_impl->RevealMapForPlayer( playerIndex );
}

void ShroudManager::revealMapForPlayerPermanently( int playerIndex )
{
	m_impl->RevealMapForPlayerPermanently( playerIndex );
}

void ShroudManager::Rva008F73F0SetEnabled( bool enabled )
{
	m_impl->Rva008F8DF0SetEnabled( enabled );
}

void ShroudManager::Rva008F7400UndoRevealMapForPlayerPermanently( int playerIndex )
{
	m_impl->UndoRevealMapForPlayerPermanently( playerIndex );
}

void ShroudManager::Rva008F7410ShroudMapForPlayer( int playerIndex )
{
	m_impl->ShroudMapForPlayer( playerIndex );
}

void ShroudManager::Rva008F7420Notify()
{
	m_impl->notify();
}

CellShroudStatus ShroudManager::getShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const
{
	return m_impl->GetShroudStatusForPlayer( playerIndex, position );
}

ObjectShroudStatus ShroudManager::getPropShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const
{
	return m_impl->GetPropShroudStatusForPlayer( playerIndex, position );
}

void ShroudManager::Rva008F7450GetMostValuableLocation( unsigned int mask, int valueIndex, Coord3D *location ) const
{
	m_impl->GetMostValuableLocation( mask, valueIndex, location );
}

bool ShroudManager::Rva008F7460GetNearestGroupWithValue( const Coord3D *source, unsigned int mask, int valueIndex, int valueRequired, Coord3D *location ) const
{
	return m_impl->GetNearestGroupWithValue( source, mask, valueIndex, valueRequired, location );
}

int ShroudManager::Rva008F7470GetValue( const Coord3D *position, int valueIndex, unsigned int mask ) const
{
	return m_impl->GetValue( position, valueIndex, mask );
}

void ShroudManager::doShroudReveal( const Coord3D *position, float radius, unsigned int mask )
{
	int cellRadius = m_impl->Rva008F74E0CellDist( radius );
	int cellY = m_impl->Rva008F74B0CellY( position->y );
	int cellX = m_impl->Rva008F7480CellX( position->x );
	m_impl->DoShroudReveal( cellX, cellY, cellRadius, mask );
}

void ShroudManager::undoShroudReveal( const Coord3D *position, float radius, unsigned int mask )
{
	int cellRadius = m_impl->Rva008F74E0CellDist( radius );
	int cellY = m_impl->Rva008F74B0CellY( position->y );
	int cellX = m_impl->Rva008F7480CellX( position->x );
	m_impl->UndoShroudReveal( cellX, cellY, cellRadius, mask );
}

void ShroudManager::Rva008F77E0ChangeValue( const Coord3D *position, float radius, int valueIndex, int delta, unsigned int mask )
{
	int cellRadius = m_impl->Rva008F74E0CellDist( radius );
	int cellY = m_impl->Rva008F74B0CellY( position->y );
	int cellX = m_impl->Rva008F7480CellX( position->x );
	m_impl->ChangeValue( cellX, cellY, cellRadius, valueIndex, delta, mask );
}

void ShroudManager::LoadPostProcess()
{
}

const char *ShroudManager::GetSnapshotName()
{
	return "ShroudManager";
}

void ShroudManager::DoXfer( Xfer &xfer )
{
	XferVersionPair version( 1, 1 );
	xfer == version;
	m_impl->Rva008FB0B0DoXfer( xfer );
}
