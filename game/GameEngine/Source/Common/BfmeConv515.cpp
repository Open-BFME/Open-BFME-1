extern "C" unsigned char __identifier("?TheEmptyString@AsciiString@@2V1@A")[];
#define bfmeTextBQF __identifier("?TheEmptyString@AsciiString@@2V1@A")
extern "C" void __identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z")() throw(...);

class BfmeThingBQF
{
public:
	__forceinline void bfmeBaseBQF(void *text, int flag)
	{
		union { void (*symbol)(); void (BfmeThingBQF::*member)(void *, int); } call;
		call.symbol = &__identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z");
		(this->*call.member)(text, flag);
	}
	BfmeThingBQF *bfmeInitBQF();
	unsigned char m_bfmeHead[0x70];
	int m_bfmeZero;
	bool m_bfmeFlag;
};

BfmeThingBQF *BfmeThingBQF::bfmeInitBQF()
{
	bfmeBaseBQF(bfmeTextBQF, 0);
	m_bfmeZero = 0;
	m_bfmeFlag = false;
	return this;
}
