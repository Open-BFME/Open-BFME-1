// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// BFME registers two global callbacks for BannerUI.apt once the window manager
// exists.  The callback holder owns the retail ref-counted wrapper created by
// the one-argument constructor at 0x0085FC20.

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text );
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
};

typedef void (__cdecl *BannerAptCallback)();

class BannerAptCallbackHolder
{
public:
	BannerAptCallbackHolder( BannerAptCallback callback );

private:
	void *m_callback;
};

class WindowManager
{
public:
	void registerAptCallback( const BFMERetailAsciiString &name,
		BannerAptCallbackHolder callback );
};

// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager
bool g_bannerAptCallbacksRegistered = 0;
extern void __cdecl bannerAptOnInitialized();
extern void __cdecl bannerAptOnButton();

void registerBannerAptCallbacks()
{
	if( g_theWindowManager && !g_bannerAptCallbacksRegistered )
	{
		{
			BFMERetailAsciiString name( "AptBannerUI::OnInitialized" );
			g_theWindowManager->registerAptCallback(
				name, bannerAptOnInitialized );
		}

		if( g_theWindowManager )
		{
			BFMERetailAsciiString name( "AptBannerUI::OnBttnBanner" );
			g_theWindowManager->registerAptCallback(
				name, bannerAptOnButton );
		}

		g_bannerAptCallbacksRegistered = true;
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?registerAptCallback@WindowManager@@QAEXABVBFMERetailAsciiString@@VBannerAptCallbackHolder@@@Z=?bindShown@WindowManager@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")
#pragma comment(linker, "/alternatename:?bannerAptOnButton@@YAXXZ=?bfmeGoDXI@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:?bannerAptOnInitialized@@YAXXZ=?Rva0050D3B0@@YAXXZ")
