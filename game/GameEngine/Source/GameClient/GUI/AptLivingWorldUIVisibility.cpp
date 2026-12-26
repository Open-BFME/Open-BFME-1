// BFME's Living World screen is an APT window.  These paired helpers preserve
// the screen's one-time show/hide state around WindowManager's indexed API.

class WindowManager
{
public:
	bool showAptWindow( int index );
	bool hideAptWindow( int index );
};

// Retail global 0x012F19E8. EA's own name for this pointer; see
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp for the definition.
extern WindowManager *g_rva012F19E8WindowManager;
unsigned char g_aptLivingWorldVisible = 0;
unsigned char g_aptLivingWorldInitialized = 0;
extern int g_aptLivingWorldWindowIndex;

int AptLivingWorldWindowIndex( int low, int high );

void showAptLivingWorldUI()
{
	if( !g_aptLivingWorldVisible )
	{
		g_rva012F19E8WindowManager->showAptWindow(
			AptLivingWorldWindowIndex( g_aptLivingWorldWindowIndex,
				g_aptLivingWorldWindowIndex ) );
		g_aptLivingWorldVisible = true;
	}
}

void hideAptLivingWorldUI()
{
	if( g_aptLivingWorldVisible )
	{
		g_rva012F19E8WindowManager->hideAptWindow(
			AptLivingWorldWindowIndex( g_aptLivingWorldWindowIndex,
				g_aptLivingWorldWindowIndex ) );
		g_aptLivingWorldVisible = false;
		g_aptLivingWorldInitialized = false;
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?AptLivingWorldWindowIndex@@YAHHH@Z=?Rva0009B4B0@@YAHHH@Z")
#pragma comment(linker, "/alternatename:?g_aptLivingWorldWindowIndex@@3HA=?g_aptLivingWorldWindowIndex@@3PAXA")
