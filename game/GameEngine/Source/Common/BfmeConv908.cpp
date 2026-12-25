// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCmpRE@BfmeOtherRE@@QAEDHH@Z=?load@Rva007E8F20Country@@QAE_NPAVRva007E8810Message@@H@Z")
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

// Four-byte counted handle returned by value (Rva007849F0Handle.cpp).
class Rva007849F0Handle
{
public:
	Rva007849F0Handle() : m_target(0) {}
	Rva007849F0Handle(const Rva007849F0Handle &other);
	~Rva007849F0Handle();
	void *m_target;
};

class Rva007849F0
{
public:
	Rva007849F0Handle getHandle();
};

class BfmeThingRD
{
public:
	Rva007849F0Handle bfmeGoRD();
	char m_bfmePad[0x18];
	Rva007849F0 *m_bfmeSub;
};

Rva007849F0Handle BfmeThingRD::bfmeGoRD()
{
	Rva007849F0 *s = m_bfmeSub;
	if (!s)
		return Rva007849F0Handle();
	return s->getHandle();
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

