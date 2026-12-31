// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// MainMenu.apt multiplayer button callback, retail 0x0051DB30. The main menu
// constructor pushes the selector string "AptMainMenu::MultiplayerButtonPressed"
// at retail 0x0051FB59 and loads this body's ILT thunk right after. The thunk
// order rules out that exact method name, so this one carries the address.

#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"

// Retail releases the string directly through StringBase at 0x008881D0.
inline UnicodeString::~UnicodeString()
{
	reinterpret_cast<StringBase<unsigned short> *>(this)->releaseBuffer();
}

class BfmeStringLiteralBase
{
	friend class AsciiString;

private:
	BfmeStringLiteralBase( const char *text );
};

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual UnicodeString fetch( const char *label, bool *exists = 0 );
};

extern GameTextInterface *TheGameText;

// The firewall helper; layout as in BfmeThingTTDAppIsEnabled.cpp (0x00690B70).
class BfmeThingTTD
{
public:
	bool applicationIsEnabled();

	const unsigned short *m_name;
	const unsigned short *m_imageFileName;
	bool m_initialized;
	bool m_applicationEnabled;
	bool m_firewallEnabled;
	char m_pad0b;
	long m_comResult;
	void *m_profile;
};

struct Rva00579160Manager
{
public:
	void bfme_setAptText( const AsciiString &name, const UnicodeString &text );
	void fire( void *target, const char *name, int a, int b, int c, int d, int e, int f );
};

// Retail global 0x012F19E8; canonical definition in GameClient/GUI/WindowManager.cpp.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
#define Rva00579160TheManager ((Rva00579160Manager *)g_rva012F19E8WindowManager)

class BfmeAptScreenMainMenu
{
public:
	void rva0051DB30MultiplayerButtonPressed( const char *name );

private:
	char m_unmodelled[ 0x250 ];
	void *m_target;
	char m_padding[ 0x14 ];
	BfmeThingTTD m_firewall;
};

void BfmeAptScreenMainMenu::rva0051DB30MultiplayerButtonPressed( const char *name )
{
	(void)name;
	// The two direct starts each call fire() on their own. The compiler merges them,
	// but both count when it hands out scratch registers for the texts below.
	if( m_firewall.m_initialized )
	{
		if( m_firewall.applicationIsEnabled() )
		{
			Rva00579160TheManager->fire(
				m_target, "StartMultiplayerNav", 0, 0, 0, 0, 0, 0 );
		}
		else
		{
			{
				AsciiString name( "APT:FirewallPopUpMessage" );
				Rva00579160TheManager->bfme_setAptText(
					name, TheGameText->fetch( "GUI:FirewallPopUpMessage" ) );
			}
			{
				AsciiString name( "APT:FirewallPopUpTitle" );
				Rva00579160TheManager->bfme_setAptText(
					name, TheGameText->fetch( "GUI:FirewallPopUpTitle" ) );
			}
			Rva00579160TheManager->fire(
				m_target, "FirewallMessageOpen", 0, 0, 0, 0, 0, 0 );
		}
	}
	else
	{
		Rva00579160TheManager->fire(
			m_target, "StartMultiplayerNav", 0, 0, 0, 0, 0, 0 );
	}
}

// Retail reaches these callees at the addresses below, where the matched bodies
// carry the names on the right.
// 0x0046CBF0
#pragma comment(linker, "/alternatename:?bfme_setAptText@Rva00579160Manager@@QAEXABVAsciiString@@ABVUnicodeString@@@Z=?bfme_setAptText@WindowManager@@QAEXABVAsciiString@@ABVUnicodeString@@@Z")
