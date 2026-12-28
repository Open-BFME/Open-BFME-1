// Open-BFME5 conversions.

class BfmeX1065;

struct BfmeFl1065
{
	char m_bfmePad[4];
	float m_bfme04;
};

class BfmeLevelAN
{
public:
	char *bfmeBuildAN(unsigned int a, int b, int c, int d, int e, int f, int g, int h);
};

class BfmeR1065
{
public:
	virtual void bfmeSlot1065R_0(void);
	virtual void bfmeSlot1065R_1(void);
	virtual void bfmeSlot1065R_2(void);
	virtual void bfmeSlot1065R_3(void);
	virtual void bfmeSlot1065R_4(void);
	virtual void bfmeSlot1065R_5(void);
	virtual void bfmeSlot1065R_6(void);
	virtual void bfmeSlot1065R_7(void);
	virtual void bfmeSlot1065R_8(void);
	virtual void bfmeSlot1065R_9(void);
	virtual void bfmeSlot1065R_10(void);
	virtual BfmeFl1065 * bfmeSlot1065R_11(void);
};

// Retail 0x012F19E8 is the game-wide manager pointer EA defines as
// `WindowManager *g_rva012F19E8WindowManager` in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp. This TU only needs
// the run()/slot calls through it, so the pointee stays the local BfmeR1065 view
// and the access is cast at the use.
class WindowManager;

extern WindowManager *g_rva012F19E8WindowManager;
// The global at 0x012B7D80 is EA's `int g_aptPalantirWindow` (defined once in
// game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptPalantir.cpp). This
// TU only pushes its address as the run() interface argument, so the int is
// cast at the use and the pushed bytes stay identical.
extern int g_aptPalantirWindow;
#define g_bfmeFmtD1065 "%d"
#define g_bfmeFmtF1065 "SetSpellButtonState"
extern char *g_bfmeTbl1065[];

class BfmeH1065;

extern "C" __declspec(dllimport) int __cdecl sprintf(char *b, char *f, int a);
extern "C" BfmeX1065 *__cdecl __identifier("?bfmeAptLevel00465CE0@@YAHPAVBfmeH1065@@@Z")(BfmeH1065 *h) throw(...);
#define bfmeConv1065 __identifier("?bfmeAptLevel00465CE0@@YAHPAVBfmeH1065@@@Z")

class BfmeH1065
{
public:
	void bfmeGo1065B(int a, int b);
};

void BfmeH1065::bfmeGo1065B(int a, int b)
{
	sprintf((char *)&a, g_bfmeFmtD1065, a + 1);
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)bfmeConv1065(this), (int)g_bfmeFmtF1065, 2, (int)&a,
		(int)g_bfmeTbl1065[b], 0, 0, 0);
}

extern "C" __declspec(dllimport) int __cdecl _snprintf(char *b, unsigned int n, char *f, double d);

void bfmeGo1065C(int a)
{
	char buf[0x10];

	_snprintf(buf, 0x10, "%g", a * ((BfmeR1065 *)g_rva012F19E8WindowManager)->bfmeSlot1065R_11()->m_bfme04);
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)g_aptPalantirWindow, (int)"ShowHelpBox", 1, (int)buf, 0, 0, 0, 0);
}
