// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ze
// The Lua registration table at 0x002EC990 pairs this callback with ObjectSpy.

struct lua_State;

extern "C" unsigned Rva00990030Lookup(lua_State *, int);
extern "C" const char *lua_tostring(lua_State *, int);

#include "../../../Include/Common/NameKeyType.h"






class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

NameKeyType NAMEKEY(const char *name);

extern "C" void Rva002E5090ScriptLogMessage(const char *message);
int bfmeNotify2_574(void *state, void *parameter);
extern "C" int io_debug(lua_State *state);

struct BfmeArgED8
{
	unsigned char pad[0x74];
	void *val74;
};

struct BfmeThingED8
{
	void doProcess(BfmeArgED8 *arg, NameKeyType key1, NameKeyType key2);
};

class Object
{
	unsigned char m_prefix[0x204];

public:
	BfmeThingED8 *m_module204;
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
};

extern GameLogic *TheGameLogic;

class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;

struct BfmeCallJ63
{
	void *invoke(void *event);
// Nothing defines this name; symbols.csv pins it at 0x0000634D, the five-byte
// ILT ?j_0000634d@@YAXXZ (game/gen_small/thunks_002.cpp, matched gen-thunk) that
// retail's broadcast callbacks reach with the event pointer, so bind it there.
#pragma comment(linker, "/alternatename:?invoke@BfmeCallJ63@@QAEPAXPAX@Z=?rva002E4CA0@Rva002E4CA0@@QBEPAXH@Z")
// ?doProcess@BfmeThingED8@@QAEXPAUBfmeArgED8@@W4NameKeyType@@1@Z is pinned at 0x0026ED80 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv818.cpp already defines as the matched 22-byte body ?doProcess@BfmeThingED8@@QAEXPAUBfmeArgED8@@@Z (retail 0x0026ED80, 22 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?doProcess@BfmeThingED8@@QAEXPAUBfmeArgED8@@W4NameKeyType@@1@Z=?doProcess@BfmeThingED8@@QAEXPAUBfmeArgED8@@@Z")
};

struct Gen_002E3AB0
{
	int *bfmeFind(int key);
};

class LuaScriptEngine
{
	static int ObjectSpy(lua_State *state);
};

int LuaScriptEngine::ObjectSpy(lua_State *state)
{
	unsigned objectID = Rva00990030Lookup(state, 1);
	if (objectID == 0)
		goto debugMode;

	{
		Object *object = TheGameLogic->findObjectByID(objectID);
		if (object == 0)
			return 0;

		unsigned targetID = Rva00990030Lookup(state, 2);
		if (targetID == 0)
			goto debugMode;

		Object *target = TheGameLogic->findObjectByID(targetID);
		if (target == 0)
			return 0;

		const char *eventName = lua_tostring(state, 3);
		NameKeyType eventKey = TheNameKeyGenerator->nameToKey(eventName);
		if (reinterpret_cast<BfmeCallJ63 *>(TheLuaScriptEngine)->invoke(
				(void *)eventKey) == 0)
		{
			io_debug(state);
			return 0;
		}

		const char *spyName = lua_tostring(state, 4);
		NameKeyType spyKey = NAMEKEY(spyName);
		if (reinterpret_cast<Gen_002E3AB0 *>(TheLuaScriptEngine)->bfmeFind(spyKey) == 0)
		{
			io_debug(state);
			return 0;
		}

		if (target->m_module204 != 0)
		{
			target->m_module204->doProcess(
					reinterpret_cast<BfmeArgED8 *>(object), eventKey, spyKey);
		}

		return 0;
	}

debugMode:
	Rva002E5090ScriptLogMessage(
		"\nEntering LUA debug mode.  Type ? for help, 'cont' to exit debug mode\n");
	bfmeNotify2_574(state, 0);
	return 0;
}
