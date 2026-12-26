// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// MainMenu.apt multiplayer button callback, retail 0x0051DB30. The main menu
// constructor pushes the selector string "AptMainMenu::MultiplayerButtonPressed"
// at retail 0x0051FB59 and loads this body's ILT thunk right after. The thunk
// order rules out that exact method name, so this one carries the address.

template <typename T> class StringBase
{
	friend class UnicodeString;

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	~StringBase();
	void releaseBuffer();

	void *m_data;
};

struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

class UnicodeString
{
public:
	UnicodeString() : m_data( 0 ) {}
	UnicodeString( const UnicodeString &other )
	{
		((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
			*(const StringBase<unsigned short> *)&other );
	}
	// Retail calls releaseBuffer (0x008881D0) directly, not the 0x0005EEA0 stub.
	~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

private:
	UnicodeStringData *m_data;
};

class BfmeStringLiteralBase
{
	friend class BFMERetailAsciiString;

private:
	BfmeStringLiteralBase( const char *text );
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text )
	{
		((BfmeStringLiteralBase *)this)->BfmeStringLiteralBase::BfmeStringLiteralBase(
			text );
	}
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	char *m_data;
};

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
	void bfme_setAptText( const BFMERetailAsciiString &name, const UnicodeString &text );
	void fire( void *target, const char *name, int a, int b, int c, int d, int e, int f );
};

extern Rva00579160Manager *Rva00579160TheManager;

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
				BFMERetailAsciiString name( "APT:FirewallPopUpMessage" );
				Rva00579160TheManager->bfme_setAptText(
					name, TheGameText->fetch( "GUI:FirewallPopUpMessage" ) );
			}
			{
				BFMERetailAsciiString name( "APT:FirewallPopUpTitle" );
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
