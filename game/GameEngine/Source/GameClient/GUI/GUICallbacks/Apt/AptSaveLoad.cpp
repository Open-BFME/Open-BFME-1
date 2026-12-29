// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// BfmeAptScreenSaveLoad destructor, retail 0x0056E230 (753 bytes of code, jump table after).
// Identity: installs the vtable pair 0x0110A684 / 0x0110A680 of constructor 0x0056E980, and its
// only caller is the deleting destructor 0x0056E830; layout follows AptQuitMenu.cpp.

#include <list>
#include "GameClient/BfmeAptScreenBaseLayout.h"
#include "ascii_string.h"

#include "../../../../../Include/Common/ScalarTypes.h"


#define TRUE true
#define FALSE false

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeHandleAG@BfmeOwnAG@@QAEHHEH@Z" )() throw( ... );
extern "C" void __identifier( "?checkMsg@Rva56E070StateOwner@@QAEHHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva0056FD90@Rva56E070StateOwner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0056fd20@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004653F0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00465400@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00465410NoOp@@YAXXZ" )() throw( ... );

// BFME SaveGameInfo (GameStateSaveGameInfoDtor.cpp): saveFileType at +0x28.
class SaveGameInfo
{
public:
	~SaveGameInfo();

	char m_unmodelled00[ 0x28 ];
	Int saveFileType;
	char m_unmodelled2C[ 0x04 ];
};

// Zero Hour GameState.h AvailableGameInfo; 0x3C bytes in BFME.
struct AvailableGameInfo
{
	AvailableGameInfo( const AvailableGameInfo &other );

	AsciiString filename;
	SaveGameInfo saveGameInfo;
	AvailableGameInfo *next;
	AvailableGameInfo *prev;
};

// Zero Hour GameState.h numbering.
#include "../../../../../Include/Common/Enums/SaveCode.h"







class BfmePopupSaveGameState
{
public:
	SaveCode loadGame( AvailableGameInfo gameInfo );
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?loadGame@GameState@@QAE?AW4SaveCode@@UAvailableGameInfo@@@Z")() throw(...);
typedef SaveCode (BfmePopupSaveGameState::*LoadGameBodyFn)(AvailableGameInfo);
static __forceinline LoadGameBodyFn loadGameBody()
{
	union { void (*symbol)(); LoadGameBodyFn member; } body;
	body.symbol = &__identifier("?loadGame@GameState@@QAE?AW4SaveCode@@UAvailableGameInfo@@@Z");
	return body.member;
}

class GameState;
extern GameState *TheGameState;

class RecorderClass
{
public:
	Bool playbackFile( AsciiString filename );
};

extern RecorderClass *TheRecorder;

class GameEngine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void reset();
};

extern GameEngine *TheGameEngine;

// ?setGamePaused@BfmeGameLogicPause@@QAEX_NH0@Z, body 0x00383490.
class BfmeGameLogicPause
{
public:
	void setGamePaused( Bool paused, Int pauseMode, Bool affectInput );
	void clearGameData( Bool showScoreScreen, Bool unknown );
};

class GameLogic : public BfmeGameLogicPause
{
};

extern GameLogic *TheGameLogic;

class Shell
{
public:
	void hide( Bool doHide );
	void showShell( Bool runInit );
};

extern Shell *TheShell;

// The shell singleton, retail 0x012F4B58: EA's `Shell *TheShell`
// (?TheShell@@3PAVShell@@A), defined once in
// game/GameEngine/Source/GameClient/GUI/Shell/Shell.cpp.  The view below is
// this TU's look at the same object, cast at the use.
class Rva0051D690Shell
{
public:
	bool check();
};

class Rva0051D690Audio
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3c();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4c();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5c();
	virtual void slot60(); virtual void slot64(); virtual void slot68();
	virtual void slot6c( int a, int b, int c );
};

// The linked build has one mangled name for the global at 0x012ED668: the
// canonical `AudioManager *TheAudio`, defined in GameAudio.cpp.
// Rva0051D690Audio is this TU's view of it.
class AudioManager;
extern AudioManager *TheAudio;

class WindowManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();

	void bfme_hideBackground( bool flag );
};

// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager

// 0x0046DD00 (`add ecx,0x1c; jmp`), landed under this opaque name; it takes the
// registration name, so the call casts it to that signature.
class Rva0046DD00
{
public:
	void invoke();
};

typedef void ( Rva0046DD00::*Rva0046DD00TakeName )( const AsciiString &name );

class GameWindowManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
};

extern GameWindowManager *TheWindowManager;

// The 0x012F4B40 singleton is the quit menu (AptQuitMenu.cpp clears it and
// tests its +0x259 flag before hiding the background).
class BfmeAptScreenQuitMenu
{
public:
	char m_unmodelled00[ 0x259 ];
	bool m_field259;
};


extern BfmeAptScreenQuitMenu *g_obj12F4B40;

class AptSaveLoad;
class BfmeAptScreenSaveLoad;
BfmeAptScreenSaveLoad *TheAptSaveLoad = 0;

extern const char *g_saveLoadRegistrations012B7E60[ 2 ];

