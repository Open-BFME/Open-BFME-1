// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ze

struct lua_State;

extern "C" unsigned Rva00990030Lookup(lua_State *, int);
extern "C" const char *lua_tostring(lua_State *, int);

struct BfmeListAllocator
{
	unsigned char m_data;
};

struct BfmeListNode
{
	BfmeListNode *m_next;
	BfmeListNode *m_previous;
	int m_value;
};

extern "C" void __identifier("?NAMEKEY@@YA?AW4NameKeyType@@PBD@Z")() throw(...);
static __forceinline void * callJ3775e(const char *eventName)
{
    typedef void * (__cdecl *Function)(const char *);
    return reinterpret_cast<Function>(&__identifier("?NAMEKEY@@YA?AW4NameKeyType@@PBD@Z"))(eventName);
}

struct BfmeCallJ19
{
	void invoke();
};

struct BfmeCallJ131
{
	void invoke();
};

extern "C" void __identifier("??0?$list@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVObject@@@1@@Z")() throw(...);
struct BfmeCallJ167
{
	__forceinline void invoke(BfmeListAllocator *allocator)
	{
		union { void (*symbol)(); void (BfmeCallJ167::*member)(BfmeListAllocator *); } call;
		call.symbol = &__identifier("??0?$list@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@QAE@ABV?$allocator@PAVObject@@@1@@Z");
		(this->*call.member)(allocator);
	}
};

extern "C" void __identifier("??1?$_List_base@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@QAE@XZ")() throw(...);
struct BfmeCallJE68
{
	__forceinline void invoke()
	{
		union { void (*symbol)(); void (BfmeCallJE68::*member)(); } call;
		call.symbol = &__identifier("??1?$_List_base@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
};

extern "C" void __identifier("?setFromLua@Rva002DFD00Value@@QAEXPAUlua_State@@H@Z")() throw(...);
struct BfmeDelayedLuaEvent
{
	__forceinline void setFromLua(lua_State *state, int index)
	{
		union { void (*symbol)(); void (BfmeDelayedLuaEvent::*member)(lua_State *, int); } call;
		call.symbol = &__identifier("?setFromLua@Rva002DFD00Value@@QAEXPAUlua_State@@H@Z");
		(this->*call.member)(state, index);
	}

	unsigned char m_data[0x18];
};

struct BfmeDelayedLuaEventList
{
	BfmeDelayedLuaEventList();
	~BfmeDelayedLuaEventList();

	void *m_vtable;
	BfmeDelayedLuaEvent m_events[3];
};

struct BfmeListInt
{
	void *m_node;

	BfmeListInt(BfmeListAllocator *allocator)
	{
		reinterpret_cast<BfmeCallJ167 *>(this)->invoke(allocator);
	}

	~BfmeListInt()
	{
		reinterpret_cast<BfmeCallJE68 *>(this)->invoke();
	}
};

#define SLOT(N) virtual int slot##N() = 0

class HordeContainInterface
{
public:
	SLOT(00); SLOT(01); SLOT(02); SLOT(03); SLOT(04); SLOT(05); SLOT(06); SLOT(07);
	SLOT(08); SLOT(09); SLOT(10); SLOT(11); SLOT(12); SLOT(13); SLOT(14); SLOT(15);
	SLOT(16); SLOT(17); SLOT(18); SLOT(19); SLOT(20); SLOT(21); SLOT(22); SLOT(23);
	SLOT(24); SLOT(25); SLOT(26); SLOT(27); SLOT(28); SLOT(29); SLOT(30); SLOT(31);
	SLOT(32); SLOT(33); SLOT(34); SLOT(35); SLOT(36); SLOT(37); SLOT(38); SLOT(39);
	SLOT(40); SLOT(41); SLOT(42); SLOT(43); SLOT(44); SLOT(45); SLOT(46); SLOT(47);
	SLOT(48); SLOT(49); SLOT(50); SLOT(51); SLOT(52); SLOT(53); SLOT(54); SLOT(55);
	SLOT(56); SLOT(57); SLOT(58); SLOT(59);
	virtual void getMemberIDs(BfmeListInt *memberIDs) = 0;
};

class ContainModuleInterface
{
public:
	SLOT(00); SLOT(01); SLOT(02); SLOT(03); SLOT(04); SLOT(05); SLOT(06); SLOT(07);
	SLOT(08); SLOT(09); SLOT(10); SLOT(11); SLOT(12); SLOT(13); SLOT(14); SLOT(15);
	SLOT(16); SLOT(17); SLOT(18); SLOT(19); SLOT(20); SLOT(21); SLOT(22); SLOT(23);
	SLOT(24); SLOT(25);
	virtual HordeContainInterface *getHordeContainInterface() = 0;
};

#undef SLOT

#include "../Object/object.h"

class GameLogic
{
public:
	Object *findObjectByID(int id);
};

extern GameLogic *TheGameLogic;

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

extern "C" void __identifier("?dispatch@Rva002E5790Call@@QAEXPAPAXPAVObject@@PAX@Z")() throw(...);
struct BfmeCallJ3D
{
	__forceinline void invoke(void *event, int objectID, BfmeDelayedLuaEventList *eventList)
	{
		union { void (*symbol)(); void (BfmeCallJ3D::*member)(void *, int, BfmeDelayedLuaEventList *); } call;
		call.symbol = &__identifier("?dispatch@Rva002E5790Call@@QAEXPAPAXPAVObject@@PAX@Z");
		(this->*call.member)(event, objectID, eventList);
	}
};

class LuaScriptEngine
{
	static int HordeBroadcastEventToMembers(lua_State *state);
};

// The Lua registration at 0x002EC990 binds this body to
// HordeBroadcastEventToMembers.
int LuaScriptEngine::HordeBroadcastEventToMembers(lua_State *state)
{
	unsigned objectID = Rva00990030Lookup(state, 1);
	if (objectID == 0)
		return 0;

	Object *object = TheGameLogic->findObjectByID(objectID);
	if (object == 0 || object->m_contain == 0)
		return 0;

	HordeContainInterface *horde = object->m_contain->getHordeContainInterface();
	if (horde != 0)
	{
		BfmeDelayedLuaEventList eventList;
		const char *eventName = lua_tostring(state, 2);
		if (eventName == 0)
			return 0;

		void *event = callJ3775e(eventName);
		void *eventData = reinterpret_cast<BfmeCallJ63 *>(g_obj12F060C)->invoke(event);
		if (eventData != 0)
		{
			eventList.m_events[0].setFromLua(state, 3);
			BfmeListAllocator allocator;
			BfmeListInt memberIDs(&allocator);
			horde->getMemberIDs(&memberIDs);

			BfmeListNode *sentinel = static_cast<BfmeListNode *>(memberIDs.m_node);
			for (BfmeListNode *node = sentinel->m_next; node != sentinel; node = node->m_next)
			{
				int memberID = node->m_value;
				reinterpret_cast<BfmeCallJ3D *>(g_obj12F060C)->invoke(eventData, memberID, &eventList);
			}
		}
	}

	return 0;
}
