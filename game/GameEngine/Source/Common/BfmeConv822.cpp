
// Retail 0x012F0898 is EA's GameLogic *TheGameLogic, defined once in
// game/GameEngine/Source/GameLogic/System/GameLogic.cpp.  BfmeMgrF5F is a
// TU-local view of that object, reached here through the canonical global.
class GameLogic;
extern GameLogic *TheGameLogic;

class Object;

// ILT 0x000160D1 -> 0x001D6810
class ObjectCreationList
{
public:
	void createInternal(const Object *primary, const Object *secondary, unsigned int lifetimeFrames) const;
};

// ILT 0x00002A59 -> 0x001D67C0
class BfmeThingFB
{
public:
	void bfmeTellFB(void *a, void *b, void *c, void *d);
};

class BfmeMgrF5F
{
public:
	unsigned char pad[0x3c];
	unsigned int m_frame3C;
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
};

static inline BfmeMgrF5F *bfmeMgrF5F(void)
{
	return (BfmeMgrF5F *)TheGameLogic;
}

struct BfmeArgF5F
{
	unsigned char pad[8];
	int m_id;
};

struct BfmeThingF5F
{
	unsigned char pad[0x58];
	ObjectCreationList *m_sub58;
	void doDispatch(BfmeArgF5F *a, void *b);
};

void BfmeThingF5F::doDispatch(BfmeArgF5F *a, void *b)
{
	ObjectCreationList *target = m_sub58;
	if (target) {
		target->createInternal(TheGameLogic->findObjectByID(a->m_id), (const Object *)b, 0);
	}
}

struct BfmeThingF63
{
	unsigned char pad[0x58];
	BfmeThingFB *m_sub58;
	void doDispatch2(BfmeArgF5F *a, void *b);
};

void BfmeThingF63::doDispatch2(BfmeArgF5F *a, void *b)
{
	BfmeThingFB *target = m_sub58;
	if (target) {
		target->bfmeTellFB(TheGameLogic->findObjectByID(a->m_id), b, b, 0);
	}
}

// 0x00990410 is the matched row `_lua_pushnumber` from the vendored Lua 4.0.1
// (game/Libraries/Source/Lua/lapi.c) -- the C-linkage COFF spelling of
// lua_pushnumber, as already spelled by the sibling lua_ externs.
struct lua_State;
extern "C" void lua_pushnumber(lua_State *L, double n);

class LuaScriptEngine
{
	static int GetFrame(lua_State *state);
	static int CurDrawablePrevAnimFraction(lua_State *state);
	static int GetRandomNumber(lua_State *state);
};

int LuaScriptEngine::GetFrame(lua_State *arg)
{
	lua_pushnumber(arg, (double)bfmeMgrF5F()->m_frame3C);
	return 1;
}

extern const float g_rva01075350;

struct BfmeSub78_2B1
{
	unsigned char pad[0x10];
	float f10;
};

struct BfmeObj2B1
{
	unsigned char pad[0x78];
	BfmeSub78_2B1 *m_sub78;
};

// Retail 0x012F060C is ?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A (data_rows.csv,
// Common/RTS/Team_updateState.cpp); g_obj12F060C was only a pin.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;
#define g_obj12F060C ( *(BfmeObj2B1 **)&TheLuaScriptEngine )

int LuaScriptEngine::CurDrawablePrevAnimFraction(lua_State *arg)
{
	float val = g_rva01075350;
	if (g_obj12F060C->m_sub78)
		val = g_obj12F060C->m_sub78->f10;
	lua_pushnumber(arg, (double)val);
	return 1;
}

extern "C" void __identifier("?Rva0002CCA5GetGameLogicRandomValueRealThunk@@YAMMMPADH@Z")() throw(...);
static __forceinline double __cdecl bfmeRandom2B7(int a, float b, const char *file, int line)
{
    typedef double (__cdecl *Function)(int, float, const char *, int);
    return reinterpret_cast<Function>(&__identifier("?Rva0002CCA5GetGameLogicRandomValueRealThunk@@YAMMMPADH@Z"))(a, b, file, line);
}

int LuaScriptEngine::GetRandomNumber(lua_State *arg)
{
	double val = bfmeRandom2B7(0, 1.0f, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\LuaScriptEngine.cpp", 0x973);
	lua_pushnumber(arg, val);
	return 1;
}
