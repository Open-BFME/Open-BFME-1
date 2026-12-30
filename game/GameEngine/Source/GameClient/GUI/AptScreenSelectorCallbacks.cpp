// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Three Apt screen callbacks that had no ledger row at all. Each screen
// constructor pushes a selector string and then loads the ILT thunk of the
// callback within about eighty bytes, so the string names the body. Retail
// 0x0051FD66 registers 0x0051D180 under "AptMainMenu::StopGameMovie". Retail
// 0x0056EA93 registers 0x0056A840 under "AptSaveLoad::OnClosed". Retail
// 0x005985F5 registers 0x00589900 under "AptPalantir::OnBttnObserveNextPlayer".
//
// Retail compiles all three with a tail jump, so each one ends in a jmp rather
// than a call and a ret.

class GameMessage;

// ?TheMessageStream@@3PAVMessageStream@@A, the same thirteen empty slots and
// appendMessage at slot 13 that Rva0051D1E0Shutdown.cpp already witnesses.
class MessageStream
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot0A() = 0;
	virtual void slot0B() = 0;
	virtual void slot0C() = 0;
	virtual GameMessage *appendMessage( int type ) = 0;
};

// TU-local view of the retail GameLogic; the global itself is the canonical
// ?TheGameLogic@@3PAVGameLogic@@A from GameLogic/System/GameLogic.cpp.
class GameLogic;

struct Rva00367E30Logic
{
	unsigned char m_unmodelled[ 0x10C ];
	int m_mode;
};

// TU-local view of the retail shell singleton, whose one identity is
// ?TheShell@@3PAVShell@@A at 0x012F4B58.
class Shell
{
public:
	unsigned char m_unmodelled[ 0x50 ];
	char m_bfmeFlagEAH;
};

struct Rva00579160Manager
{
	void bfmeRunEAH();
};

extern MessageStream *TheMessageStream;
extern Shell *TheShell;
class BfmeAptScreenSaveLoad;
extern BfmeAptScreenSaveLoad *TheAptSaveLoad;
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A (data_rows.csv,
// GUI/WindowManager.cpp); Rva00579160TheManager was only a pin.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
#define Rva00579160TheManager ( *(Rva00579160Manager **)&g_rva012F19E8WindowManager )
// ?ThePlayerList@@3PAVPlayerList@@A -- retail 0x012ED748, defined once in
// Common/RTS/PlayerList.cpp. The view above is this TU's own layout of it.
class PlayerList
{
public:
	void observeNextPlayer( bool forward ); // PlayerListObserveNextPlayer.cpp
};
extern PlayerList *ThePlayerList;

extern GameLogic *TheGameLogic;

static inline Rva00367E30Logic *bfmeTheLogic()
{
	return (Rva00367E30Logic *)TheGameLogic;
}

class BfmeAptScreenMainMenu
{
public:
	void _bfme_stopGameMovie( const char *name );
};

class BfmeAptScreenSaveLoad
{
public:
	void _bfme_onClosed( const char *name );
};

class BfmeAptScreenPalantir
{
public:
	void _bfme_onBttnObserveNextPlayer( const char *name );
};

void BfmeAptScreenMainMenu::_bfme_stopGameMovie( const char *name )
{
	(void)name;
	if ( bfmeTheLogic()->m_mode != 8 )
		TheMessageStream->appendMessage( 0x1D );
}

void BfmeAptScreenSaveLoad::_bfme_onClosed( const char *name )
{
	(void)name;
	if ( TheShell )
		TheShell->m_bfmeFlagEAH = 1;
	if ( reinterpret_cast<void * &>(TheAptSaveLoad) )
		Rva00579160TheManager->bfmeRunEAH();
}

// The palantir body compiles to retail's nineteen bytes, but it cannot take a
// ledger row yet. The generated gap row ?j_0058990e@@YAXXZ claims five of those
// bytes as a standalone thunk at 0x0058990E, which is really this body's tail
// jump, and add_match refuses a claim that starts before a scaffold it would
// retire. Retracting that gap row unblocks the claim.
void BfmeAptScreenPalantir::_bfme_onBttnObserveNextPlayer( const char *name )
{
	(void)name;
	ThePlayerList->observeNextPlayer( true );
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?_bfme_stopGameMovie@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
// ?_bfme_stopGameMovie@BfmeAptScreenMainMenu@@QAEXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?_bfme_stopGameMovie@BfmeAptScreenMainMenu@@QAEXXZ" )()
{
	__identifier( "?_bfme_stopGameMovie@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
}
