extern "C" unsigned char __identifier("??_7DynamicAudioEventRTS@@6B@")[];
#define bfmeVftBTB __identifier("??_7DynamicAudioEventRTS@@6B@")

extern "C" void __identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("??0AudioEventRTS@@QAE@ABV0@@Z")() throw(...);
struct BfmeSubBTB
{
	__forceinline void bfmeSetBTB(void *one, void *two)
	{
		union { void (*symbol)(); void (BfmeSubBTB::*member)(void *, void *); } call;
		call.symbol = &__identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z");
		(this->*call.member)(one, two);
	}
	__forceinline void bfmeCopyBTB(const BfmeSubBTB &that)
	{
		union { void (*symbol)(); void (BfmeSubBTB::*member)(const BfmeSubBTB &); } call;
		call.symbol = &__identifier("??0AudioEventRTS@@QAE@ABV0@@Z");
		(this->*call.member)(that);
	}
	unsigned char m_bfmeHead[4];
};

class BfmeThingBTB
{
public:
	BfmeThingBTB *bfmeInitBTB(void *one, void *two);
	BfmeThingBTB *bfmeCopyBTB(const BfmeThingBTB &that);
	void *m_bfmeVft;
	BfmeSubBTB m_bfmeSub;
};

BfmeThingBTB *BfmeThingBTB::bfmeInitBTB(void *one, void *two)
{
	m_bfmeVft = bfmeVftBTB;
	m_bfmeSub.bfmeSetBTB(one, two);
	return this;
}

// ?bfmeCopyBTB@BfmeThingBTB@@QAEPAV1@ABV1@@Z
BfmeThingBTB *BfmeThingBTB::bfmeCopyBTB(const BfmeThingBTB &that)
{
	m_bfmeVft = bfmeVftBTB;
	m_bfmeSub.bfmeCopyBTB(that.m_bfmeSub);
	return this;
}
