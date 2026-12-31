// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/stlp_nodealloc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include "internal_cell.h"
#include "debug_release.h"
#include "shroudmanager_impl.h"
#include "../../../GameEngine/Source/Common/System/xfer.h"

inline void ShroudManagerImpl::Rva008FC250NotifyCell( int playerIndex, int status, ShroudManagerCell *cell )
{
	if( playerIndex == m_notifyPlayer )
	{
		unsigned int index = cell - m_cells;
		m_notifyCallback( index % (unsigned int)m_cellCountX, index / (unsigned int)m_cellCountX, status );
	}
}

void ShroudManagerCell::ChangeValue( int playerIndex, int valueIndex, int delta )
{
	DASSERT( playerIndex>=0&&playerIndex<ShroudManager::MAX_PLAYER );
	DASSERT( valueIndex>=0&&valueIndex<ShroudManager::MAX_VALUES );
	unsigned short *value = &m_player[playerIndex].m_value[valueIndex];
	delta += *value;
	if( delta < 0 )
		delta = 0;
	else if( delta > 0xffff )
		delta = 0xffff;
	*value = (unsigned short)delta;
}

void ShroudManagerCell::Rva008FC290DoXfer( Xfer &xfer )
{
	Xfer::Version version;
	version.data[0] = 1;
	version.data[1] = 1;
	xfer == version;
	for( int i = 0; i < ShroudManager::MAX_PLAYER; ++i )
		xfer == m_player[i].m_numLooker;
}

void ShroudManagerCell::InvalidateShroudedStatusForAllCOIs( int playerIndex )
{
	for( ShroudManagerCOI *cur = m_firstCOI; cur; cur = cur->GetNext() )
	{
		DASSERT( cur->GetObject() );
		cur->GetObject()->InvalidateShroudedStatusForPlayer( playerIndex );
	}
}

void ShroudManagerCell::AddLooker( ShroudManagerImpl *manager, int playerIndex )
{
	DASSERT( playerIndex>=0&&playerIndex<ShroudManager::MAX_PLAYER );
	int before = GetShroudStatusForPlayer( playerIndex );
	DASSERT( m_player[playerIndex].m_numLooker!=0xfffe );
	++m_player[playerIndex].m_numLooker;
	if( m_player[playerIndex].m_numLooker == 0 )
		m_player[playerIndex].m_numLooker = 1;
	int after = GetShroudStatusForPlayer( playerIndex );
	if( after != before )
	{
		InvalidateShroudedStatusForAllCOIs( playerIndex );
		manager->Rva008FC250NotifyCell( playerIndex, after, this );
	}
}

void ShroudManagerCell::RemoveLooker( ShroudManagerImpl *manager, int playerIndex )
{
	DASSERT( playerIndex>=0&&playerIndex<ShroudManager::MAX_PLAYER );
	DASSERT( m_player[playerIndex].m_numLooker!=0xffff );
	DASSERT( m_player[playerIndex].m_numLooker>0 );
	int before = GetShroudStatusForPlayer( playerIndex );
	--m_player[playerIndex].m_numLooker;
	int after = GetShroudStatusForPlayer( playerIndex );
	if( after != before )
	{
		InvalidateShroudedStatusForAllCOIs( playerIndex );
		manager->Rva008FC250NotifyCell( playerIndex, after, this );
	}
}

void ShroudManagerCell::ShroudIfFogged( ShroudManagerImpl *manager, int playerIndex )
{
	DASSERT( playerIndex>=0&&playerIndex<ShroudManager::MAX_PLAYER );
	if( m_player[playerIndex].m_numLooker == 0 )
	{
		m_player[playerIndex].m_numLooker = 0xffff;
		InvalidateShroudedStatusForAllCOIs( playerIndex );
		manager->Rva008FC250NotifyCell( playerIndex, 2, this );
	}
}
