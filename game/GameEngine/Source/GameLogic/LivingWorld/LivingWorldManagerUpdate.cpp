// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

// Open-BFME: retail RVA 0x006174D0, 369 bytes.
//
// LivingWorldManager::update, slot 5 of the table 0x01116BFC. The body passes
// the literal at 0x01116C60 to the CRC desync log, "POTENTIAL DESYNC: Forced into
// EnterLogic State. (LivingWorldManager::update)" -- retail naming this function.
// It advances the manager's integer-keyed object map, updates the eye-tower
// state at +0x28C, and handles the cursor transition after the pass.
//
// Codegen note: the entry CRC-desync guard must read the sink into a LOCAL
// before testing it.  Reading the global twice (guard, then argument) leaves
// MSVC 7.1 allocating ECX for the hash-table begin() hidden return slot at
// +0x67; hoisting it selects EAX, as retail does.  Everything else in the body
// is invariant under that choice -- ten earlier passes permuted the loop and
// iterator spelling instead and stayed two bytes short.

#define _STLP_NO_EXCEPTIONS 1
#include "Common/STLTypedefs.h"
#include <hash_map>

// The global at 0x012F0898 is retail's `GameLogic *TheGameLogic`; this TU
// carries the address-derived view struct for it and casts at each use.
// +0x1A0 is the FP-mode nesting count: the body calls setFPMode when it is
// zero, then increments it.
struct Rva00367E30Logic
{
	char m_pad00[0x1A0];
	int m_fp;
};

extern void setFPMode();

class BfmeHostDQ
{
public:
	void bfmeTickDQ();
};

class Rva0060FEB0Owner
{
public:
	void resetAll();
};

class LivingWorldEyeTower
{
public:
	void updateState();
};

// ILT 0x0000B63B reaches the bool(int) method at 0x003BDEC0.
class Rva003BDEC0
{
public:
	bool anyMatching(int mask);
};

class BfmeC977
{
public:
	char bfmeGo977C();
};

class Mouse
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2C() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38(int cursor) = 0;

	void _bfme_setEngineVisibility(bool visible);
};

class Glo012F4B98Type
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	// Slot 0x14, the vcall at retail +0x11f.  No evidence names it: the only
	// methods targets/game/reverse/symbols.csv gives this class -- report, run, after,
	// notifyTarget -- are all mangled QAE (public NON-virtual __thiscall), so
	// none of them can be a vtable slot.  Slot-derived until something names it.
	virtual void slot14() = 0;
};

extern unsigned char Rva00563970GetFlag();
// ILT 0x00024848 reaches the verified ShowControlBar(bool) at 0x004C0E10.

extern "C" void __identifier("?rva00616110@BfmeLivingWorldManager@@QAEXXZ")();
extern "C" void __identifier("?ShowControlBar@@YAX_N@Z")();
extern "C" void __identifier("?bfmeTickDQ@BfmeHostDQ@@QAEXXZ")();
extern "C" void __identifier("?updateState@LivingWorldEyeTower@@QAEXXZ")();
extern "C" void __identifier("?Rva00563970GetFlag@@YAEXZ")();
extern "C" void __identifier("?bfmeGo977C@BfmeC977@@QAEDXZ")();
extern "C" void __identifier("?resetAll@Rva0060FEB0Owner@@QAEXXZ")();
extern "C" void __identifier("?rva0060ee80@Rva0060EE80Manager@@QAEXXZ")();
extern "C" void bfmeRetailCritterDesyncLog();

extern Mouse *TheMouse;

class Rva006174D0Object
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	// Slot 0x0C, the `call [edx+0xc]` at retail +0x88, reached once per mapped
	// object per manager tick.  A per-object tick is plausible but unproven --
	// nothing names this slot -- so it stays slot-derived.
	virtual void slot0C() = 0;
};

// _SBServer * mapped type: targets/game/reverse/symbols.csv pins retail's shared hashtable::begin
// body at 0x00611610 under this instantiation, and ICF gives every int-keyed
// pointer map that same body.  The element's own type is applied at the single
// place the body uses it, below.
// The void * copy has its own body at 0x000D09C0, so it cannot stand in here.
struct _SBServer;
typedef _STL::hash_map<int, _SBServer *> Rva006174D0Map;

struct Rva006174D0State
{
	char m_pad00[4];
	int m_field04;
};

