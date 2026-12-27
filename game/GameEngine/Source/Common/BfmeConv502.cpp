struct BfmePairBOC
{
	void *m_bfmeOne;
	void *m_bfmeTwo;
};

extern "C" void __identifier("?rva003A44A0@Gen003BDE80Element@@QAEX_N@Z")();
typedef void (__stdcall *BfmeTailBOCThunk)(int flag);

class BfmeThingBOC
{
public:
	void bfmeGoBOC(BfmePairBOC *pair);
	unsigned char m_bfmeHead[0xc];
	void *m_bfmeA;
	void *m_bfmeB;
};

void BfmeThingBOC::bfmeGoBOC(BfmePairBOC *pair)
{
	m_bfmeA = pair->m_bfmeOne;
	m_bfmeB = pair->m_bfmeTwo;
	((BfmeTailBOCThunk)&__identifier("?rva003A44A0@Gen003BDE80Element@@QAEX_N@Z"))(1);
}
