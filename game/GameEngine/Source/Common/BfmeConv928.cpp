// Open-BFME5 conversions.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <list>

extern char g_bfme928Handler[];
// Retail 0x0044975B is the ILT thunk ?j_0004975b@@YAXXZ (body 0x0078FA30);
// nothing defines this local spelling of the callback address.
#pragma comment(linker, "/alternatename:?g_bfme928Handler@@3PADA=?j_0004975b@@YAXXZ")

struct BfmeObj928A
{
	int m_bfmePad;
	unsigned int m_bfmeBits;
	char m_bfmePad2[0x10];
	char *m_bfmeFn;
};

void __stdcall bfmeTail928A(BfmeObj928A *a);
// The call target is ILT 0x00016AA4; nothing defines this local spelling.
#pragma comment(linker, "/alternatename:?bfmeTail928A@@YGXPAUBfmeObj928A@@@Z=?j_00016aa4@@YAXXZ")

void __stdcall bfmeGo928A(BfmeObj928A *a)
{
	a->m_bfmeBits |= 0x80;
	a->m_bfmeFn = g_bfme928Handler;
	*(BfmeObj928A *volatile *)&a = a;
	bfmeTail928A(a);
}

class BfmeSub928B
{
public:
	virtual void bfmeSlot928B00();
	virtual void bfmeSlot928B01();
	virtual void bfmeSlot928B02();
	virtual void bfmeVirt928B(void *a);
};

class BfmeThing928B
{
public:
	void bfmeGo928B(void *a);
	char m_bfmePad[0x74];
	BfmeSub928B *m_bfmeSub;
};

void BfmeThing928B::bfmeGo928B(void *a)
{
	if (!m_bfmeSub)
		return;
	if (!a)
		return;
	m_bfmeSub->bfmeVirt928B(a);
}

struct BfmeArg928C
{
	void *m_bfmeP;
};

class BfmeSub928C
{
public:
	void bfmeTail928C(void *p);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002b526@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTail928C@BfmeSub928C@@QAEXPAX@Z=?j_0002b526@@YAXXZ")
};

class BfmeThing928C
{
public:
	void bfmeGo928C(BfmeArg928C *a);
	char m_bfmePad[0x1c0];
	BfmeSub928C *m_bfmeSub;
};

void BfmeThing928C::bfmeGo928C(BfmeArg928C *a)
{
	void *p = a->m_bfmeP;
	if (!p)
		return;
	BfmeSub928C *s = m_bfmeSub;
	if (!s)
		return;
	s->bfmeTail928C(p);
}

class Rva00894D80Accessor
{
public:
	static unsigned int increment(unsigned int *value);
};

class BfmeThing928D
{
public:
	BfmeThing928D *bfmeGo928D(void **src);
	void *m_bfmeP;
};

BfmeThing928D *BfmeThing928D::bfmeGo928D(void **src)
{
	void *p = *src;
	m_bfmeP = p;
	if (p)
		Rva00894D80Accessor::increment((unsigned int *)p);
	return this;
}

class BfmeThing928E;
void bfmeCall928E(BfmeThing928E *t, void *a, void *b, void *c);
// The call target is ILT 0x00028033 (body 0x004BEBD0, GadgetTextEntryInput);
// nothing defines this local spelling.
#pragma comment(linker, "/alternatename:?bfmeCall928E@@YAXPAVBfmeThing928E@@PAX11@Z=?j_00028033@@YAXXZ")

class BfmeThing928E
{
public:
	void bfmeGo928E(void *a, void *b, void *c);
};

void BfmeThing928E::bfmeGo928E(void *a, void *b, void *c)
{
	bfmeCall928E(this, a, b, c);
}

class BfmeSub928F
{
public:
	void bfmeTail928F();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00007ea5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTail928F@BfmeSub928F@@QAEXXZ=?freeAllTextures@W3DShadowTextureManager@@QAEXXZ")
};

struct Rva007B4CD0Entry
{
	char m_pad00[0x34];
	int m_type;
	char m_pad38[0x9c];
	Rva007B4CD0Entry *m_next;
};

class Shadow
{
public:
	virtual void slot00(int);
	virtual void slot04(int);
	virtual void release();
	void setOpacityFade(int, int, int, int, int, int, int, int);
};

class BfmeThing928F
{
public:
	void bfmeGo928F();
	void bfmeOne928F();
	void bfmeTwo928F();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001c9a9@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTwo928F@BfmeThing928F@@QAEXXZ=?releaseLists@Rva007AEB10Owner@@QAEXXZ")

	void *m_pad00;
	Rva007B4CD0Entry *m_list04;
	Rva007B4CD0Entry *m_list08;
	char m_bfmePad[0x240];
	BfmeSub928F *m_bfmeSub;
};

void BfmeThing928F::bfmeGo928F()
{
	bfmeOne928F();
	bfmeTwo928F();
	m_bfmeSub->bfmeTail928F();
}

void BfmeThing928F::bfmeOne928F()
{
	_STL::list<Shadow *> pending;

	for (int list = 0; list <= 1; ++list)
	{
		Rva007B4CD0Entry *entry = list ? m_list04 : m_list08;
		while (entry)
		{
			if (entry->m_type == 0x400 || entry->m_type == 0x800)
				pending.push_back((Shadow *)entry);
			entry = entry->m_next;
		}
	}

	for (_STL::list<Shadow *>::iterator it = pending.begin();
		it != pending.end(); ++it)
	{
		(*it)->setOpacityFade(0, 0, 0, 0, 0, 0, 0, 0);
		(*it)->release();
	}
	pending.clear();
}

extern "C" __declspec(dllimport) void __stdcall SetErrorMode(void *h);
extern char g_bfme928Vft[];

class BfmeThing928G
{
public:
	void bfmeGo928G();
	void bfmeTail928G();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000495f8@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTail928G@BfmeThing928G@@QAEXXZ=?j_000495f8@@YAXXZ")
	char *m_bfmeVft;
	char m_bfmePad[0x58];
	void *m_bfmeH;
};

void BfmeThing928G::bfmeGo928G()
{
	void *h = m_bfmeH;
	m_bfmeVft = g_bfme928Vft;
	SetErrorMode(h);
	bfmeTail928G();
}
