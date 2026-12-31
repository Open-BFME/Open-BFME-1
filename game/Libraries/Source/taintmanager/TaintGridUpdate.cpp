#include "taintmanager_impl.h"

// BFME 1.03's phase-5 TaintManager update forwards to the owned grid at
// facade offset +0x0C. The grid has no per-frame work in this build.

// Reset and update have distinct no-op entries in retail. Keeping them
// out of the caller's translation unit preserves its call before setRegion.
void Gen_008812D0::bfmeReset()
{
}

void Gen_008812D0::update()
{
}

class Rva008811C0DwordField
{
public:
    __declspec(noinline) int get() const;
};

int Rva008811C0DwordField::get() const
{
    const Gen_008812D0 *grid = reinterpret_cast<const Gen_008812D0 *>(this);
    return reinterpret_cast<int>(grid->m_bfmeVisitor);
}

class Rva00880E40Forward
{
public:
    int forward() const;
private:
    char m_lead[12];
    Rva008811C0DwordField *m_target;
};

int Rva00880E40Forward::forward() const
{
    return m_target->get();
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

// 0x008811E0: two dwords and a byte flag, returns this
class Rva008811E0Pair
{
public:
	Rva008811E0Pair(int a, int b, bool flag);

	int m_a;
	int m_b;
	bool m_flag;
};

// ??0Rva008811E0Pair@@QAE@HH_N@Z
Rva008811E0Pair::Rva008811E0Pair(int a, int b, bool flag) : m_a(a), m_b(b), m_flag(flag)
{
}

void Rva00881BE0Class::update( int amount, bool absolute )
{
	BfmeCellFC *cell = reinterpret_cast<BfmeCellFC *>(this);
	if ( !absolute )
	{
		amount += cell->m_bfmeKind;
	}

	if ( amount < 0 )
	{
		amount = 0;
	}
	else if ( amount > 255 )
	{
		amount = 255;
	}

	cell->m_bfmeKind = (unsigned char)amount;

	if ( cell->m_bfmeKind == 128 )
	{
		cell->m_bfmeValue = 0;
	}
	else
	{
		cell->m_bfmeValue = (cell->m_bfmeKind > 128) ? 1 : 2;
	}
}

class Gen_00881460
{
public:
	int bfmeValueAt(int x, int y) const;
};

int Gen_00881460::bfmeValueAt(int x, int y) const
{
	const Gen_008812D0 *grid = reinterpret_cast<const Gen_008812D0 *>(this);
	if (x < 0 || x >= grid->m_width)
		return 0;
	if (y < 0 || y >= grid->m_height)
		return 0;

	BfmeCellFC *cell = &grid->m_cells[y * grid->m_width + x];
	if (cell == 0)
		return 0;
	return cell->m_bfmeValue;
}

int Gen_008814C0::bfmeKindAt(int x, int y) const
{
	const Gen_008812D0 *grid = reinterpret_cast<const Gen_008812D0 *>(this);
	if (x < 0 || x >= grid->m_width)
		return 0x80;
	if (y < 0 || y >= grid->m_height)
		return 0x80;

	BfmeCellFC *cell = &grid->m_cells[y * grid->m_width + x];
	if (cell == 0)
		return 0x80;
	return cell->m_bfmeKind;
}
