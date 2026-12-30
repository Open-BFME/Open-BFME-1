// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAllocUNB@@YAPAXI@Z=??2Gen007F0130@@SAPAXI@Z")
#pragma comment(linker, "/alternatename:?bfmeBaseUNC@BfmeThingUNC@@QAEXXZ=?bfmeReset@Gen_00808B80@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeFreeArrayUND@@YAXPAX@Z=??_V@YAXPAX@Z")
#pragma comment(linker, "/alternatename:?bfmeFreeRecUNA@@YAXPAX@Z=?Rva00806580@@YAXPAURva00806580Record@@@Z")
#pragma comment(linker, "/alternatename:?bfmeFreeUNA@@YAXPAXH@Z=??3Gen007F0170@@SAXPAX@Z")
#pragma comment(linker, "/alternatename:?bfmeNextIdUNC@@YAHXZ=_Rva0080E440")
#pragma comment(linker, "/alternatename:?bfmeSetUND@BfmeStrUND@@QAEXPBD@Z=?set@?$StringBase@D@@QAEXABV1@@Z")
// Open-BFME5 conversions.

extern void *g_bfmeVftUNB[];
extern void *g_bfmeVftBUNA[];

void bfmeFreeRecUNA(void *p);
void bfmeFreeUNA(void *p, int n);

class BfmeThingUNA
{
public:
	void *bfmeDelUNA(unsigned char flags);
	void *m_bfmeVft;
	int m_bfme04;
	void *m_bfmeRec;
};

void *BfmeThingUNA::bfmeDelUNA(unsigned char flags)
{
	m_bfmeVft = g_bfmeVftUNB;
	bfmeFreeRecUNA(m_bfmeRec);
	m_bfmeRec = 0;
	m_bfme04 = 0;
	m_bfmeVft = g_bfmeVftBUNA;
	if (flags & 1)
		bfmeFreeUNA(this, 0x14);
	return this;
}

extern void *g_bfmeVftUNB[];

void *bfmeAllocUNB(unsigned n);

// 0x008064A0 IS THE RECORD CREATE of the DirtySock record module
// (game/Libraries/Source/DirtySock/Y2Rva00806580Module.cpp), which defines it
// taking no argument; retail's caller here pushes 0x1000 and cleans it with the
// `add esp, 4` at +0x24, so the argument is dead weight at the call site.  It is
// declared here with its defining signature and called through a one-argument
// view of its own type, which is what keeps the push and the `add esp, 4` in
// retail's bytes while the call still names the real symbol.
struct Rva00806580Record;
Rva00806580Record *Rva008064A0(void);
typedef Rva00806580Record *( *Rva008064A0WithArg )( int );

class BfmeThingUNB
{
public:
	void *m_bfmeVft;
	int m_bfme04;
	void *m_bfmeRec;
	int m_bfme0c;
	char m_bfme10;
};

BfmeThingUNB *bfmeNewUNB(void)
{
	BfmeThingUNB *p = (BfmeThingUNB *)bfmeAllocUNB(0x14);
	if (p) {
		p->m_bfmeVft = g_bfmeVftUNB;
		p->m_bfmeRec = ( ( Rva008064A0WithArg )Rva008064A0 )( 0x1000 );
		p->m_bfme04 = 0;
		p->m_bfme0c = 0;
		p->m_bfme10 = 0;
		return p;
	}
	return 0;
}

extern void *g_bfmeVftUNC[];

class BfmeThingUNC;

class BfmeSinkUNC
{
public:
	virtual void bfmeV0UNC() = 0;
	virtual void bfmeRegisterUNC(BfmeThingUNC *p) = 0;
};

struct BfmeMidUNC
{
	char m_bfmePad[0x2a0];
	BfmeSinkUNC *m_bfmeSink;
};

struct BfmeOwnerUNC
{
	char m_bfmePad[0xc];
	BfmeMidUNC *m_bfmeMid;
};

int bfmeNextIdUNC(void);

