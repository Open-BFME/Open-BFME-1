// Open-BFME5 conversions.

__declspec(dllimport) void __cdecl bfmeFreeUEW(void *p, unsigned int n);

class BfmeThingUEW
{
public:
	void *bfmeGoUE(unsigned int flags);
	void bfmeDtorUEW();
};

void *BfmeThingUEW::bfmeGoUE(unsigned int flags)
{
	bfmeDtorUEW();
	if (flags & 1)
		bfmeFreeUEW(this, 0x12b4);
	return this;
}

extern "C" void __identifier("??1BfmeDropObjectA@@QAE@XZ")() throw(...);

class BfmeSubVBW
{
public:
	__forceinline void bfmeDtorVBW()
	{
		union { void (*symbol)(); void (BfmeSubVBW::*member)(); } call;
		call.symbol = &__identifier("??1BfmeDropObjectA@@QAE@XZ");
		(this->*call.member)();
	}
	int m_refCount;
};

class BfmeThingVBW
{
public:
	void bfmeGoVB();
	int m_bfmePad;
	BfmeSubVBW *m_bfmeP;
};

void BfmeThingVBW::bfmeGoVB()
{
	BfmeSubVBW *p = m_bfmeP;
	if (!p)
		return;
	if (--p->m_refCount != 0)
		return;
	BfmeSubVBW *s = m_bfmeP;
	if (s) {
		s->bfmeDtorVBW();
		bfmeFreeUEW(s, 0x18);
	}
}

__declspec(dllimport) void __cdecl bfmeFreeVCW(void *p);

class Gen_00893990
{
public:
	void bfmeCleanup();
};

class BfmeNodeVCW
{
public:
	int m_bfmePad;
	BfmeNodeVCW *m_next;
};

class BfmeThingVCW
{
public:
	void bfmeGoVC();
	BfmeNodeVCW *m_bfmeHead;
};

void BfmeThingVCW::bfmeGoVC()
{
	BfmeNodeVCW *n = m_bfmeHead;
	if (n) {
		BfmeNodeVCW *next = n->m_next;
		((Gen_00893990 *)n)->bfmeCleanup();
		bfmeFreeVCW(n);
		m_bfmeHead = next;
	}
}

extern char g_bfmeVftVDW[];

class BfmeThingVDW
{
public:
	BfmeThingVDW *bfmeGoVD();
	void bfmeBaseVDW(int a, int b);
	char *m_bfmeVft;
	unsigned int m_bfmeBits;
};

BfmeThingVDW *BfmeThingVDW::bfmeGoVD()
{
	bfmeBaseVDW(0x18, 8);
	m_bfmeBits = (m_bfmeBits & 0xffffc07f) | 0x0fff0040;
	m_bfmeVft = g_bfmeVftVDW;
	return this;
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("?Rva0089A490Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A4A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?slotAt08@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt0C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt14@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?slotAt18@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt1C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt20@AptObject@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?slotAt24@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z")() throw(...);
extern "C" void __identifier("?slotAt2C@AptValue@@UAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?slotAt30@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slotAt38@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt3C@AptObject@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z")() throw(...);
extern "C" void __identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")() throw(...);
// retail 0x01136238: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern char g_bfmeVftVDW[76];
extern "C" void * __identifier("?g_bfmeVftVDW@@3PADA")[19] =
{
	(void *)__identifier("?Rva0089A490Noop@@YAXXZ"),
	(void *)__identifier("?Rva0089A4A0Noop@@YAXXZ"),
	(void *)__identifier("?slotAt08@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt0C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt14@AptObject@@UAE_NXZ"),
	(void *)__identifier("?slotAt18@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt1C@AptObject@@UAEHXZ"),
	(void *)__identifier("?slotAt20@AptObject@@UAEXH@Z"),
	(void *)__identifier("?slotAt24@AptObject@@UAE_NXZ"),
	(void *)__identifier("?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z"),
	(void *)__identifier("?slotAt2C@AptValue@@UAE_NHHH@Z"),
	(void *)__identifier("?slotAt30@AptValue@@UAEXXZ"),
	(void *)__identifier("??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?slotAt38@AptValue@@UAEXXZ"),
	(void *)__identifier("?slotAt3C@AptObject@@UAEXXZ"),
	(void *)__identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z"),
	(void *)__identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z"),
	(void *)__identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")
};
