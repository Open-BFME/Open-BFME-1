// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Open-BFME7: Lua script bindings lane "luaA" (cdecl int f(lua_State*)).
// Address-derived names where the real ZH identity is unknown.

struct lua_State;
extern "C" int lua_gettop( lua_State *state );
extern "C" int lua_type( lua_State *state, int index );
extern "C" const char *lua_tostring( lua_State *state, int index );
extern "C" void lua_pushnil( lua_State *state );

extern "C" unsigned Rva00990030Lookup( lua_State *range, int index );

#define _bfmeString10CF498 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\LuaScriptEngine.cpp"

#include "../../../../Libraries/Source/math/MathCoord3D.h"

extern "C" void __identifier("?aiBfmeCommand3A@AICommandInterface@@QAEXW4CommandSourceType@@@Z")() throw(...);
class Rva002E9F70CommandIface
{
public:
	__forceinline void j_000186e7(int arg)
	{
		union { void (*symbol)(); void (Rva002E9F70CommandIface::*member)(int); } call;
		call.symbol = &__identifier("?aiBfmeCommand3A@AICommandInterface@@QAEXW4CommandSourceType@@@Z");
		(this->*call.member)(arg);
	}
};

extern "C" void __identifier("?getAIStateType@AIUpdateInterface@@QBE?AW4AIStateType@@XZ")() throw(...);
extern "C" void __identifier("?bfme_preloadAssets_wrapper@ControlBar@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeReady@Gen_0026FD20@@QBEHXZ")() throw(...);
class BfmeAI956
{
public:
	__forceinline int bfmeKind956()
	{
		union { void (*symbol)(); int (BfmeAI956::*member)(); } call;
		call.symbol = &__identifier("?getAIStateType@AIUpdateInterface@@QBE?AW4AIStateType@@XZ");
		return (this->*call.member)();
	}
	__forceinline bool j_0004a057()
	{
		union { void (*symbol)(); bool (BfmeAI956::*member)(); } call;
		call.symbol = &__identifier("?bfmeReady@Gen_0026FD20@@QBEHXZ");
		return (this->*call.member)();
	}
	__forceinline void j_000486fd()
	{
		union { void (*symbol)(); void (BfmeAI956::*member)(); } call;
		call.symbol = &__identifier("?bfme_preloadAssets_wrapper@ControlBar@@QAEXXZ");
		(this->*call.member)();
	}

	char m_unreconstructed00[ 0x20 ];
	Rva002E9F70CommandIface m_cmdAt20;
};

struct Rva002E5FF0Field23C
{
	char m_unreconstructed00[ 4 ];
	void *m_field4;
};

class ThingTemplate;

class Object
{
public:
	bool getAttributeModifierBonus( int type, float *bonus ) const;

	void *m_vftable;
	ThingTemplate *m_thingTemplate;
	char m_unreconstructed08[ 0x1F8 ];
	void *m_at200;
	BfmeAI956 *m_ai;
	void *m_at208;
	char m_unreconstructed20c[ 0x23c - 0x20c ];
	Rva002E5FF0Field23C *m_team;
};

class GameLogic
{
public:
	Object *findObjectByID( int id );
};

extern GameLogic *TheGameLogic;

int GetGameLogicRandomValue( int lo, int hi, const char *file, int line );

extern "C" void lua_pushboolean(lua_State *state, int value);

class LuaScriptEngine
{
	static int ObjectDescription(lua_State *state);
	static int ObjectTeamName(lua_State *state);
	static int ObjectTemplateName(lua_State *state);
	static int ObjectTestCanSufferFear(lua_State *state);
	static int ObjectSetDelayedDeath(lua_State *state);
	static int ObjectSetChanting(lua_State *state);
	static int ObjectSetEnragedState(lua_State *state);
	static int ObjectDispatchEvent(lua_State *state);
	static int CurDrawableModelcondition(lua_State *state);
	static int ObjectTestModelCondition(lua_State *state);
	static int ObjectEnterRampageState(lua_State *state);
};

// ?ObjectTestCanSufferFear@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectTestCanSufferFear(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
	{
		lua_pushnil( state );
		return 0;
	}
	Object *object = TheGameLogic->findObjectByID( id );
	if( object )
	{
		bool flag = true;
		float bonus = 0.0f;
		if( object->getAttributeModifierBonus( 4, &bonus ) )
			flag = (float)GetGameLogicRandomValue( 0, 1, _bfmeString10CF498, 0x794 ) > bonus;
		if( object->m_ai && object->m_ai->bfmeKind956() == 0x2d )
			flag = false;
		lua_pushboolean( state, flag );
		return 1;
	}
	lua_pushnil( state );
	return 1;
}

extern "C" void lua_pushstring( lua_State *state, const char *str );
extern "C" const char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define g_bfmeEmptyAscii __identifier("?g_bfmeEmptyAscii@@3QBDB")

