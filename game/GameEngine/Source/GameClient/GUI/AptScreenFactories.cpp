#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
#include <list>
#include <vector>

// Retail 0x00888600: the UnicodeString spelling is the StringBase body.
#pragma comment(linker, "/alternatename:?concat@UnicodeString@@QAEXPBGH@Z=?concat@?$StringBase@G@@QAEXPBGH@Z")

// FILE: AptScreenFactories.cpp ///////////////////////////////////////////////
//
// BFME-only. Fifteen ninety-eight-byte factories sit between 0x00104AC0 and
// 0x001051C0, one per .apt screen, and a table in .data pairs each with its
// screen name. Each is the same three lines: new a screen object of a fixed
// size, hand the argument to its constructor, return the pointer or null if the
// allocation failed.
//
// The table gives the screen, not the function, so the C++ names here are ours.
// The sizes and the constructor addresses are read off the retail bodies, and
// each object is described only by its size - nothing in these bodies touches a
// member, so there is no layout to recover and none is invented.
//
// Objectives.apt and PlayerStatus.apt share one factory at 0x00104F40; the two
// table entries point at the same body.
//
///////////////////////////////////////////////////////////////////////////////

// LoadScreen.apt, retail 0x00104AC0, object 0x258 bytes.
class BfmeAptScreenLoadScreen
{
public:
	BfmeAptScreenLoadScreen( void *context );

private:
	char m_unmodelled[ 0x258 ];
};

// ?createAptScreenLoadScreen@@YGPAXPAX@Z
void * __stdcall createAptScreenLoadScreen( void *context )
{
	return new BfmeAptScreenLoadScreen( context );
}

// LanLobby.apt, retail 0x00104B40, object 0x3DC bytes.
class BfmeAptScreenLanLobby
{
public:
	BfmeAptScreenLanLobby( void *context );

private:
	char m_unmodelled[ 0x3DC ];
};

// ?createAptScreenLanLobby@@YGPAXPAX@Z
void * __stdcall createAptScreenLanLobby( void *context )
{
	return new BfmeAptScreenLanLobby( context );
}

// MainMenu.apt, retail 0x00104BC0, object 0x280 bytes.
class BfmeAptScreenMainMenu
{
public:
	BfmeAptScreenMainMenu( void *context );

private:
	char m_unmodelled[ 0x280 ];
};

// ?createAptScreenMainMenu@@YGPAXPAX@Z
void * __stdcall createAptScreenMainMenu( void *context )
{
	return new BfmeAptScreenMainMenu( context );
}

// OnlineShell.apt, retail 0x00104C40, object 0x280 bytes.
class BfmeAptScreenOnlineShell
{
public:
	BfmeAptScreenOnlineShell( void *context );

private:
	char m_unmodelled[ 0x280 ];
};

// ?createAptScreenOnlineShell@@YGPAXPAX@Z
void * __stdcall createAptScreenOnlineShell( void *context )
{
	return new BfmeAptScreenOnlineShell( context );
}

// Options.apt, retail 0x00104CC0, object 0x310 bytes.
class BfmeAptScreenOptions
{
public:
	BfmeAptScreenOptions( void *context );

private:
	char m_unmodelled[ 0x310 ];
};

// ?createAptScreenOptions@@YGPAXPAX@Z
void * __stdcall createAptScreenOptions( void *context )
{
	return new BfmeAptScreenOptions( context );
}

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

public:
	void set( const StringBase<T> &other );
	void trim();

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	void *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString
{
public:
	static UnicodeString TheEmptyString;

	UnicodeString() : m_data( 0 ) {}
	// Retail calls the base constructor at 0x00888DE0 here.
	__forceinline UnicodeString( const unsigned short *text )
	{
		((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase( text );
	}
	UnicodeString( const UnicodeString &other )
	{
		((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
			*(const StringBase<unsigned short> *)&other );
	}
	~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }
	void format( UnicodeString format, ... );
	void format( const unsigned short *format, ... );
	void concat( const unsigned short *text, int length );
	void set( const UnicodeString &other )
	{
		((StringBase<unsigned short> *)this)->set(
			*(const StringBase<unsigned short> *)&other );
	}
	void trim()
	{
		((StringBase<unsigned short> *)this)->trim();
	}
	bool isEmpty() const { return !m_data || m_data->m_length == 0; }
const unsigned short *str() const
{
	static const unsigned short TheNullChr = 0;
	return m_data ? (const unsigned short *)((char *)m_data + 8)
		: &TheNullChr;
}

private:
	UnicodeStringData *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}
	void format( AsciiString format, ... );
	void concat( const char *text, int length );
	const char *str() const
	{
		static const char TheNullChr = 0;
		return m_data ? (const char *)m_data + 8 : &TheNullChr;
	}
};

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const unsigned short *text );
extern "C" __declspec(dllimport) int __cdecl atoi( const char *text );
extern "C" int __cdecl strcmp( const char *left, const char *right );
extern "C" char * __cdecl strcpy( char *destination, const char *source );
extern "C" void * __cdecl memset( void *destination, int value, unsigned int count );
extern "C" __declspec(dllimport) int __cdecl sprintf(
	char *destination, const char *format, ... );

extern "C" int __cdecl __identifier("?rva0066b3e0@@YAHHH@Z")( int slot, int localSlot ) throw(...);
#define untranslatedSlotPosition __identifier("?rva0066b3e0@@YAHHH@Z")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	void *winGetUserData();
	int winHide( bool hide );
	int winEnable( bool enable );
};
UnicodeString GadgetTextEntryGetText( GameWindow *textEntry );
void GadgetTextEntrySetText( GameWindow *textEntry, UnicodeString text );
void GadgetListBoxReset( GameWindow *listBox );
__declspec(noinline) void BfmeGadgetListBoxSetAudioFeedback( GameWindow *listBox, bool enabled );
int GadgetListBoxAddEntryText( GameWindow *listBox, UnicodeString text, int color,
	int row, int column = -1, bool overwrite = true );

// ?BfmeGadgetListBoxSetAudioFeedback@@YAXPAVGameWindow@@_N@Z
__declspec(noinline) void BfmeGadgetListBoxSetAudioFeedback( GameWindow *listBox, bool enabled )
{
	if ( listBox )
	{
		unsigned char *userData = (unsigned char *)listBox->winGetUserData();
		userData[ 0x10 ] = (unsigned char)enabled;
	}
}

class GameTextInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09();
	virtual UnicodeString fetch( const char *label, bool *exists = 0 );
};

extern GameTextInterface *TheGameText;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetworkInterface.h
class NetworkInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20();
	virtual void sendDisconnectChat( UnicodeString text );
	virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29();
	virtual void quitGame();
	virtual void voteForPlayerDisconnect( int slot );
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37();
	virtual unsigned int getLocalPlayerID();
	virtual UnicodeString getPlayerName( int player );
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
	virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
	virtual void slot56();
	virtual bool _bfme_isSlotLocalOrLive( int slot );
};

extern NetworkInterface *TheNetwork;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/LanguageFilter.h
class LanguageFilter
{
public:
	void filterLine( UnicodeString &line );
};

extern LanguageFilter *TheLanguageFilter;

// DisconnectScreen.apt, retail 0x00104D40, object 0x26C bytes.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/DisconnectMenu.h
class DisconnectMenu
{
public:
	void removePlayer( int slot, UnicodeString playerName );
	void sendChat( UnicodeString text );
	void setPlayerName( int slot, UnicodeString playerName );
	void setPlayerTimeoutTime( int slot, int percent );
};

extern "C" void __identifier( "?go@Rva0046B3B0@@QBEXXZ" )() throw( ... );
class WindowManager
{
public:
	void bfme_hideBackground( bool hide );
	__declspec( noinline ) void bfme_showBackground( int kind );
	void unidentified_000062DF();
	void bfme_setAptText( const AsciiString &name, const UnicodeString &text );
	__forceinline void unidentified_0001A483(  )
	{
		union { void (*symbol)(); void (WindowManager::*member)(  ); } call;
		call.symbol = &__identifier( "?go@Rva0046B3B0@@QBEXXZ" );
		(this->*call.member)(  );
	}
	void unidentified_00015235( int movie, const char *function, int argumentCount,
		const void *argument1, const void *argument2, int unused1, int unused2, int unused3 );

private:
	char m_bfmePrefix[ 0x1B8 ];
	int m_bfmePendingBackgroundKind;
	int m_bfmeRememberedBackgroundKind;
	int m_bfmeBackgroundMovie;
};

