// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAlloc1051@@YAPAXH@Z=?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")
#pragma comment(linker, "/alternatename:?bfmeCount1051@@YAHHHPADH@Z=?j_00001bae@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeInit1051@@YAXPAUBfmeSubN1051@@H@Z=?j_0000317f@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeSend1051@BfmeSub1051@@QAEXHHHHHH@Z=?getBestContactPoint@GeometryInfo@@QBE_NPAUCoord3D@@PBU2@PBDHH_N@Z")
// Open-BFME5 conversions.

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class BfmeLog1051
{
public:
	__forceinline void bfmeLog1051(int a, char *f, int n, char *t, int p, int q, int r, int s)
	{
		union { void (*symbol)(); void (BfmeLog1051::*member)(int, char *, int, char *, int, int, int, int); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(a, f, n, t, p, q, r, s);
	}
};

// Retail's WindowManager global at 0x012F19E8, under the one linked-build
// spelling.  BfmeLog1051 above is this TU's view of the same object.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

static inline BfmeLog1051 *bfmeLog1051View(void)
{
	return (BfmeLog1051 *)g_rva012F19E8WindowManager;
}


class BfmeA1051
{
public:
	void bfmeGo1051A(void);

	char m_bfmePad[0x250];
	int m_bfmeId;
	char m_bfmePad2[4];
	int m_bfmeState;
};

void BfmeA1051::bfmeGo1051A(void)
{
	m_bfmeState = 4;
	bfmeLog1051View()->bfmeLog1051(m_bfmeId, "assignOpen", 1, "advanced", 0, 0, 0, 0);
}

struct BfmeC1051
{
	char m_bfmePad[0xc];
	int m_bfme0c;
	int m_bfme10;
};

struct BfmeS1051
{
	char m_bfmePad[0x3c];
	int m_bfme3c;
};

// Retail's GameLogic singleton; only GameLogic.cpp defines it.  BfmeS1051
// above is this TU's view of the layout it reads.
class GameLogic;
extern GameLogic *TheGameLogic;
int bfmeCount1051(int a, int b, char *f, int n);

class BfmeB1051
{
public:
	void bfmeGo1051B(void);

	char m_bfmePad[4];
	BfmeC1051 *m_bfmeC;
	char m_bfmePad2[0x18];
	int m_bfme20;
	int m_bfme24;
};

void BfmeB1051::bfmeGo1051B(void)
{
	BfmeC1051 *c = m_bfmeC;
	int n = bfmeCount1051(c->m_bfme0c, c->m_bfme10, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\OCLUpdate.cpp", 0x6a);
	int base = reinterpret_cast<BfmeS1051 *>(TheGameLogic)->m_bfme3c;

	m_bfme24 = base;
	m_bfme20 = base + n;
}

class BfmeSub1051
{
public:
	void bfmeSend1051(int a, int b, int c, int d, int e, int f);
};

class BfmeD1051
{
public:
	void bfmeGo1051D(int a, int b, int c, int d, int e);

	char m_bfmePad[0x60];
	BfmeSub1051 m_bfmeSub;
};

void BfmeD1051::bfmeGo1051D(int a, int b, int c, int d, int e)
{
	m_bfmeSub.bfmeSend1051(a, b, c, d, e, 0);
}

struct BfmeSubN1051
{
	char m_bfmePad[4];
};

struct BfmeN1051
{
	int m_bfmeFirst;
	BfmeSubN1051 m_bfmeSub;
};

void *bfmeAlloc1051(int n);
void bfmeInit1051(BfmeSubN1051 *s, int a);

void * __stdcall bfmeGo1051G(int a)
{
	BfmeN1051 *n = (BfmeN1051 *)bfmeAlloc1051(0x2c);

	n->m_bfmeFirst = 0;
	bfmeInit1051(&n->m_bfmeSub, a);
	return n;
}
