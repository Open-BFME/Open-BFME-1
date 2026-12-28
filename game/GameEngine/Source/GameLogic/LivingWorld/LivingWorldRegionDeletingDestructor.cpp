// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: LivingWorldRegion scalar-deleting destructor at retail RVA
// 0x0061AB30 (30 bytes). The region constructor at 0x0061AF80 installs vtable
// 0x01117258; slot zero routes through ILT 0x00040B6A to this wrapper, while
// slot two returns the literal class name "LivingWorldRegion". The wrapper's
// destructor call routes through ILT 0x0001C990 to the exact 0x0061A780 body.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00618ED0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0061A850Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?rva0061B170@LivingWorldRegion@@QAEXPAVXfer@@@Z" )() throw( ... );

class LivingWorldRegion
{
public:
	virtual ~LivingWorldRegion();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( livingWorldRegionSlot01, LivingWorldRegion, "?Rva00618ED0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( livingWorldRegionSlot02, LivingWorldRegion, "?name@Rva0061A850Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( livingWorldRegionSlot03, LivingWorldRegion, "?rva0061B170@LivingWorldRegion@@QAEXPAVXfer@@@Z" )
};

void forceLivingWorldRegionDeletingDestructor()
{
	LivingWorldRegion value;
}
