// Open-BFME5 conversions.

class BfmeE1216
{
public:
	virtual void bfmeV1216A();
	virtual void bfmeV1216B();
	unsigned m_bfme04;
};

class BfmeA1216
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1216 **m_bfme08;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1216 **m_bfme60;
};

#include "AptValue/Rva00899560Pool.h"

class Rva008AE770Stack;
struct Rva008D0F10Context;
extern void rva008D0F10InvokeNamedMember(Rva008AE770Stack *, Rva008D0F10Context *);

typedef void (__cdecl *Rva008D0F10Step)(BfmeA1216 *a, const unsigned char **b);

void bfmeGo1216(BfmeA1216 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1216 *e;
	Rva00899560Pool *g;

	p = *b;
	c = *p;
	*b = p + 1;
	e = a->m_bfme60[c];
	a->m_bfme08[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1216A();
	(reinterpret_cast<Rva008D0F10Step>(rva008D0F10InvokeNamedMember))(a, b);
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1216B();
	--a->m_bfme00;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}
