// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AttackNugget scalar-deleting destructor at retail RVA
// 0x001D6D50 (30 bytes). AttackNugget's exact constructor at 0x001D6CD0
// installs vtable 0x0109F5D0, whose slot zero routes through ILT 0x00010816
// to this wrapper. The wrapper calls the complete destructor through ILT
// 0x00013C2D (body 0x001D6D80) before the retail operator-delete call.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoCV@BfmeThingCV@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva001D63B0@@QBEXPBVObject@@0I@Z" )() throw( ... );
extern "C" void __identifier( "?create@AttackNugget@@UBEPAVObject@@PBV2@PBUCoord3D@@1M@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001D6D40@@YGXPAX0@Z" )() throw( ... );

class AttackNugget
{
public:
	virtual ~AttackNugget();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( attackNuggetSlot01, AttackNugget, "?bfmeGoCV@BfmeThingCV@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( attackNuggetSlot02, AttackNugget, "?method@Rva001D63B0@@QBEXPBVObject@@0I@Z" )
	BFME_TABLE_SLOT( attackNuggetSlot03, AttackNugget, "?create@AttackNugget@@UBEPAVObject@@PBV2@PBUCoord3D@@1M@Z" )
	BFME_TABLE_SLOT( attackNuggetSlot04, AttackNugget, "?Rva001D6D40@@YGXPAX0@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceAttackNuggetDeletingDestructor(const AttackNugget &that)
{
	AttackNugget value(that);
}
