// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
//
// GameLogic method at retail 0x0038D100 (1516 B including its 8-entry mode
// jump table).  It came in as an __emit lift named deleteLoadScreen, but it
// returns a Bool (al=1 on every exit) and itself calls the real Zero Hour
// deleteLoadScreen shape at 0x00382CE0 (delete m_loadScreen, clear it) and
// the updateLoadProgress shape at 0x00382CC0.  Its real name is not
// recovered, so it keeps the address.  Callers: GameEngine's client
// subsystem update and 0x004329D0, both through ILT 0x00028E4B's family.
//
// What it does: while the +0x94 flag is set it pumps the load screen for the
// first frames of a network game, then clears the flag and fades the load
// screen out through TheTransitionHandler's FadeWholeScreen group, choosing
// the fade by game mode, and finally restores the mouse and audio.

#include "ascii_string.h"

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;

// The ledger rows of these bodies carry other owner names; call them through
// the rows' names.
extern "C" void __cdecl __identifier("?set@Rva004893C0ByteSetter@@QAEXXZ")();
extern "C" void __cdecl __identifier("?clear@Rva004893D0ByteClear@@QAEXXZ")();
extern "C" void __cdecl __identifier("?h00489410@Glo00EF3330@@QAEXXZ")();
extern "C" void __cdecl __identifier("?h004893E0@Glo00EF3330@@QAEXXZ")();
extern "C" void __cdecl __identifier("?bfmeForward@Gen_00382CC0@@QAEXPAX@Z")();
extern "C" void __cdecl __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")();

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class GameEngine
{
public:
	virtual void vslot00(void);
	virtual void vslot04(void);
	virtual void vslot08(void);
	virtual void vslot0C(void);
	virtual void vslot10(void);
	virtual void vslot14(void);
	virtual void vslot18(void);
	virtual void vslot1C(void);
	virtual void vslot20(void);
	virtual void vslot24(void);
	virtual void vslot28(void);
	virtual void vslot2C(void);
	virtual void vslot30(void);
	virtual void vslot34(void);
	virtual void vslot38(void);
	virtual void vslot3C(void);
	virtual void vslot40(void);                                           // OS/message pump
};

class NetworkInterface
{
public:
	virtual void vslot00(void);
	virtual void vslot04(void);
	virtual void vslot08(void);
	virtual void vslot0C(void);
	virtual void vslot10(void);
	virtual void vslot14(void);
	virtual void vslot18(void);
	virtual void vslot1C(void);
	virtual void vslot20(void);
	virtual void vslot24(void);
	virtual void vslot28(void);
	virtual void vslot2C(void);
	virtual void vslot30(void);
	virtual void vslot34(void);
	virtual void vslot38(void);
	virtual void vslot3C(void);
	virtual void vslot40(void);
	virtual void vslot44(void);
	virtual void vslot48(void);
	virtual void vslot4C(void);
	virtual void vslot50(void);
	virtual void vslot54(void);
	virtual void vslot58(void);
	virtual void vslot5C(void);
	virtual void vslot60(void);
	virtual void vslot64(void);
	virtual void vslot68(void);
	virtual void vslot6C(void);
	virtual void vslot70(void);
	virtual void vslot74(void);
	virtual void vslot78(void);
	virtual void vslot7C(void);
	virtual void vslot80(void);
	virtual void vslot84(void);
	virtual void vslot88(void);
	virtual void vslot8C(void);
	virtual void vslot90(void);
	virtual void vslot94(void);
	virtual void vslot98(void);
	virtual void vslot9C(void);
	virtual void vslotA0(void);
	virtual void vslotA4(void);
	virtual void vslotA8(void);
	virtual void vslotAC(void);
	virtual Bool _bfme_isWaitingForPlayers(void);                        // +0xB0
};

