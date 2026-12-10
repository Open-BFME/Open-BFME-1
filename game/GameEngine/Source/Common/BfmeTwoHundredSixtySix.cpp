// cl: /Od
// ?bfmeDoPF@BfmeThingPF@@QAEXPADPAXH@Z is pinned at 0x0082E160 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1460.cpp already defines as the matched 136-byte body ?bfmeFindV20@@YGHPBDII@Z (retail 0x0082E160, 136 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoPF@BfmeThingPF@@QAEXPADPAXH@Z=?bfmeFindV20@@YGHPBDII@Z")

// A run given as a pair of ends passed on as a start and a length, built
// without optimisation. The callee is pinned by address; nothing here names it.

struct BfmeRangePF
{
	char *m_bfmeAt;				// 0x0
	char *m_bfmeEnd;			// 0x4
};

class BfmeThingPF
{
public:
	void bfmeGoPF(const BfmeRangePF *span, void *what);

	void bfmeDoPF(char *at, void *what, int many);
};

void BfmeThingPF::bfmeGoPF(const BfmeRangePF *span, void *what)
{
	bfmeDoPF(span->m_bfmeAt, what, span->m_bfmeEnd - span->m_bfmeAt);
}
