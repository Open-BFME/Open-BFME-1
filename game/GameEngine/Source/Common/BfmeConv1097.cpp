// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeClr1097@BfmeR1097@@QAEXXZ=?j_00044f5d@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCmp1097@BfmeSub1097@@QAEHPAV1@@Z=?compare@?$StringBase@D@@QBEHABV1@@Z")
#pragma comment(linker, "/alternatename:?bfmeFirst1097@BfmeP1097@@QAEHHH@Z=?j_0004b290@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeGet1097@BfmeD1097@@QAEPAVBfmeR1097@@H@Z=?j_0001dde5@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeOff1097@BfmeR1097@@QAEXPAVBfmeU1097@@@Z=?j_0003d90b@@YAXXZ")
// Open-BFME5 conversions.

class BfmeSub1097
{
public:
	int bfmeCmp1097(BfmeSub1097 *o);
	char m_bfmePad[4];
};

class BfmeU1097
{
public:
	char m_bfmePad[0x28];
	BfmeSub1097 m_bfme28;
	char m_bfmePad1[0x9c];
	char m_bfmec8;
	char m_bfmePad2[0x2c3];
	BfmeU1097 *m_bfme38c;
};

class BfmeR1097
{
public:
	void bfmeClr1097(void);
	void bfmeOff1097(BfmeU1097 *u);
	char m_bfmePad[0x28];
	BfmeSub1097 m_bfme28;
};

struct BfmeS1097
{
	char m_bfmePad[8];
	BfmeU1097 *m_bfme08;
};

class BfmeD1097
{
public:
	BfmeR1097 *bfmeGet1097(int h);
};

// The global this TU reads is the game's TheScriptEngine, whose defining
// decorated name carries the pointee type
// (?TheScriptEngine@@3PAVScriptEngine@@A), so the pointee is declared under
// the real class name here and the modelling class is reached by cast. A cast
// between pointer types emits nothing, so the compiled bytes are unchanged.
class ScriptEngine;

class BfmeP1097
{
public:
	int bfmeFirst1097(int a, int b);
};

extern ScriptEngine *TheScriptEngine;
// Retail 0x012EF1D8: use the existing data owner; retain the local pointee view.
extern class ThingFactory *TheThingFactory;

// retail 0x012ED748: EA's `PlayerList *ThePlayerList`, defined once in
// game/GameEngine/Source/Common/RTS/PlayerList.cpp, so the reference carries
// the defining name ?ThePlayerList@@3PAVPlayerList@@A. BfmeD1097 is this TU's
// local view of the pointee; cast at the use.
class PlayerList;
extern PlayerList *ThePlayerList;

void __stdcall bfmeGo1097A(int a, char b)
{
	int h = ((BfmeP1097*)TheScriptEngine)->bfmeFirst1097(a + 0x10, 0);
	BfmeR1097 *r;
	BfmeU1097 *u;

	if (!(short)h)
		return;
	r = ((BfmeD1097 *)ThePlayerList)->bfmeGet1097(h);
	if (!r)
		return;
	if (b) {
		r->bfmeClr1097();
		return;
	}
	u = reinterpret_cast<BfmeS1097 *>(TheThingFactory)->m_bfme08;
	r->bfmeClr1097();
	while (u) {
		if ((u->m_bfmec8 & 0x80) && !u->m_bfme28.bfmeCmp1097(&r->m_bfme28))
			r->bfmeOff1097(u);
		u = u->m_bfme38c;
	}
}
