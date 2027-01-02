// cl: /DNDEBUG /DWIN32 /MD /O2 /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../Include/Common/ScalarTypes/Real.h"

struct lua_State;

extern "C" int lua_gettop(lua_State *state);
extern "C" double lua_tonumber(lua_State *state, int index);
extern "C" void lua_pushnumber(lua_State *state, double value);
extern "C" const char *lua_tostring(lua_State *state, int index);
extern "C" void lua_pushnil(lua_State *state);
extern "C" void lua_pushboolean(lua_State *state, int value);
extern "C" void lua_pushstring(lua_State *state, const char *value);

extern Real GetGameClientRandomValueReal(Real low, Real high, char *file, int line);

class LuaScriptEngine
{
	static int GetClientRandomNumberReal(lua_State *state);
	static int CurDrawablePrevAnimationState(lua_State *state);
	static int CurDrawablePrevAnimation(lua_State *state);
	static int CurDrawableObjectStatus(lua_State *state);
	static int CurDrawableIsCurrentTargetKindof(lua_State *state);
};

int LuaScriptEngine::GetClientRandomNumberReal(lua_State *state)
{
	if (lua_gettop(state) <= 1) {
		lua_pushnumber(state, 0.0);
	} else {
		Real low = (Real)lua_tonumber(state, 1);
		Real high = (Real)lua_tonumber(state, 2);
#line 1744 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\LuaScriptEngine.cpp"
		lua_pushnumber(state, GetGameClientRandomValueReal(low, high, __FILE__, __LINE__));
	}
	return 1;
}
#line 30

#include "../../../Include/Common/Enums/KindOfType.h"

template<int Bits> class BitFlags
{
public:
	static int getSingleBitFromName(const char *name);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	bool isKindOf(KindOfType kind) const;
};

class Object : public Thing {};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	Object *findObjectByID(int id);
};

extern GameLogic *TheGameLogic;

struct LuaTargetRecord
{
	char m_targetPad[0x2B4];
	int m_targetID;
};

struct LuaTargetOwner
{
	char m_targetPad[0xFC];
	LuaTargetRecord *m_target;
};

#include "ascii_string.h"

// Retail has this check expanded in the two callbacks below.
template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }

struct LuaDrawableLink
{
	AsciiString m_previousAnimationState;
	AsciiString m_transitionAnimationState;
	AsciiString m_previousAnimation;
	LuaTargetOwner *m_owner;
};

struct LuaDrawableState
{
	char m_drawablePad[0x78];
	LuaDrawableLink *m_drawable;
};

// Retail 0x012F060C is ?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A (data_rows.csv,
// Common/RTS/Team_updateState.cpp); g_obj12F060C was only a pin.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;
#define g_obj12F060C ( *(LuaDrawableState **)&TheLuaScriptEngine )

int LuaScriptEngine::CurDrawableIsCurrentTargetKindof(lua_State *state)
{
	LuaDrawableLink *drawable = g_obj12F060C->m_drawable;
	if (drawable != 0 && drawable->m_owner != 0 && drawable->m_owner->m_target != 0) {
		Object *target = TheGameLogic->findObjectByID(drawable->m_owner->m_target->m_targetID);
		if (target != 0 && lua_gettop(state) > 0) {
			int kind = BitFlags<181>::getSingleBitFromName(lua_tostring(state, 1));
			if (target->isKindOf((KindOfType)kind)) {
				lua_pushboolean(state, 1);
				return 1;
			}
		}
	} else {
		lua_pushnil(state);
	}

	lua_pushboolean(state, 0);
	return 1;
}

int LuaScriptEngine::CurDrawablePrevAnimationState(lua_State *state)
{
	AsciiString previousState;
	LuaDrawableLink *drawable = g_obj12F060C->m_drawable;
	if (drawable != 0) {
		previousState = drawable->m_previousAnimationState;
	}

	if (!previousState.isEmpty()) {
		lua_pushstring(state, previousState.str());
	} else {
		lua_pushnil(state);
	}
	return 1;
}

int LuaScriptEngine::CurDrawablePrevAnimation(lua_State *state)
{
	AsciiString previousAnimation;
	LuaDrawableLink *drawable = g_obj12F060C->m_drawable;
	if (drawable != 0) {
		previousAnimation = drawable->m_previousAnimation;
	}

	if (!previousAnimation.isEmpty()) {
		lua_pushstring(state, previousAnimation.str());
	} else {
		lua_pushnil(state);
	}
	return 1;
}

