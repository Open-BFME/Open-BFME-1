// Open-BFME5 conversions.

extern "C" void *__identifier("??_7Rva008D5FD0TailDtor@@6B@")[];
#define bfmeVft1055B __identifier("??_7Rva008D5FD0TailDtor@@6B@")
extern "C" void *__identifier("??_7Rva008D5FF0TailDtor@@6B@")[];
#define bfmeVft1055C __identifier("??_7Rva008D5FF0TailDtor@@6B@")

extern "C" void __identifier("??0Rva01137770Value@@QAE@IIPAVRvaD60Virtual@@@Z")() throw(...);
class BfmeB1055
{
public:
	BfmeB1055 *bfmeGo1055B(int a, int b, int c, int d);
	BfmeB1055 *bfmeGo1055C(int a, int b, int c, int d);
	__forceinline void bfmeBase1055(int b, int c, int d)
	{
		union { void (*symbol)(); void (BfmeB1055::*member)(int, int, int); } call;
		call.symbol = &__identifier("??0Rva01137770Value@@QAE@IIPAVRvaD60Virtual@@@Z");
		(this->*call.member)(b, c, d);
	}

	void *m_bfmeVfptr;
	char m_bfmePad[0x2c];
	int m_bfme30;
};

BfmeB1055 *BfmeB1055::bfmeGo1055B(int a, int b, int c, int d)
{
	bfmeBase1055(b, c, d);
	m_bfme30 = a;
	m_bfmeVfptr = bfmeVft1055B;
	return this;
}

BfmeB1055 *BfmeB1055::bfmeGo1055C(int a, int b, int c, int d)
{
	bfmeBase1055(b, c, d);
	m_bfme30 = a;
	m_bfmeVfptr = bfmeVft1055C;
	return this;
}

struct BfmeR1055
{
	char m_bfmePad[0xab4];
	int m_bfmeH;
};

struct BfmeT1055
{
	BfmeR1055 *m_bfmeA;
	int m_bfmeB;
};

extern "C" void bfmeHook1055(void);
void bfmeCall1055(int h, void (*fn)(void), BfmeT1055 *t);

void bfmeGo1055E(BfmeR1055 *p, int b)
{
	BfmeT1055 t;

	t.m_bfmeA = p;
	t.m_bfmeB = b;
	bfmeCall1055(p->m_bfmeH, bfmeHook1055, &t);
}
