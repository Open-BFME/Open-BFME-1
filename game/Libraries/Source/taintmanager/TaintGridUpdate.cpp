// BFME 1.03's phase-5 TaintManager update forwards to the owned grid at
// facade offset +0x0C. The grid has no per-frame work in this build.

class Gen_008812D0
{
public:
	void bfmeReset();
	void update();
};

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
private:
    char m_lead[0x2C];
    int m_value;
};

int Rva008811C0DwordField::get() const
{
    return m_value;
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
private:
    unsigned char m_lead[4];
    int m_value;
};

int Rva00881220DwordField::get() const
{
    return m_value;
}

class Rva00881230ByteField
{
public:
    unsigned char get() const;
private:
    unsigned char m_value;
};

unsigned char Rva00881230ByteField::get() const
{
    return m_value;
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

class Rva00881BE0Class
{
public:
	unsigned char m_value;
	int m_state;

	void update( int amount, bool absolute );
};

void Rva00881BE0Class::update( int amount, bool absolute )
{
	if ( !absolute )
	{
		amount += m_value;
	}

	if ( amount < 0 )
	{
		amount = 0;
	}
	else if ( amount > 255 )
	{
		amount = 255;
	}

	m_value = (unsigned char)amount;

	if ( m_value == 128 )
	{
		m_state = 0;
	}
	else
	{
		m_state = (m_value > 128) ? 1 : 2;
	}
}

// Both grid readers use the same eight-byte cells as the update above.
class BfmeCellFC
{
public:
    unsigned char m_bfmeKind;
    unsigned char m_bfmeGap[3];
    int m_bfmeValue;
};

class Gen_00881460
{
public:
	int bfmeValueAt(int x, int y) const;
private:
	int m_bfmeGap[8];							// +0x00
	int m_bfmeWidth;							// +0x20
	int m_bfmeHeight;							// +0x24
	BfmeCellFC *m_bfmeCells;					// +0x28
};

int Gen_00881460::bfmeValueAt(int x, int y) const
{
	if (x < 0 || x >= m_bfmeWidth)
		return 0;
	if (y < 0 || y >= m_bfmeHeight)
		return 0;

	BfmeCellFC *cell = &m_bfmeCells[y * m_bfmeWidth + x];
	if (cell == 0)
		return 0;
	return cell->m_bfmeValue;
}

class Gen_008814C0
{
public:
	int bfmeKindAt(int x, int y) const;
private:
	int m_bfmeGap[8];							// +0x00
	int m_bfmeWidth;							// +0x20
	int m_bfmeHeight;							// +0x24
	BfmeCellFC *m_bfmeCells;					// +0x28
};

int Gen_008814C0::bfmeKindAt(int x, int y) const
{
	if (x < 0 || x >= m_bfmeWidth)
		return 0x80;
	if (y < 0 || y >= m_bfmeHeight)
		return 0x80;

	BfmeCellFC *cell = &m_bfmeCells[y * m_bfmeWidth + x];
	if (cell == 0)
		return 0x80;
	return cell->m_bfmeKind;
}