struct Rva002E5FF0Str
{
	void *m_data;
};

extern "C" Rva002E5FF0Str __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50Str __identifier("?TheEmptyString@AsciiString@@2V1@A")

// ?ObjectTeamName@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectTeamName(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
	{
		lua_pushnil( state );
		return 1;
	}
	Object *object = TheGameLogic->findObjectByID( id );
	if( object )
	{
		void *field2 = object->m_team->m_field4;
		Rva002E5FF0Str *str = !field2 ? &Rva01336E50Str : (Rva002E5FF0Str *)( (char *)field2 + 0x14 );
		lua_pushstring( state, str->m_data ? (const char *)str->m_data + 8 : g_bfmeEmptyAscii );
		return 1;
	}
	lua_pushnil( state );
	return 1;
}

extern "C" void __identifier("?getSingleBitFromName@?$BitFlags@$0BDA@@@SAHPBD@Z")() throw(...);
static __forceinline int bfmeLookup_001c62b0(void *name)
{
    typedef int (__cdecl *Function)(void *);
    return reinterpret_cast<Function>(&__identifier("?getSingleBitFromName@?$BitFlags@$0BDA@@@SAHPBD@Z"))(name);
}

// ?ObjectTestModelCondition@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectTestModelCondition(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
	{
		lua_pushnil( state );
		return 1;
	}
	Object *object = TheGameLogic->findObjectByID( id );
	if( object )
	{
		const char *name = lua_tostring( state, 2 );
		if( name )
		{
			int idx = bfmeLookup_001c62b0( (void *)name );
			if( idx != -1 )
			{
				unsigned *bits = (unsigned *)( (char *)object + 0x110 );
				bool bit = ( bits[ (unsigned)idx >> 5 ] & ( 1u << ( idx & 0x1f ) ) ) != 0;
				lua_pushboolean( state, bit );
				return 1;
			}
		}
	}
	lua_pushnil( state );
	return 1;
}

class Rva002E9F70Vtbl94
{
public:
	virtual void v0( void ) {}
	virtual void v1( void ) {}
	virtual void v2( void ) {}
	virtual void v3( void ) {}
	virtual void v4( void ) {}
	virtual void v5( void ) {}
	virtual void v6( void ) {}
	virtual void v7( void ) {}
	virtual void v8( void ) {}
	virtual void v9( void ) {}
	virtual void v10( void ) {}
	virtual void v11( void ) {}
	virtual void v12( void ) {}
	virtual void v13( void ) {}
	virtual void v14( void ) {}
	virtual void v15( void ) {}
	virtual void v16( void ) {}
	virtual void v17( void ) {}
	virtual void v18( void ) {}
	virtual void v19( void ) {}
	virtual void v20( void ) {}
	virtual void v21( void ) {}
	virtual void v22( void ) {}
	virtual void v23( void ) {}
	virtual void v24( void ) {}
	virtual void v25( void ) {}
	virtual void v26( void ) {}
	virtual void v27( void ) {}
	virtual void v28( void ) {}
	virtual void v29( void ) {}
	virtual void v30( void ) {}
	virtual void v31( void ) {}
	virtual void v32( void ) {}
	virtual void v33( void ) {}
	virtual void v34( void ) {}
	virtual void v35( void ) {}
	virtual void v36( void ) {}
	virtual void v37call( bool arg ) {}
};

// ?ObjectEnterRampageState@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectEnterRampageState(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
		return 0;
	Object *object = TheGameLogic->findObjectByID( id );
	if( !object )
		return 0;
	void *p1 = object->m_at208;
	if( p1 && *( (unsigned char *)p1 + 0x5c ) )
		return 0;
	void *p2 = object->m_at200;
	if( !p2 )
		return 0;
	( (Rva002E9F70Vtbl94 *)p2 )->v37call( 1 );
	BfmeAI956 *child = object->m_ai;
	if( !child )
		return 0;
	if( child->j_0004a057() )
		child->j_000486fd();
	child->m_cmdAt20.j_000186e7( 1 );
	return 0;
}


// Retail inlines this wrapper into StringBase<char> directly; declare just the
// StringBase<char> members it reaches (see build/whatif/wrapfix.py).
template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
public:
	void set(const StringBase<T> &other);
private:
	StringBase(const T *text);
	void releaseBuffer();
};
class AsciiString
{
public:
	AsciiString() { m_data = 0; }
	AsciiString(const char *text)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(text);
	}
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
	AsciiString &operator=(const AsciiString &text) { ((StringBase<char> *)this)->set(*(const StringBase<char> *)&text); return *this; }
	const char *str() const
	{
		return m_data ? (const char *)m_data + 8 : g_bfmeEmptyAscii;
	}

	void *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	void *m_vftable;
	Overridable *m_nextOverride;
	const Overridable *getFinalOverride() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	char m_pad08[ 0x18 ];
	AsciiString m_name;
};

