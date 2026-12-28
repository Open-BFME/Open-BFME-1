// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: TunnelTracker scalar-deleting destructor at retail RVA 0x000F8D50
// (30 bytes). The exact constructor at 0x000F8980 installs vtable 0x01085FD8,
// whose slot zero routes through ILT 0x000123FF to this wrapper. The complete
// destructor is reached through ILT 0x0002A19E.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@TunnelTracker@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva000F8A30Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@TunnelTracker@@MAEXPAVXfer@@@Z" )() throw( ... );

class TunnelTracker
{
public:
	virtual ~TunnelTracker();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tunnelTrackerSlot01, TunnelTracker, "?loadPostProcess@TunnelTracker@@MAEXXZ" )
	BFME_TABLE_SLOT( tunnelTrackerSlot02, TunnelTracker, "?name@Rva000F8A30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tunnelTrackerSlot03, TunnelTracker, "?xfer@TunnelTracker@@MAEXPAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceTunnelTrackerDeletingDestructor(const TunnelTracker &that)
{
	TunnelTracker value(that);
}
