// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Two BfmeAptScreenMainMenu button handlers with no ledger row: retail
// 0x0051DCF0 and 0x0051DB10. The constructor at 0x0051F3A0 registers them
// under the selector strings "AptMainMenu::LoadReplay" and
// "AptMainMenu::OnlineButtonPressed", and AptMainMenuConstructor.cpp already
// names both methods. Each one first runs the shell music helper at
// 0x0051D590 on this, which Rva0051D590ShellMusic.cpp calls first().

class Rva0051D590
{
public:
	void first();
};

void showAptSaveLoad( void *arg0, int flags, const volatile char extra );

// Retail 0x006304A0, reached through ILT 0x0004B664
// (MainMenuUtilsStartPatchCheckBFME.cpp).
void StartPatchCheck( bool checkingBeforeOnline );

class BfmeAptScreenMainMenu
{
public:
	void _bfme_loadReplay( const char *name );
	void _bfme_onlineButtonPressed( const char *name );
};

void BfmeAptScreenMainMenu::_bfme_loadReplay( const char *name )
{
	(void)name;
	( (Rva0051D590 *)this )->first();
	showAptSaveLoad( (void *)2, 4, 0 );
}

void BfmeAptScreenMainMenu::_bfme_onlineButtonPressed( const char *name )
{
	(void)name;
	( (Rva0051D590 *)this )->first();
	StartPatchCheck( true );
}

// Other files register or call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?_bfme_loadReplay@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
// ?_bfme_loadReplay@BfmeAptScreenMainMenu@@QAEXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?_bfme_loadReplay@BfmeAptScreenMainMenu@@QAEXXZ" )()
{
	__identifier( "?_bfme_loadReplay@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
}
extern "C" void __cdecl __identifier( "?_bfme_onlineButtonPressed@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
// ?_bfme_onlineButtonPressed@BfmeAptScreenMainMenu@@QAEXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?_bfme_onlineButtonPressed@BfmeAptScreenMainMenu@@QAEXXZ" )()
{
	__identifier( "?_bfme_onlineButtonPressed@BfmeAptScreenMainMenu@@QAEXPBD@Z" )();
}
