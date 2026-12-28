extern "C" unsigned char bfmeVftTB[];

extern "C" void __identifier("??0Rva00899F00Base@@QAE@IH@Z")() throw(...);
class BfmeThingTB
{
public:
	__declspec(dllimport) __forceinline void bfmeBaseTB(int one, int two)
	{
		union { void (*symbol)(); void (BfmeThingTB::*member)(int, int); } call;
		call.symbol = &__identifier("??0Rva00899F00Base@@QAE@IH@Z");
		(this->*call.member)(one, two);
	}
	BfmeThingTB *bfmeInitTB();
	void *m_bfmeVft;
};

BfmeThingTB *BfmeThingTB::bfmeInitTB()
{
	bfmeBaseTB(0x1e, 8);
	m_bfmeVft = bfmeVftTB;
	return this;
}
