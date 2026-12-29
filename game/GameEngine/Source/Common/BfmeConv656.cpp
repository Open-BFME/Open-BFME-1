extern "C" unsigned char __identifier("??_7LANGameSlot@@6B@")[];

extern "C" void __identifier("??0BfmeOwnVSW@@QAE@XZ")() throw(...);
struct BfmeThingCVE
{
	__forceinline void bfmeBaseCVE()
	{
		union { void (*symbol)(); void (BfmeThingCVE::*member)(); } call;
		call.symbol = &__identifier("??0BfmeOwnVSW@@QAE@XZ");
		(this->*call.member)();
	}
	BfmeThingCVE *bfmeInitCVE();
	void *volatile m_bfmeVft;
	unsigned char m_bfmeGap[0x40];
	volatile int m_bfmeA;
	volatile int m_bfmeB;
	volatile int m_bfmeC;
	volatile int m_bfmeD;
	volatile int m_bfmeE;
	volatile int m_bfmeF;
	volatile short m_bfmeG;
	unsigned char m_bfmeGap2[2];
	volatile int m_bfmeH;
	volatile int m_bfmeI;
};

BfmeThingCVE *BfmeThingCVE::bfmeInitCVE()
{
	bfmeBaseCVE();
	m_bfmeVft = __identifier("??_7LANGameSlot@@6B@");
	m_bfmeA = 0;
	m_bfmeB = 0;
	m_bfmeC = 0;
	m_bfmeD = 0;
	m_bfmeE = 0;
	m_bfmeF = 0;
	m_bfmeG = 0;
	m_bfmeH = 0;
	m_bfmeI = 0;
	return this;
}
