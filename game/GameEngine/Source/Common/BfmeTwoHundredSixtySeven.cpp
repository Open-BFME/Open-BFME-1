// cl: /Od
// ?bfmeDoPG@BfmeThingPG@@QAEXPADPAXH@Z is pinned at 0x0082E1F0 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1483.cpp already defines as the matched 240-byte body ?bfmeRFindV41@@YGHPADII@Z (retail 0x0082E1F0, 240 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoPG@BfmeThingPG@@QAEXPADPAXH@Z=?bfmeRFindV41@@YGHPADII@Z")

// A run given as a pair of ends passed on as a start and a length, built
// without optimisation. The callee is pinned by address; nothing here names it.

struct BfmeRangePG
{
	char *m_bfmeAt;				// 0x0
	char *m_bfmeEnd;			// 0x4
};

class BfmeThingPG
{
public:
	void bfmeGoPG(const BfmeRangePG *span, void *what);

	void bfmeDoPG(char *at, void *what, int many);
};

void BfmeThingPG::bfmeGoPG(const BfmeRangePG *span, void *what)
{
	bfmeDoPG(span->m_bfmeAt, what, span->m_bfmeEnd - span->m_bfmeAt);
}
