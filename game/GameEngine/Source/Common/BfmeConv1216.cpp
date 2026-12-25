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

class BfmeG1216
{
public:
	int m_bfme00;
	int m_bfme04;
};

struct Rva00899560Pool;

extern Rva00899560Pool *g_rva01337810GcRoots;

// Retail 0x008D0F10 and 0x008A30C0 are the gen-asm dump bodies
// (game/gen_asm/d_008cb600.asm and game/gen_asm/d_008a0830.asm); the
// bfmeStep1216* spellings were pins for them, not definitions.  The owners are
// address-derived void() symbols, so reference those and cast at the calls.
class Rva008AE770Stack;
struct Rva008D0F10Context;
extern void rva008D0F10InvokeNamedMember(Rva008AE770Stack *, Rva008D0F10Context *);
extern void d_008a30c0();

typedef void (__cdecl *Rva008D0F10Step)(BfmeA1216 *a, const unsigned char **b);
typedef void (__fastcall *Rva008A30C0Idle)(BfmeG1216 *self);

void bfmeGo1216(BfmeA1216 *a, const unsigned char **b)
{
	const unsigned char *p;
	unsigned char c;
	BfmeE1216 *e;
	BfmeG1216 *g;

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
	g = (BfmeG1216 *)g_rva01337810GcRoots;
	if (g->m_bfme04 && a->m_bfme00 == 0)
		(reinterpret_cast<Rva008A30C0Idle>(d_008a30c0))(g);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008a30c0@@YAXXZ=?rva008A30C0@Rva00899560Pool@@QAEXXZ")
