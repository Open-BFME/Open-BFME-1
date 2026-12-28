// Open-BFME5 conversions.

class BfmeX1070;

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class BfmeR1070
{
public:
	__forceinline void bfmeRun1070(BfmeX1070 *a, char *b, int c, char *d, char *e, char *f, char *g, char *h)
	{
		union { void (*symbol)(); void (BfmeR1070::*member)(BfmeX1070 *, char *, int, char *, char *, char *, char *, char *); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(a, b, c, d, e, f, g, h);
	}
};

// The global at 0x012F19E8 is EA's
// `WindowManager *g_rva012F19E8WindowManager` (defined in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp); BfmeR1070 is this
// TU's view of the same object, so the uses cast.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

// The global at 0x012B7D80 is EA's `int g_aptPalantirWindow` (defined once in
// game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptPalantir.cpp). This
// TU only pushes its address as the run() interface argument, so the int is
// cast at the use and the pushed bytes stay identical.
extern int g_aptPalantirWindow;


class BfmeSub1070
{
public:
	virtual void bfmeSlot1070S_0(void);
	virtual void bfmeSlot1070S_1(void);
};

class BfmeG1070
{
public:
	virtual void bfmeSlot1070G_0(void);
	virtual void bfmeSlot1070G_1(void);
	virtual void bfmeSlot1070G_2(void);
	virtual void bfmeSlot1070G_3(void);
	virtual void bfmeSlot1070G_4(void);
	virtual void bfmeSlot1070G_5(void);
	virtual void bfmeSlot1070G_6(void);
	virtual void bfmeSlot1070G_7(void);
	virtual void bfmeSlot1070G_8(void);
	virtual void bfmeSlot1070G_9(void);
	virtual void bfmeSlot1070G_10(void);
	virtual void bfmeSlot1070G_11(void);
	virtual void bfmeSlot1070G_12(void);
	virtual void bfmeSlot1070G_13(void);
};

class LANAPI;
extern LANAPI *TheLAN;

extern "C" void __identifier("?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ")() throw(...);
class BfmeT1070
{
public:
	__forceinline void bfmeTail1070(void)
	{
		union { void (*symbol)(); void (BfmeT1070::*member)(void); } call;
		call.symbol = &__identifier("?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ");
		(this->*call.member)();
	}
};

class GameEngine;
extern GameEngine *TheGameEngine;


class BfmeQ1070
{
public:
	void bfmeGo1070A(void);
	char m_bfmePad[0x250];
	BfmeX1070 *m_bfme250;
	char m_bfmePad1[8];
	BfmeSub1070 m_bfmeSub;
	char m_bfmePad2[0x148];
	int m_bfme3a8;
};

void BfmeQ1070::bfmeGo1070A(void)
{
	if (!g_rva012F19E8WindowManager || !m_bfme3a8)
		return;
	m_bfme3a8 = 0;
	m_bfmeSub.bfmeSlot1070S_1();
	if (TheLAN)
		reinterpret_cast<BfmeG1070 *>(TheLAN)->bfmeSlot1070G_13();
	(*reinterpret_cast<BfmeT1070 **>(&TheGameEngine))->bfmeTail1070();
	((BfmeR1070 *)g_rva012F19E8WindowManager)->bfmeRun1070(m_bfme250, "CancelGame", 0, 0, 0, 0, 0, 0);
}

extern "C" __declspec(dllimport) int __cdecl sprintf(char *b, char *f, int a);



void bfmeGo1070B(float a)
{
	char buf[0x10];
	int n = 1 - (int)(a * -100.0f);

	if (n < 1)
		n = 1;
	else if (n > 100)
		n = 100;
	sprintf(buf, "%d", n);
	((BfmeR1070 *)g_rva012F19E8WindowManager)->bfmeRun1070((BfmeX1070 *)g_aptPalantirWindow, "SetRankProgressBar", 1, buf, 0, 0, 0, 0);
}
