// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BfmeOnlineProfileScreen destructor, retail 0x00553EE0, 702 bytes.
// Mirrors createAptScreenOnlineProfile (AptScreenFactories.cpp, retail
// 0x0055BBA0 / object ctor 0x00557C00, still gen_asm): the singleton lives at
// 0x012F4AB4 (TheBfmeOnlineProfileSlot). If this instance is the live
// singleton and g_rva012F19E8WindowManager (0x012F19E8) is set, it unregisters 8
// image gadgets (through _bfme_removeNamedAptGadget, already pinned by
// OnlineHomeDestructor.cpp) and 4 player-level-icon tooltips (through
// removeAptObject) by name, then clears the singleton. The base class
// destructor call (vfptr reset to ??_7BfmeAptGameWindow@@6B@ then
// bfmeDestroy(), pinned 0x00021FC1, reaching ??1S4Owner@@UAE@XZ) runs
// unconditionally, same shape as OnlineHomeDestructor.cpp / OnlineChatDestructor.cpp.

#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?aptSlot1@BfmeOnlineProfileScreen@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?dup_00553e50@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva_00553e40_constant_one@@YGHIIII@Z" )() throw( ... );
extern "C" void __identifier( "?aptSlot5@BfmeOnlineProfileScreen@@UAEXXZ" )() throw( ... );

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

class WindowManager
{
public:
	void _bfme_removeNamedAptGadget( const AsciiString &name );
	void removeAptObject( const AsciiString &name );
};

extern WindowManager *g_rva012F19E8WindowManager;

class BfmeOnlineProfileScreen;
extern BfmeOnlineProfileScreen *TheBfmeOnlineProfileSlot;

const char *g_bfmeOnlineProfileImageA = "OnlineProfile/componentImages/ImageA";
const char *g_bfmeOnlineProfileImageB = "OnlineProfile/componentImages/ImageB";
const char *g_bfmeOnlineProfileImageC = "OnlineProfile/componentImages/ImageC";
const char *g_bfmeOnlineProfileImageD = "OnlineProfile/componentImages/ImageD";
extern const char *g_bfmeOnlineProfileImageLevelIconA;
extern const char *g_bfmeOnlineProfileImageLevelIconB;
extern const char *g_bfmeOnlineProfileImageLevelIconC;
extern const char *g_bfmeOnlineProfileImageLevelIconD;

class BfmeOnlineProfileScreen : public BfmeAptGameWindow
{
public:
	virtual ~BfmeOnlineProfileScreen();
public:
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot01, BfmeAptGameWindow, "?aptSlot1@BfmeOnlineProfileScreen@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot02, BfmeAptGameWindow, "?dup_00553e50@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot03, BfmeAptGameWindow, "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot04, BfmeAptGameWindow, "?rva_00553e40_constant_one@@YGHIIII@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot05, BfmeAptGameWindow, "?aptSlot5@BfmeOnlineProfileScreen@@UAEXXZ" )
};

BfmeOnlineProfileScreen::~BfmeOnlineProfileScreen()
{
	if( TheBfmeOnlineProfileSlot == this )
	{
		if( g_rva012F19E8WindowManager )
		{
			{
				AsciiString name( g_bfmeOnlineProfileImageA );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageB );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageC );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageD );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageLevelIconA );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageLevelIconB );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageLevelIconC );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( g_bfmeOnlineProfileImageLevelIconD );
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
			}
			{
				AsciiString name( "OnlineShell/OnlineProfile/tooltipPlayerLevelIconGondor" );
				g_rva012F19E8WindowManager->removeAptObject( name );
			}
			{
				AsciiString name( "OnlineShell/OnlineProfile/tooltipPlayerLevelIconRohan" );
				g_rva012F19E8WindowManager->removeAptObject( name );
			}
			{
				AsciiString name( "OnlineShell/OnlineProfile/tooltipPlayerLevelIconIsengard" );
				g_rva012F19E8WindowManager->removeAptObject( name );
			}
			{
				AsciiString name( "OnlineShell/OnlineProfile/tooltipPlayerLevelIconMordor" );
				g_rva012F19E8WindowManager->removeAptObject( name );
			}
		}
		TheBfmeOnlineProfileSlot = 0;
	}
}
