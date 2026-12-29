// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeBaseENE@BfmeThingENE@@QAEPAUBfmeSubENE@@XZ=?j_0002cc8c@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallENA@BfmeThingENA@@QAEXPAX@Z=?j_0004606f@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallENC@BfmeSubENC@@QAEXPAX@Z=?j_00016414@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallENG@BfmeGlobENG@@QAEXXZ=?j_0000e0b6@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallENJ@@YAXPAX0@Z=?j_00004c37@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCmpENF@BfmeSubENF@@QAEHPBD@Z=?compareNoCase@?$StringBase@D@@QBEHPBD@Z")
#pragma comment(linker, "/alternatename:?bfmeJoinENLa@@YAPAXPAX0@Z=?j_00023254@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeJoinENLb@@YAPAXPAX0@Z=?j_0003f7ce@@YAXXZ")
struct BfmeThingENA
{
	void bfmeGoENA(void *a, void *b);
	void bfmeCallENA(void *b);
	unsigned char m_bfmeHead[4];
	void *m_bfmeP;
};

void BfmeThingENA::bfmeGoENA(void *a, void *b)
{
	m_bfmeP = a;
	bfmeCallENA(b);
}

class BfmeSubENC
{
public:
	void bfmeCallENC(void *a);
};

struct BfmeThingENC
{
	BfmeThingENC *bfmeGoENC(void *a);
	BfmeSubENC *m_bfmeP;
};

BfmeThingENC *BfmeThingENC::bfmeGoENC(void *a)
{
	m_bfmeP->bfmeCallENC(a);
	return this;
}

struct BfmeSubENE
{
	unsigned char m_bfmeHead[8];
	void *m_bfmeP;
	unsigned char m_bfmePad[0xc];
	int m_bfmeK;
};

struct BfmeThingENE
{
	BfmeSubENE *bfmeGoENE(void *a);
	BfmeSubENE *bfmeBaseENE();
};

BfmeSubENE *BfmeThingENE::bfmeGoENE(void *a)
{
	BfmeSubENE *s = bfmeBaseENE();
	s->m_bfmeP = a;
	s->m_bfmeK = 6;
	return s;
}

static const char bfmeStrENF[] = "NoSound";

class BfmeSubENF
{
public:
	int bfmeCmpENF(const char *s);
};

struct BfmeThingENF
{
	bool bfmeGoENF();
	unsigned char m_bfmeHead[0x14];
	BfmeSubENF m_bfmeSub;
};

bool BfmeThingENF::bfmeGoENF()
{
	return m_bfmeSub.bfmeCmpENF((const char *)bfmeStrENF) == 0;
}

class BfmeGlobENG
{
public:
	void bfmeCallENG();
};

// Retail spells the singleton at 0x012F076C TheScriptEngine; this view type
// keeps the one call this TU makes, so the global is declared under its real
// name and the view is cast at the use.
class ScriptEngine;
extern ScriptEngine *TheScriptEngine;

struct BfmeThingENG
{
	void bfmeGoENG(void *unused);
	unsigned char m_bfmeHead[0x30];
	char m_bfmeFlag;
};

void BfmeThingENG::bfmeGoENG(void *unused)
{
	m_bfmeFlag = 1;
	((BfmeGlobENG *)TheScriptEngine)->bfmeCallENG();
}

extern "C" void __identifier("?dump@Rva0013C720Owner@@QAE_NPBD@Z")() throw(...);

struct BfmeHolderENI
{
	__forceinline void bfmeCallENI(void *x)
	{
		union { void (*symbol)(); void (BfmeHolderENI::*member)(void *); } call;
		call.symbol = &__identifier("?dump@Rva0013C720Owner@@QAE_NPBD@Z");
		(this->*call.member)(x);
	}
};

bool __stdcall bfmeGoENI(void *a)
{
	((BfmeHolderENI *)&a)->bfmeCallENI(a);
	return true;
}

void __cdecl bfmeCallENJ(void *p, void *a);

struct BfmeThingENJ
{
	void bfmeGoENJ(void *a);
	unsigned char m_bfmeHead[8];
	void *m_bfmeP;
};

void BfmeThingENJ::bfmeGoENJ(void *a)
{
	bfmeCallENJ(m_bfmeP, a);
}

struct BfmeSubENK
{
	unsigned char m_bfmeHead[0x11];
	char m_bfmeC;
};

extern "C" void __identifier("?winGetUserData@GameWindow@@QAEPAXXZ")() throw(...);
class BfmeObjENK
{
public:
	__forceinline BfmeSubENK *bfmeGetENK()
	{
		union { void (*symbol)(); BfmeSubENK * (BfmeObjENK::*member)(); } call;
		call.symbol = &__identifier("?winGetUserData@GameWindow@@QAEPAXXZ");
		return (this->*call.member)();
	}
};

void bfmeGoENK(BfmeObjENK *o, char v)
{
	if (o)
	{
		BfmeSubENK *s = o->bfmeGetENK();
		s->m_bfmeC = v;
	}
}

void *__cdecl bfmeJoinENLa(void *a, void *b);
void *__cdecl bfmeJoinENLb(void *a, void *b);

struct BfmeThingENLa
{
	BfmeThingENLa *bfmeGoENLa(BfmeThingENLa *o);
	unsigned char m_bfmeHead[4];
	void *m_bfmeP;
};

BfmeThingENLa *BfmeThingENLa::bfmeGoENLa(BfmeThingENLa *o)
{
	void *ov = o->m_bfmeP;
	m_bfmeP = bfmeJoinENLa(m_bfmeP, ov);
	return this;
}

struct BfmeThingENLb
{
	BfmeThingENLb *bfmeGoENLb(BfmeThingENLb *o);
	unsigned char m_bfmeHead[4];
	void *m_bfmeP;
};

BfmeThingENLb *BfmeThingENLb::bfmeGoENLb(BfmeThingENLb *o)
{
	void *ov = o->m_bfmeP;
	m_bfmeP = bfmeJoinENLb(m_bfmeP, ov);
	return this;
}

struct BfmeItemENM
{
	virtual void bfmeV0();
	virtual void bfmeVirt1ENM();
	unsigned int m_bfmeFlags;
};

struct BfmeThingENM
{
	void bfmeGoENMa();
	void bfmeGoENMb();
	int m_bfmeN;
	unsigned char m_bfmePad[4];
	BfmeItemENM **m_bfmeArr;
};

void BfmeThingENM::bfmeGoENMa()
{
	BfmeItemENM *it = m_bfmeArr[m_bfmeN - 1];
	unsigned char b = (unsigned char)(it->m_bfmeFlags >> 30);
	if ((b & 1) == 0)
		it->bfmeVirt1ENM();
	--m_bfmeN;
}

void BfmeThingENM::bfmeGoENMb()
{
	BfmeItemENM *it = m_bfmeArr[m_bfmeN - 1];
	unsigned char b = (unsigned char)(it->m_bfmeFlags >> 30);
	if ((b & 1) == 0)
		it->bfmeVirt1ENM();
	--m_bfmeN;
}
