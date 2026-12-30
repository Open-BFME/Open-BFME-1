extern "C" unsigned char __identifier("??_7INIMemberA@@6B@")[];
#define bfmeVftTK __identifier("??_7INIMemberA@@6B@")

extern "C" void __identifier("?rva009CB970@TextFile@@SAXXZ")() throw(...);
class BfmeThingTK
{
public:
	__forceinline void bfmeBaseTK()
	{
		union { void (*symbol)(); void (BfmeThingTK::*member)(); } call;
		call.symbol = &__identifier("?rva009CB970@TextFile@@SAXXZ");
		(this->*call.member)();
	}
	BfmeThingTK *bfmeInitTK();
	void *m_bfmeVft;
	void *m_bfmeOne;
	void *m_bfmeTwo;
	void *m_bfmeThree;
	void *m_bfmeFour;
};

BfmeThingTK *BfmeThingTK::bfmeInitTK()
{
	m_bfmeVft = bfmeVftTK;
	m_bfmeOne = 0;
	m_bfmeTwo = 0;
	m_bfmeThree = 0;
	m_bfmeFour = 0;
	bfmeBaseTK();
	return this;
}
