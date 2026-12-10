// cl: /Od
// ?bfmeDoPH@BfmeThingPH@@QAEXPADPAXH@Z is pinned at 0x0082EC00 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1480.cpp already defines as the matched 206-byte body ?bfmeFindV39@@YGHPADII@Z (retail 0x0082EC00, 206 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoPH@BfmeThingPH@@QAEXPADPAXH@Z=?bfmeFindV39@@YGHPADII@Z")

// A run given as a pair of ends passed on as a start and a length, built
// without optimisation. The callee is pinned by address; nothing here names it.

struct BfmeRangePH
{
	char *m_bfmeAt;				// 0x0
	char *m_bfmeEnd;			// 0x4
};

class BfmeThingPH
{
public:
	void bfmeGoPH(const BfmeRangePH *span, void *what);

	void bfmeDoPH(char *at, void *what, int many);
};

void BfmeThingPH::bfmeGoPH(const BfmeRangePH *span, void *what)
{
	bfmeDoPH(span->m_bfmeAt, what, span->m_bfmeEnd - span->m_bfmeAt);
}
