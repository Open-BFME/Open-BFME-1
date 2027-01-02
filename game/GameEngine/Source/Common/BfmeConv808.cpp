// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCallEFC@@YGXPAUBfmeAEFC@@M@Z=?j_0001536b@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeOneEFF@@YAPAXPAXH@Z=_lua_tostring")
#pragma comment(linker, "/alternatename:?bfmeTwoEFF@@YAXHPAX@Z=?j_0001327d@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoEFFb@@YAXHPAX@Z=?j_0001327d@@YAXXZ")
// ?bfmeClearEFG@BfmeThingEFG@@QAEXXZ is pinned at 0x0001D4B7 (symbols.csv), the 5-byte ILT that game/gen_small/thunks_013.cpp already defines as ?j_0001d4b7@@YAXXZ (matched gen-thunk, route 0x000D66F0 = 95 B Gen_hashraw_000d66f0); nothing defines the name. Bind the call there.
struct BfmeAEFC
{
	unsigned char m_bfmeHead[0x40];
	float m_bfmeF;
};

struct BfmeBEFC
{
	unsigned char m_bfmeHead[8];
	float m_bfmeF;
};

void __stdcall bfmeCallEFC(BfmeAEFC *a, float v);

void __stdcall bfmeGoEFCa(BfmeAEFC *a, BfmeBEFC *b)
{
	bfmeCallEFC(a, b->m_bfmeF - a->m_bfmeF);
}

struct BfmeBEFD
{
	unsigned char m_bfmeHead[0x40];
	float m_bfmeF;
};

void __stdcall bfmeGoEFCb(BfmeAEFC *a, BfmeBEFD *b)
{
	bfmeCallEFC(a, b->m_bfmeF - a->m_bfmeF);
}

extern "C" void __identifier("?friend_getFinalOverride@Overridable@@QAEPAV1@XZ")() throw(...);
struct BfmeNodeEFE
{
	__forceinline BfmeNodeEFE *bfmeUpdEFE()
	{
		union { void (*symbol)(); BfmeNodeEFE * (BfmeNodeEFE::*member)(); } call;
		call.symbol = &__identifier("?friend_getFinalOverride@Overridable@@QAEPAV1@XZ");
		return (this->*call.member)();
	}
	unsigned char m_bfmeHead[4];
	BfmeNodeEFE *m_bfmeQ;
	unsigned char m_bfmePad[0x18];
	int m_bfmeX;
};

struct BfmeThingEFE
{
	int bfmeGoEFE();
	unsigned char m_bfmeHead[4];
	BfmeNodeEFE *m_bfmeP;
	unsigned char m_bfmePad[0x18];
	int m_bfmeX;
};

int BfmeThingEFE::bfmeGoEFE()
{
	BfmeNodeEFE *p = m_bfmeP;
	if (p)
	{
		BfmeNodeEFE *q = p->m_bfmeQ;
		if (q)
			p = q->bfmeUpdEFE();
		return p->m_bfmeX;
	}
	return m_bfmeX;
}

void *__cdecl bfmeOneEFF(void *a, int n);
void __cdecl bfmeTwoEFF(int n, void *r);

struct lua_State;
class LuaScriptEngine
{
	static int CurDrawableHideModule(lua_State *state);
	static int CurDrawableShowModule(lua_State *state);
};

int LuaScriptEngine::CurDrawableHideModule(lua_State *a)
{
	bfmeTwoEFF(1, bfmeOneEFF(a, 1));
	return 0;
}

extern "C" void __identifier("?_M_copy_from@?$hashtable@URva000D6770Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva000D6770ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva000D6770Value@@@7@@_STL@@QAEXABV12@@Z")() throw(...);
extern "C" void __identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@@2@@_STL@@QAEXXZ")() throw(...);
class BfmeThingEFG
{
public:
	BfmeThingEFG *bfmeGoEFGa(BfmeThingEFG *o);
	BfmeThingEFG *bfmeGoEFGb(BfmeThingEFG *o);
	__forceinline void bfmeClearEFG()
	{
		union { void (*symbol)(); void (BfmeThingEFG::*member)(); } call;
		call.symbol = &__identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000d66f0_m4cd@@@_STL@@@2@@_STL@@QAEXXZ");
		(this->*call.member)();
	}
	__forceinline void bfmeCopyEFG(BfmeThingEFG *o)
	{
		union { void (*symbol)(); void (BfmeThingEFG::*member)(BfmeThingEFG *); } call;
		call.symbol = &__identifier("?_M_copy_from@?$hashtable@URva000D6770Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva000D6770ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva000D6770Value@@@7@@_STL@@QAEXABV12@@Z");
		(this->*call.member)(o);
	}
};

BfmeThingEFG *BfmeThingEFG::bfmeGoEFGa(BfmeThingEFG *o)
{
	if (o != this)
	{
		bfmeClearEFG();
		bfmeCopyEFG(o);
	}
	return this;
}

BfmeThingEFG *BfmeThingEFG::bfmeGoEFGb(BfmeThingEFG *o)
{
	if (o != this)
	{
		bfmeClearEFG();
		bfmeCopyEFG(o);
	}
	return this;
}

void __cdecl bfmeTwoEFFb(int n, void *r);

int LuaScriptEngine::CurDrawableShowModule(lua_State *a)
{
	bfmeTwoEFFb(0, bfmeOneEFF(a, 1));
	return 0;
}

struct BfmeNodeEFH
{
	__forceinline BfmeNodeEFH *bfmeUpdEFH()
	{
		union { void (*symbol)(); BfmeNodeEFH * (BfmeNodeEFH::*member)(); } call;
		call.symbol = &__identifier("?friend_getFinalOverride@Overridable@@QAEPAV1@XZ");
		return (this->*call.member)();
	}
	unsigned char m_bfmeHead[4];
	BfmeNodeEFH *m_bfmeQ;
	unsigned char m_bfmePad[0x10c];
	char m_bfmeC;
};

struct BfmeThingEFH
{
	char bfmeGoEFH();
	unsigned char m_bfmeHead[4];
	BfmeNodeEFH *m_bfmeP;
	unsigned char m_bfmePad[0x10c];
	char m_bfmeC;
};

char BfmeThingEFH::bfmeGoEFH()
{
	BfmeNodeEFH *p = m_bfmeP;
	if (p)
	{
		BfmeNodeEFH *q = p->m_bfmeQ;
		if (q)
			p = q->bfmeUpdEFH();
		return p->m_bfmeC;
	}
	return m_bfmeC;
}
