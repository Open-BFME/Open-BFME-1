#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
//
// BfmeAptScreenMainMenu constructor, retail 0x0051F3A0, 3409 bytes.
//
// The first-instance branch publishes the object at 0x012F49B4, registers the
// 26 fscommand callbacks of MainMenu.apt (22 plain Rva0051EDB0-held
// showAptScreen bindings, three Rva0051EE20-held showAptScreenWithArg bindings
// that all resolve to bfmeProvide 0x0051E9B0, and the
// Rva0051EE90-held RenderCredits binding through showPalantirScreen), pulls the
// map path through GetModuleFileNameW into the +0x268 TTD member, then bumps
// the TimesInGame counter and reads FlashTutorial through OptionPreferences.
//
// The +0x218 registry subobject is a real secondary base here: retail stores
// its vftable (0x011061C0) in constructor-initializer position between the
// primary store and the member initializers, and its presence is what makes
// the EH state numbering jump 0 -> 2 when the TTD member lands.

// by-value string plumbing, same shapes as AptScreenFactories.cpp
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

extern const unsigned short BFMEEmptyUnicodeString;

struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

class UnicodeString
{
public:
	UnicodeString() : m_data( 0 ) {}
	UnicodeString( const unsigned short *text );
	UnicodeString( const UnicodeString &other );
	~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }
	const unsigned short *str() const
	{
		return m_data ? (const unsigned short *)((char *)m_data + 8)
			: &BFMEEmptyUnicodeString;
	}

private:
	UnicodeStringData *m_data;
};


extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(
	void *module, unsigned short *filename, unsigned long size );

#include "../../../Include/Common/ScalarTypes/Int.h"
typedef unsigned char Bool;

class __multiple_inheritance FunctorTarget;
class __multiple_inheritance BfmeAptScreenMainMenu;
typedef void (BfmeAptScreenMainMenu::*FunctorMethod)( void );

// The registered addresses are retail's incremental-link thunks.
#define tutorialExitThunk j_00004985
void tutorialExitThunk();
#define loadCampaignThunk j_00005150
void loadCampaignThunk();
#define optionsThunk j_00014f7e
void optionsThunk();
#define loadGameThunk j_00019d21
void loadGameThunk();
#define multiplayerButtonPressedThunk j_0001c27e
void multiplayerButtonPressedThunk();
#define goodCampaignThunk j_00022b33
void goodCampaignThunk();
#define skirmishThunk j_00022f2f
void skirmishThunk();
#define evilCampaignThunk j_00029f4b
void evilCampaignThunk();
#define levelSelectThunk j_00036516
void levelSelectThunk();
#define acceptFireWallButtonThunk j_00038b0e
void acceptFireWallButtonThunk();
#define renderCreditsThunk j_0003ce1b
void renderCreditsThunk();
#define tutorialThunk j_0003d98d
void tutorialThunk();
#define battleSchoolThunk j_0003eecd
void battleSchoolThunk();
#define lanThunk j_0003f0cb
void lanThunk();
#define cancelFireWallButtonThunk j_00043554
void cancelFireWallButtonThunk();
#define continueCampaignThunk j_00043c9d
void continueCampaignThunk();

union BfmeObjectivesMethodBits
{
	FunctorMethod method;
	struct
	{
		void (*code)();
		int delta;
	} raw;
};

__forceinline FunctorMethod bfmeObjectivesMethodFromThunk( void (*code)() )
{
	BfmeObjectivesMethodBits bits;
	bits.raw.code = code;
	bits.raw.delta = 0;
	return bits.method;
}

// 16-byte bound-method payload: target, refcount slot, {code, delta}.
struct FunctorBinding
{
	FunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	unsigned int m_unmodelled;
	FunctorMethod m_method;
};

