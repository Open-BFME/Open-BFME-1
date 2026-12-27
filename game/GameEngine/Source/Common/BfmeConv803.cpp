// cl: /O2 /GR- /EHsc- /Igame/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCallEBL@BfmeObjEBL@@QAEXPAX0@Z=?j_0000a803@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCmpEBMa@@YADPAX0@Z=?j_00013c78@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCmpEBMb@@YADPAX0@Z=?j_000397ac@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoEBK@BfmeObjEBK@@QAEXPAX0@Z=?bfmeGoCIB@BfmeThingCIB@@QAEXPAX0@Z")
// BfmeObjEBJ only ever receives the INI* receiver of INI::initFromINI, so the
// call below goes through the real header rather than a stand-in member whose
// name nothing defines.
#include "Common/INI/INI.h"

class BfmeObjEBJ;

extern "C" unsigned char bfmeStrEBJ[];

void __stdcall bfmeGoEBJ(BfmeObjEBJ *o, void *b)
{
	reinterpret_cast<INI *>(o)->initFromINI(b, (const FieldParse *)bfmeStrEBJ);
}

class BfmeObjEBK
{
public:
	void bfmeTwoEBK(void *x, void *b);
};

// Retail body at 0x007E8900 is BfmeThingRF::bfmeGoRF; declared here (no real
// header owns it) so this call spells its defining mangled name.
class BfmeThingRF
{
public:
	void *bfmeGoRF(void *key, void *fallback);
};

extern void *g_bfmeXEBK;

void __stdcall bfmeGoEBKa(BfmeObjEBK *o)
{
	reinterpret_cast<BfmeThingRF *>(o)->bfmeGoRF(g_bfmeXEBK, 0);
}

void __stdcall bfmeGoEBKb(BfmeObjEBK *o, void *b)
{
	o->bfmeTwoEBK(g_bfmeXEBK, b);
}

class BfmeObjEBL
{
public:
	void bfmeCallEBL(void *a, void *b);
	void *m_bfmeA;
	void *m_bfmeB;
};

extern "C" BfmeObjEBL __identifier("?Rva00EF1000Global@@3URva00EF1000Storage@@A");
#define g_bfmeObjEBL __identifier("?Rva00EF1000Global@@3URva00EF1000Storage@@A")

void bfmeGoEBL()
{
	g_bfmeObjEBL.bfmeCallEBL(g_bfmeObjEBL.m_bfmeA, g_bfmeObjEBL.m_bfmeB);
}

char bfmeCmpEBMa(void *a, void *b);
char bfmeCmpEBMb(void *a, void *b);

bool bfmeGoEBMa(void *a, void *b)
{
	return bfmeCmpEBMa(a, b) == 0;
}

bool bfmeGoEBMb(void *a, void *b)
{
	return bfmeCmpEBMb(a, b) == 0;
}

struct BfmeSubEBN
{
	unsigned char m_bfmeHead[0x20];
	char m_bfmeC;
	unsigned char m_bfmePad[3];
	void *m_bfmeP;
};

extern "C" void __identifier("?winGetUserData@GameWindow@@QAEPAXXZ")() throw(...);
class BfmeObjEBN
{
public:
	__forceinline BfmeSubEBN *bfmeGetEBN()
	{
		union { void (*symbol)(); BfmeSubEBN * (BfmeObjEBN::*member)(); } call;
		call.symbol = &__identifier("?winGetUserData@GameWindow@@QAEPAXXZ");
		return (this->*call.member)();
	}
};

void *bfmeGoEBNa(BfmeObjEBN *o)
{
	if (!o)
		return 0;
	BfmeSubEBN *s = o->bfmeGetEBN();
	if (!s)
		return 0;
	return s->m_bfmeP;
}

char bfmeGoEBNb(BfmeObjEBN *o)
{
	if (!o)
		return 0;
	BfmeSubEBN *s = o->bfmeGetEBN();
	if (!s)
		return 0;
	return s->m_bfmeC;
}
