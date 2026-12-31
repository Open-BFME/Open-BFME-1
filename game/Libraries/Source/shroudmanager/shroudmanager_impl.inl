#pragma once

// ShroudManagerImpl's small functions; they need the cell's size.

#include "internal_cell.h"
#include "shroudmanager_impl.h"

inline ShroudManagerCell *ShroudManagerImpl::GetCell( float x, float y ) const
{
	int cellX = FLOOR_TO_INT( ( x - m_extents.lo.x ) * m_inverseCellSize );
	if( cellX < 0 || cellX >= m_cellCountX )
		return 0;
	int cellY = FLOOR_TO_INT( ( y - m_extents.lo.y ) * m_inverseCellSize );
	if( cellY < 0 || cellY >= m_cellCountY )
		return 0;
	return &m_cells[m_cellCountX * cellY + cellX];
}

inline ShroudManagerCell *ShroudManagerImpl::GetCell( int cellX, int cellY ) const
{
	if( cellX < 0 || cellX >= m_cellCountX || cellY < 0 || cellY >= m_cellCountY )
		return 0;
	return &m_cells[cellY * m_cellCountX + cellX];
}

inline void ShroudManagerImpl::getCellRange( ShroudManagerCell **first, ShroudManagerCell **last, int x1, int x2, int y ) const
{
	if( x2 < 0 || x1 >= m_cellCountX || y < 0 || y >= m_cellCountY )
	{
		*first = *last = 0;
		return;
	}
	*first = *last = m_cells + y * m_cellCountX;
	if( x1 > 0 )
		*first += x1;
	*last += x2 < m_cellCountX ? x2 + 1 : m_cellCountX;
}
