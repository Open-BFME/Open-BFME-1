// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BfmeAptScreenOnlineHome destructor, retail 0x00545FF0, 293 bytes.
// Named by AptOnlineHome::InitGadgets / OnlineHome gadget string xrefs and
// vtable 0x01107B70 (installed by ctor 0x005484E0 / S4Guarded0055BAA0).

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00546160Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?updateAptCurrentDateAndTime@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva_00545ca0_constant_one@@YGHIIII@Z" )() throw( ... );
extern "C" void __identifier( "?updatePeerResponses00547160@BfmeAptScreenOnlineHome@@UAEXXZ" )() throw( ... );

class BfmeAptGameWindow
{
public:
	virtual ~BfmeAptGameWindow()
	{
		bfmeDestroy();
	}
	void bfmeDestroy();

private:
	unsigned char m_unmodelled[ 0x3C ];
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

void _bfme_closeAptScreen( const AsciiString &name );

extern WindowManager *g_rva012F19E8WindowManager;
extern void *TheBfmeOnlineHomeSlot;
extern const char *g_onlineHomeGadgetsImage;
extern const char *g_onlineHomeGadgetsImageLevelIconMain;

class BfmeAptScreenOnlineHome : public BfmeAptGameWindow
{
public:
	virtual ~BfmeAptScreenOnlineHome();
public:
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot01, BfmeAptGameWindow, "?Rva00546160Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot02, BfmeAptGameWindow, "?updateAptCurrentDateAndTime@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot03, BfmeAptGameWindow, "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot04, BfmeAptGameWindow, "?rva_00545ca0_constant_one@@YGHIIII@Z" )
	BFME_TABLE_SLOT( bfmeAptGameWindowSlot05, BfmeAptGameWindow, "?updatePeerResponses00547160@BfmeAptScreenOnlineHome@@UAEXXZ" )
};

BfmeAptScreenOnlineHome::~BfmeAptScreenOnlineHome()
{
	if( this == TheBfmeOnlineHomeSlot )
	{
		{
			AsciiString name( g_onlineHomeGadgetsImage );
			g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
		}
		{
			AsciiString name( g_onlineHomeGadgetsImageLevelIconMain );
			g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget( name );
		}
		{
			AsciiString name( "OnlineShell/OnlineHome/tooltipPlayerLevelIcon" );
			g_rva012F19E8WindowManager->removeAptObject( name );
		}
		{
			AsciiString name( "AptOnlineHome::InitGadgets" );
			_bfme_closeAptScreen( name );
		}
		TheBfmeOnlineHomeSlot = 0;
	}
}
