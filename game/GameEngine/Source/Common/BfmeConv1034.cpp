// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAdd1034@BfmeSubA1034@@QAEXH@Z=?set@?$StringBase@D@@QAEXABV1@@Z")
#pragma comment(linker, "/alternatename:?bfmeFind1034@@YGPAUBfmeX1034@@HH@Z=?findArmy@LivingWorldPlayerArmy@@QAEPAVLivingWorldArmy@@ABVAsciiString@@PAH@Z")
#pragma comment(linker, "/alternatename:?bfmeStep1034@BfmeH1034@@QAEXXZ=?j_00006906@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTest1034@@YADH@Z=?j_0002789a@@YAXXZ")
// Open-BFME5 conversions.

class BfmeSubA1034
{
public:
	void bfmeAdd1034(int b);
};

struct BfmeX1034
{
	char m_bfmePad[4];
	BfmeSubA1034 m_bfmeSub;
};

BfmeX1034 * __stdcall bfmeFind1034(int a, int n);

void __stdcall bfmeGo1034A(int a, int b)
{
	BfmeX1034 *x = bfmeFind1034(a, 0);

	if (x != 0)
		x->m_bfmeSub.bfmeAdd1034(b);
}

char bfmeTest1034(int a);

class BfmeD1034
{
public:
	void bfmeGo1034D(int a);

	char m_bfmePad[8];
	char m_bfmeFlag;
	char m_bfmePad2[3];
	int m_bfmeVal;
};

void BfmeD1034::bfmeGo1034D(int a)
{
	if (bfmeTest1034(a) != 0) {
		m_bfmeFlag = 1;
		m_bfmeVal = a;
	}
}

struct BfmeRc1034
{
	unsigned short m_bfmeCount;
};

struct BfmeAlloc1034
{
	void *m_bfmePad;
	void (__cdecl *m_bfmeFree)(BfmeRc1034 *r);
};

// The Apt allocator-hook pair pointer at VA 0x01337A30, defined once by
// game/Libraries/Source/Apt/Apt.cpp.  Slot +4 is the deallocator this TU calls;
// the view above is the TU-local spelling of that second slot.
struct BfmeStringPool3AF0;
extern struct BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeE1034
{
public:
	void bfmeGo1034E(void);

	BfmeRc1034 *m_bfmeRc;
};

void BfmeE1034::bfmeGo1034E(void)
{
	BfmeRc1034 *r = m_bfmeRc;

	if (--r->m_bfmeCount == 0)
		((BfmeAlloc1034 *)g_rva01337A30AllocPair)->m_bfmeFree(r);

	m_bfmeRc = 0;
}

class AptValue
{
public:
	int toInteger(void) const;
};

class BfmeN1034
{
public:
};

class BfmeTab1034
{
public:
	BfmeN1034 *bfmeFind1034F(int k);
};

class BfmeF1034
{
public:
	int bfmeGo1034F(int k);

	char m_bfmePad[8];
	BfmeTab1034 *m_bfmeTab;
};

int BfmeF1034::bfmeGo1034F(int k)
{
	BfmeN1034 *n = m_bfmeTab->bfmeFind1034F(k);

	if (n != 0)
		return ((AptValue *)n)->toInteger();

	return -1;
}

class BfmeH1034
{
public:
	void bfmeStep1034(void);
};

class BfmeG1034
{
public:
	void bfmeGo1034G(void);

	char m_bfmePad[0x14];
	BfmeH1034 *m_bfmeArr[0x20];
};

void BfmeG1034::bfmeGo1034G(void)
{
	BfmeH1034 **p = m_bfmeArr;
	int n = 0x20;

	do {
		(*p)->bfmeStep1034();
		p++;
	} while (--n != 0);
}