void _bfme_closeAptScreen( const AsciiString &name );
void bfmeOpenEAH( void *param );

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
public:
	BFME_TABLE_BASE
	virtual void _bfme_AptGameWindowSlot01() = 0;
	virtual void _bfme_AptGameWindowSlot02() = 0;
	virtual void _bfme_AptGameWindowSlot03() = 0;
	virtual void _bfme_AptGameWindowSlot04() = 0;
	virtual void _bfme_AptGameWindowSlot05() = 0;
	virtual void _bfme_AptGameWindowSlot06() = 0;
	virtual void _bfme_AptGameWindowSlot07() = 0;
	virtual void _bfme_AptGameWindowSlot08() = 0;
	virtual void _bfme_AptGameWindowSlot09() = 0;
	virtual void _bfme_AptGameWindowSlot10() = 0;
	virtual void _bfme_AptGameWindowSlot11() = 0;
	virtual void _bfme_AptGameWindowSlot12() = 0;
	virtual void _bfme_AptGameWindowSlot13() = 0;
};

class BfmeAptScreenSaveLoadSecondary
{
public:
	virtual void slot00() = 0;

private:
	char m_unmodelled[ 0x3c ];
};

class BfmeAptScreenSaveLoad : public _bfme_AptGameWindow, public BfmeAptScreenSaveLoadSecondary
{
public:
	virtual ~BfmeAptScreenSaveLoad();

private:
	Int m_state;
	AvailableGameInfo *m_selectedGame25C;
	Bool m_pausedOnEntry260;
	char m_unmodelled261[ 0x278 - 0x261 ];
	Bool m_flag278;
	char m_unmodelled279[ 0x280 - 0x279 ];
	Bool m_flag280;
	_STL::list<AvailableGameInfo> m_games284;
public:
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot01, _bfme_AptGameWindow, "?bfmeHandleAG@BfmeOwnAG@@QAEHHEH@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot02, _bfme_AptGameWindow, "?checkMsg@Rva56E070StateOwner@@QAEHHPAX0@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot03, _bfme_AptGameWindow, "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot04, _bfme_AptGameWindow, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot05, _bfme_AptGameWindow, "?rva0056FD90@Rva56E070StateOwner@@QAEHXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot06, _bfme_AptGameWindow, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot07, _bfme_AptGameWindow, "?m@Gen_0056fd20@@QAEIXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot08, _bfme_AptGameWindow, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot09, _bfme_AptGameWindow, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot10, _bfme_AptGameWindow, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot11, _bfme_AptGameWindow, "?Rva004653F0True@@YA_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot12, _bfme_AptGameWindow, "?Rva00465400@@YAXXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot13, _bfme_AptGameWindow, "?Rva00465410NoOp@@YAXXZ" )
};

// ??1BfmeAptScreenSaveLoad@@UAE@XZ
BfmeAptScreenSaveLoad::~BfmeAptScreenSaveLoad()
{
	if( g_theWindowManager )
	{
		Bool showBackground = FALSE;
		for( Int i = 0; i < 2; ++i )
		{
			( reinterpret_cast<Rva0046DD00 *>( g_theWindowManager )->*
				reinterpret_cast<Rva0046DD00TakeName>( &Rva0046DD00::invoke ) )(
				AsciiString( g_saveLoadRegistrations012B7E60[ i ] ) );
		}

		_bfme_closeAptScreen( AsciiString( "AptSaveLoad::InitGadgets" ) );
		reinterpret_cast<AptSaveLoad * &>(TheAptSaveLoad) = 0;

		if( TheGameLogic )
			TheGameLogic->setGamePaused( m_pausedOnEntry260, 2, TRUE );

		if( m_state == 5 && m_selectedGame25C )
		{
			switch( m_selectedGame25C->saveGameInfo.saveFileType )
			{
			case 0:
				showBackground = TRUE;
			case 1:
				m_flag280 = TRUE;
				break;
			case 2:
				if( reinterpret_cast<void * &>(g_obj12F4B40) )
					static_cast<BfmeAptScreenQuitMenu *>( reinterpret_cast<void * &>(g_obj12F4B40) )->m_field259 = TRUE;
				m_flag280 = FALSE;
				break;
			case 3:
				m_flag280 = TRUE;
				break;
			}

			bfmeOpenEAH( (void *)2 );
			g_theWindowManager->slot14();
			TheWindowManager->slot14();
			TheShell->hide( TRUE );

			if( m_selectedGame25C->saveGameInfo.saveFileType != 3 )
			{
				switch( (((BfmePopupSaveGameState *)TheGameState)->*loadGameBody())( *m_selectedGame25C ) )
				{
				case SC_FILE_NOT_FOUND:
					TheGameLogic->clearGameData( FALSE, TRUE );
					TheGameEngine->reset();
					TheShell->showShell( TRUE );
					break;
				}
			}
			else if( !TheRecorder->playbackFile( m_selectedGame25C->filename ) )
			{
				TheGameLogic->clearGameData( FALSE, TRUE );
				TheGameEngine->reset();
				TheShell->showShell( TRUE );
			}
		}
		else if( m_state == 9 )
		{
			bfmeOpenEAH( 0 );
			if( m_flag278 )
				TheShell->hide( TRUE );
		}

		if( m_flag280 )
			g_theWindowManager->bfme_hideBackground( showBackground );

		if( !TheShell || !((Rva0051D690Shell *)TheShell)->check() )
			((Rva0051D690Audio *)TheAudio)->slot6c( 2, 1, 0 );
	}
}