extern WindowManager *g_rva012F19E8WindowManager;
DisconnectMenu *TheDisconnectMenu = 0;
void _bfme_closeAptScreen( const AsciiString &name );

class Shell
{
public:
	void showShellMap( bool useShellMap );
};

extern Shell *TheShell;

void WindowManager::bfme_showBackground( int kind )
{
	int zero = 0;
	m_bfmePendingBackgroundKind = kind;

	switch( kind )
	{
	case 0:
		m_bfmePendingBackgroundKind = zero;
		break;
	case 2:
		m_bfmeRememberedBackgroundKind = zero;
		unidentified_00015235(
			m_bfmeBackgroundMovie, "ShowInGameBackground", zero,
			reinterpret_cast< const void * >( zero ),
			reinterpret_cast< const void * >( zero ), zero, zero, zero );
		break;
	case 1:
		m_bfmeRememberedBackgroundKind = zero;
		unidentified_00015235(
			m_bfmeBackgroundMovie, "ShowFrontEndBackground", zero,
			reinterpret_cast< const void * >( zero ),
			reinterpret_cast< const void * >( zero ), zero, zero, zero );
		break;
	}
}

class __multiple_inheritance FunctorTarget;
typedef void (FunctorTarget::*FunctorMethod)( void );

// The registered addresses are retail's incremental-link thunks.
#define onRollOutBttnSpellThunk j_000074af
void onRollOutBttnSpellThunk();
#define onBttnSpellThunk j_00010401
void onBttnSpellThunk();
#define onRollOverBttnSpellThunk j_0001692d
void onRollOverBttnSpellThunk();
#define totalCampaignScoreThunk j_0001cd37
void totalCampaignScoreThunk();
#define continueThunk j_0004785c
void continueThunk();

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

struct FunctorBinding
{
	FunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	unsigned int m_unmodelled;
	FunctorMethod m_method;
};

// The callback binding is a distinct overload axis in retail.  Its layout is
// the shared 16-byte binding payload; keeping the type distinct selects the
// Objectives/PlayerStatus wrapper constructors while the registry still takes
// its canonical common holder types.
struct BfmeObjectivesFunctorBinding
{
	BfmeObjectivesFunctorBinding( FunctorMethod method, FunctorTarget *target )
		: m_target( target ), m_method( method ) {}

	FunctorTarget *m_target;
	unsigned int m_unmodelled;
	FunctorMethod m_method;
};

class FunctorWrapperHead;

class Rva0050F840FunctorHolder
{
public:
	Rva0050F840FunctorHolder( FunctorBinding binding );
	Rva0050F840FunctorHolder( const BfmeObjectivesFunctorBinding &binding );

private:
	FunctorWrapperHead *m_ptr;
};

class Rva0050F8B0FunctorHolder
{
public:
	Rva0050F8B0FunctorHolder( FunctorBinding binding );
	Rva0050F8B0FunctorHolder( BfmeObjectivesFunctorBinding binding );

private:
	void *m_ptr;
};

#include "../../../Include/Common/bfme_table_slot.h"
#include "../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva00505B00Deleting, "??1GameWindow@@MAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva00505B00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?rva0050AA30@BfmeQuickMatchScreen@@QAEXPAX@Z")() throw(...);
class FunctorWrapperHead
{
public:
	FunctorWrapperHead() : m_refCount( 0 ) {}
	BFME_TABLE_BASE
	virtual ~FunctorWrapperHead() {}

	unsigned int m_refCount;
};

class Rva0050F920FunctorWrapper : public FunctorWrapperHead
{
public:
	Rva0050F920FunctorWrapper( const FunctorBinding &binding )
		: m_binding( binding ) {}

	FunctorBinding m_binding;
};

class Rva0050F920FunctorHolder
{
public:
	Rva0050F920FunctorHolder( FunctorBinding binding )
	{
		m_ptr = new Rva0050F920FunctorWrapper( binding );
		if( m_ptr )
			++m_ptr->m_refCount;
	}
	Rva0050F920FunctorHolder( const BfmeObjectivesFunctorBinding &binding );

private:
	FunctorWrapperHead *m_ptr;
};

void _bfme_setAptScreenRef( const AsciiString &name,
	Rva0050F840FunctorHolder callback );

class _bfme_AptGameWindow
{
public:
	_bfme_AptGameWindow( void *context );
	virtual ~_bfme_AptGameWindow();
	void _bfme_showAptScreen( const AsciiString &name,
		Rva0050F8B0FunctorHolder callback );
	void _bfme_showAptScreenWithArg( const AsciiString &name, void *argument,
		Rva0050F920FunctorHolder callback );

private:
	char m_unmodelled[ 0x254 ];
};

extern const void *BfmeAptScreenDisconnectScreenSecondaryVftable[];

class BfmeAptFunctorMarker {};

struct BfmeAptDisconnectTail
{
	int first;
	int second;
};

class __multiple_inheritance BfmeAptScreenDisconnectScreen
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	BfmeAptScreenDisconnectScreen( void *context );
	virtual ~BfmeAptScreenDisconnectScreen();
	int _bfme_checkMsg( int msg, void *control, void *data );
	void _bfme_getPlayerColor( const char *name, void *value, bool setting );
	void _bfme_onChatEnterText( const char *argument );
	void _bfme_onInitGadget( const char *name, void *argument, GameWindow *window );
	void _bfme_onInitialized( const char *argument );
	void _bfme_onKick( const char *argument );
	void _bfme_onQuit( const char *argument );

private:
	GameWindow *m_textDisplayControl;
	GameWindow *m_textEntryWindow;
	char m_unmodelledState;
	bool m_isQuitting;
	char m_unmodelledTail[ 0xA ];
};

