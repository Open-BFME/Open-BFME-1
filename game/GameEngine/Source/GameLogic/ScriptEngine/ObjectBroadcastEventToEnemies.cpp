// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
// stlport
// Retail RVA 0x002E8370, 658 bytes.  The Lua registration at 0x002EC990
// binds ILT 0x00014D67 to this callback as ObjectBroadcastEventToEnemies.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"

struct lua_State;
extern "C" int lua_type(lua_State *, int);
extern "C" const char *lua_tostring(lua_State *, int);
extern "C" double lua_tonumber(lua_State *, int);

unsigned Rva00990030Lookup(lua_State *, int);

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
};

class Player;

class Object
{
public:
	Player *getControllingPlayer() const;

	unsigned char m_pad00[0x38];
	Coord3D m_position;
};

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
class GameLogic
{
public:
	__forceinline Object *bfmeFind1011(int id)
	{
		union { void (*symbol)(); Object * (GameLogic::*member)(int); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(id);
	}
};

extern GameLogic *TheGameLogic;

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
	UnicodeString m_string;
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
	void invoke(void *event, void *object, BfmeDelayedLuaEventList *eventList);
};

// Two names in this unit had no body. Retail's own bytes settle both
// (tools/callees.py on this file's row): the call reaches 0x009F2960, whose
// rowed name is the HHHHH spelling of the wide forwarder (57 B, matched,
// BfmeWideResultForward.cpp), so retail's second slot is an Int and not the
// Float this view declared; and the relationship filter's getPlayerMask is
// vtable ??_7PartitionFilterRelationship@@6B@ slot [2] = 0x004034DB =
// ?j_000034db, the thunk onto the rowed non-virtual
// ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (78 B, 0x001DC910).
#pragma comment(linker, "/alternatename:?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HMHHH@Z=?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z")

void j_000034db();	// ILT onto ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (0x001DC910)

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *link(PartitionFilter *next);
	PartitionFilter *m_next;
};

class Rva001DCBB0Filter : public PartitionFilter
{
public:
	virtual bool Allow(const Object &) const;
	Rva001DCBB0Filter(Object *object, unsigned char match);

	Player *m_player;
	unsigned char m_match;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *object, int flags, bool match)
		: m_object(object), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	  // vtable ??_7PartitionFilterRelationship@@6B@ slot [2] = 0x004034DB =
	  // ?j_000034db, the thunk onto the rowed non-virtual
	  // ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (0x001DC910). The virtual
	  // spelling has no ledger row, so an /alternatename is unjudgeable here;
	  // forward into the pinned thunk instead of inventing a body.
	  virtual unsigned int AllowPlayer() const;

	Object *m_object;
	int m_flags;
	bool m_match;
};

struct Rva002E8370Entry
{
	Object *object;
	unsigned unknown04;
};

struct Rva002E8370ResultData
{
	std::vector<Rva002E8370Entry> entries;
	Rva002E8370Entry *current;
	int references;
};

struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { std::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct BfmeWideResult
{
	Rva002E8370ResultData *value;

	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &);
	Object *next(Object *&object)
	{
		if (value->current == value->entries.end())
			return 0;
		object = (value->current++)->object;
		return object;
	}
	~BfmeWideResult()
	{
		if (--value->references == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(value);
	}
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(int, int, int, int, int);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;


class Rva006C9270GlobalData
{
	unsigned char m_pad00[0xec8];

public:
	unsigned char m_broadcastEnemies;
};

class Rva003FD060TerrainLogic
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual float getGroundHeight(float x, float y, Coord3D *normal) const = 0;
};

class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

static __forceinline Rva003FD060TerrainLogic *localTerrainLogic()
{
	return (Rva003FD060TerrainLogic *)TheTerrainLogic;
}

class View
{
public:
	virtual ~View();
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void setBroadcastPoint(Coord3D *, int, int, int) = 0;
};

extern View *TheTacticalView;

// ?ObjectBroadcastEventToEnemies@@YAHPAUlua_State@@@Z
int ObjectBroadcastEventToEnemies(lua_State *state)
{
	lua_State *luaState = state;
	Object *object;
	unsigned objectID = Rva00990030Lookup(luaState, 1);
	if (!objectID && lua_type(luaState, 1) != 1)
		return 0;

	object = TheGameLogic->bfmeFind1011(objectID);
	if (object == 0)
		return 0;

	BfmeDelayedLuaEventList eventList;
	const char *eventName = lua_tostring(luaState, 2);
	if (eventName == 0)
		return 0;

	NameKeyType eventKey = TheNameKeyGenerator->nameToKey(eventName);
	void *eventData = reinterpret_cast<BfmeCallJ63 *>(g_obj12F060C)->invoke(
		(void *)eventKey);
	if (eventData == 0)
		return 0;

	float radius = (float)lua_tonumber(luaState, 3);
	const char *text = lua_tostring(luaState, 4);
	BfmeDispatchDelayedLuaEvent *events =
		reinterpret_cast<BfmeDispatchDelayedLuaEvent *>(&eventList.m_events[0]);
	events[0].m_objectID = objectID;
	events[0].m_type = 3;
	if (text != 0)
	{
		BFMERetailAsciiString value(text);
		reinterpret_cast<UnicodeString *>(&events[1].m_string)->set(
			reinterpret_cast<const UnicodeString &>(value));
		events[1].m_type = 4;
	}

	PartitionFilterRelationship relationship(object, 1, false);
	Rva001DCBB0Filter filter(object, 0);
	relationship.link(reinterpret_cast<PartitionFilter *>(&filter));
	int radiusBits = *(int *)&radius;

	if (reinterpret_cast<Rva006C9270GlobalData *>(TheWritableGlobalData)->
		m_broadcastEnemies != 0)
	{
		Coord3D position;
		position.x = object->m_position.x;
		position.y = object->m_position.y;
		position.z = object->m_position.z;
		position.z = localTerrainLogic()->getGroundHeight(
			position.x, position.y, 0);
		TheTacticalView->setBroadcastPoint(&position, radiusBits,
			-256, 0);
	}

	BfmeWideResult iterator =
		((BfmeWideForwardC *)(*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager)))->bfmeForwardWideC(
			(int)((char *)object + 0x38), radiusBits, 1,
			(int)&relationship, 1);

	Object *other;
	while (iterator.next(other))
	{
		reinterpret_cast<BfmeObjectEventDispatch *>(g_obj12F060C)->invoke(
			eventData, other, &eventList);
	}

	return 0;
}

// Nothing defines ??1BfmeDelayedLuaEventList@@QAE@XZ; its pin 0x00013156 is the
// matched five-byte ILT ?j_00013156@@YAXXZ (game/gen_small/thunks_008.cpp), the
// thunk the four broadcast callbacks' own rows already call, so bind it there
// instead of giving the class a destructor body retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1BfmeDelayedLuaEventList@@QAE@XZ=??1Rva000EDC40@@QAE@XZ")
