
extern void *g_activeObj12F0610;
extern "C" void __identifier("?Rva002E5090ScriptLogMessage@@YAXPBD@Z")(const char *message);
extern "C" void __identifier("?Rva002E51C0LuaErrorFrame@@YAXPAUlua_State@@PAUlua_Debug@@@Z")() throw(...);
static __forceinline void __cdecl bfmeNotify1_574(void *obj, void *param)
{
    typedef void (__cdecl *Function)(void *, void *);
    reinterpret_cast<Function>(&__identifier("?Rva002E51C0LuaErrorFrame@@YAXPAUlua_State@@PAUlua_Debug@@@Z"))(obj, param);
}
int __cdecl bfmeNotify2_574(void *obj, void *param);

void __cdecl bfmeHandleDeactivation574(void *obj, void *param)
{
	if (g_activeObj12F0610 == obj) {
		g_activeObj12F0610 = 0;
		__identifier("?Rva002E5090ScriptLogMessage@@YAXPBD@Z")("Step to ");
		bfmeNotify1_574(obj, param);
		bfmeNotify2_574(obj, param);
	}
}

extern const char g_bfmeEmptyAscii[];

struct BfmeStrHolder43D
{
	const char *m_raw;
	const char* str() const
	{
		return m_raw ? (const char*)((char*)m_raw + 8) : g_bfmeEmptyAscii;
	}
};

// 0x00996070 is lua_dobuffer (game/Libraries/Source/Lua/ldo.c, vendored lua-4.0.1).
// 0x0098FDE0 is lua_settop (game/Libraries/Source/Lua/lapi.c, vendored lua-4.0.1).
struct lua_State;
extern "C" int __cdecl lua_dobuffer(lua_State *state, const char *buff, unsigned int size, const char *name);
extern "C" void __cdecl lua_settop(lua_State *state, int index);

struct BfmeThing43D
{
	unsigned char pad[8];
	void *m_field8;
	void *m_fieldC;
	void doDispatch8(void *arg1, void *arg2, BfmeStrHolder43D *nameHolder);
	void doDispatchC(void *arg1, void *arg2, BfmeStrHolder43D *nameHolder);
};

void BfmeThing43D::doDispatch8(void *arg1, void *arg2, BfmeStrHolder43D *nameHolder)
{
	const char *str = nameHolder->str();
	lua_dobuffer((lua_State *)m_field8, (const char *)arg1, (unsigned int)arg2, str);
	lua_settop((lua_State *)m_field8, 0);
}

void BfmeThing43D::doDispatchC(void *arg1, void *arg2, BfmeStrHolder43D *nameHolder)
{
	const char *str = nameHolder->str();
	lua_dobuffer((lua_State *)m_fieldC, (const char *)arg1, (unsigned int)arg2, str);
	lua_settop((lua_State *)m_fieldC, 0);
}

extern const float g_rva01075350;

class BfmeBaseA97
{
public:
	virtual void v0();
	virtual bool vfn1(void *a, void *b);
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void vfn6(void *a, void *b_sub38);
	unsigned char pad[0x60 - 4];
	float m_f60;
	void handleMatch(void *a, void *b);
	void checkAndDispatch(void *a, void *b);
};

void BfmeBaseA97::checkAndDispatch(void *a, void *b)
{
	if (vfn1(a, b)) {
		handleMatch(a, b);
	}
	if (m_f60 > g_rva01075350) {
		vfn6(a, (char*)b + 0x38);
	}
}
