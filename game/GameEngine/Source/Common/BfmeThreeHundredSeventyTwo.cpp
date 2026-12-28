extern "C" void __identifier("??0Rva00352810ParserRegistration@@QAE@PAX0PAVDataChunkInput@@PAVAsciiString@@@Z")() throw(...);
extern "C" unsigned char _bfmeVftXB[];

class BfmeThingXB
{
public:
	__forceinline void bfmeSetupXB(void * a0, void * a1, void * a2, void * a3) { union { void (*raw)(); void (BfmeThingXB::*call)(void *, void *, void *, void *); } u; u.raw = __identifier("??0Rva00352810ParserRegistration@@QAE@PAX0PAVDataChunkInput@@PAVAsciiString@@@Z"); (this->*u.call)(a0, a1, a2, a3); }
	BfmeThingXB *bfmeInitXB(void *one, void *two, void *three);
	void *m_bfmeVft;
	unsigned char m_bfmeGapOne[0x10];
	void *m_bfmeOne;
	unsigned char m_bfmeInner[0x80];
	int m_bfmeFlag;
};

BfmeThingXB *BfmeThingXB::bfmeInitXB(void *one, void *two, void *three)
{
	bfmeSetupXB(m_bfmeInner, &m_bfmeFlag, two, three);
	m_bfmeOne = one;
	m_bfmeFlag = 0;
	m_bfmeVft = _bfmeVftXB;
	return this;
}
