#include "taintmanager_impl.h"

// BFME 1.03's phase-5 TaintManager update forwards to the owned grid at
// facade offset +0x0C. The grid has no per-frame work in this build.

// Reset and update have distinct no-op entries in retail. Keeping them
// out of the caller's translation unit preserves its call before SetExtents.
void TaintManagerImpl::bfmeReset()
{
}

void TaintManagerImpl::update()
{
}

int TaintManagerImpl::get() const
{
    return reinterpret_cast<int>(m_bfmeVisitor);
}

int BfmeTaintManager::forward() const
{
    return m_bfmeGrid->get();
}

class Rva00881220DwordField
{
public:
    int get() const;
};

int Rva00881220DwordField::get() const
{
    return reinterpret_cast<const BfmeCellFC *>(this)->m_bfmeValue;
}

class Rva00881230ByteField
{
public:
    unsigned char get() const;
};

unsigned char Rva00881230ByteField::get() const
{
    return reinterpret_cast<const BfmeCellFC *>(this)->m_bfmeKind;
}

void BfmeCellFC::update( int amount, bool absolute )
{
	if ( !absolute )
	{
		amount += m_bfmeKind;
	}

	if ( amount < 0 )
	{
		amount = 0;
	}
	else if ( amount > 255 )
	{
		amount = 255;
	}

	m_bfmeKind = (unsigned char)amount;

	if ( m_bfmeKind == 128 )
	{
		m_bfmeValue = 0;
	}
	else
	{
		m_bfmeValue = (m_bfmeKind > 128) ? 1 : 2;
	}
}

int TaintManagerImpl::bfmeValueAt(int x, int y) const
{
	if (x < 0 || x >= m_width)
		return 0;
	if (y < 0 || y >= m_height)
		return 0;

	BfmeCellFC *cell = &m_cells[y * m_width + x];
	if (cell == 0)
		return 0;
	return cell->m_bfmeValue;
}

int TaintManagerImpl::bfmeKindAt(int x, int y) const
{
	if (x < 0 || x >= m_width)
		return 0x80;
	if (y < 0 || y >= m_height)
		return 0x80;

	BfmeCellFC *cell = &m_cells[y * m_width + x];
	if (cell == 0)
		return 0x80;
	return cell->m_bfmeKind;
}