class Display
{
public:
	virtual void vslot00(void);
	virtual void vslot04(void);
	virtual void vslot08(void);
	virtual void vslot0C(void);
	virtual void vslot10(void);
	virtual void vslot14(void);
	virtual void vslot18(void);
	virtual void vslot1C(void);
	virtual void vslot20(void);
	virtual void vslot24(void);
	virtual void vslot28(void);
	virtual void vslot2C(void);
	virtual void vslot30(void);
	virtual void vslot34(void);
	virtual void vslot38(void);
	virtual void vslot3C(void);
	virtual void vslot40(void);
	virtual void vslot44(void);
	virtual void vslot48(void);
	virtual void vslot4C(void);
	virtual void vslot50(void);
	virtual void vslot54(void);
	virtual void vslot58(void);
	virtual void vslot5C(void);
	virtual void vslot60(void);
	virtual void vslot64(void);
	virtual void vslot68(void);
	virtual void vslot6C(void);
	virtual void vslot70(void);
	virtual void vslot74(void);
	virtual void vslot78(void);
	virtual void vslot7C(void);
	virtual void vslot80(void);
	virtual void vslot84(void);
	virtual void vslot88(void);
	virtual void vslot8C(void);
	virtual void vslot90(void);
	virtual void vslot94(void);
	virtual void vslot98(void);
	virtual void vslot9C(void);
	virtual void vslotA0(void);
	virtual void vslotA4(void);
	virtual void vslotA8(void);
	virtual void vslotAC(void);
	virtual void vslotB0(void);
	virtual void vslotB4(void);
	virtual void vslotB8(void);
	virtual void vslotBC(void);
	virtual void vslotC0(void);
	virtual void vslotC4(void);
	virtual void vslotC8(void);
	virtual void vslotCC(void);
	virtual void vslotD0(void);
	virtual void vslotD4(void);
	virtual void vslotD8(void);
	virtual void vslotDC(void);
	virtual void vslotE0(void);
	virtual void vslotE4(void);
	virtual void vslotE8(AsciiString movieName, Int arg1, Int arg2);
	virtual void vslotEC(void);
	virtual Bool vslotF0(void);

	void bfmeStopMovie(void);                                             // 0x0040EFF0

	char m_pad004[0x111 - 0x004];
	Bool m_field111;                                                      // +0x111
	char m_pad112[0x138 - 0x112];
	Int pct(void) const { return m_field138; }
	Int m_field138;                                                      // +0x138
};

class GameWindowTransitionsHandler
{
public:
	virtual void vslot00(void);
	virtual void vslot04(void);
	virtual void vslot08(void);
	virtual void vslot0C(void);
	virtual void vslot10(void);
	virtual void vslot14(void);

	void setGroup(AsciiString groupName, Bool immediate);
	void reverse(AsciiString groupName);
	Bool isFinished(void);
	__forceinline void callRva004893C0(void) // sets +0x55
	{
		union { void (__cdecl *symbol)(); void (GameWindowTransitionsHandler::*member)(void); } c;
		c.symbol = &__identifier("?set@Rva004893C0ByteSetter@@QAEXXZ");
		(this->*c.member)();
	}
	__forceinline void callRva004893D0(void) // clears +0x55
	{
		union { void (__cdecl *symbol)(); void (GameWindowTransitionsHandler::*member)(void); } c;
		c.symbol = &__identifier("?clear@Rva004893D0ByteClear@@QAEXXZ");
		(this->*c.member)();
	}
	__forceinline void callRva00489410(void)
	{
		union { void (__cdecl *symbol)(); void (GameWindowTransitionsHandler::*member)(void); } c;
		c.symbol = &__identifier("?h00489410@Glo00EF3330@@QAEXXZ");
		(this->*c.member)();
	}
	__forceinline void callRva004893E0(void)
	{
		union { void (__cdecl *symbol)(); void (GameWindowTransitionsHandler::*member)(void); } c;
		c.symbol = &__identifier("?h004893E0@Glo00EF3330@@QAEXXZ");
		(this->*c.member)();
	}
};

extern GameWindowTransitionsHandler *TheTransitionHandler;

// Scoped guard: the constructor (0x00382960) and this inline destructor
// each poke TheTransitionHandler when it exists.
class Rva00382960
{
public:
	__declspec(noinline) Rva00382960(void);
	~Rva00382960(void)
	{
		if (TheTransitionHandler)
			TheTransitionHandler->callRva00489410();
	}
};

