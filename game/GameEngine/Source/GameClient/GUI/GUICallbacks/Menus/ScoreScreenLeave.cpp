// Retail RVA 0x00573000, 359 bytes.
// The callers at 0x005731C0, 0x005731D0, and 0x0057811D identify this routine
// as the shared score-screen exit path.

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/shims/asciistring_downloadmanager

#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../../Include/Common/ScalarTypes.h"

enum ObjectID
{
	OBJECT_ID_UNUSED = 0
};

extern "C" void __identifier("?bfmeInitVSG@BfmeCreditsVSG@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfme_hideBackground@WindowManager@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?apply@Rva00465B80@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCommit@Gen_005A4470@@QAEXXZ")() throw(...);
extern "C" void __identifier("?flag@Rva003BCB00@@QAE_NXZ")() throw(...);

// The timed-operation pump's firstCall binding, retail 0x00435D6E
// (?fade005651F0@@YAIM_N@Z: unsigned int __cdecl (float, bool)), and the serial key it
// writes, retail 0x012ED588 (?fadeQueueKey@@3IA).
extern unsigned int __cdecl fade005651F0( float, bool );
extern unsigned fadeQueueKey;

class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &name, int owner );
	virtual void slot00();
	~AudioEventRTS();

private:
	unsigned char m_unmodelled[ 0x6c ];
};

extern "C" void __identifier( "?setIsLogicalAudio@AudioEventRTS@@QAEX_N@Z" )() throw( ... );
class LwsAudioEventRTS
{
public:
	__forceinline void setIsLogicalAudio( Bool logical )
	{
		union { void (*symbol)(); void (LwsAudioEventRTS::*member)( Bool ); } call;
		call.symbol = &__identifier( "?setIsLogicalAudio@AudioEventRTS@@QAEX_N@Z" );
		(this->*call.member)( logical );
	}
};

class ClientSubsystem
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
	virtual void slot40();
	virtual void addAudioEvent( AudioEventRTS *event );
	virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54();
	virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual void slot68();
	virtual void slot6c( int a, int b, int c );
};

class CampaignManager
{
public:
	__forceinline bool hasFollowUp()
	{
		typedef bool (CampaignManager::*MemberThunk)();
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?flag@Rva003BCB00@@QAE_NXZ");
		return (this->*thunk.member)();
	}
};

class Rva012F49B4Thing
{
public:
	__forceinline void returnToShell()
	{
		typedef void (Rva012F49B4Thing::*MemberThunk)();
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?bfmeInitVSG@BfmeCreditsVSG@@QAEXXZ");
		(this->*thunk.member)();
	}
};

class WindowManager
{
public:
	__forceinline void returnToShell()
	{
		typedef void (WindowManager::*MemberThunk)();
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?apply@Rva00465B80@@QAEXXZ");
		(this->*thunk.member)();
	}

	__forceinline void hideBackgroundForLeave( Bool hide )
	{
		typedef void (WindowManager::*MemberThunk)( Bool );
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?bfme_hideBackground@WindowManager@@QAEX_N@Z");
		(this->*thunk.member)( hide );
	}
};

class Mouse
{
public:
	__forceinline void returnToShell()
	{
		typedef void (Mouse::*MemberThunk)();
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?bfmeCommit@Gen_005A4470@@QAEXXZ");
		(this->*thunk.member)();
	}
};

class Shell
{
public:
	char m_unmodelled[ 0x50 ];
	Bool m_shellMapActive;
};

class BfmeAptScreenScoreScreen
{
public:
	char m_unmodelled[ 0x25c ];
	int m_gameType;
};

class AudioManager;

extern AudioManager *TheAudio;
// Retail 0x012F1028: use the existing data owner; retain the local pointee view.
extern class LivingWorldLogic *TheLivingWorldLogic;
class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager
extern Mouse *TheMouse;
extern Shell *TheShell;
extern BfmeAptScreenScoreScreen *Rva012F4B50ScoreScreen;

class LoadGameFadeHolder
{
public:
	LoadGameFadeHolder( void *binding ) throw();
	LoadGameFadeHolder( const LoadGameFadeHolder &other ) throw() : m_ptr( other.m_ptr ) {}
	~LoadGameFadeHolder() throw() {}

	void *m_ptr;
};

bool postTimedOp( LoadGameFadeHolder holder, void *key );

// ?_bfme_leaveScoreScreen@@YAXXZ
void _bfme_leaveScoreScreen()
{
	if ( Rva012F4B50ScoreScreen == 0 )
		return;

	((ClientSubsystem *)TheAudio)->slot6c( 2, 1, 0 );
	if ( Rva012F4B50ScoreScreen->m_gameType == 0 )
	{
		if ( reinterpret_cast<CampaignManager *>(TheLivingWorldLogic)->hasFollowUp() )
		{
			if ( reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu) != 0 )
				reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu)->returnToShell();
			g_theWindowManager->returnToShell();
			return;
		}

		TheShell->m_shellMapActive = 1;
		g_theWindowManager->returnToShell();
		TheMouse->returnToShell();
		g_theWindowManager->hideBackgroundForLeave( true );
		postTimedOp( LoadGameFadeHolder( (void *)fade005651F0 ),
			(void *)&fadeQueueKey );
		return;
	}

	AudioEventRTS event( AsciiString( "Shell2Music" ), 2 );
	((LwsAudioEventRTS *)&event)->setIsLogicalAudio( false );
	((ClientSubsystem *)TheAudio)->addAudioEvent( &event );
	g_theWindowManager->returnToShell();
}
