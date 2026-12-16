struct BfmeItemEUA
{

	void bfmeRunEUAa(void *ctx);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025554@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunEUAa@BfmeItemEUA@@QAEXPAX@Z=?j_00025554@@YAXXZ")
	void bfmeRunEUAb(void *ctx);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00039716@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunEUAb@BfmeItemEUA@@QAEXPAX@Z=?j_00039716@@YAXXZ")
	void bfmeRunEUAc(void *ctx);
	void bfmeRunEUAd(void *ctx);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000b66d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunEUAd@BfmeItemEUA@@QAEXPAX@Z=?j_0000b66d@@YAXXZ")
	void bfmeRunEUAe(void *ctx);
};

class BfmeGlobAEUA
{
public:
	int bfmeFirstEUA(int id, int z);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004b290@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFirstEUA@BfmeGlobAEUA@@QAEHHH@Z=?j_0004b290@@YAXXZ")
};

class BfmeGlobBEUA
{
public:
	BfmeItemEUA *bfmeLookEUA(int *id);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ee60@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeLookEUA@BfmeGlobBEUA@@QAEPAUBfmeItemEUA@@PAH@Z=?j_0002ee60@@YAXXZ")
};

// 0x012F076C is retail's ScriptEngine singleton (defined once in
// GameLogic/ScriptEngine/ScriptEngine.cpp). This TU reaches only the one
// method it calls through its own view, so the global keeps the canonical
// spelling and the view is taken by casting; bytes are unchanged.
class ScriptEngine;
extern ScriptEngine *TheScriptEngine;

static inline BfmeGlobAEUA *theScriptEngineAEUA() { return (BfmeGlobAEUA *)TheScriptEngine; }

// 0x012ED748 is retail's PlayerList singleton (game/GameEngine/Source/Common/RTS/PlayerList.cpp
// defines `PlayerList *ThePlayerList`); only the address-derived lookup this TU spells
// is still unnamed, so the global keeps its real spelling and the read is cast.
class PlayerList;

extern PlayerList *ThePlayerList;	// retail [0x012ED748]

void __stdcall bfmeGoEUAa(int id, void *ctx)
{
	id = theScriptEngineAEUA()->bfmeFirstEUA(id, 0);
	while ((unsigned short)id)
	{
		BfmeItemEUA *it = ((BfmeGlobBEUA *)ThePlayerList)->bfmeLookEUA(&id);
		if (it)
			it->bfmeRunEUAa(ctx);
	}
}

void __stdcall bfmeGoEUAb(int id, void *ctx)
{
	id = theScriptEngineAEUA()->bfmeFirstEUA(id, 0);
	while ((unsigned short)id)
	{
		BfmeItemEUA *it = ((BfmeGlobBEUA *)ThePlayerList)->bfmeLookEUA(&id);
		if (it)
			it->bfmeRunEUAb(ctx);
	}
}

void __stdcall bfmeGoEUAc(int id, void *ctx)
{
	id = theScriptEngineAEUA()->bfmeFirstEUA(id, 0);
	while ((unsigned short)id)
	{
		BfmeItemEUA *it = ((BfmeGlobBEUA *)ThePlayerList)->bfmeLookEUA(&id);
		if (it)
			it->bfmeRunEUAc(ctx);
	}
}

void __stdcall bfmeGoEUAd(int id, void *ctx)
{
	id = theScriptEngineAEUA()->bfmeFirstEUA(id, 0);
	while ((unsigned short)id)
	{
		BfmeItemEUA *it = ((BfmeGlobBEUA *)ThePlayerList)->bfmeLookEUA(&id);
		if (it)
			it->bfmeRunEUAd(ctx);
	}
}

void __stdcall bfmeGoEUAe(int id, void *ctx)
{
	id = theScriptEngineAEUA()->bfmeFirstEUA(id, 0);
	while ((unsigned short)id)
	{
		BfmeItemEUA *it = ((BfmeGlobBEUA *)ThePlayerList)->bfmeLookEUA(&id);
		if (it)
			it->bfmeRunEUAe(ctx);
	}
}

