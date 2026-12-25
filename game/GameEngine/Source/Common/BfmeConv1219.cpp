// Open-BFME5 conversions.

class AptValue
{
public:
	virtual void bfmeV1219A();
	virtual void bfmeV1219B();
	bool rva00898480Check();
	unsigned m_bfme04;
};

class BfmeA1219
{
public:
	int m_bfme00;
	int m_bfme04;
	AptValue **m_bfme08;
};

class BfmeG1219
{
public:
	int m_bfme00;
	int m_bfme04;
};

struct Rva00899560Pool;

extern Rva00899560Pool *g_rva01337810GcRoots;
extern void d_008a30c0();

void bfmeGo1219(BfmeA1219 *a, const unsigned char **b)
{
	const unsigned char *p;
	AptValue *e;
	BfmeG1219 *g;

	p = (const unsigned char *)(((unsigned int)*b + 3) & 0xfffffffc);
	*b = p + 4;
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1219B();
	--a->m_bfme00;
	if (!e->rva00898480Check())
		*b += *(const int *)p;
	g = (BfmeG1219 *)g_rva01337810GcRoots;
	if (g->m_bfme04 && a->m_bfme00 == 0)
	{
		typedef void (__fastcall *Call)(BfmeG1219 *);
		(reinterpret_cast<Call>(d_008a30c0))(g);
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008a30c0@@YAXXZ=?rva008A30C0@Rva00899560Pool@@QAEXXZ")