// ?ObjectTemplateName@LuaScriptEngine@@CAHPAUlua_State@@@Z
// The neutral name records the proven Lua callback boundary; no public EA
// spelling is claimed.  Object::m_thingTemplate is the Thing +4 pointer, and
// ThingTemplate::m_name is the source-backed AsciiString at +20.
int LuaScriptEngine::ObjectTemplateName(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
	{
		lua_pushnil( state );
		return 1;
	}
	Object *object = TheGameLogic->findObjectByID( id );
	if( object )
	{
		ThingTemplate *thingTemplate = object->m_thingTemplate;
		if( thingTemplate && thingTemplate->m_nextOverride )
			thingTemplate = (ThingTemplate *)thingTemplate->m_nextOverride->getFinalOverride();
		lua_pushstring( state, thingTemplate->m_name.str() );
		return 1;
	}
	lua_pushnil( state );
	return 1;
}

AsciiString DescribeObject( const Object *object );

// ?ObjectDescription@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectDescription(lua_State *state)
{
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
	{
		lua_pushnil( state );
		return 1;
	}
	Object *object = TheGameLogic->findObjectByID( id );
	AsciiString result = DescribeObject( object );
	lua_pushstring( state, result.m_data ? (const char *)result.m_data + 8 : g_bfmeEmptyAscii );
	return 1;
}

extern "C" unsigned Rva00990210Lookup( lua_State *range, int index );

extern "C" void __identifier("?rva001C1EA0@Rva001C1EA0Object@@QAEX_N@Z")() throw(...);
class Rva002E6B70Object : public Object
{
public:
	// The retail call is through ILT RVA 0x0001E33F to body RVA 0x001C1EA0.
	// Its public Object method name is not recovered; the body references the
	// EnragedBehavior module literal, so retain an address-derived ABI view.
	__forceinline void rva001C1EA0(bool flag)
	{
		union { void (*symbol)(); void (Rva002E6B70Object::*member)(bool); } call;
		call.symbol = &__identifier("?rva001C1EA0@Rva001C1EA0Object@@QAEX_N@Z");
		(this->*call.member)(flag);
	}
};

// ?ObjectSetEnragedState@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectSetEnragedState(lua_State *state)
{
	if( lua_gettop( state ) < 2 )
		return 0;
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
		return 0;
	Rva002E6B70Object *object = (Rva002E6B70Object *)TheGameLogic->findObjectByID( id );
	if( !object )
		return 0;
	bool flag = Rva00990210Lookup( state, 2 ) != 0;
	object->rva001C1EA0( flag );
	return 1;
}

extern "C" void __identifier("?rva001CF8F0@Object@@QAEX_N@Z")() throw(...);
class Rva002E6A00Object : public Object
{
public:
	// The retail call is through ILT RVA 0x0001ED6C to body RVA 0x001CF8F0.
	// The public Object method name is not recovered; retain an address-derived
	// ABI view for the ObjectSetChanting binding.
	__forceinline void rva001CF8F0(bool flag)
	{
		union { void (*symbol)(); void (Rva002E6A00Object::*member)(bool); } call;
		call.symbol = &__identifier("?rva001CF8F0@Object@@QAEX_N@Z");
		(this->*call.member)(flag);
	}
};

// ?ObjectSetChanting@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectSetChanting(lua_State *state)
{
	if( lua_gettop( state ) < 2 )
		return 0;
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
		return 0;
	Rva002E6A00Object *object = (Rva002E6A00Object *)TheGameLogic->findObjectByID( id );
	if( !object )
		return 0;
	bool flag = Rva00990210Lookup( state, 2 ) != 0;
	object->rva001CF8F0( flag );
	return 1;
}

// ?ObjectSetDelayedDeath@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectSetDelayedDeath(lua_State *state)
{
	if( lua_gettop( state ) < 2 )
		return 0;
	unsigned id = Rva00990030Lookup( state, 1 );
	if( !id && lua_type( state, 1 ) != 1 )
		return 0;
	Object *object = TheGameLogic->findObjectByID( id );
	if( !object )
		return 0;
	bool delayed = Rva00990210Lookup( state, 2 ) != 0;
	Rva002E9F70Vtbl94 *contain = (Rva002E9F70Vtbl94 *)object->m_at200;
	if( !contain )
		return 0;
	contain->v37call( delayed );
	return 0;
}

#include "../../../Include/Common/NameKeyType.h"





// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

extern NameKeyGenerator *TheNameKeyGenerator;

struct BfmeDelayedLuaEvent
{
	unsigned char m_data[0x18];
};

