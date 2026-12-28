// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "OnlineLoginPreferences.h"
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00548D10Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?_bfme_syncLoginGadgets@BfmeAptScreenOnlineLogin@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeHandleAH@BfmeOwnAH@@QAEHPAXHEH@Z" )() throw( ... );
extern "C" void __identifier( "?rva00552aa0@BfmeAptScreenOnlineLogin@@QAEHPAXI00@Z" )() throw( ... );
extern "C" void __identifier( "?_bfme_update@BfmeAptScreenOnlineLogin@@UAEXXZ" )() throw( ... );

class BfmeAptGameWindow
{
public:
	virtual ~BfmeAptGameWindow()
	{
		bfmeDestroy();
	}
	void bfmeDestroy();

private:
	unsigned char m_unmodelled[ 0x38 ];
public:
	BFME_TABLE_BASE
	virtual void bfmeAptGameWindowSlot01() = 0;
	virtual void bfmeAptGameWindowSlot02() = 0;
	virtual void bfmeAptGameWindowSlot03() = 0;
	virtual void bfmeAptGameWindowSlot04() = 0;
	virtual void bfmeAptGameWindowSlot05() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_00021fc1@@YAXXZ
// (game/gen_small/thunks_016.cpp, matched gen-thunk, target 0x00864e20), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeDestroy@BfmeAptGameWindow@@QAEXXZ=?j_00021fc1@@YAXXZ")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowManager.h
class GameWindowManager
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2C() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38() = 0;
	virtual void slot3C() = 0;
	virtual void slot40() = 0;
	virtual void slot44() = 0;
	virtual void slot48() = 0;
	virtual void slot4C() = 0;
	virtual void slot50() = 0;
	virtual void slot54() = 0;
	virtual void slot58() = 0;
	virtual void slot5C() = 0;
	virtual void slot60() = 0;
	virtual void slot64() = 0;
	virtual void slot68() = 0;
	virtual void slot6C() = 0;
	virtual void slot70() = 0;
	virtual void slot74() = 0;
	virtual void slot78() = 0;
	virtual void slot7C() = 0;
	virtual void slot80() = 0;
	virtual void slot84() = 0;
	virtual void slot88() = 0;
	virtual void slot8C() = 0;
	virtual void slot90() = 0;
	virtual void slot94() = 0;
	virtual void slot98() = 0;
	virtual void slot9C() = 0;
	virtual void bfmeOnlineLoginShutdown() = 0;
};

class BfmeImeManager
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void bfmeDetach() = 0;
};

void _bfme_closeAptScreen( const AsciiString &name );

extern GameWindowManager *TheWindowManager;
class IMEManagerInterface;
extern IMEManagerInterface *TheIMEManager;

class BfmeAptScreenOnlineLogin;
extern BfmeAptScreenOnlineLogin *TheBfmeOnlineLogin;

class BfmeAptScreenOnlineLogin : public BfmeAptGameWindow
{
public:
	virtual ~BfmeAptScreenOnlineLogin();

private:
	GameSpyLoginPreferences m_state;
	unsigned char m_unmodelled74[ 0xA8 - 0x74 ];
	AsciiString m_name;
	unsigned int m_tail;
public:
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot01, BfmeAptGameWindow, "?Rva00548D10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot02, BfmeAptGameWindow, "?_bfme_syncLoginGadgets@BfmeAptScreenOnlineLogin@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot03, BfmeAptGameWindow, "?bfmeHandleAH@BfmeOwnAH@@QAEHPAXHEH@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot04, BfmeAptGameWindow, "?rva00552aa0@BfmeAptScreenOnlineLogin@@QAEHPAXI00@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot05, BfmeAptGameWindow, "?_bfme_update@BfmeAptScreenOnlineLogin@@UAEXXZ" )
};

BfmeAptScreenOnlineLogin::~BfmeAptScreenOnlineLogin()
{
	if( TheBfmeOnlineLogin == this )
	{
		{
			AsciiString callback( "AptOnlineLogin::InitGadgets" );
			_bfme_closeAptScreen( callback );
		}
		if( TheWindowManager )
			TheWindowManager->bfmeOnlineLoginShutdown();
		((BfmeImeManager *)TheIMEManager)->bfmeDetach();
		TheBfmeOnlineLogin = 0;
	}
}
