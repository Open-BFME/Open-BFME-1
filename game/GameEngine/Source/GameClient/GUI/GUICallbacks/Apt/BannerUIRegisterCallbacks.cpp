// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BFME registers two global callbacks for BannerUI.apt once the window manager
// exists.  The callback holder owns the retail ref-counted wrapper created by
// the one-argument constructor at 0x0085FC20.

#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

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
};
// Retail registers through ILT 0x00023083. The class of the callback holder is not
// known, so the call names the thunk.
extern void j_00023083();
typedef void ( WindowManager::*RegisterAptCallbackFn )( const AsciiString &, BannerAptCallbackHolder );
static __forceinline RegisterAptCallbackFn registerAptCallbackFn()
{
	union { void ( *symbol )(); RegisterAptCallbackFn member; } call;
	call.symbol = j_00023083;
	return call.member;
}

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
			AsciiString name( "AptBannerUI::OnInitialized" );
			( g_theWindowManager->*registerAptCallbackFn() )(
				name, bannerAptOnInitialized );
		}

		if( g_theWindowManager )
		{
			AsciiString name( "AptBannerUI::OnBttnBanner" );
			( g_theWindowManager->*registerAptCallbackFn() )(
				name, bannerAptOnButton );
		}

		g_bannerAptCallbacksRegistered = true;
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bannerAptOnButton@@YAXXZ=?bfmeGoDXI@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:?bannerAptOnInitialized@@YAXXZ=?Rva0050D3B0@@YAXXZ")