typedef unsigned char Bool;



// The status word this binding tests sits at +0x90 of the target record, inside
// the run LuaTargetRecord already declares as padding, so reading it through an
// accessor keeps that layout and the rows above it unchanged.
class LuaTargetStatus
{
public:
	Bool test(int bit) const
	{
		return (Bool)((m_bits[(unsigned int)bit >> 5] & (1u << (bit & 31))) != 0);
	}

	Bool isKindOf(int bit) const
	{
		return test(bit);
	}

private:
	unsigned int m_lead[0x24];
	unsigned int m_bits[2];
};

// ?CurDrawableObjectStatus@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::CurDrawableObjectStatus(lua_State *state)
{
	LuaDrawableLink *drawable = g_obj12F060C->m_drawable;
	if (drawable != 0) {
		LuaTargetOwner *owner = drawable->m_owner;
		if (owner != 0 && lua_gettop(state) > 0) {
			Bool hit = 0;
			const char *name = lua_tostring(state, 1);
			LuaTargetStatus *status = (LuaTargetStatus *)owner->m_target;
			int bit = BitFlags<86>::getSingleBitFromName(name);
			if (bit != -1)
				hit = status->isKindOf(bit);

			if (hit) {
				lua_pushnumber(state, 1.0);
				return 1;
			}
		}
	}

	lua_pushnil(state);
	return 1;
}

#define LUA_API extern "C"
#include "../../../../Libraries/Source/Lua/luadebug.h"
#undef LUA_API
#include <string.h>

// Keep the call while exposing reverseFind's read-only buffer accesses.
// ?reverseFind@?$StringBase@D@@QBEPBDD@Z
template <typename T>
inline __declspec(noinline) const T *StringBase<T>::reverseFind(T c) const
{
    const T *start = m_data ? &m_data->data[0] : (const T *)"";
    const T *p = start + (m_data ? m_data->length : 0);
    while (p != start) {
        --p;
        if (*p == c) {
            return p;
        }
    }
    return 0;
}

extern "C" void __cdecl __identifier("??0AsciiString@@QAE@XZ")() throw(...);
// Retail calls the out-of-line string destructor here, through ILT 0x0000D828.
extern "C" void __identifier("??1AsciiString@@QAE@XZ")() throw(...);
class OutOfLineString
{
public:
    __forceinline void destroy()
    {
        union { void (*raw)(void); void (OutOfLineString::*member)(void); } call;
        call.raw = &__identifier("??1AsciiString@@QAE@XZ");
        (this->*call.member)();
    }
};
struct Rva002E5090CtorCall {};
typedef void (Rva002E5090CtorCall::*Rva002E5090Ctor)(void);
template<class P> __forceinline P Rva002E5090CtorPointer(void (*function)(void))
{
    union { void (*raw)(void); P member; } pointer;
    pointer.raw = function;
    return pointer.member;
}
class Rva002E5090StaticMessage
{
public:
    __forceinline Rva002E5090StaticMessage()
    {
        (reinterpret_cast<Rva002E5090CtorCall *>(this)->*Rva002E5090CtorPointer<Rva002E5090Ctor>(__identifier("??0AsciiString@@QAE@XZ")))();
    }
    // The static's atexit teardown (0x00C6FE40, _$E2) jumps to the
    // out-of-line string destructor through its ILT 0x0000D828.
    __forceinline ~Rva002E5090StaticMessage()
    {
        ((OutOfLineString *)this)->destroy();
    }
    void *m_data;
};

class ScriptEngine
{
public:
    void AppendDebugMessage(const AsciiString &message, bool forcePause);
};

// Retail 0x012ED5C8 is ?TheWritableGlobalData@@3PAVGlobalData@@A (data_rows.csv,
// Common/GlobalData.cpp); TheGlobalData was only a pin.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
#define TheGlobalData ( *(void **)&TheWritableGlobalData )
extern ScriptEngine *TheScriptEngine;

