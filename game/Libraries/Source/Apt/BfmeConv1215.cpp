// Open-BFME5 conversions.

class BfmeE1215
{
public:
	virtual void bfmeV1215A();
	virtual void bfmeV1215B();
	unsigned m_bfme04;
};

class BfmeA1215
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1215 **m_bfme08;
	char m_bfmePad0c[0x60 - 0x0c];
	BfmeE1215 **m_bfme60;
};

#include "AptValue/Rva00899560Pool.h"

class Rva8D0B00State;
struct Rva8D0B00Context;
void rva8D0B00RouteAction(Rva8D0B00State *state, Rva8D0B00Context *context);	// Apt opcode 0x3D, 0x008D0B00

typedef void (__cdecl *Rva008D0B00Step)(BfmeA1215 *a, const unsigned char **b);

void bfmeGo1215(BfmeA1215 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1215 *e;
	Rva00899560Pool *g;

	p = *b;
	c = *p;
	*b = p + 1;
	e = a->m_bfme60[c];
	a->m_bfme08[a->m_bfme00] = e;
	++a->m_bfme00;
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1215A();
	(reinterpret_cast<Rva008D0B00Step>(rva8D0B00RouteAction))(a, b);
	e = a->m_bfme08[a->m_bfme00 - 1];
	if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
		e->bfmeV1215B();
	--a->m_bfme00;
	g = g_rva01337810GcRoots;
	if (g->m_count && a->m_bfme00 == 0)
		g->rva008A30C0();
}