BfmeAptScreenDisconnectScreen::BfmeAptScreenDisconnectScreen( void *context )
	: _bfme_AptGameWindow( context )
{
	*(const void ***)( (char *)this + 0x218 ) = BfmeAptScreenDisconnectScreenSecondaryVftable;
	m_textDisplayControl = 0;
	m_textEntryWindow = 0;
	m_unmodelledState = 0;
	m_isQuitting = false;

	if( TheDisconnectMenu == 0 )
	{
		TheDisconnectMenu = (DisconnectMenu *)this;
		memset( m_unmodelledTail, 0, sizeof( BfmeAptDisconnectTail ) );
		g_rva012F19E8WindowManager->bfme_showBackground( 2 );

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_onInitGadget;
			AsciiString initGadgets( "DisconnectScreen::InitGadgets" );
			_bfme_setAptScreenRef( initGadgets,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		_bfme_AptGameWindow *registry = (_bfme_AptGameWindow *)( (char *)this + 0x218 );

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_onInitialized;
			AsciiString initialized( "AptDisconnectScreen::OnInitialized" );
			registry->_bfme_showAptScreen( initialized,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_onQuit;
			AsciiString quit( "AptDisconnectScreen::Quit" );
			registry->_bfme_showAptScreen( quit,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_onKick;
			AsciiString kick( "AptDisconnectScreen::Kick" );
			registry->_bfme_showAptScreen( kick,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_onChatEnterText;
			AsciiString chat( "AptDisconnectScreen::Chat::OnBttnEnterText" );
			registry->_bfme_showAptScreen( chat,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		AsciiString playerColor;
		FunctorMethod playerColorCallback =
			(FunctorMethod)&BfmeAptScreenDisconnectScreen::_bfme_getPlayerColor;
		for( int slot = 0; slot < 8; ++slot )
		{
			playerColor.format( (AsciiString)"DisconnectScreen:PlayerColor:%d", slot );
			registry->_bfme_showAptScreenWithArg( playerColor, (void *)slot,
				FunctorBinding( playerColorCallback, (FunctorTarget *)this ) );
			((DisconnectMenu *)this)->removePlayer( slot, UnicodeString::TheEmptyString );
		}
	}
}

extern int g_bfmeChatColor;

// ?removePlayer@DisconnectMenu@@QAEXHVUnicodeString@@@Z
void DisconnectMenu::removePlayer( int slot, UnicodeString playerName )
{
	AsciiString variableName;
	char slotText[ 32 ];
	variableName.format( (AsciiString)"DisconnectScreen::PlayerName%d", slot );

	if( playerName.isEmpty() )
	{
		UnicodeString blank( L" " );
		g_rva012F19E8WindowManager->bfme_setAptText( variableName, blank );
	}
	else
	{
		g_rva012F19E8WindowManager->bfme_setAptText( variableName, playerName );

		if( *(GameWindow **)( (char *)this + 0x258 ) )
		{
			UnicodeString text;
			text.format( TheGameText->fetch( "Network:PlayerLeftGame" ), playerName.str() );
			GadgetListBoxAddEntryText( *(GameWindow **)( (char *)this + 0x258 ),
				text, g_bfmeChatColor, -1, -1, true );
		}
	}

	sprintf( slotText, "%d", slot );

	int movie = *(int *)( (char *)this + 0x250 );
	g_rva012F19E8WindowManager->unidentified_00015235(
		movie, "HideKickButton", 1, slotText,
		reinterpret_cast< const void * >( 0 ), 0, 0, 0 );
	*(char *)( (char *)this + 0x262 + slot ) = 0;

	variableName.format( (AsciiString)"DisconnectScreen::VotesReceived%d", slot );
	{
		const UnicodeString &blank2 = UnicodeString( L" " );
		g_rva012F19E8WindowManager->bfme_setAptText( variableName, blank2 );
	}
}

void DisconnectMenu::setPlayerName( int slot, UnicodeString playerName )
{
	AsciiString variableName;
	char slotText[ 32 ];
	variableName.format( (AsciiString)"DisconnectScreen::PlayerName%d", slot );

	if( playerName.isEmpty() )
	{
		{
			UnicodeString blank( L" " );
			g_rva012F19E8WindowManager->bfme_setAptText( variableName, blank );
		}
		setPlayerTimeoutTime( slot, 0 );
	}
	else
	{
		g_rva012F19E8WindowManager->bfme_setAptText( variableName, playerName );
		sprintf( slotText, "%d", slot );

		int movie = *(int *)( (char *)this + 0x250 );
		g_rva012F19E8WindowManager->unidentified_00015235(
			movie, "HideKickButton", 1, slotText,
			reinterpret_cast< const void * >( 0 ), 0, 0, 0 );
		*(char *)( (char *)this + 0x262 + slot ) = 0;
		setPlayerTimeoutTime( slot, 100 );
	}
}

void DisconnectMenu::setPlayerTimeoutTime( int slot, int percent )
{
	AsciiString slotText;
	slotText.format( (AsciiString)"%d", slot );

	AsciiString percentText;
	percentText.format( (AsciiString)"%d", percent );

	const char *percentArgument = percentText.str();
	const char *slotArgument = slotText.str();
	int movie = *(int *)( (char *)this + 0x250 );
	g_rva012F19E8WindowManager->unidentified_00015235(
		movie, "SetBarPercent", 2, slotArgument, percentArgument, 0, 0, 0 );
}

// upstream: reference DisconnectMenu::sendChat forwards the line to
// Network::sendDisconnectChat; the ZH-style twin first runs it through
// TheLanguageFilter when one exists.
void DisconnectMenu::sendChat( UnicodeString text )
{
	if( TheLanguageFilter )
		TheLanguageFilter->filterLine( text );
	TheNetwork->sendDisconnectChat( text );
}

BfmeAptScreenDisconnectScreen::~BfmeAptScreenDisconnectScreen()
{
	*(const void ***)( (char *)this + 0x218 ) = BfmeAptScreenDisconnectScreenSecondaryVftable;

	if( TheDisconnectMenu == (DisconnectMenu *)this )
	{
		TheDisconnectMenu = 0;
		if( !m_isQuitting )
			g_rva012F19E8WindowManager->bfme_hideBackground( false );

		AsciiString name( "DisconnectScreen::InitGadgets" );
		_bfme_closeAptScreen( name );
	}

}

// ?_bfme_onQuit@BfmeAptScreenDisconnectScreen@@QAEXPBD@Z
void BfmeAptScreenDisconnectScreen::_bfme_onQuit( const char * )
{
	m_isQuitting = true;

	UnicodeString message = TheNetwork->getPlayerName( TheNetwork->getLocalPlayerID() );
	message.concat( L" has left the game.", wcslen( L" has left the game." ) );
	((DisconnectMenu *)this)->sendChat( message );

	for( int slot = 0; slot < 8; ++slot )
	{
		if( !TheNetwork->_bfme_isSlotLocalOrLive( slot ) )
			TheNetwork->voteForPlayerDisconnect( slot );
	}

	TheNetwork->quitGame();
}

// ?_bfme_onChatEnterText@BfmeAptScreenDisconnectScreen@@QAEXPBD@Z
void BfmeAptScreenDisconnectScreen::_bfme_onChatEnterText( const char * )
{
	UnicodeString text;
	if( m_textEntryWindow )
	{
		text.set( GadgetTextEntryGetText( m_textEntryWindow ) );
		GadgetTextEntrySetText( m_textEntryWindow, UnicodeString::TheEmptyString );
		text.trim();
		if( !text.isEmpty() )
			((DisconnectMenu *)this)->sendChat( text );
	}
}

class BfmeMsgHandler
{
public:
	int defaultHandler( int msg, void *control, void *data );
};

// ?_bfme_checkMsg@BfmeAptScreenDisconnectScreen@@QAEHHPAX0@Z
// Window-message filter: anything the default handler consumed is done; a
// GBM_SELECTED (0x4008) is always claimed, and a GEM_EDIT_DONE (0x4030) from
// the chat entry with no data submits the pending chat line.
int BfmeAptScreenDisconnectScreen::_bfme_checkMsg( int msg, void *control, void *data )
{
	if( ((BfmeMsgHandler *)this)->defaultHandler( msg, control, data ) == 1 )
		return 1;

	switch( msg )
	{
	case 0x4008:
		break;
	case 0x4030:
		if( control == m_textEntryWindow && data == 0 )
			_bfme_onChatEnterText( (const char *)data );
		break;
	default:
		return 0;
	}
	return 1;
}

// ?_bfme_onInitGadget@BfmeAptScreenDisconnectScreen@@QAEXPBDPAXPAVGameWindow@@@Z
void BfmeAptScreenDisconnectScreen::_bfme_onInitGadget(
	const char *name, void *, GameWindow *window )
{
	if( strcmp( name, "ChatBox" ) == 0 )
	{
		m_textDisplayControl = window;
		return;
	}

	if( strcmp( name, "ChatEntry" ) == 0 )
	{
		m_textEntryWindow = window;
		GadgetTextEntrySetText( window, UnicodeString::TheEmptyString );
		return;
	}

	if( strcmp( name, "RulesBox" ) == 0 )
	{
		GadgetListBoxReset( window );
		BfmeGadgetListBoxSetAudioFeedback( window, true );
		GadgetListBoxAddEntryText( window,
			TheGameText->fetch( "APT:DisconnectRules" ), -1, -1, -1, true );
	}
}

// ?_bfme_onKick@BfmeAptScreenDisconnectScreen@@QAEXPBD@Z
void BfmeAptScreenDisconnectScreen::_bfme_onKick( const char *argument )
{
	if( argument && *argument )
	{
		int slot = atoi( argument );
		int localSlot = TheNetwork->getLocalPlayerID();
		slot = untranslatedSlotPosition( slot, localSlot );
		TheNetwork->voteForPlayerDisconnect( slot );
	}
}

// ?_bfme_getPlayerColor@BfmeAptScreenDisconnectScreen@@QAEXPBDPAX_N@Z
void BfmeAptScreenDisconnectScreen::_bfme_getPlayerColor(
	const char *, void *value, bool setting )
{
	if( !setting )
		strcpy( (char *)value, "0xFFFFFFFF" );
}

// ?createAptScreenDisconnectScreen@@YGPAXPAX@Z
void * __stdcall createAptScreenDisconnectScreen( void *context )
{
	return new BfmeAptScreenDisconnectScreen( context );
}

// SaveLoad.apt, retail 0x00104DC0, object 0x288 bytes.
class BfmeAptScreenSaveLoad
{
public:
	BfmeAptScreenSaveLoad( void *context );

private:
	char m_unmodelled[ 0x288 ];
};

// ?createAptScreenSaveLoad@@YGPAXPAX@Z
void * __stdcall createAptScreenSaveLoad( void *context )
{
	return new BfmeAptScreenSaveLoad( context );
}

// Skirmish.apt, retail 0x00104E40, object 0x43C bytes.
class BfmeAptScreenSkirmish
{
public:
	BfmeAptScreenSkirmish( void *context );

private:
	char m_unmodelled[ 0x43C ];
};

// ?createAptScreenSkirmish@@YGPAXPAX@Z
void * __stdcall createAptScreenSkirmish( void *context )
{
	return new BfmeAptScreenSkirmish( context );
}

// QuitMenu.apt, retail 0x00104EC0, object 0x260 bytes.
class BfmeAptScreenQuitMenu
{
public:
	BfmeAptScreenQuitMenu( void *context );

private:
	char m_unmodelled[ 0x260 ];
};

// ?createAptScreenQuitMenu@@YGPAXPAX@Z
void * __stdcall createAptScreenQuitMenu( void *context )
{
	return new BfmeAptScreenQuitMenu( context );
}

// Objectives.apt and PlayerStatus.apt, retail 0x00104F40, object 0x290 bytes.
// Both screens share this object and its callback registry.
class Rva0052B730FunctorWrapper : public FunctorWrapperHead
{
public:
	Rva0052B730FunctorWrapper( const BfmeObjectivesFunctorBinding &binding )
		: m_binding( binding ) {}

	BfmeObjectivesFunctorBinding m_binding;
};

class Rva0052B780FunctorWrapper : public FunctorWrapperHead
{
public:
	Rva0052B780FunctorWrapper( const BfmeObjectivesFunctorBinding &binding )
		: m_binding( binding ) {}

	BfmeObjectivesFunctorBinding m_binding;
};

inline Rva0050F920FunctorHolder::Rva0050F920FunctorHolder(
	const BfmeObjectivesFunctorBinding &binding )
{
	m_ptr = new Rva0052B730FunctorWrapper( binding );
	if( m_ptr )
		++m_ptr->m_refCount;
}

inline Rva0050F840FunctorHolder::Rva0050F840FunctorHolder(
	const BfmeObjectivesFunctorBinding &binding )
{
	m_ptr = new Rva0052B780FunctorWrapper( binding );
	if( m_ptr )
		++m_ptr->m_refCount;
}

extern const void *BfmeAptScreenObjectivesVftable[];
extern const void *BfmeAptScreenObjectivesSecondaryVftable[];
// The objectives screen singleton (retail VA 0x012F49E4); its factory below
// installs the first instance.
void *g_obj12F49E4 = 0;
extern const char *g_bfmeObjectivesProviderNames[];

class AptPlayerStatus : public _bfme_AptGameWindow,
	public BfmeAptFunctorMarker
{
public:
	void ReturnToGame( const char *argument );
};

void j_0000d69d();
void j_00025b08();
void j_0001bba8();
void j_00001df2();
void j_0000d314();
void j_000303f5();

class BfmeAptScreenObjectivesVtableBase : public BfmeAptFunctorMarker
{
public:
	__forceinline BfmeAptScreenObjectivesVtableBase( void *owner )
	{
		*(const void * volatile *)owner =
			BfmeAptScreenObjectivesVftable;
		*(const void **)( (char *)owner + 0x218 ) =
			BfmeAptScreenObjectivesSecondaryVftable;
	}
};

class __declspec(novtable) __multiple_inheritance BfmeAptScreenObjectives
	: public _bfme_AptGameWindow, public BfmeAptScreenObjectivesVtableBase
{
public:
	BfmeAptScreenObjectives( void *context );
	void bfmeOnInitialized( const char *argument );
	void ReturnToGame( const char *argument );
	void bfmeProvide( const char *selector, void *value, bool setting );
	void bfmeProvideObjectiveText( const char *selector, void *value, bool setting );
	void bfmeProvideObjectiveStatus( const char *selector, void *value, bool setting );
	void bfmePlayerColor( const char *selector, void *value, bool setting );
	void bfmeInitGadgets( const char *name, void *argument, GameWindow *window );

private:
	_STL::vector<int> m_players;
	int m_screenType;
	GameWindow *m_playerControls[ 8 ];
	signed char m_playerSlots[ 8 ];
};

BfmeAptScreenObjectives::BfmeAptScreenObjectives( void *context )
	: _bfme_AptGameWindow( context ),
	  BfmeAptScreenObjectivesVtableBase( this ), m_screenType( 2 )
{
	if( g_obj12F49E4 == 0 )
	{
		g_obj12F49E4 = this;
		memset( m_playerControls, 0, sizeof( m_playerControls ) );
		memset( m_playerSlots, 0, sizeof( m_playerSlots ) );

		_bfme_AptGameWindow *registry =
			(_bfme_AptGameWindow *)( (char *)this + 0x218 );

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( j_0000d69d );
			AsciiString name( "AptObjectivesMenu::OnInitialized" );
			registry->_bfme_showAptScreen( name,
				BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&AptPlayerStatus::ReturnToGame;
			AsciiString name( "AptObjectivesMenu::ReturnToGame" );
			registry->_bfme_showAptScreen( name,
				BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( j_0000d69d );
			AsciiString name( "AptPlayerStatus::OnInitialized" );
			registry->_bfme_showAptScreen( name,
				BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&AptPlayerStatus::ReturnToGame;
			AsciiString name( "AptPlayerStatus::ReturnToGame" );
			registry->_bfme_showAptScreen( name,
				BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( j_00025b08 );
			for( int index = 0; index < 2; ++index )
			{
				AsciiString name( g_bfmeObjectivesProviderNames[ index ] );
				registry->_bfme_showAptScreenWithArg( name, (void *)index,
					BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
			}
		}

		AsciiString objectiveName;
		for( int objective = 0; objective < 9; ++objective )
		{
			objectiveName.format( (AsciiString)"Objective%d", objective + 1 );
			registry->_bfme_showAptScreenWithArg( objectiveName, (void *)objective,
				BfmeObjectivesFunctorBinding(
					bfmeObjectivesMethodFromThunk( j_0001bba8 ),
					(FunctorTarget *)this ) );
			objectiveName.concat( "Status", 6 );
			registry->_bfme_showAptScreenWithArg( objectiveName, (void *)objective,
				BfmeObjectivesFunctorBinding(
					bfmeObjectivesMethodFromThunk( j_00001df2 ),
					(FunctorTarget *)this ) );
		}

		{
			int player = 0;
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( j_0000d314 );
			for( ; player < 8; ++player )
			{
				objectiveName.format(
					(AsciiString)"ScoreScreen:PlayerColor:%d", player );
				registry->_bfme_showAptScreenWithArg( objectiveName, (void *)player,
					BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
			}
		}

		g_rva012F19E8WindowManager->bfme_showBackground( 2 );

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( j_000303f5 );
			AsciiString name( "AptPlayerStatus::InitGadgets" );
			_bfme_setAptScreenRef( name,
				BfmeObjectivesFunctorBinding( callback, (FunctorTarget *)this ) );
		}
	}
}

// ?createAptScreenObjectives@@YGPAXPAX@Z
void * __stdcall createAptScreenObjectives( void *context )
{
	return new BfmeAptScreenObjectives( context );
}

// ScoreScreen.apt, retail 0x00104FC0, object 0x334 bytes.
struct BfmeScoreScreenPlayerRow
{
	int color;
	AsciiString faction;
};

class BfmeAptScreenScoreScreen
{
public:
	BfmeAptScreenScoreScreen( void *context );
	void bfmeProvide( const char *selector, void *value, bool setting );
	void bfmeProvideObjectiveChecked( const char *selector, void *value, bool setting );
	void heroVetUpgrade( int index, char *output, bool setting );
	void _bfme_getPlayerFaction( int index, char *output, bool setting );
	void _bfme_setPlayerTable( int row, int field, const UnicodeString &text );

private:
	char m_unmodelled_prefix[ 0x264 ];
	_STL::vector<BfmeScoreScreenPlayerRow> m_playerTable;
	char m_unmodelled_middle[ 0x78 ];
	_STL::vector<bool> m_heroVetUpgrades;
	char m_unmodelled_tail[ 0x38 ];
};

// ?bfmeProvide@BfmeAptScreenScoreScreen@@QAEXPBDPAX_N@Z
void BfmeAptScreenScoreScreen::bfmeProvide(
	const char *selector, void *value, bool setting )
{
	if( !setting )
	{
		char *output = (char *)value;
		int index = (int)selector;
		*(unsigned short *)output = (unsigned short)'0';
		if( index >= 0 && index < 5 )
			sprintf( output, "%d", *(int *)( (char *)this + 0x278 + index * 4 ) );
	}
}

// ?bfmeProvideObjectiveChecked@BfmeAptScreenScoreScreen@@QAEXPBDPAX_N@Z
void BfmeAptScreenScoreScreen::bfmeProvideObjectiveChecked(
	const char *selector, void *value, bool setting )
{
	if( !setting )
	{
		int index = (int)selector;
		char *output = (char *)value;
		*(unsigned short *)output = (unsigned short)'0';
		if( index >= 0 &&
			index < *(int *)( (char *)this + 0x304 ) &&
			index < 8 )
		{
			unsigned char checked = *(unsigned char *)( (char *)this + 0x308 + index );
			sprintf( output, "%d", checked != 0 );
		}
	}
}

extern char g_aptPalantirNumberFormat[];

// ?heroVetUpgrade@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z
void BfmeAptScreenScoreScreen::heroVetUpgrade(
	int index, char *output, bool setting )
{
	if( !setting )
	{
		*(unsigned short *)output = (unsigned short)'0';
		if( index >= 0 && (unsigned int)index < m_heroVetUpgrades.size() && index < 12 )
			sprintf( output, g_aptPalantirNumberFormat,
				m_heroVetUpgrades[ index ] != false );
	}
}

// ?_bfme_getPlayerFaction@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z
void BfmeAptScreenScoreScreen::_bfme_getPlayerFaction(
	int index, char *output, bool setting )
{
	if( !setting )
	{
		*output = 0;
		if( !m_playerTable.empty() &&
			(unsigned int)index < m_playerTable.size() )
			strcpy( output, m_playerTable[ index ].faction.str() );
	}
}

// ?_bfme_setPlayerTable@BfmeAptScreenScoreScreen@@QAEXHHABVUnicodeString@@@Z
void BfmeAptScreenScoreScreen::_bfme_setPlayerTable(
	int row, int field, const UnicodeString &text )
{
	AsciiString variableName;
	variableName.format( (AsciiString)"PlayerTable:%d:%d", row, field );
	g_rva012F19E8WindowManager->bfme_setAptText( variableName, text );
}

// ?createAptScreenScoreScreen@@YGPAXPAX@Z
void * __stdcall createAptScreenScoreScreen( void *context )
{
	return new BfmeAptScreenScoreScreen( context );
}

extern "C" const void *__identifier("??_7AptCampaignReview@@6B_bfme_AptGameWindow@@@")[];
#define BfmeAptScreenCampaignReviewVftable __identifier("??_7AptCampaignReview@@6B_bfme_AptGameWindow@@@")
extern "C" const void *__identifier("??_7AptCampaignReview@@6BBfmeAptFunctorMarker@@@")[];
#define BfmeAptScreenCampaignReviewSecondaryVftable __identifier("??_7AptCampaignReview@@6BBfmeAptFunctorMarker@@@")
void *g_obj12F495C = 0;

// These are the three template specializations used by CampaignReview's
// callbacks.  Their constructors are incremental-link thunks in retail; the
// distinct types preserve the three wrapper vtables at 0x1104C24/30/3C.
#define CampaignReviewShowHolder Rva0050E1D0FunctorHolder
class CampaignReviewShowHolder
{
public:
	CampaignReviewShowHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

#define CampaignReviewRefHolder Rva0050E240FunctorHolder
class CampaignReviewRefHolder
{
public:
	CampaignReviewRefHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

#define CampaignReviewArgHolder Rva0050E2B0FunctorHolder
class CampaignReviewArgHolder
{
public:
	CampaignReviewArgHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

class CampaignReviewRegistry
{
public:
	void showAptScreen( const AsciiString &name,
		CampaignReviewShowHolder callback );
	void showAptScreenWithArg( const AsciiString &name, void *argument,
		CampaignReviewArgHolder callback );
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z")() throw(...);
typedef void (CampaignReviewRegistry::*CampaignReviewRegistry_showAptScreenFn)(const AsciiString &, CampaignReviewShowHolder);
static __forceinline CampaignReviewRegistry_showAptScreenFn CampaignReviewRegistry_showAptScreen()
{
	union { void (*symbol)(); CampaignReviewRegistry_showAptScreenFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
	return body.member;
}
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z")() throw(...);
typedef void (CampaignReviewRegistry::*ShowAptScreenWithArgBodyFn)(const AsciiString &, void *, CampaignReviewArgHolder);
static __forceinline ShowAptScreenWithArgBodyFn showAptScreenWithArgBody()
{
	union { void (*symbol)(); ShowAptScreenWithArgBodyFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreenWithArg@_bfme_AptGameWindow@@QAEXABVAsciiString@@PAXVRva0050F920FunctorHolder@@@Z");
	return body.member;
}

extern "C" void __cdecl __identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z")( const AsciiString &name,
	CampaignReviewRefHolder callback ) throw(...);
#define campaignReviewSetAptScreenRef __identifier("?_bfme_setAptScreenRef@@YAXABVAsciiString@@VRva0050F840FunctorHolder@@@Z")

// CampaignReview.apt, retail 0x00105040, object 0x258 bytes.
class AptCampaignReviewBodyView {};
extern "C" void __identifier( "?_bfme_playerSideType@AptCampaignReview@@QAEXPBDPAX_N@Z" )() throw( ... );

class __declspec(novtable) __multiple_inheritance AptCampaignReview
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	AptCampaignReview( void *context );
	void DisplayVictoryLevel();
	__declspec( noinline ) void _bfme_playerSideType()
	{
		// The matched body takes the functor's three arguments; a jump leaves them in place.
		union { void ( *symbol )(); void ( AptCampaignReviewBodyView::*member )(); } call;
		call.symbol = &__identifier( "?_bfme_playerSideType@AptCampaignReview@@QAEXPBDPAX_N@Z" );
		( ( ( AptCampaignReviewBodyView * )( void * )this )->*call.member )();
	}

};

class Rva003BEDD0
{
public:
	int classify();
};

// The retail global has the canonical CampaignObject spelling.  Its
// subobject at offset zero is the matched list classifier, so the inherited
// view preserves the existing Rva003BEDD0 method symbol while the data
// relocation names the actual engine global.
class CampaignObject : public Rva003BEDD0
{
};

// Retail 0x012F1028 is EA's LivingWorldLogic *TheLivingWorldLogic, defined
// once in GameLogic/LivingWorld/LivingWorldLogic.cpp; the view above keeps the
// existing Rva003BEDD0 method symbol.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

AptCampaignReview::AptCampaignReview( void *context )
	: _bfme_AptGameWindow( context )
{
	*(const void ***)( (char *)this ) = BfmeAptScreenCampaignReviewVftable;
	*(const void ***)( (char *)this + 0x218 ) =
		BfmeAptScreenCampaignReviewSecondaryVftable;

	if( g_obj12F495C == 0 )
	{
		g_obj12F495C = this;
		_bfme_AptGameWindow *registry =
			(_bfme_AptGameWindow *)( (char *)this + 0x218 );
		CampaignReviewRegistry *campaignRegistry =
			(CampaignReviewRegistry *)registry;

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( continueThunk );
			AsciiString name( "AptCampaignReview::Continue" );
			(campaignRegistry->*CampaignReviewRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&AptCampaignReview::DisplayVictoryLevel;
			AsciiString name( "AptCampaignReview::InitGadgets" );
			campaignReviewSetAptScreenRef( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( totalCampaignScoreThunk );
			AsciiString name( "TotalCampaignScore" );
			(campaignRegistry->*showAptScreenWithArgBody())( name, (void *)0,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&AptCampaignReview::_bfme_playerSideType;
			AsciiString name( "playerSideType" );
			(campaignRegistry->*showAptScreenWithArgBody())( name, (void *)1,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		DisplayVictoryLevel();
		g_rva012F19E8WindowManager->unidentified_0001A483();
	}
}

// ?DisplayVictoryLevel@AptCampaignReview@@QAEXXZ
void AptCampaignReview::DisplayVictoryLevel()
{
	if( TheLivingWorldLogic == 0 )
	{
		g_rva012F19E8WindowManager->bfme_setAptText(
			AsciiString( "APT:CmpgnRevResult" ),
			UnicodeString::TheEmptyString );
		return;
	}

	int result = static_cast<Rva003BEDD0 *>(
		(CampaignObject *)TheLivingWorldLogic )->classify();
	if( result == 2 )
	{
		AsciiString variableName( "APT:CmpgnRevResult" );
		g_rva012F19E8WindowManager->bfme_setAptText( variableName,
			TheGameText->fetch( "APT:TotalVictoryCaps", 0 ) );
	}
	else if( result == 1 )
	{
		AsciiString variableName( "APT:CmpgnRevResult" );
		g_rva012F19E8WindowManager->bfme_setAptText( variableName,
			TheGameText->fetch( "APT:VictoryCaps", 0 ) );
	}
	else if( result == 0 )
	{
		AsciiString variableName( "APT:CmpgnRevResult" );
		g_rva012F19E8WindowManager->bfme_setAptText( variableName,
			TheGameText->fetch( "APT:SurvivedCaps", 0 ) );
	}
	else
	{
		AsciiString variableName( "APT:CmpgnRevResult" );
		g_rva012F19E8WindowManager->bfme_setAptText(
			variableName, UnicodeString::TheEmptyString );
	}
}

// ?createAptScreenCampaignReview@@YGPAXPAX@Z
void * __stdcall createAptScreenCampaignReview( void *context )
{
	return new AptCampaignReview( context );
}

// InGameChat.apt, retail 0x001050C0, object 0x2A4 bytes.
class AptInGameChat
{
public:
	AptInGameChat( void *context );

private:
	char m_unmodelled[ 0x2A4 ];
};

// ?createAptScreenInGameChat@@YGPAXPAX@Z
void * __stdcall createAptScreenInGameChat( void *context )
{
	return new AptInGameChat( context );
}

// SpellStore.apt, retail 0x00105140, object 0x2D4 bytes.
extern "C" const void *__identifier("??_7BfmeAptScreenSpellStore@@6B_bfme_AptGameWindow@@@")[];
#define BfmeAptScreenSpellStoreVftable __identifier("??_7BfmeAptScreenSpellStore@@6B_bfme_AptGameWindow@@@")
extern "C" const void *__identifier("??_7BfmeAptScreenSpellStore@@6BBfmeAptFunctorMarker@@@")[];
#define BfmeAptScreenSpellStoreSecondaryVftable __identifier("??_7BfmeAptScreenSpellStore@@6BBfmeAptFunctorMarker@@@")
class BfmeAptScreenSpellStore;
extern BfmeAptScreenSpellStore *g_purchaseScienceWindow;

#define SpellStoreHolder Rva00599F70FunctorHolder
class SpellStoreHolder
{
public:
	SpellStoreHolder( FunctorBinding binding );

private:
	void *m_ptr;
};

class SpellStoreRegistry
{
public:
	void showAptScreen( const AsciiString &name, SpellStoreHolder callback );
};
// The defined body has another name; only its address is taken here.
typedef void (SpellStoreRegistry::*SpellStoreRegistry_showAptScreenFn)(const AsciiString &, SpellStoreHolder);
static __forceinline SpellStoreRegistry_showAptScreenFn SpellStoreRegistry_showAptScreen()
{
	union { void (*symbol)(); SpellStoreRegistry_showAptScreenFn member; } body;
	body.symbol = &__identifier("?_bfme_showAptScreen@_bfme_AptGameWindow@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z");
	return body.member;
}

class __declspec(novtable) __multiple_inheritance BfmeAptScreenSpellStore
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	BfmeAptScreenSpellStore( void *context );
	virtual ~BfmeAptScreenSpellStore();
	void _bfme_onBttnClose();
	void _bfme_onClosed();
	void _bfme_onInitialized();
	void unidentified_000062DF();

private:
	bool m_field258;
	bool m_field259;
	bool m_field25A;
	bool m_field25B;
	int m_field25C;
	struct SpellStorePair
	{
		int first;
		int second;
	};
	SpellStorePair m_fields260[ 12 ];
	int m_fields2C0[ 4 ];
	bool m_field2D0;
	bool m_field2D1;
};

BfmeAptScreenSpellStore::BfmeAptScreenSpellStore( void *context )
	: _bfme_AptGameWindow( context )
{
	*(const void ***)( (char *)this ) = BfmeAptScreenSpellStoreVftable;
	*(const void ***)( (char *)this + 0x218 ) =
		BfmeAptScreenSpellStoreSecondaryVftable;
	m_field258 = false;
	m_field259 = true;
	m_field25A = false;
	m_field25B = true;
	m_field25C = 0;

	SpellStorePair *field = m_fields260;
	for( int i = 0; i < 12; ++i, ++field )
	{
		field->first = 0;
		field->second = 0;
	}
	for( int i = 0; i < 4; ++i )
		m_fields2C0[ i ] = -1;
	m_field2D0 = false;
	m_field2D1 = false;

	if( g_rva012F19E8WindowManager )
	{
		reinterpret_cast<void * &>(g_purchaseScienceWindow) = this;
		SpellStoreRegistry *registry =
			(SpellStoreRegistry *)( (char *)this + 0x218 );

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenSpellStore::_bfme_onInitialized;
			AsciiString name( "AptSpellStore::OnInitialized" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenSpellStore::_bfme_onClosed;
			AsciiString name( "AptSpellStore::OnClosed" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				(FunctorMethod)&BfmeAptScreenSpellStore::_bfme_onBttnClose;
			AsciiString name( "AptSpellStore::OnBttnClose" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( onBttnSpellThunk );
			AsciiString name( "AptSpellStore::OnBttnSpell" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( onRollOverBttnSpellThunk );
			AsciiString name( "AptSpellStore::OnRollOverBttnSpell" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		{
			FunctorMethod callback =
				bfmeObjectivesMethodFromThunk( onRollOutBttnSpellThunk );
			AsciiString name( "AptSpellStore::OnRollOutBttnSpell" );
			(registry->*SpellStoreRegistry_showAptScreen())( name,
				FunctorBinding( callback, (FunctorTarget *)this ) );
		}

		if( m_field25B )
		{
			g_rva012F19E8WindowManager->bfme_showBackground( 2 );
			m_field25B = false;
		}
		unidentified_000062DF();
	}
}

// ?createAptScreenSpellStore@@YGPAXPAX@Z
void * __stdcall createAptScreenSpellStore( void *context )
{
	return new BfmeAptScreenSpellStore( context );
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
// Retail's nameToKey returns this enum by value; MSVC mangles a by-value enum
// return as ?AW4NameKeyType@@, the matched defining symbol (0x0008FFC0).
enum NameKeyType
{
	NAMEKEY_INVALID = 0,
	NAMEKEY_MAX = 1 << 23,
	FORCE_NAMEKEYTYPE_LONG = 0x7fffffff
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

extern NameKeyGenerator *TheNameKeyGenerator;

class BfmeAptScreenBaseBodyView {};
extern "C" void __identifier( "??1GameWindow@@MAE@XZ" )() throw( ... );

class __declspec( novtable ) BfmeAptScreenBase
{
public:
	BfmeAptScreenBase( void *context );
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeAptScreenBase()
	{
		union { void ( *symbol )(); void ( BfmeAptScreenBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1GameWindow@@MAE@XZ" );
		( ( ( BfmeAptScreenBaseBodyView * )( void * )this )->*call.member )();
	}
	BFME_TABLE_BASE
	virtual void slot0();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

// QuickMatchMenu, retail 0x001051C0, object 0x2B0 bytes.
class BfmeAptScreenQuickMatchMenu : public BfmeAptScreenBase
{
public:
	BfmeAptScreenQuickMatchMenu( void *context );
	BFME_TABLE_SLOT( slot0, BfmeAptScreenBase, "?destroy@?$Rva00505B00Deleting@$0A@@@QAEPAXI@Z" )
	void _bfme_initGadgets();

private:
	bool m_isMatching;
	char m_pad219[ 3 ];
	int m_matchingLevel;
	bool m_isStopping;
	char m_pad221[ 3 ];
	int m_selectedMap;
	int m_parentOptionsKey;
	GameWindow *m_parentOptions;
	int m_maxPingKey;
	GameWindow *m_maxPing;
	int m_numPlayersKey;
	GameWindow *m_numPlayers;
	int m_ladderKey;
	GameWindow *m_ladder;
	int m_maxDisconnectsKey;
	GameWindow *m_maxDisconnects;
	int m_sideKey;
	GameWindow *m_side;
	int m_colorKey;
	GameWindow *m_color;
	int m_backKey;
	GameWindow *m_back;
	int m_startKey;
	GameWindow *m_start;
	int m_currentMatchingLevelKey;
	GameWindow *m_currentMatchingLevel;
	int m_personalInfoKey;
	GameWindow *m_personalInfo;
	int m_mapSelectKey;
	GameWindow *m_mapSelect;
	int m_parentProgressKey;
	GameWindow *m_parentProgress;
	int m_quickMatchListKey;
	GameWindow *m_quickMatchList;
	int m_widenKey;
	GameWindow *m_widen;
	int m_stopKey;
	GameWindow *m_stop;
	int m_parentStatsKey;
	GameWindow *m_parentStats;
};

BfmeAptScreenQuickMatchMenu::BfmeAptScreenQuickMatchMenu( void *context )
	: BfmeAptScreenBase( context )
{
	m_isMatching = false;
	m_matchingLevel = 0;
	m_isStopping = false;
	m_selectedMap = 0;
	m_parentOptionsKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ParentOptions" );
	m_parentOptions = 0;
	m_maxPingKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxMaxPing" );
	m_maxPing = 0;
	m_numPlayersKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxNumPlayers" );
	m_numPlayers = 0;
	m_ladderKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxLadder" );
	m_ladder = 0;
	m_maxDisconnectsKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxMaxDisconnects" );
	m_maxDisconnects = 0;
	m_sideKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxSide" );
	m_side = 0;
	m_colorKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ComboBoxColor" );
	m_color = 0;
	m_backKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ButtonBack" );
	m_back = 0;
	m_startKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ButtonStart" );
	m_start = 0;
	m_currentMatchingLevelKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:currentMatchingLevel" );
	m_currentMatchingLevel = 0;
	m_personalInfoKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:PersonalInfo" );
	m_personalInfo = 0;
	m_mapSelectKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ListBoxMapSelect" );
	m_mapSelect = 0;
	m_parentProgressKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ParentProgress" );
	m_parentProgress = 0;
	m_quickMatchListKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ListboxQuickMatch" );
	m_quickMatchList = 0;
	m_widenKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ButtonWiden" );
	m_widen = 0;
	m_stopKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ButtonStop" );
	m_stop = 0;
	m_parentStatsKey = TheNameKeyGenerator->nameToKey( "WOLQuickMatchMenu.wnd:ParentStats" );
	m_parentStats = 0;
}

// ?createAptScreenQuickMatchMenu@@YGPAXPAX@Z
void * __stdcall createAptScreenQuickMatchMenu( void *context )
{
	return new BfmeAptScreenQuickMatchMenu( context );
}

// WOLQuickMatchMenu, retail 0x00506040, object 0x28 bytes. The odd one out: its
// constructor is inlined rather than called, so the factory runs the base
// constructor at 0x00470620, stores its own vtable, zeroes the member at +0x24,
// and then clears the singleton at 0x012F4820 before returning. Only the base
// class is polymorphic-and-separate here; everything else is this one call site.
class BfmeQuickMatchScreenBase
{
public:
	BfmeQuickMatchScreenBase( void *context );
	BFME_TABLE_BASE
	virtual void slot0();

private:
	char m_unmodelled[ 0x20 ];
};

class BfmeQuickMatchScreen : public BfmeQuickMatchScreenBase
{
public:
	BfmeQuickMatchScreen( void *context );
	BFME_TABLE_SLOT( slot0, BfmeQuickMatchScreenBase, "?rva0050AA30@BfmeQuickMatchScreen@@QAEXPAX@Z" )

private:
	int m_fieldAt24;
};

extern "C" void *__identifier("?TheQuickMatchLadderPanel@@3PAVBfmeQuickMatchLadderPanel@@A");   // 0x012F4820
#define TheBfmeQuickMatchScreenSlot __identifier("?TheQuickMatchLadderPanel@@3PAVBfmeQuickMatchLadderPanel@@A")

inline BfmeQuickMatchScreen::BfmeQuickMatchScreen( void *context )
	: BfmeQuickMatchScreenBase( context )
{
	m_fieldAt24 = 0;
	TheBfmeQuickMatchScreenSlot = 0;
}

// ?createAptScreenWOLQuickMatchMenu@@YGPAXPAX@Z
void * __stdcall createAptScreenWOLQuickMatchMenu( void *context )
{
	return new BfmeQuickMatchScreen( context );
}

// OnlineProfile, retail 0x0055BBA0, object 0x3C bytes. Two departures from the
// rest: it is __cdecl rather than __stdcall - retail returns with a bare ret -
// and it refuses to build a second one, returning null when the singleton at
// 0x012F4AB4 is already set.
class BfmeOnlineProfileScreen
{
public:
	BfmeOnlineProfileScreen( void *context );

private:
	char m_unmodelled[ 0x3C ];
};

extern BfmeOnlineProfileScreen *TheBfmeOnlineProfileSlot;   // 0x012F4AB4

// ?createAptScreenOnlineProfile@@YAPAXPAX@Z
void *createAptScreenOnlineProfile( void *context )
{
	if( TheBfmeOnlineProfileSlot )
		return 0;

	return new BfmeOnlineProfileScreen( context );
}

typedef int Int;
typedef int Color;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowManager.h
class GameWindowManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void winSetFocus( GameWindow *window );
	virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48();
	virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52();
	virtual void slot53(); virtual void slot54();
	virtual GameWindow *winGetWindowFromId( GameWindow *parent, NameKeyType id );
};

extern GameWindowManager *TheWindowManager;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/PeerDefs.h
class GameSpyInfoInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual AsciiString getLocalName();
	virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30();
	virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34();
	virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38();
	virtual void slot39(); virtual void slot40(); virtual void slot41(); virtual void slot42();
	virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46();
	virtual void slot47(); virtual void slot48(); virtual void slot49(); virtual void slot50();
	virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54();
	virtual void slot55(); virtual void slot56();
	virtual void registerTextWindow( GameWindow *window );
};

extern GameSpyInfoInterface *TheGameSpyInfo;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/GSConfig.h
class GameSpyConfigInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual int getPingTimeoutInMs();
};

extern GameSpyConfigInterface *TheGameSpyConfig;

class LadderInfo;
typedef std::list<LadderInfo *> LadderInfoList;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/LadderDefs.h
class LadderList
{
public:
	const LadderInfo *findLadderByIndex( Int index );
	const LadderInfoList *getLocalLadders();
	const LadderInfoList *getSpecialLadders();
	const LadderInfoList *getStandardLadders();
};

extern LadderList *TheLadderList;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/QuickmatchPreferences.h
class QuickMatchPreferences
{
public:
	QuickMatchPreferences();
	virtual ~QuickMatchPreferences();
	Int getMaxDisconnects();
	Int getMaxPoints();
	Int getMinPoints();
	Int getNumPlayers();
	Int getMaxPing();
	Int getSide();

private:
	char m_unmodelled[ 16 ];
};

class Image;
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Image.h
class ImageCollection
{
public:
	const Image *findImageByName( const AsciiString &name );
};

extern ImageCollection *TheMappedImageCollection;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/StagingRoomGameInfo.h
class GameSpyStagingRoom
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void reset();
};

extern GameSpyStagingRoom *TheGameSpyGame;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowTransitions.h
class GameWindowTransitionsHandler
{
public:
	void setGroup( AsciiString groupName, bool immediate = false );
};

extern GameWindowTransitionsHandler *TheTransitionHandler;

class BfmeThingEGD
{
public:
	GameWindow *bfmeGoEGD( void *key );
};

class BfmeQuickMatchLadderPanel
{
public:
	void populateLadderList();
};

extern BfmeQuickMatchLadderPanel *TheQuickMatchLadderPanel;

class Gen_00505530
{
public:
	void bfmeChanged();
};

extern int GameSpyColor[];
enum { GSCOLOR_DEFAULT = 0 };
enum { MAX_DISCONNECTS_COUNT = 5 };
static Int MAX_DISCONNECTS[MAX_DISCONNECTS_COUNT] = { 0, 5, 10, 25, 50 };
static bool isInQuickMatchInit = false;
static const Image *quickMatchSelectedImage = 0;
static const Image *quickMatchUnselectedImage = 0;
extern Int quickMatchMaxPingEntries;
static Int quickMatchMaxPoints = 100;
Int quickMatchMinPoints = 0;

void GadgetStaticTextSetText( GameWindow *window, UnicodeString text );
void GadgetListBoxReset( GameWindow *listBox );
void GadgetComboBoxReset( GameWindow *comboBox );
int GadgetComboBoxAddEntry( GameWindow *comboBox, UnicodeString text, Color color );
void GadgetComboBoxSetSelectedPos( GameWindow *comboBox, Int selected, bool notify = true );
void GadgetComboBoxGetSelectedPos( GameWindow *comboBox, Int *selected );
void *GadgetComboBoxGetItemData( GameWindow *comboBox, Int selected );
void UpdateLocalPlayerStats();
void UpdateStartButton();
void populateQMColorComboBox( QuickMatchPreferences &pref );
void populateQMSideComboBox( Int side, const LadderInfo *ladder );
void populateQuickMatchMapSelectListbox( QuickMatchPreferences &pref );

static GameWindow *aptButtonBuddies = 0;

#ifndef max
#define max(a,b) ((a) > (b) ? (a) : (b))
#endif

void BfmeAptScreenQuickMatchMenu::_bfme_initGadgets()
{
	BfmeThingEGD *lookup = (BfmeThingEGD *)this;

	static NameKeyType buttonBuddiesID = NAMEKEY_INVALID;
	buttonBuddiesID = TheNameKeyGenerator->nameToKey(
		"WOLQuickMatchMenu.wnd:ButtonBuddies" );
	aptButtonBuddies = TheWindowManager->winGetWindowFromId(
		0, buttonBuddiesID );
	if( aptButtonBuddies )
		aptButtonBuddies->winHide( true );

	m_parentOptions = lookup->bfmeGoEGD( (void *)m_parentOptionsKey );
	m_maxPing = lookup->bfmeGoEGD( (void *)m_maxPingKey );
	m_start = lookup->bfmeGoEGD( (void *)m_startKey );
	m_back = lookup->bfmeGoEGD( (void *)m_backKey );
	m_mapSelect = lookup->bfmeGoEGD( (void *)m_mapSelectKey );
	m_numPlayers = lookup->bfmeGoEGD( (void *)m_numPlayersKey );
	m_ladder = lookup->bfmeGoEGD( (void *)m_ladderKey );
	m_maxDisconnects = lookup->bfmeGoEGD( (void *)m_maxDisconnectsKey );
	m_side = lookup->bfmeGoEGD( (void *)m_sideKey );
	m_color = lookup->bfmeGoEGD( (void *)m_colorKey );
	m_personalInfo = lookup->bfmeGoEGD( (void *)m_personalInfoKey );
	m_parentProgress = lookup->bfmeGoEGD( (void *)m_parentProgressKey );
	m_quickMatchList = lookup->bfmeGoEGD( (void *)m_quickMatchListKey );
	m_stop = lookup->bfmeGoEGD( (void *)m_stopKey );
	m_widen = lookup->bfmeGoEGD( (void *)m_widenKey );
	m_parentStats = lookup->bfmeGoEGD( (void *)m_parentStatsKey );

	TheGameSpyInfo->registerTextWindow( m_quickMatchList );

	if( TheLadderList->getStandardLadders()->size() == 0
		&& TheLadderList->getSpecialLadders()->size() == 0
		&& TheLadderList->getLocalLadders()->size() == 0 )
	{
		m_ladder->winEnable( false );
	}

	GameWindow *staticTextTitle = lookup->bfmeGoEGD( (void *)TheNameKeyGenerator->nameToKey(
		"WOLQuickMatchMenu.wnd:StaticTextTitle" ) );
	if( staticTextTitle )
	{
		UnicodeString tmp;
		tmp.format( TheGameText->fetch( "GUI:QuickMatchTitle" ),
			TheGameSpyInfo->getLocalName().str() );
		GadgetStaticTextSetText( staticTextTitle, tmp );
	}

	m_start->winHide( false );
	GadgetListBoxReset( m_quickMatchList );
	TheWindowManager->winSetFocus( (GameWindow *)this );

	quickMatchSelectedImage = TheMappedImageCollection->findImageByName(
		AsciiString( "CustomMatch_selected" ) );
	quickMatchUnselectedImage = TheMappedImageCollection->findImageByName(
		AsciiString( "CustomMatch_deselected" ) );

	QuickMatchPreferences pref;
	UnicodeString s;
	quickMatchMaxPoints = pref.getMaxPoints();
	quickMatchMinPoints = pref.getMinPoints();

	Color c = GameSpyColor[GSCOLOR_DEFAULT];
	GadgetComboBoxReset( m_numPlayers );
	Int i;
	for( i = 1; i < 5; ++i )
	{
		s.format( TheGameText->fetch( "GUI:PlayersVersusPlayers" ), i, i );
		GadgetComboBoxAddEntry( m_numPlayers, s, c );
	}
	GadgetComboBoxSetSelectedPos( m_numPlayers, max( 0, pref.getNumPlayers() ) );

	GadgetComboBoxReset( m_maxDisconnects );
	GadgetComboBoxAddEntry( m_maxDisconnects, TheGameText->fetch( "GUI:Any" ), c );
	for( i = 1; i < MAX_DISCONNECTS_COUNT; ++i )
	{
		s.format( L"%d", MAX_DISCONNECTS[i] );
		GadgetComboBoxAddEntry( m_maxDisconnects, s, c );
	}
	m_selectedMap = max( 0, pref.getMaxDisconnects() );
	GadgetComboBoxSetSelectedPos( m_maxDisconnects, m_selectedMap );
	m_isStopping = false;
	m_isMatching = true;

	GadgetComboBoxReset( m_maxPing );
	quickMatchMaxPingEntries = (TheGameSpyConfig->getPingTimeoutInMs() - 1) / 100;
	quickMatchMaxPingEntries++;
	for( i = 1; i < quickMatchMaxPingEntries; ++i )
	{
		s.format( TheGameText->fetch( "GUI:TimeInMilliseconds" ), i * 100 );
		GadgetComboBoxAddEntry( m_maxPing, s, c );
	}
	GadgetComboBoxAddEntry( m_maxPing, TheGameText->fetch( "GUI:ANY" ), c );
	m_matchingLevel = pref.getMaxPing();
	if( m_matchingLevel < 0 )
		m_matchingLevel = 0;
	if( m_matchingLevel >= quickMatchMaxPingEntries )
		m_matchingLevel = quickMatchMaxPingEntries - 1;
	GadgetComboBoxSetSelectedPos( m_maxPing, m_matchingLevel );

	m_isMatching = false;
	populateQMColorComboBox( pref );

	Int selected;
	GadgetComboBoxGetSelectedPos( m_ladder, &selected );
	Int index = (Int)GadgetComboBoxGetItemData( m_ladder, selected );
	const LadderInfo *li = TheLadderList->findLadderByIndex( index );
	populateQMSideComboBox( pref.getSide(), li );

	if( TheQuickMatchLadderPanel )
		TheQuickMatchLadderPanel->populateLadderList();
	TheShell->showShellMap( true );
	TheGameSpyGame->reset();

	GadgetListBoxReset( m_mapSelect );
	populateQuickMatchMapSelectListbox( pref );
	UpdateLocalPlayerStats();
	UpdateStartButton();

	TheTransitionHandler->setGroup( AsciiString( "WOLQuickMatchMenuFade" ) );
	m_currentMatchingLevel = lookup->bfmeGoEGD( (void *)m_currentMatchingLevelKey );
	((Gen_00505530 *)this)->bfmeChanged();
	m_parentStats->winHide( true );
	m_parentProgress->winHide( true );
	m_quickMatchList->winHide( true );
	m_stop->winHide( true );
	m_widen->winHide( true );
	isInQuickMatchInit = false;
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x01104DE4, read from the retail image.
extern "C" void __identifier("?handle@Rva0050EAF0@@WCBI@AEXXZ")();
extern "C" void * const __identifier("?BfmeAptScreenDisconnectScreenSecondaryVftable@@3PAPBXA")[1] =
{
	(void *)&__identifier("?handle@Rva0050EAF0@@WCBI@AEXXZ"),
};

// Other files call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??_GBfmeAptScreenDisconnectScreen@@UAEPAXI@Z" )();
// ?handle@Rva0050EAF0@@UAEXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?handle@Rva0050EAF0@@UAEXXZ" )()
{
	__identifier( "??_GBfmeAptScreenDisconnectScreen@@UAEPAXI@Z" )();
}
