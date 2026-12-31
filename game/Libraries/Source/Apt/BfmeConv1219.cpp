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

#include "AptValue/Rva00899560Pool.h"

void bfmeGo1219(BfmeA1219 *a, const unsigned char **b)
{
	const unsigned char *p;
	AptValue *e;
	Rva00899560Pool *g;

	p = (const unsigned char *)(((unsigned int)*b + 3) & 0xfffffffc);
	*b = p + 4;
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1219B();
	--a->m_bfme00;
	if (!e->rva00898480Check())
		*b += *(const int *)p;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
	{
		g->rva008A30C0();
	}
}