class LivingWorldManager
{
public:
	virtual void update();

private:
	char m_pad04[0x20C];
	// No witness for +0x210 (tools/name_oracle.py --class BfmeLivingWorldManager
	// --offset 0x210 has none), and the landed sibling's m_objects is the
	// AsciiString-keyed map at +0x194, not this one -- offset-keyed spelling.
	Rva006174D0Map m_map210;
	char m_pad224[0x64];
	bool m_flag288;
	char m_pad289[3];
	LivingWorldEyeTower *m_eyeTower;
};

// Retail spells this global `GameLogic *TheGameLogic` (?TheGameLogic@@3PAVGameLogic@@A),
// defined once in GameLogic.cpp; the reads go through the TU-local view struct.
class GameLogic;
extern GameLogic *TheGameLogic;
static inline Rva00367E30Logic *TheBfmeGameLogicView() { return (Rva00367E30Logic *)TheGameLogic; }
// Retail 0x012F7048 is ?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A (data_rows.csv,
// GameClient/LivingWorld.cpp); g_bfmeStateDF was only a pin.
// Retire ?g_bfmeStateDF@@3PAURva006174D0State@@A
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define g_bfmeStateDF ( *(Rva006174D0State **)&g_rva012F7048LivingWorld )
// Retire ?TheLivingWorldLogic@@3PAVRva003BF540@@A
class Rva003BF540;
extern "C" Rva003BF540 *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define TheLivingWorldLogic __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
class WindowManager;
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager
class AptPalantir;
extern AptPalantir *TheAptPalantir;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;

// ?update@BfmeLivingWorldManager@@QAEXXZ
void LivingWorldManager::update()
{
	Rva00367E30Logic *logic = TheBfmeGameLogicView();
	int *fp = &logic->m_fp;
	if (*fp == 0)
		setFPMode();
	++*fp;

	void *desyncSinkEnter = TheCRCParameterCheck;
	if (desyncSinkEnter)
	{
		((void (__cdecl *)(void *, const char *))bfmeRetailCritterDesyncLog)(
			desyncSinkEnter, "POTENTIAL DESYNC: Forced into EnterLogic State. (LivingWorldManager::update)");
	}

	((void (__fastcall *)(LivingWorldManager *))__identifier("?rva00616110@BfmeLivingWorldManager@@QAEXXZ"))(this);
	((void (__fastcall *)(void *))__identifier("?resetAll@Rva0060FEB0Owner@@QAEXXZ"))(this);
	((void (__fastcall *)(LivingWorldManager *))__identifier("?rva0060ee80@Rva0060EE80Manager@@QAEXXZ"))(this);
	((void (__fastcall *)(void *))__identifier("?bfmeTickDQ@BfmeHostDQ@@QAEXXZ"))(this);

	if (m_eyeTower)
		((void (__fastcall *)(void *))__identifier("?updateState@LivingWorldEyeTower@@QAEXXZ"))(m_eyeTower);

	Rva006174D0Map::iterator it(m_map210.begin());
	for (; it != m_map210.end(); ++it)
	{
		((Rva006174D0Object *)it->second)->slot0C();
	}

	if (!m_flag288 && g_bfmeStateDF->m_field04 == 1
		&& ((unsigned char (__cdecl *)())__identifier("?Rva00563970GetFlag@@YAEXZ"))()
		&& !reinterpret_cast<Rva003BDEC0 *>(TheLivingWorldLogic)->anyMatching(8))
	{
		((void (__cdecl *)(bool))__identifier("?ShowControlBar@@YAX_N@Z"))(true);
		if (TheMouse)
			TheMouse->_bfme_setEngineVisibility(true);
	}

	Glo012F4B98Type *global012F4B98 = reinterpret_cast<Glo012F4B98Type *>(TheAptPalantir);
	global012F4B98->slot14();
	Rva00367E30Logic *logicExit = TheBfmeGameLogicView();
	--logicExit->m_fp;

	void *desyncSink = TheCRCParameterCheck;
	if (desyncSink)
	{
		((void (__cdecl *)(void *, const char *))bfmeRetailCritterDesyncLog)(
			desyncSink, "LeaveLogic() called.");
	}

	if (g_bfmeStateDF->m_field04 == 0
		&& !((char (__fastcall *)(void *))__identifier("?bfmeGo977C@BfmeC977@@QAEDXZ"))(g_theWindowManager))
	{
		TheMouse->slot38(0x28);
	}
}
