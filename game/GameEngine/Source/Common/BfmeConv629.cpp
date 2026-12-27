extern "C" unsigned char __identifier("??_7DamageInfo@@6B@")[];
#define bfmeVftCNIa __identifier("??_7DamageInfo@@6B@")
extern "C" unsigned char __identifier("??_7DamageInfoOutput@@6B@")[];
#define bfmeVftCNIb __identifier("??_7DamageInfoOutput@@6B@")

extern "C" void __identifier("??0Gen_001C07A0@@QAE@ABV0@@Z")() throw(...);
struct BfmeBaseCNI
{
	__forceinline void bfmeCopyBaseCNI(BfmeBaseCNI *other)
	{
		union { void (*symbol)(); void (BfmeBaseCNI::*member)(BfmeBaseCNI *); } call;
		call.symbol = &__identifier("??0Gen_001C07A0@@QAE@ABV0@@Z");
		(this->*call.member)(other);
	}
	unsigned char m_bfmeHead[0x48];
};

struct BfmeThingCNI
{
	void *m_bfmeVft;
	BfmeBaseCNI m_bfmeBase;
	void *volatile m_bfmeVft2;
	volatile int m_bfmeA;
	volatile int m_bfmeB;
	volatile bool m_bfmeFlag;
};

void bfmeCopyCNI(BfmeThingCNI *self, BfmeThingCNI *other)
{
	if (self == 0)
		return;
	self->m_bfmeVft = bfmeVftCNIa;
	self->m_bfmeBase.bfmeCopyBaseCNI(&other->m_bfmeBase);
	self->m_bfmeVft2 = bfmeVftCNIb;
	self->m_bfmeA = other->m_bfmeA;
	self->m_bfmeB = other->m_bfmeB;
	self->m_bfmeFlag = other->m_bfmeFlag;
}
