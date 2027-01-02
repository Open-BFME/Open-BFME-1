// cl: /O2 /Ob0

class BfmeAttackNuggetBase
{
public:
	BfmeAttackNuggetBase();
	virtual ~BfmeAttackNuggetBase();
};

class Rva0059AA90 : public BfmeAttackNuggetBase
{
	int m_04;
	char m_08;
	char m_09;
	int m_0C;
	char m_gap[0x10];
	int m_20;
	int m_24;

public:
	Rva0059AA90();
	virtual ~Rva0059AA90();
	virtual void rva0001AA9BTailBaseSlot01();
	virtual void rva0001AA9BTailBaseSlot02();
	virtual void rva0001AA9BTailBaseSlot03();
	virtual void rva0001AA9BTailBaseSlot04();
	virtual void rva0001AA9BTailBaseSlot05();
	virtual void rva0001AA9BTailBaseSlot06();
	virtual void rva0001AA9BTailBaseSlot07();
};

Rva0059AA90::Rva0059AA90()
{
	m_24 = 0;
	m_0C = 0;
	m_04 = 0x11;
	m_20 = -1;
	m_09 = 1;
}
