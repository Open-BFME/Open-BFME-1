// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: BuffNuggetFXNugget scalar-deleting destructor at retail RVA
// 0x0042D7A0 (30 bytes). Its exact constructor at 0x0042D2B0, complete
// destructor at 0x0042D7D0, parser, and recovered field layout establish the
// class. The destructor ILT is 0x0002499C.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?method@Rva0042D410Owner@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@BuffNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoFHH@BfmeThingFHH@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class BuffNuggetFXNugget
{
public:
	virtual ~BuffNuggetFXNugget();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( buffNuggetFXNuggetSlot01, BuffNuggetFXNugget, "?method@Rva0042D410Owner@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( buffNuggetFXNuggetSlot02, BuffNuggetFXNugget, "?doFXObj@BuffNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( buffNuggetFXNuggetSlot03, BuffNuggetFXNugget, "?bfmeGoFHH@BfmeThingFHH@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( buffNuggetFXNuggetSlot04, BuffNuggetFXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceBuffNuggetFXNuggetDeletingDestructor(const BuffNuggetFXNugget &that)
{
	BuffNuggetFXNugget value(that);
}
