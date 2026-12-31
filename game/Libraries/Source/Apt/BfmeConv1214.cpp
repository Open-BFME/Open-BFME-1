// Open-BFME5 conversions.

class BfmeE1214
{
public:
	virtual void bfmeV1214();
	unsigned m_bfme04;
};

class BfmeA1214
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1214 **m_stack;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1214 **m_bfme60;
};

#include "AptValue/Rva00899560Pool.h"

class Rva008AE770Stack;
struct Rva008D0F10Context;
extern void rva008D0F10InvokeNamedMember(Rva008AE770Stack *, Rva008D0F10Context *);

typedef void (__cdecl *Rva008D0F10Step)(BfmeA1214 *a, const unsigned char **b);

class Rva8CD130State;
struct Rva8CD130Context;

void rva8CD130NamedDispatch(Rva8CD130State *state, Rva8CD130Context *context);

void bfmeGo1214(BfmeA1214 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char index;
	BfmeE1214 *e;
	Rva00899560Pool *g;

	p = *b;
	index = *p;
	*b = p + 1;
	e = a->m_bfme60[index];
	a->m_stack[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1214();
	(reinterpret_cast<Rva008D0F10Step>(rva008D0F10InvokeNamedMember))(a, b);
	rva8CD130NamedDispatch((Rva8CD130State *)a, (Rva8CD130Context *)b);
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}