inline __declspec(noinline) Rva00382960::Rva00382960(void)
{
	if (TheTransitionHandler)
		TheTransitionHandler->callRva004893E0();
}

class WindowManager
{
public:
	void bfme_hideBackground(Bool hide);

	char m_pad000[0x1b8];
	Int m_field1B8;                                                       // +0x1B8
};

class Mouse
{
public:
	void _bfme_setEngineVisibility(Bool visible);
};

class AudioManager
{
public:
	virtual void vslot00(void);
	virtual void vslot04(void);
	virtual void vslot08(void);
	virtual void vslot0C(void);
	virtual void vslot10(void);
	virtual void vslot14(void);
	virtual void vslot18(void);
	virtual void vslot1C(void);
	virtual void vslot20(void);
	virtual void vslot24(void);
	virtual void vslot28(void);
	virtual void vslot2C(void);
	virtual void vslot30(void);
	virtual void vslot34(void);
	virtual void vslot38(void);
	virtual void vslot3C(Int value);
};

class GlobalData
{
public:
	char m_pad000[0x1278];
	Bool m_field1278;                                                     // +0x1278
};

class TimedOperation;

// The one-pointer by-value holder built from the group name.
class Rva0038BD90NamedPtr
{
public:
	Rva0038BD90NamedPtr(AsciiString name);                                 // 0x0038BD90
	Rva0038BD90NamedPtr(const Rva0038BD90NamedPtr &other);
	~Rva0038BD90NamedPtr(void);

private:
	TimedOperation *m_value;
};

// postTimedOp's ledger row names the same one-pointer holder LoadGameFadeHolder.
class LoadGameFadeHolder;
Bool postTimedOp(LoadGameFadeHolder holder, void *key);
typedef Bool (*PostNamedOp)(Rva0038BD90NamedPtr holder, void *key);

class LoadScreen
{
public:
	virtual void vslot00(void);
	virtual void update(Int percent);
};

class GameLogic
{
public:
	Bool rva0038D100(void);
	__forceinline void callRva00382CC0(Int progress) // m_loadScreen->update(progress)
	{
		union { void (__cdecl *symbol)(); void (GameLogic::*member)(Int); } c;
		c.symbol = &__identifier("?bfmeForward@Gen_00382CC0@@QAEXPAX@Z");
		(this->*c.member)(progress);
	}
	void destroyLoadScreen(void);                                         // 0x00382CE0

	char m_pad000[0x3c];
	UnsignedInt m_frame;                                                  // +0x3C
	char m_pad040[0x70 - 0x40];
	AsciiString m_string70;                                               // +0x70
	char m_pad074[0x94 - 0x74];
	Bool m_field94;                                                       // +0x94
	Bool m_field95;                                                       // +0x95
	char m_pad096[0x10c - 0x96];
	Int m_gameMode;                                                       // +0x10C
	char m_pad110[0x118 - 0x110];
	LoadScreen *m_loadScreen;                                             // +0x118
};

extern GameEngine *TheGameEngine;
extern NetworkInterface *TheNetwork;
extern GameLogic *TheGameLogic;
extern Display *TheDisplay;
extern GlobalData *TheWritableGlobalData;
extern "C" WindowManager *__identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A");
#define g_theWindowManager __identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A")
extern Mouse *TheMouse;
extern AudioManager *TheAudio;
Real g_Va012F089C;
extern UnsignedInt fadeQueueKey;

// ?rva0038D100@GameLogic@@QAE_NXZ
// Queues the fade operation under a group name.  The name's temporary has to
// live in this helper's scope: retail gives it a stack slot apart from the
// scoped guard's, which a braced local in the body does not.
static __forceinline void postFadeOp(const AsciiString &groupName)
{
	((PostNamedOp)postTimedOp)(groupName, &fadeQueueKey);
}

