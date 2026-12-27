class AptPalantir
{
public:
	virtual void unused0();
	virtual void unused1();
	virtual void unused2();
	virtual void unused3();
	virtual void unused4();
	virtual void unused5();
	virtual void unused6();
	virtual void unused7();
	virtual void unused8();
	virtual void unused9();
	virtual void unused10();
	virtual void initialize();

	unsigned char m_unmodelled04[ 0x50 ];
	int m_jewelMode;
};

class WindowManager
{
public:
};

extern AptPalantir *TheAptPalantir;
// Retail global 0x012F19E8. EA's own name for this pointer; see
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp for the definition.
extern WindowManager *g_rva012F19E8WindowManager;
extern unsigned char g_aptPalantirClosed;
extern unsigned char g_aptPalantirShowRequested;
extern int g_aptPalantirWindow;
extern const char g_rva01080FC0[2];
extern const char g_rva01081238[];
extern "C" void __cdecl __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);

// ?aptPalantirOnInitialized@@YAXXZ
void aptPalantirOnInitialized()
{
	g_aptPalantirClosed = 0;
	g_aptPalantirShowRequested = 0;
	if( TheAptPalantir )
		TheAptPalantir->initialize();

	const char *jewel;
	switch( TheAptPalantir->m_jewelMode )
	{
		case 1:
			jewel = g_rva01080FC0;
			break;
		default:
			jewel = g_rva01081238;
			break;
	}
	union { void (*raw)(); char *(WindowManager::*member)(void *, const char *,
		int, void *, int, int, int, int); }
		add = { __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z") };
	(g_rva012F19E8WindowManager->*add.member)( (void *)g_aptPalantirWindow,
		"BrightenJewel", 1, (void *)jewel, 0, 0, 0, 0 );
}
