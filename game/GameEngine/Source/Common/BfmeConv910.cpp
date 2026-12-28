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
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
// retail 0x01136238: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern char g_bfmeVftVDW[76];
extern "C" void * __identifier("?g_bfmeVftVDW@@3PADA")[19] =
{
	(void *)__identifier("?Rva0089A490Noop@@YAXXZ"),
	(void *)__identifier("?Rva0089A4A0Noop@@YAXXZ"),
	(void *)__identifier("?invoke@Rva00891810Object@@QAEXXZ"),
	(void *)__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ"),
	(void *)__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z"),
	(void *)__identifier("?value@Rva00899480True@@QBE_NXZ"),
	(void *)__identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ"),
	(void *)__identifier("?getBit8@Rva008993E0Owner@@QAEHXZ"),
	(void *)__identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z"),
	(void *)__identifier("?value@Rva008994A0True@@QBE_NXZ"),
	(void *)__identifier("?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z"),
	(void *)__identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z"),
	(void *)__identifier("?apply@Rva008918A0@@QAEXXZ"),
	(void *)__identifier("??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z"),
	(void *)__identifier("?Rva008918B0Noop@@YAXXZ"),
	(void *)__identifier("?process@Rva00899460Object@@QAEXXZ"),
	(void *)__identifier("?notify@Q4Base00D35D68@@QAEXHH@Z"),
	(void *)__identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z"),
	(void *)__identifier("?contains@Rva008994D0@@QAE_NPAI@Z")
};