Bool GameLogic::rva0038D100(void)
{
	if (!m_field94)
		return true;

	TheGameEngine->vslot40();

	if (TheNetwork && !TheNetwork->_bfme_isWaitingForPlayers())
	{
		Int mode = m_gameMode;
		if (mode == 2 || mode == 6 || mode == 1 || mode == 5)
		{
			UnsignedInt frame = TheGameLogic->m_frame;
			if (frame < 6)
			{
				if (frame >= 5)
				{
					if (m_loadScreen)
						m_loadScreen->update(100);
					return true;
				}
				callRva00382CC0((Int)g_Va012F089C);
				g_Va012F089C += 0.25f;
				return true;
			}
		}
	}

	Bool restoreMouse = false;
	m_field94 = false;

	if (m_loadScreen && TheDisplay->vslotF0() && !TheWritableGlobalData->m_field1278)
	{
		if (m_field95)
		{
			{
				Rva00382960 guard;
				TheTransitionHandler->vslot10();
				TheTransitionHandler->setGroup("FadeWholeScreen", false);
				TheTransitionHandler->callRva004893C0();
				TheTransitionHandler->vslot14();
			}
			while (TheDisplay->vslotF0() && TheDisplay->pct() < 100 && !TheTransitionHandler->isFinished())
			{
				TheGameEngine->vslot40();
				Sleep(1);
			}
			TheDisplay->bfmeStopMovie();
			TheTransitionHandler->reverse("FadeWholeScreen");
			TheTransitionHandler->vslot14();
			TheTransitionHandler->callRva004893D0();
			m_field95 = false;
			restoreMouse = true;
		}
		else
		{
			switch (m_gameMode)
			{
				case 0:
				case 7:
					g_theWindowManager->bfme_hideBackground(true);
					if (m_string70.isNotEmpty())
					{
						TheTransitionHandler->setGroup("FadeWholeScreen", false);
						TheTransitionHandler->callRva004893C0();
						while (TheDisplay->vslotF0() && TheDisplay->pct() < 100 && !TheTransitionHandler->isFinished())
						{
							TheGameEngine->vslot40();
							Sleep(5);
						}
						destroyLoadScreen();
						if (m_string70.isNotEmpty())
						{
							TheDisplay->vslotE8(m_string70, 1, 0x30);
							postFadeOp("FadeWholeScreen");
							{
								union { void (__cdecl *symbol)(); void (AsciiString::*member)(void); } c;
								c.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
								(m_string70.*c.member)();
							}
						}
						else
						{
							TheDisplay->vslotEC();
							TheTransitionHandler->callRva004893D0();
						}
					}
					else
					{
						TheDisplay->vslotEC();
						TheTransitionHandler->callRva004893D0();
						restoreMouse = true;
					}
					break;

				case 2:
				case 3:
				case 6:
					TheTransitionHandler->setGroup("FadeWholeScreen", false);
					TheTransitionHandler->callRva004893C0();
					TheTransitionHandler->vslot14();
					while (TheDisplay->vslotF0() && TheDisplay->pct() < 100 && !TheTransitionHandler->isFinished())
					{
						TheGameEngine->vslot40();
						Sleep(5);
					}
					postFadeOp("FadeWholeScreen");
					TheTransitionHandler->vslot14();
					break;

				case 4:
					TheTransitionHandler->vslot10();
					if (!g_theWindowManager || !g_theWindowManager->m_field1B8)
					{
						TheTransitionHandler->setGroup("FadeWholeScreen", false);
						TheTransitionHandler->vslot14();
						while (TheDisplay->vslotF0() && TheDisplay->pct() < 100 && !TheTransitionHandler->isFinished())
						{
							TheGameEngine->vslot40();
							Sleep(1);
						}
					}
					restoreMouse = true;
					break;

				default:
					TheDisplay->vslotEC();
					TheTransitionHandler->callRva004893D0();
					restoreMouse = true;
					break;
			}
		}
	}
	else
	{
		restoreMouse = true;
	}

	if (m_loadScreen)
		destroyLoadScreen();
	if (restoreMouse)
		TheMouse->_bfme_setEngineVisibility(true);
	TheDisplay->m_field111 = false;
	TheGameEngine->vslot40();
	if (TheAudio)
		TheAudio->vslot3C(0);
	return true;
}