class BfmeThingUNC
{
public:
	BfmeThingUNC(int a, BfmeOwnerUNC *o);
	void bfmeBaseUNC();
	void *m_bfmeVft;
	int m_bfmeA;
	BfmeOwnerUNC *m_bfmeOwner;
	int m_bfmeId;
	BfmeSinkUNC *m_bfmeSink;
};

BfmeThingUNC::BfmeThingUNC(int a, BfmeOwnerUNC *o)
{
	m_bfmeVft = g_bfmeVftUNC;
	bfmeBaseUNC();
	m_bfmeOwner = o;
	m_bfmeA = a;
	m_bfmeId = bfmeNextIdUNC();
	m_bfmeSink = o->m_bfmeMid->m_bfmeSink;
	m_bfmeSink->bfmeRegisterUNC(this);
}

extern "C" char __identifier("?TheEmptyString@AsciiString@@2V1@A")[];
#define g_bfmeEmptyUND __identifier("?TheEmptyString@AsciiString@@2V1@A")

class BfmeStrUND
{
public:
	void bfmeSetUND(const char *s);
	char m_bfmePad[4];
};

void bfmeFreeArrayUND(void *p);

class BfmeThingUND
{
public:
	void bfmeClearUND();
	char m_bfmePad[0xc];
	BfmeStrUND m_bfmeStr[6];
	char m_bfmePad2[0x30];
	void *m_bfmeBuf;
	int m_bfme58;
	char m_bfmePad3[8];
	char m_bfme64;
};

void BfmeThingUND::bfmeClearUND()
{
	if (m_bfmeBuf) {
		bfmeFreeArrayUND(m_bfmeBuf);
		m_bfmeBuf = 0;
	}
	m_bfme58 = 0;
	m_bfme64 = 0;
	for (int i = 0; i < 6; ++i)
		m_bfmeStr[i].bfmeSetUND(g_bfmeEmptyUND);
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0112BBE8, read from the retail image.
extern "C" void __identifier("?bfmeDelUNA@BfmeThingUNA@@QAEPAXE@Z")();
extern "C" void __identifier("?setField04@Rva007FA6B0Owner@@QAEXPAX@Z")();
extern "C" void __identifier("?rva007FA790@Rva007FA6C0@@QAEHI@Z")();
extern "C" void __identifier("?bfmeGoVFA@BfmeThingVFA@@QAEHPAUBfmeRecVFA@@@Z")();
extern "C" void __identifier("?openHost@Rva007FA6C0@@QAEHPAURva007FA6C0Arg@@E@Z")();
extern "C" void __identifier("?bfmeGoTMB@BfmeThingTMB@@QAEXXZ")();
extern "C" void * const __identifier("?g_bfmeVftUNB@@3PAPAXA")[6] =
{
	(void *)&__identifier("?bfmeDelUNA@BfmeThingUNA@@QAEPAXE@Z"),
	(void *)&__identifier("?setField04@Rva007FA6B0Owner@@QAEXPAX@Z"),
	(void *)&__identifier("?rva007FA790@Rva007FA6C0@@QAEHI@Z"),
	(void *)&__identifier("?bfmeGoVFA@BfmeThingVFA@@QAEHPAUBfmeRecVFA@@@Z"),
	(void *)&__identifier("?openHost@Rva007FA6C0@@QAEHPAURva007FA6C0Arg@@E@Z"),
	(void *)&__identifier("?bfmeGoTMB@BfmeThingTMB@@QAEXXZ"),
};

// retail 0x0112B3B8, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_007f4880@@UAEPAXI@Z")();
extern "C" int __cdecl _purecall(void);
extern "C" void * const __identifier("?g_bfmeVftBUNA@@3PAPAXA")[4] =
{
	(void *)&__identifier("??_GGen_dtor_007f4880@@UAEPAXI@Z"),
	(void *)&_purecall,
	(void *)&_purecall,
	(void *)&_purecall,
};
