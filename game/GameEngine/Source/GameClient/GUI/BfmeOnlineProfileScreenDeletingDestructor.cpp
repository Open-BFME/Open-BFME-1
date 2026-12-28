// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: BfmeOnlineProfileScreen scalar-deleting destructor at retail RVA
// 0x005543A0 (30 bytes). The exact OnlineProfile constructor at 0x00557C00
// installs vtable 0x011085E8, whose slot zero routes through ILT 0x0003F666;
// the matched complete destructor at 0x00553EE0 resets that view and tears
// down the registered profile images and tooltips.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?aptSlot1@BfmeOnlineProfileScreen@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?dup_00553e50@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva_00553e40_constant_one@@YGHIIII@Z" )() throw( ... );
extern "C" void __identifier( "?aptSlot5@BfmeOnlineProfileScreen@@UAEXXZ" )() throw( ... );

class BfmeOnlineProfileScreen
{
public:
	virtual ~BfmeOnlineProfileScreen();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeOnlineProfileScreenSlot01, BfmeOnlineProfileScreen, "?aptSlot1@BfmeOnlineProfileScreen@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeOnlineProfileScreenSlot02, BfmeOnlineProfileScreen, "?dup_00553e50@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeOnlineProfileScreenSlot03, BfmeOnlineProfileScreen, "?OnProgressUpdate@DownloadManager@@UAEJHHHH@Z" )
	BFME_TABLE_SLOT( bfmeOnlineProfileScreenSlot04, BfmeOnlineProfileScreen, "?rva_00553e40_constant_one@@YGHIIII@Z" )
	BFME_TABLE_SLOT( bfmeOnlineProfileScreenSlot05, BfmeOnlineProfileScreen, "?aptSlot5@BfmeOnlineProfileScreen@@UAEXXZ" )
};

void forceBfmeOnlineProfileScreenDeletingDestructor()
{
	BfmeOnlineProfileScreen value;
}
