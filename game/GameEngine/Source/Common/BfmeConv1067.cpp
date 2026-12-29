// Open-BFME5 conversions.

class BfmeX1067;

// "%d", defined in BfmeConv799.cpp.
extern "C" const char bfmeFmtStrDZF[];

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class BfmeR1067
{
public:
	__forceinline void bfmeRun1067(BfmeX1067 *a, char *b, int c, char *d, char *e, char *f, char *g, char *h)
	{
		union { void (*symbol)(); void (BfmeR1067::*member)(BfmeX1067 *, char *, int, char *, char *, char *, char *, char *); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(a, b, c, d, e, f, g, h);
	}
};

// Retail 0x012F19E8 is the game-wide manager pointer EA defines as
// `WindowManager *g_rva012F19E8WindowManager` in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp. This TU only needs
// the run() through it, so the pointee stays the local BfmeR1067 view and the
// access is cast at the use.
class WindowManager;

extern WindowManager *g_rva012F19E8WindowManager;
extern "C" BfmeX1067 *__identifier("?g_aptLivingWorldWindowIndex@@3PAXA");
#define g_bfmeV1067 __identifier("?g_aptLivingWorldWindowIndex@@3PAXA")

// The global at 0x012B7D80 is EA's `int g_aptPalantirWindow` (defined once in
// game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/AptPalantir.cpp). This
// TU only pushes its address as the run() interface argument, so the int is
// cast at the use and the pushed bytes stay identical.  g_bfmeV1067 is a
// different global (0x012F49A8) and keeps its own name.
extern int g_aptPalantirWindow;
#define g_bfmeFmtD1067 ((char *)bfmeFmtStrDZF)
extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define g_bfmeLit1067 __identifier("?g_bfmeEmptyAscii@@3QBDB")

extern "C" __declspec(dllimport) int __cdecl _snprintf(char *b, unsigned int n, char *f, int a);
int Rva0009B4B0(int a, int b);
static __forceinline BfmeX1067 *bfmeMk1067(BfmeX1067 *a, BfmeX1067 *b)
{
	return (BfmeX1067 *)Rva0009B4B0((int)a, (int)b);
}

struct BfmeN1067
{
	char *m_bfme00;
};

void bfmeGo1067A(int a, BfmeN1067 *n)
{
	char buf[0x10];
	char *q;
	char *s;

	_snprintf(buf, 0x10, g_bfmeFmtD1067, a);
	q = n->m_bfme00;
	s = q ? q + 8 : g_bfmeLit1067;
	((BfmeR1067 *)g_rva012F19E8WindowManager)->bfmeRun1067((BfmeX1067 *)g_aptPalantirWindow, "CreateRadarPing", 2, buf, s, 0, 0, 0);
}

void bfmeGo1067B(int a, char b)
{
	char buf[0x10];
	char *s;

	_snprintf(buf, 0x10, g_bfmeFmtD1067, a);
	s = b ? "RegionConqueredNoticeEvil" : "RegionConqueredNoticeGood";
	union { void (*symbol)(); void (BfmeR1067::*member)(BfmeX1067 *, char *, int, char *, char *, char *, char *, char *); } call;
	call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
	(((BfmeR1067 *)g_rva012F19E8WindowManager)->*call.member)(bfmeMk1067(g_bfmeV1067, g_bfmeV1067), "CreateRegionConqueredNotice", 2, buf, s, 0, 0, 0);
}
