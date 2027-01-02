// Lua callback: ObjectHideSubObjectPermanently
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

struct lua_State;

extern "C" int lua_gettop(lua_State *state);
extern "C" int lua_type(lua_State *state, int index);
extern "C" const char *lua_tostring(lua_State *state, int index);

extern "C" unsigned Rva00990030Lookup(lua_State *range, int index);
extern "C" unsigned Rva00990210Lookup(lua_State *range, int index);

#include "ascii_string.h"

// Retail 0x391C6 is an incremental-link thunk to FUN_008135c0; the call names
// that body.
extern "C" void __identifier("?invoke@S4Sink004135C0@@QAEXABVAsciiString@@HHHH@Z")() throw(...);

class S4Sink004135C0
{
};



class Object
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual S4Sink004135C0 *getDrawable();
};

class GameLogic
{
public:
	Object *findObjectByID(int value);
};

extern GameLogic *TheGameLogic;

class LuaScriptEngine
{
	static int ObjectHideSubObjectPermanently(lua_State *state);
};

int LuaScriptEngine::ObjectHideSubObjectPermanently(lua_State *state)
{
	unsigned objectID;
	Object *object;
	if (lua_gettop(state) != 3
		|| ((objectID = Rva00990030Lookup(state, 1)) == 0
			&& lua_type(state, 1) != 1)
		|| (object = TheGameLogic->findObjectByID((int)objectID)) == 0)
		return 0;

	{
		AsciiString name(lua_tostring(state, 2));
		typedef void (S4Sink004135C0::*Invoke)(const AsciiString &, bool, int, int, int);
		union { void (*fn)(); Invoke call; } u = { __identifier("?invoke@S4Sink004135C0@@QAEXABVAsciiString@@HHHH@Z") };
		(object->getDrawable()->*u.call)(
			name, Rva00990210Lookup(state, 3) == 0, 1, 0, 0);
	}
	return 0;
}
