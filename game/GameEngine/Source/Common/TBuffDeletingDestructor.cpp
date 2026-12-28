// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for TBuff.
// Vtable 0x00D1E134 slots name this class (?xfer@TBuff@@UAEXPAVXfer@@@Z); its slot zero routes
// through ILT 0x00009444 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0003AF5D reaches cleanup body 0x006DABB0.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva006DAD20Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva006DAC30Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@TBuff@@UAEXPAVXfer@@@Z")() throw(...);

class TBuff
{
private:
	virtual ~TBuff();
private:
	friend void forceTBuffDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, TBuff, "?Rva006DAD20Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, TBuff, "?name@Rva006DAC30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, TBuff, "?xfer@TBuff@@UAEXPAVXfer@@@Z" )
};

void forceTBuffDeletingDestructor()
{
	TBuff value;
}