// the holder types ARE the callee parameter types: each binds a 16-byte
// FunctorBinding by value and builds in the callee's argument slot
class Rva0051EDB0FunctorHolder
{
public:
	Rva0051EDB0FunctorHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

class Rva0051EE20FunctorHolder
{
public:
	Rva0051EE20FunctorHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

class Rva0051EE90FunctorHolder
{
public:
	Rva0051EE90FunctorHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

#include "../../../Include/Common/bfme_table_slot.h"
#include "../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva0051E6B0Deleting, "??1BfmeThingBHG@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva0051E6B0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
// primary base, retail size through the +0x218 boundary
class _bfme_AptGameWindow
{
public:
	_bfme_AptGameWindow( void *context );
	BFME_TABLE_BASE
	virtual void _bfme_noop();
	void _bfme_showAptScreen( const AsciiString &name,
		Rva0051EDB0FunctorHolder callback );
	void _bfme_showAptScreenWithArg( const AsciiString &name, void *argument,
		Rva0051EE20FunctorHolder callback );

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
typedef void (_bfme_AptGameWindow::*Bfme_showAptScreenBodyFn)(const AsciiString &, Rva0051EDB0FunctorHolder);
static __forceinline Bfme_showAptScreenBodyFn bfme_showAptScreenBody()
{
	union { void (*symbol)(); Bfme_showAptScreenBodyFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
	return body.member;
}
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z")() throw(...);
typedef void (_bfme_AptGameWindow::*Bfme_showAptScreenWithArgBodyFn)(const AsciiString &, void *, Rva0051EE20FunctorHolder);
static __forceinline Bfme_showAptScreenWithArgBodyFn bfme_showAptScreenWithArgBody()
{
	union { void (*symbol)(); Bfme_showAptScreenWithArgBodyFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z");
	return body.member;
}

// the +0x218 registry subobject: a tracked 0x40-byte secondary base; novtable
// suppresses its own vftable store so only the derived's lands
class __declspec(novtable) Rva00465200GameWindow
{
public:
	Rva00465200GameWindow() {}
	virtual ~Rva00465200GameWindow();
	void showPalantirScreen( const AsciiString &name,
		Rva0051EE90FunctorHolder callback );

private:
	char m_unmodelled[ 0x3C ];
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?showPalantirScreen@Rva00465200GameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
typedef void (Rva00465200GameWindow::*ShowPalantirScreenBodyFn)(const AsciiString &, Rva0051EE90FunctorHolder);
static __forceinline ShowPalantirScreenBodyFn showPalantirScreenBody()
{
	union { void (*symbol)(); ShowPalantirScreenBodyFn member; } body;
	body.symbol = &__identifier("?showPalantirScreen@Rva00465200GameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
	return body.member;
}

class BfmeA1024
{
public:
	void bfmeGo1024A( int image, int logo );
};

struct Rva00579160Manager {};
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A (data_rows.csv,
// GUI/WindowManager.cpp); Rva00579160TheManager was only a pin.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
#define Rva00579160TheManager ( *(Rva00579160Manager **)&g_rva012F19E8WindowManager )

class ClientRoot4120
{
public:
	unsigned char m_pad[ 0xC6 ];
	unsigned char m_resolutionChangePending;
};

// Retail 0x012F1464 is EA's GameClient *TheGameClient, defined once in
// game/GameEngine/Source/GameClient/GameClient.cpp.  ClientRoot4120 is a
// TU-local view of that object reached through the canonical global.
class GameClient;
extern GameClient *TheGameClient;
static inline ClientRoot4120 *theClientRoot4120( void )
{
	return (ClientRoot4120 *)TheGameClient;
}

class GameTextInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09();
	virtual UnicodeString fetch( const char *label, bool *exists = 0 );
};

extern GameTextInterface *TheGameText;

// a tracked 4-byte member: empty store ctor, real dtor
#define RvaPtr27c BfmeTailV
class RvaPtr27c
{
public:
	RvaPtr27c() : m_v( 0 ) {}
	~RvaPtr27c();

private:
	void *m_v;
};

class BfmeAptFunctorMarker {};

struct Rva012F49B4Thing {};
class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;

class Mouse
{
public:
	void _bfme_setEngineVisibility( bool visible );
};

extern Mouse *TheMouse;

class GlobalData
{
public:
	unsigned char m_pad0[ 0xBB4 ];
	unsigned char m_shellMapOn;
	unsigned char m_pad1[ 0x20A ];
	unsigned char m_b0DBF;
};

extern GlobalData *TheWritableGlobalData;

class BfmeThingTTDBodyView {};
extern "C" void __identifier( "??1?$HashTemplateClass@IPAVMeshClass@@@@QAE@XZ" )() throw( ... );

class BfmeThingTTD
{
public:
	BfmeThingTTD();
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeThingTTD()
	{
		union { void ( *symbol )(); void ( BfmeThingTTDBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1?$HashTemplateClass@IPAVMeshClass@@@@QAE@XZ" );
		( ( ( BfmeThingTTDBodyView * )( void * )this )->*call.member )();
	}
	void initialize( const unsigned short *text, const unsigned short *path );

private:
	int m_bfme00;
	int m_bfme04;
	char m_bfme08;
	char m_bfme09;
	char m_bfme0a;
	char m_bfmePad;
	long m_bfmeHr;
	int m_bfme10;
};

class UserPreferences
{
public:
	virtual ~UserPreferences();
	virtual bool load( AsciiString filename );
	virtual bool write();
	Int getInt( AsciiString key, Int defaultValue ) const;
	void setInt( AsciiString key, Int val );
	bool getBool( AsciiString key, bool defaultValue ) const;
	void setBool( AsciiString key, bool val );

private:
	char m_map[ 0xC ];
	AsciiString m_filename;
};

class OptionPreferences : public UserPreferences
{
public:
	OptionPreferences();
	virtual ~OptionPreferences();
};

class __multiple_inheritance BfmeAptScreenMainMenu
	: public _bfme_AptGameWindow, public Rva00465200GameWindow,
	public BfmeAptFunctorMarker
{
public:
	BfmeAptScreenMainMenu( void *context );
	virtual ~BfmeAptScreenMainMenu();
	BFME_TABLE_SLOT( _bfme_noop, _bfme_AptGameWindow, "?destroy@?$Rva0051E6B0Deleting@$0A@@@QAEPAXI@Z" )

	void _bfme_onInitialized();
	void _bfme_credits();
	void _bfme_creditsExit();
	void _bfme_exitGame();
	void _bfme_loadReplay();
	void _bfme_onlineButtonPressed();
	void _bfme_stopGameMovie();
	void bfmeProvide( const char *name, void *argument, bool setting );
	void rva0051EFE0();

private:
	Bool m_b258;
	Bool m_b259;
	Bool m_b25a;
	Bool m_b25b;
	Bool m_b25c;
	Bool m_b25d;
	Bool m_b25e;
	Int m_z260;
	Int m_i264;
	BfmeThingTTD m_ttd;
	RvaPtr27c m_p27c;
};

// ??0BfmeAptScreenMainMenu@@QAE@PAX@Z
BfmeAptScreenMainMenu::BfmeAptScreenMainMenu( void *context )
	: _bfme_AptGameWindow( context ),
	m_b258( false ), m_b259( false ), m_b25a( false ), m_b25b( false ),
	m_b25c( false ), m_b25d( false ), m_b25e( false ),
	m_i264( theClientRoot4120() != 0 && theClientRoot4120()->m_resolutionChangePending != 0
		? 8 : 0 ),
	m_ttd()
{
	if( reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu) == 0 )
	{
		_bfme_AptGameWindow *registry = (_bfme_AptGameWindow *)( (char *)this + 0x218 );
		reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu) = (Rva012F49B4Thing *)this;

		{
			AsciiString logo( "LogoWithShadow" );
			AsciiString image( "Image" );
			((BfmeA1024 *)Rva00579160TheManager)->bfmeGo1024A(
				(int)&image, (int)&logo );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_onInitialized;
			AsciiString name( "AptMainMenu::OnInitialized" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( goodCampaignThunk );
			AsciiString name( "AptMainMenu::GoodCampaign" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( evilCampaignThunk );
			AsciiString name( "AptMainMenu::EvilCampaign" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( continueCampaignThunk );
			AsciiString name( "AptMainMenu::ContinueCampaign" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( loadCampaignThunk );
			AsciiString name( "AptMainMenu::LoadCampaign" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( skirmishThunk );
			AsciiString name( "AptMainMenu::Skirmish" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( optionsThunk );
			AsciiString name( "AptMainMenu::Options" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_credits;
			AsciiString name( "AptMainMenu::Credits" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_creditsExit;
			AsciiString name( "AptMainMenu::CreditsExit" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_exitGame;
			AsciiString name( "AptMainMenu::ExitGame" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( tutorialThunk );
			AsciiString name( "AptMainMenu::Tutorial" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( loadGameThunk );
			AsciiString name( "AptMainMenu::LoadGame" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_loadReplay;
			AsciiString name( "AptMainMenu::LoadReplay" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( levelSelectThunk );
			AsciiString name( "AptMainMenu::LevelSelect" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( lanThunk );
			AsciiString name( "AptMainMenu::LAN" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_onlineButtonPressed;
			AsciiString name( "AptMainMenu::OnlineButtonPressed" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( multiplayerButtonPressedThunk );
			AsciiString name( "AptMainMenu::MultiplayerButtonPressed" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( acceptFireWallButtonThunk );
			AsciiString name( "AptMainMenu::AcceptFireWallButton" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( cancelFireWallButtonThunk );
			AsciiString name( "AptMainMenu::CancelFireWallButton" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( battleSchoolThunk );
			AsciiString name( "AptMainMenu::BattleSchool" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( tutorialExitThunk );
			AsciiString name( "AptMainMenu::TutorialExit" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::_bfme_stopGameMovie;
			AsciiString name( "AptMainMenu::StopGameMovie" );
			(registry->*bfme_showAptScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::bfmeProvide;
			AsciiString name( "MainMenuLevel" );
			(registry->*bfme_showAptScreenWithArgBody())( name, (void *)0,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::bfmeProvide;
			AsciiString name( "MainMenuContinueCampaign" );
			(registry->*bfme_showAptScreenWithArgBody())( name, (void *)1,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenMainMenu::bfmeProvide;
			AsciiString name( "BlinkBattleSchoolOff" );
			(registry->*bfme_showAptScreenWithArgBody())( name, (void *)3,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}
		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( renderCreditsThunk );
			AsciiString name( "AptMainMenu::RenderCredits" );
			(this->*showPalantirScreenBody())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		unsigned short path[ 0x104 ] = { 0 };
		GetModuleFileNameW( 0, path, 0x208 );
		m_ttd.initialize(
			TheGameText->fetch( "GUI:Command&ConquerGenerals" ).str(), path );

		TheWritableGlobalData->m_b0DBF = 0;
		TheMouse->_bfme_setEngineVisibility( false );

		OptionPreferences prefs;
		int count = prefs.getInt( AsciiString( "TimesInGame" ), 0 ) + 1;
		prefs.setInt( AsciiString( "TimesInGame" ), count );
		m_b25d = prefs.getBool( AsciiString( "FlashTutorial" ), true );
		if( count > 5 && m_b25d )
		{
			m_b25d = false;
			prefs.setBool( AsciiString( "FlashTutorial" ), false );
		}
		prefs.write();

		if( !TheWritableGlobalData->m_shellMapOn )
			m_b25a = true;
	}
}

BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;

// ---------------------------------------------------------------------------
// Retail 0x0051EFE0 (381 bytes): BfmeAptScreenMainMenu primary-vtable slot 12
// (+0x30, through ILT 0x00026B2A). Unless the screen at +0x27C is
// "CreditsMenu", it closes credits (helper 0x0051D690) or reverses the
// PreParchmentMapFade_StartNew transition, clears TheShell+0x59, and while
// +0x264 holds 8 (the resolution-change state the constructor sets) it puts
// up the GUI:ValidateDisplayMode prompt with two bound-method callbacks
// (ILTs 0x0001B932 / 0x0003512A), a 10-second timeout and a visible cursor.
// No name survives for the slot, so the method keeps its address.
class GameWindowTransitionsHandler
{
public:
	void reverse( AsciiString groupName );
};
extern GameWindowTransitionsHandler *TheTransitionHandler;

class Shell
{
public:
	unsigned char m_pad[ 0x59 ];
	Bool m_b59;
};
extern Shell *TheShell;

class Rva0051D690
{
public:
	void apply();
};

void bfmeSetVNH( float seconds );

class Rva0051EF00FunctorHolder
{
public:
	Rva0051EF00FunctorHolder( FunctorBinding binding );
	Rva0051EF00FunctorHolder( const Rva0051EF00FunctorHolder & );
	~Rva0051EF00FunctorHolder();
	void *m_ptr;
};

class Rva0051EF70FunctorHolder
{
public:
	Rva0051EF70FunctorHolder( FunctorBinding binding );
	Rva0051EF70FunctorHolder( const Rva0051EF70FunctorHolder & );
	~Rva0051EF70FunctorHolder();
	void *m_ptr;
};

class UnicodeStringYX;
struct Rva522990RefPtr;
void Rva00522990ConfigureMessageBox( int, const UnicodeStringYX &,
	const UnicodeStringYX &, Rva522990RefPtr, Rva522990RefPtr );
typedef void (__cdecl *Rva0051EFE0MessageCall)( int, const UnicodeString &,
	const UnicodeString &, Rva0051EF00FunctorHolder, Rva0051EF70FunctorHolder );

void j_0001b932();	// existing 5-byte address identity, routes to 0x0051D2E0
void j_0003512a();	// existing 5-byte address identity, routes to 0x0051D300

void BfmeAptScreenMainMenu::rva0051EFE0()
{
	if( ((const StringBase<char> *)&m_p27c)->compare( "CreditsMenu" ) == 0 )
		return;

	if( m_b25b )
		((Rva0051D690 *)this)->apply();
	else if( m_b25c )
		TheTransitionHandler->reverse( AsciiString( "PreParchmentMapFade_StartNew" ) );
	TheShell->m_b59 = false;

	if( m_i264 != 8 )
		return;

	union { FunctorMethod method; struct { unsigned code; int delta; } words; } a, c;
	m_b25e = false;
	a.words.code = (unsigned)&j_0003512a; a.words.delta = 0;
	c.words.code = (unsigned)&j_0001b932; c.words.delta = 0;
	((Rva0051EFE0MessageCall)&Rva00522990ConfigureMessageBox)( 2,
		TheGameText->fetch( "GUI:ValidateDisplayModeTitle" ),
		TheGameText->fetch( "GUI:ValidateDisplayModeMessage" ),
		Rva0051EF00FunctorHolder( FunctorBinding( c.method, (FunctorTarget *)this ) ),
		Rva0051EF70FunctorHolder( FunctorBinding( a.method, (FunctorTarget *)this ) ) );
	bfmeSetVNH( 10.0f );
	TheMouse->_bfme_setEngineVisibility( true );
}
