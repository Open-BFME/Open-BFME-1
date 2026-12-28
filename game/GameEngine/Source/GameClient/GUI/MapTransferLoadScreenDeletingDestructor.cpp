// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for MapTransferLoadScreen.
// Vtable 0x00CF9B60 slots name this class (?update@MapTransferLoadScreen@@UAEXH@Z); its slot zero routes
// through ILT 0x0000F538 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00034081 reaches cleanup body 0x00490E10.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGo1023B@BfmeB1023@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?init@MapTransferLoadScreen@@UAEXPAVGameInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeReset@Gen_00490F00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00490E00NoOp@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )() throw( ... );

class MapTransferLoadScreen
{
public:
	virtual ~MapTransferLoadScreen();
private:
	friend void forceMapTransferLoadScreenDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( mapTransferLoadScreenSlot01, MapTransferLoadScreen, "?bfmeGo1023B@BfmeB1023@@QAEXH@Z" )
	BFME_TABLE_SLOT( mapTransferLoadScreenSlot02, MapTransferLoadScreen, "?init@MapTransferLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( mapTransferLoadScreenSlot03, MapTransferLoadScreen, "?bfmeReset@Gen_00490F00@@QAEXXZ" )
	BFME_TABLE_SLOT( mapTransferLoadScreenSlot04, MapTransferLoadScreen, "?body@Rva00490E00NoOp@@QAEXHH@Z" )
	BFME_TABLE_SLOT( mapTransferLoadScreenSlot05, MapTransferLoadScreen, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

void forceMapTransferLoadScreenDeletingDestructor()
{
	MapTransferLoadScreen value;
}
