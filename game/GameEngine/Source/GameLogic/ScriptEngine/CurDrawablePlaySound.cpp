// cl: /DNDEBUG /DWIN32 /MD /O2 /Igame/Libraries/Source/WWVegas/WWLib

struct lua_State;

extern "C" int lua_gettop(lua_State *state);
extern "C" const char *lua_tostring(lua_State *state, int index);

#include "../../../Include/Common/DrawableID.h"




class Drawable
{
public:
	DrawableID getID() const;
};

struct LuaDrawableLink
{
	char m_drawablePad[0x0C];
	Drawable *m_drawable;
};

struct LuaDrawableState
{
	char m_drawablePad[0x78];
	LuaDrawableLink *m_drawable;
};

// Retail's global at 0x012F060C is EA's `LuaScriptEngine *TheLuaScriptEngine`
// (defined once in GameEngine/Source/Common/RTS/Team_updateState.cpp), so the
// extern must be spelled with the real class to mangle to
// ?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A.  LuaDrawableState above is only
// the offset view read here, so the cast stays at the use.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;

#include "ascii_string.h"

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &eventName, DrawableID drawableID);
	virtual void unusedVirtual();
	~AudioEventRTS();

private:
	char m_eventData[0x6C];
};

class AudioManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16();
	virtual unsigned int addAudioEvent(const AudioEventRTS *event);
};

extern AudioManager *TheAudio;

class LuaScriptEngine
{
	static int CurDrawablePlaySound(lua_State *state);
};

// ?CurDrawablePlaySound@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::CurDrawablePlaySound(lua_State *state)
{
	LuaDrawableLink *selection = reinterpret_cast<LuaDrawableState *>(TheLuaScriptEngine)->m_drawable;
	Drawable *drawable;
	if (selection == 0
		|| (drawable = selection->m_drawable) == 0
		|| lua_gettop(state) <= 0
		|| TheAudio == 0)
		return 0;
	AudioEventRTS event(lua_tostring(state, 1), drawable->getID());
	TheAudio->addAudioEvent(&event);
	return 0;
}