// Retail 0x002E5090: script debug output, also of Lua's print() (lbaselib.c). C linkage, as C code
// calls it; EA's name is unknown.
extern "C" void __cdecl Rva002E5090ScriptLogMessage(const char *input)
{
    unsigned char enabled = ((unsigned char *)TheGlobalData)[0xa90];
    if (!enabled)
        return;

    static Rva002E5090StaticMessage storage;
    AsciiString &message = *(AsciiString *)&storage;
    const char *text = input;
    int length = text ? (int)strlen(text) : 0;
    StringBase<char> *base = (StringBase<char> *)&message;
    base->concat(text, length);

    if (message.StringBase<char>::getLength() > 0x50)
        goto scan;
    if (base->reverseFind('\n') == 0)
        return;

scan:
    const char *start = message.str();
    int currentLength = message.StringBase<char>::getLength();

    const char *end = start + currentLength;
    while (end != start)
    {
        --end;
        if (*end == '\n')
        {
            base->removeLastChar();
            break;
        }
    }

    ScriptEngine *engine = TheScriptEngine;
    engine->AppendDebugMessage(message, false);
    base->clear();
}

// The body pin and matched callers identify the Lua debug console callback.
class BfmeAwakenDebug
{
public:
#define SLOT(n) virtual void slot##n() = 0;
SLOT(00) SLOT(04) SLOT(08) SLOT(0C) SLOT(10) SLOT(14) SLOT(18) SLOT(1C)
SLOT(20) SLOT(24) SLOT(28) SLOT(2C) SLOT(30) SLOT(34) SLOT(38) SLOT(3C)
SLOT(40) SLOT(44) SLOT(48) SLOT(4C) SLOT(50) SLOT(54) SLOT(58) SLOT(5C)
SLOT(60) SLOT(64) SLOT(68) SLOT(6C) SLOT(70) SLOT(74) SLOT(78) SLOT(7C)
SLOT(80) SLOT(84) SLOT(88) SLOT(8C) SLOT(90)
#undef SLOT
	virtual int slot94(char *buffer, int size, bool *inputAvailable) = 0;
};

extern void *g_Rva00F36E5C; // VA 01336E5C debug manager cell (data_rows.csv owner)
#define TheBfmeAwakenDebug (static_cast<BfmeAwakenDebug *>(g_Rva00F36E5C))
extern void *g_activeObj12F0610;
extern "C" void __identifier("?Rva002E51C0LuaErrorFrame@@YAXPAUlua_State@@PAUlua_Debug@@@Z")() throw(...);
static __forceinline void __cdecl bfmeNotify1_574(void *state, void *activation)
{
    typedef void (__cdecl *Function)(void *, void *);
    reinterpret_cast<Function>(&__identifier("?Rva002E51C0LuaErrorFrame@@YAXPAUlua_State@@PAUlua_Debug@@@Z"))(state, activation);
}

int __cdecl bfmeNotify2_574(void *state, void *parameter)
{
	lua_Debug activation;
	char command[250];
	bool inputAvailable = false;
	if (parameter == 0) {
		parameter = &activation;
		lua_getstack((lua_State *)state, 1, &activation);
	}

	Rva002E5090ScriptLogMessage("> ");
readCommand:
	if (TheBfmeAwakenDebug->slot94(command, 250, &inputAvailable) > 0) {
		if (strcmp(command, "cont") == 0) {
			Rva002E5090ScriptLogMessage("cont - Exiting LUA debug mode.\n");
			g_activeObj12F0610 = 0;
			return 0;
		}
		if (strcmp(command, "step") == 0) {
			Rva002E5090ScriptLogMessage("step\n");
			g_activeObj12F0610 = state;
			return 0;
		}
		if (strcmp(command, "where") == 0) {
			bfmeNotify1_574(state, parameter);
			Rva002E5090ScriptLogMessage("> ");
		} else if (strncmp(command, "?", 1) == 0) {
			Rva002E5090ScriptLogMessage("cont - continue, step - single step script, where - describe current execution point.\n");
			Rva002E5090ScriptLogMessage("Any other text is passed to the LUA interpreter.  Try print('something')\n");
			Rva002E5090ScriptLogMessage("> ");
		} else {
			Rva002E5090ScriptLogMessage(command);
			Rva002E5090ScriptLogMessage("\n");
			lua_dostring((lua_State *)state, command);
			lua_settop((lua_State *)state, 0);
			Rva002E5090ScriptLogMessage("> ");
		}
	}
	if (inputAvailable)
		goto readCommand;
	Rva002E5090ScriptLogMessage("No console input devices.  Exiting LUA debug mode.\n");
	return 0;
}

// The Lua library's function table calls this for debug(), in place of Lua
// 4.0.1's own io_debug, which reads stdin.
extern "C" int __cdecl io_debug(lua_State *state)
{
	Rva002E5090ScriptLogMessage(
		"\nEntering LUA debug mode.  Type ? for help, 'cont' to exit debug mode\n");
	return bfmeNotify2_574(state, 0);
}
