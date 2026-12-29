extern "C" void *bfmeVft0ZL[];
extern "C" void *bfmeVft1ZL[];
extern "C" void *bfmeVft2ZL[];

class Rva005EA400
{
public:
	Rva005EA400(const Rva005EA400 &other);

	void *m_bfmeVft0ZL;
	unsigned char m_bfmePad0ZL[4];
	void *m_bfmeVft1ZL;
};

class Rva005E9390
{
public:
	Rva005E9390(const Rva005E9390 &other);

	void *m_bfmeVft2ZL;
	unsigned char m_bfmePad1ZL[0x40];
};

class BfmeDerivedZL : public Rva005EA400, public Rva005E9390
{
public:
	BfmeDerivedZL(BfmeDerivedZL *other);

	int m_bfmeAZL;
	int m_bfmeBZL;
	int m_bfmeCZL;
};

BfmeDerivedZL::BfmeDerivedZL(BfmeDerivedZL *other)
	: Rva005EA400(*static_cast<Rva005EA400 *>(other)), Rva005E9390(*static_cast<Rva005E9390 *>(other))
{
	m_bfmeVft0ZL = bfmeVft0ZL;
	m_bfmeVft1ZL = bfmeVft1ZL;
	m_bfmeVft2ZL = bfmeVft2ZL;

	m_bfmeAZL = other->m_bfmeAZL;
	m_bfmeBZL = other->m_bfmeBZL;
	m_bfmeCZL = other->m_bfmeCZL;
}
