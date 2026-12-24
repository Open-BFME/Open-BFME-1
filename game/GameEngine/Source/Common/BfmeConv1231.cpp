// Open-BFME5 conversions.

class AptValue
{
public:
	int toInteger(void) const;
};

class BfmeE1231
{
public:
	virtual void bfmeV1231A();
	virtual void bfmeV1231B();
	unsigned m_bfme04;
};

class BfmeB1231
{
public:
	int m_bfme00;
	void *m_bfme04;
	void *m_bfme08;
};

class BfmeA1231
{
public:
	int m_bfme00;
	int m_bfme04;
	BfmeE1231 **m_bfme08;
};

// The emitter at 0x008CF5A0 (Rva008CF5A0ResolveSubmit.cpp).
class Rva8CCCE0Value;
class Rva8CD130Value;
class Rva008CF5A0Dispatch
{
public:
	void resolveSubmit(void *first, void *second, Rva8CCCE0Value *input, Rva8CD130Value *nameValue, void *key, int last);
};

void bfmeGo1231(BfmeA1231 *a, BfmeB1231 *b)
{
	BfmeE1231 *e1;
	BfmeE1231 *e2;
	BfmeE1231 *e3;
	BfmeE1231 *e;
	void *v;
	int i;

	e1 = a->m_bfme08[a->m_bfme00 - 1];
	e2 = a->m_bfme08[a->m_bfme00 - 2];
	e3 = a->m_bfme08[a->m_bfme00 - 3];
	v = (void *)((AptValue *)e1)->toInteger();
	((Rva008CF5A0Dispatch *)a)->resolveSubmit(b->m_bfme04, b->m_bfme08, (Rva8CCCE0Value *)e3, (Rva8CD130Value *)e2, v, 0);
	for (i = 1; i <= 3; ++i) {
		e = a->m_bfme08[a->m_bfme00 - i];
		if (!((unsigned char)(e->m_bfme04 >> 30) & 1))
			e->bfmeV1231B();
	}
	a->m_bfme00 -= 3;
}
