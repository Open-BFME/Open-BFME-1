// cl: /DNDEBUG /MD /EHsc

#include "Rva00899F00Base.h"
#include "AptValue/Rva00899560Pool.h"

__forceinline Rva00899560Value::Rva00899560Value(unsigned int type)
{
	unsigned int flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
	m_flags = flags;
	if (type != 0x1c && type != 0xa)
	{
		m_flags = flags | 0x40000000;
		g_rva01337810GcRoots->addPooled(this);
	}
	else
	{
		m_flags = flags & 0xBFFFFFFF;
	}
}

// ?addPooled@Rva00899560Pool@@ absent-from-retail
inline void Rva00899560Pool::addPooled(Rva00899560Value *value)
{
	if (m_count >= m_capacity)
	{
		value->m_flags &= 0xBFFFFFFF;
		return;
	}
	m_items[m_count] = value;
	++m_count;
}

Rva00899F00Base::Rva00899F00Base(unsigned int argument0, int argument1)
	: Rva00899560Value(argument0), m_state(argument1)
{
	*(unsigned char *)&m_bits = 0;
	m_bits &= 0xFFFFFCFF;
	m_stateBits = 0;
}
