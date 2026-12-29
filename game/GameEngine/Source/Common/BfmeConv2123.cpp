// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAppendAAV@BfmeMsgAAV@@QAEXH@Z=?j_00001370@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeClearAAV@@YAXH@Z=?InitRandom@@YAXI@Z")
#pragma comment(linker, "/alternatename:?bfmeGoAAV@Shell40D9@@QAEX_N@Z=?j_000428ed@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeShowAAV@Shell40D9@@QAEXXZ=?j_00006aaa@@YAXXZ")
extern "C" void __identifier("?push@U4Sink0060D3B0@@QAEX_N0@Z")() throw(...);
struct Rva00367E30Logic
{
	__forceinline void bfmeStopAAV(int a, int b)
	{
		union { void (*symbol)(); void (Rva00367E30Logic::*member)(int, int); } call;
		call.symbol = &__identifier("?push@U4Sink0060D3B0@@QAEX_N0@Z");
		(this->*call.member)(a, b);
	}
};

class GameLogic;
extern GameLogic *TheGameLogic;

// TU-local method view of the retail global at 0x012F0898; the global itself is
// declared with its real type (GameLogic *) so the linked build has one symbol.
static inline Rva00367E30Logic *theBfmeGameLogic()
{
	return (Rva00367E30Logic *)TheGameLogic;
}

#include "../../Include/Common/Enums/GameDifficulty.h"






class ScriptEngine
{
public:
	void setGlobalDifficulty(GameDifficulty difficulty);
};

extern ScriptEngine *TheScriptEngine;

class BfmeMsgAAV
{
public:
	void bfmeAppendAAV(int a);
};

class MessageStream
{
public:
	virtual void bfmeSlot0AAV();
	virtual void bfmeSlot1AAV();
	virtual void bfmeSlot2AAV();
	virtual void bfmeSlot3AAV();
	virtual void bfmeSlot4AAV();
	virtual void bfmeSlot5AAV();
	virtual void bfmeSlot6AAV();
	virtual void bfmeSlot7AAV();
	virtual void bfmeSlot8AAV();
	virtual void bfmeSlot9AAV();
	virtual void bfmeSlot10AAV();
	virtual void bfmeSlot11AAV();
	virtual void bfmeSlot12AAV();
	virtual BfmeMsgAAV *bfmeNewMsgAAV(int kind);
};

extern MessageStream *TheMessageStream;

// Retail global 0x012F4B58 is EA's shell singleton, defined once under the
// canonical spelling (Shell *TheShell).
class Shell
{
public:
	unsigned char m_bfmeHeadAAV[0x50];
	unsigned char m_bfme50AAV;
};

// bfmeShowAAV (ILT 0x00006AAA) and bfmeGoAAV (ILT 0x000428ED) are pinned
// under the Shell40D9 spelling, so the calls go through that view; the casts
// are pointer-size neutral.
class Shell40D9
{
public:
	void bfmeShowAAV();
	void bfmeGoAAV(bool a);
};

extern Shell *TheShell;

extern bool g_bfmeDirtyYH;
int g_bfmeArgAAV = 1;
unsigned char g_bfmeFlagAAV = 1;
extern void *g_bfmePtrAAV;
unsigned char g_bfmeDoneAAV = 0;

void bfmeClearAAV(int a);
void bfmeAltAAV(void);

void bfmeShutdownAAV(void);

void bfmeShutdownAAV(void)
{
	g_bfmeDirtyYH = 0;

	theBfmeGameLogic()->bfmeStopAAV(0, 0);
	TheScriptEngine->setGlobalDifficulty((GameDifficulty)g_bfmeArgAAV);

	if (g_bfmeFlagAAV == 0 && g_bfmePtrAAV != 0)
	{
		bfmeAltAAV();
	}
	else
	{
		bfmeClearAAV(0);

		BfmeMsgAAV *m = TheMessageStream->bfmeNewMsgAAV(0x1e);

		m->bfmeAppendAAV(0);
		m->bfmeAppendAAV(g_bfmeArgAAV);
		m->bfmeAppendAAV(0);
	}

	TheShell->m_bfme50AAV = 1;
	((Shell40D9 *)TheShell)->bfmeShowAAV();
	((Shell40D9 *)TheShell)->bfmeGoAAV(true);

	g_bfmeDoneAAV = 1;
}
