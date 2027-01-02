struct BfmeRefDYE
{
	unsigned char m_bfmeHead[4];
	long m_bfmeRef;
};

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long *p);

// The base at +0 is copied by StringBase<char>'s copy constructor.
extern "C" void __identifier("??0?$StringBase@D@@AAE@ABV0@@Z")();

struct BfmeThingDYE
{
	BfmeThingDYE *bfmeGoDYE(BfmeThingDYE *o);
	unsigned char m_bfmeHead[4];
	BfmeRefDYE *m_bfmeP;
};

BfmeThingDYE *BfmeThingDYE::bfmeGoDYE(BfmeThingDYE *o)
{
	union
	{
		void (*m_function)();
		void (BfmeThingDYE::*m_method)(const BfmeThingDYE &);
	} copyBase = { __identifier("??0?$StringBase@D@@AAE@ABV0@@Z") };
	(this->*copyBase.m_method)(*o);
	BfmeRefDYE *p = o->m_bfmeP;
	m_bfmeP = p;
	if (p)
		InterlockedIncrement(&p->m_bfmeRef);
	return this;
}

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *a, const char *b);
extern "C" const unsigned char bfmeStrDYF[];

// Retail's singleton at 0x012F4C5C is EA's Mouse *TheMouse (defined once in
// GameEngine/Source/GameClient/Input/Mouse.cpp), so the extern must be spelled
// Mouse * to mangle to ?TheMouse@@3PAVMouse@@A.
class Mouse
{
public:
	void _bfme_setEngineVisibility(bool visible);
};

extern Mouse *TheMouse;

void bfmeGoDYF(const char *s)
{
	TheMouse->_bfme_setEngineVisibility(_strcmpi(s, (const char *)bfmeStrDYF) == 0);
}

extern "C" __declspec(dllimport) int __cdecl sscanf(const char *s, const char *fmt, void *out);

int bfmeGoDYG(void *s)
{
	if (!s)
		return -1;
	if (sscanf((const char *)s, "_level%d", &s) == 1)
		return (int)s;
	return -1;
}