struct BfmeDelayedLuaEventList
{
	BfmeDelayedLuaEventList();
	~BfmeDelayedLuaEventList();

	void *m_vtable;
	BfmeDelayedLuaEvent m_events[3];
};

struct BfmeDispatchDelayedLuaEvent
{
	void *m_vtable;
	float m_number;
	unsigned char m_boolean;
	unsigned char m_padding[3];
	unsigned m_objectID;
	AsciiString m_string;
	unsigned m_type;
};

struct LuaDrawableState
{
	unsigned char m_data[0x78];
};

// Retail 0x012F060C is ?TheLuaScriptEngine@@3PAVLuaScriptEngine@@A (data_rows.csv,
// Common/RTS/Team_updateState.cpp); g_obj12F060C was only a pin.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;
#define g_obj12F060C ( *(LuaDrawableState **)&TheLuaScriptEngine )

extern "C" void __identifier("?rva002E4CA0@Rva002E4CA0@@QBEPAXH@Z")() throw(...);
struct BfmeCallJ63
{
	__forceinline void *invoke(void *event)
	{
		union { void (*symbol)(); void * (BfmeCallJ63::*member)(void *); } call;
		call.symbol = &__identifier("?rva002E4CA0@Rva002E4CA0@@QBEPAXH@Z");
		return (this->*call.member)(event);
	}
// Nothing defines this name; symbols.csv pins it at 0x0000634D, the five-byte
// ILT ?j_0000634d@@YAXXZ (game/gen_small/thunks_002.cpp, matched gen-thunk) that
// retail's broadcast callbacks reach with the event pointer, so bind it there.
};

struct BfmeObjectEventDispatch
{
	// The second argument is an Object pointer here.  Retail's dispatcher
	// consumes its +0x204 module field; the horde sibling supplies the same
	// slot from its member-pointer list.
	void invoke( void *event, void *object, BfmeDelayedLuaEventList *eventList );
};

// The registration at 0x002EC990 pairs ObjectDispatchEvent with the thunk at
// RVA 0x0001A578, which jumps directly to this 320-byte body.  The body uses
// the delayed-event list's established three-record layout: record zero is an
// object-ID value (type 3), and record one is a copied string (type 4).
// ?ObjectDispatchEvent@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectDispatchEvent(lua_State *state)
{
	unsigned objectID = Rva00990030Lookup( state, 1 );
	if( !objectID && lua_type( state, 1 ) != 1 )
		return 0;
	Object *object = TheGameLogic->findObjectByID( objectID );
	if( !object )
		return 0;

	BfmeDelayedLuaEventList eventList;
	unsigned eventID = Rva00990030Lookup( state, 2 );
	if( !eventID && lua_type( state, 1 ) != 1 )
		return 0;
	const char *eventName = lua_tostring( state, 3 );
	if( !eventName )
		return 0;

	NameKeyType eventKey = TheNameKeyGenerator->nameToKey( eventName );
	void *eventData = reinterpret_cast<BfmeCallJ63 *>(g_obj12F060C)->invoke(
		(void *)eventKey);
	if( eventData )
	{
		const char *text = lua_tostring( state, 4 );
		BfmeDispatchDelayedLuaEvent *events =
			reinterpret_cast<BfmeDispatchDelayedLuaEvent *>( &eventList.m_events[0] );
		events[0].m_objectID = eventID;
		events[0].m_type = 3;
		{
			AsciiString value( text );
			events[1].m_string = value;
			events[1].m_type = 4;
		}
		reinterpret_cast<BfmeObjectEventDispatch *>(g_obj12F060C)->invoke(
			eventData, object, &eventList);
	}

	return 0;
}

extern "C" void lua_pushnumber( lua_State *state, double value );

#pragma intrinsic( _ReadWriteBarrier )
extern "C" void _ReadWriteBarrier( void );


extern LuaScriptEngine *TheLuaScriptEngine;


// ?CurDrawableModelcondition@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::CurDrawableModelcondition(lua_State *state)
{
	void *field78 = *(void **)( (char *)TheLuaScriptEngine + 0x78 );
	if( field78 )
	{
		unsigned *esiBase = *(unsigned **)( (char *)field78 + 0xc );
		if( esiBase )
		{
			if( lua_gettop( state ) > 0 )
			{
				const char *name = lua_tostring( state, 1 );
				int idx = bfmeLookup_001c62b0( (void *)name );
				if( idx != -1 )
				{
					unsigned char bit = ( esiBase[ ( (unsigned)idx >> 5 ) + ( 0x250 / 4 ) ] & ( 1u << ( idx & 0x1f ) ) ) != 0;
					_ReadWriteBarrier();
					if( bit != 0 )
					{
						lua_pushnumber( state, 1.0 );
						return 1;
					}
				}
			}
		}
	}
	lua_pushnil( state );
	return 1;
}
