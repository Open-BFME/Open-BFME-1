// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCmpRE@BfmeOtherRE@@QAEDHH@Z=?load@Rva007E8F20Country@@QAE_NPAVRva007E8810Message@@H@Z")
#pragma comment(linker, "/alternatename:?bfmeFillRD@BfmeSubRD@@QAEXPAPAX@Z=?j_0003ba61@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeFreeRC@@YAXPAX@Z=??_V@YAXPAX@Z")
#pragma comment(linker, "/alternatename:?bfmeOneRB@@YAXHPAUBfmeObjRB@@@Z=?j_0003f427@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoRB@@YAXHH@Z=?j_0003fd82@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoRF@@YAPAXPAX0@Z=_Rva007EE720")
// Open-BFME5 conversions.

struct BfmeObjRB
{
	int m_bfmeOn;
};

extern BfmeObjRB *g_bfmeGlobRB;
void bfmeOneRB(int f, BfmeObjRB *p);
void bfmeTwoRB(int k, int f);

void bfmeGoRB(void)
{
	BfmeObjRB *p = g_bfmeGlobRB;
	if (p && p->m_bfmeOn) {
		bfmeOneRB(0, p);
		bfmeTwoRB(0xb, 0);
	}
}

void bfmeFreeRC(void *p);

class BfmeThingRC
{
public:
	void bfmeGoRC();
	char m_bfmePad[0x24];
	void *m_bfmeP;
	int m_bfmeN;
};

void BfmeThingRC::bfmeGoRC()
{
	void *p = m_bfmeP;
	if (p) {
		bfmeFreeRC(p);
		m_bfmeP = 0;
		m_bfmeN = 0;
	}
}

class BfmeSubRD
{
public:
	void bfmeFillRD(void **out);
};

class BfmeThingRD
{
public:
	void **bfmeGoRD(void **out);
	char m_bfmePad[0x18];
	BfmeSubRD *m_bfmeSub;
};

void **BfmeThingRD::bfmeGoRD(void **out)
{
	volatile int tmp = 0;
	BfmeSubRD *s = m_bfmeSub;
	if (!s) {
		*out = 0;
		return out;
	}
	s->bfmeFillRD(out);
	return out;
}

class BfmeOtherRE
{
public:
	char bfmeCmpRE(int a, int b);
};

class BfmeThingRE
{
public:
	char bfmeGoRE(BfmeOtherRE *o);
	int m_bfmeA;
	int m_bfmeB;
};

char BfmeThingRE::bfmeGoRE(BfmeOtherRE *o)
{
	if (!o->bfmeCmpRE(m_bfmeA, m_bfmeB))
		return 0;
	++m_bfmeB;
	return 1;
}

char *Rva007EBCA0(const char *record, const char *tag);
void *bfmeTwoRF(void *r, void *b);

class BfmeThingRF
{
public:
	void *bfmeGoRF(void *a, void *b);
	char m_bfmePad[0x10];
	void *m_bfmeT;
};

void *BfmeThingRF::bfmeGoRF(void *a, void *b)
{
	char *r = Rva007EBCA0((const char *)m_bfmeT, (const char *)a);
	if (!r)
		return b;
	return bfmeTwoRF(r, b);
}

