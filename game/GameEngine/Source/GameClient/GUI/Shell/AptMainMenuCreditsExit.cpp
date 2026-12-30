// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
//
// BfmeAptScreenMainMenu::_bfme_creditsExit, retail 0x0051E010, 178 bytes. The
// main menu constructor at 0x0051F3A0 pushes the selector string
// "AptMainMenu::CreditsExit" at 0x0051F811 and loads this body's ILT thunk a
// few bytes later, which is what names it. The body resets and deletes
// TheCredits, restores the shell music the credits roll stopped, reverses the
// MainMenuToCreditsScreen transition and puts the frame rate cap back.

#include "StringInline.h"

// Same six virtuals, in the same order, that CreditsMenuInit_Thunk.cpp reads
// off ??_7CreditsManager@@6B@.
class CreditsManager
{
public:
	virtual ~CreditsManager();
	virtual void init();
	virtual void load();
	virtual void postProcessLoad();
	virtual void reset();
	virtual void update();
	virtual void draw();
};

// Same shell singleton and same restore() that
// Rva0051D690MainMenuHelper.cpp uses.
class Rva0051D690Shell
{
public:
	void restore();

	unsigned char m_unmodelled[ 0x59 ];
	unsigned char m_flag59;
};

// The other half of that pair -- retail's `if (!TheShell || !TheShell->check())`
// -- is the shell method at ILT 0x0002000E.  That slot only routes to 0x0057F250,
// which the ledger owns as game/GameEngine/Source/Common/BfmeConv904.cpp's
// ?bfmeGoMC@BfmeThingMC@@QAEHXZ: the same TheAudio global at 0x012ED668, the
// same vtable call at +0xB0, the same bool-in-AL result.  BfmeThingMC is that
// body's ledger class, a placeholder -- the real owner is the Shell -- so the
// class is forward declared here and the cast at the use is the whole
// translation.  Its ledger return type is int while retail tests only AL
// (`test al,al` at +0x3C), hence the explicit (char) narrowing.
class BfmeThingMC
{
public:
	int bfmeGoMC();
};

class Rva0051D690Audio
{
public:
	virtual void slot00(); virtual void slot04();
	virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54();
	virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual void slot68();
	virtual void slot6c( int a, int b, int c );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowTransitions.h
class GameWindowTransitionsHandler
{
public:
	void reverse( AsciiString name );
};

struct Rva006C9270GlobalData
{
	unsigned char m_head[ 0x24 ];
	int m_framesPerSecondLimit;
};

#define BFME_VSLOT( n ) virtual void _bfme_slot##n( void ) = 0
class GameEngine
{
public:
	BFME_VSLOT( 0 ); BFME_VSLOT( 1 ); BFME_VSLOT( 2 ); BFME_VSLOT( 3 );
	BFME_VSLOT( 4 ); BFME_VSLOT( 5 ); BFME_VSLOT( 6 ); BFME_VSLOT( 7 );
	BFME_VSLOT( 8 ); BFME_VSLOT( 9 ); BFME_VSLOT( 10 );
	virtual void setFramesPerSecondLimit( int fps ) = 0;
};
#undef BFME_VSLOT

extern CreditsManager *TheCredits;
// Retail's global at 0x012F4B58 is EA's shell singleton, `Shell *TheShell`
// (?TheShell@@3PAVShell@@A), defined once in
// game/GameEngine/Source/GameClient/GUI/Shell/Shell.cpp.  Rva0051D690Shell above
// is this TU's view of the pointee, so the global is forward declared with its
// real type and the casts at the uses are the whole translation.
class Shell;
extern Shell *TheShell;

// Retail's global at 0x012ED668 is EA's `AudioManager *TheAudio`, defined once in
// game/GameEngine/Source/Common/Audio/GameAudio.cpp.  Rva0051D690Audio above is
// this TU's view of the pointee, so the canonical global is forward declared and
// the cast at the use is the whole translation.
class AudioManager;
extern AudioManager *TheAudio;
extern GameWindowTransitionsHandler *TheTransitionHandler;
// Retail's global at 0x012ED5C8 is EA's `GlobalData *TheWritableGlobalData`,
// defined once in Common/GlobalData.cpp.  Rva006C9270GlobalData above is this
// TU's view of the pointee, so the canonical global is forward declared and the
// cast at the use is the whole translation.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
extern GameEngine *TheGameEngine;

class BfmeAptScreenMainMenu
{
public:
	void _bfme_creditsExit( const char *name );

private:
	unsigned char m_head[ 0x264 ];
	int m_state264;
	unsigned char m_gap268[ 0x14 ];
	AsciiString m_name27C;
};

void BfmeAptScreenMainMenu::_bfme_creditsExit( const char *name )
{
	(void)name;
	if ( TheCredits )
	{
		TheCredits->reset();
		delete TheCredits;
		TheCredits = 0;
	}
	if ( !TheShell || !(char)((BfmeThingMC *)TheShell)->bfmeGoMC() )
	{
		((Rva0051D690Audio *)TheAudio)->slot6c( 2, 1, 0 );
		((Rva0051D690Shell *)TheShell)->restore();
	}
	TheTransitionHandler->reverse( AsciiString( "MainMenuToCreditsScreen" ) );
	m_state264 = 0;
	m_name27C.~AsciiString();
	((Rva0051D690Shell *)TheShell)->m_flag59 = 0;
	TheGameEngine->setFramesPerSecondLimit(
		((Rva006C9270GlobalData *)TheWritableGlobalData)->m_framesPerSecondLimit );
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?_bfme_creditsExit@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
// ?_bfme_creditsExit@BfmeAptScreenMainMenu@@QAEXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?_bfme_creditsExit@BfmeAptScreenMainMenu@@QAEXXZ" )()
{
	__identifier( "?_bfme_creditsExit@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
}
