// Open-BFME5 conversions.

class BfmeX1068;

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class BfmeR1068
{
public:
	__forceinline void bfmeRun1068(BfmeX1068 *a, char *b, int c, char *d, char *e, char *f, char *g, char *h)
	{
		union { void (*symbol)(); void (BfmeR1068::*member)(BfmeX1068 *a, char *b, int c, char *d, char *e, char *f, char *g, char *h); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(a, b, c, d, e, f, g, h);
	}
};

// Retail 0x012F19E8 is the game-wide manager pointer EA defines as
// `WindowManager *g_rva012F19E8WindowManager` in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp. This TU only needs
// the run() through it, so the pointee stays the local BfmeR1068 view and the
// access is cast at the use.
class WindowManager;

extern WindowManager *g_rva012F19E8WindowManager;

// The global at 0x012B7D80 is EA's `int g_aptPalantirWindow` (defined once in
// game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptPalantir.cpp). This
// TU only pushes its address as the run() interface argument, so the int is
// cast at the use and the pushed bytes stay identical.
extern int g_aptPalantirWindow;
#define g_bfmeFmtD1068 "%d"

extern "C" __declspec(dllimport) int __cdecl sprintf(char *b, char *f, int a);

void bfmeGo1068A(int a, int b)
{
	int v = b;

	if (!v)
		v = 1;
	sprintf((char *)&b, g_bfmeFmtD1068, a + 1);
	sprintf((char *)&a, g_bfmeFmtD1068, v);
	((BfmeR1068 *)g_rva012F19E8WindowManager)->bfmeRun1068((BfmeX1068 *)g_aptPalantirWindow, "SetHeroSelectButtonHealthBar", 2, (char *)&b, (char *)&a, 0, 0, 0);
}

void bfmeGo1068B(int a, int b)
{
	int v = b;

	if (!v)
		v = 1;
	sprintf((char *)&b, g_bfmeFmtD1068, a + 1);
	sprintf((char *)&a, g_bfmeFmtD1068, v);
	((BfmeR1068 *)g_rva012F19E8WindowManager)->bfmeRun1068((BfmeX1068 *)g_aptPalantirWindow, "SetHeroSelectButtonRankProgress", 2, (char *)&b, (char *)&a, 0, 0, 0);
}
