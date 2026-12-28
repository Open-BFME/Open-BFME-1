// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for Money.
// Constructor 0x000E1540 installs dedicated vtable 0x00C83D18; its slot
// zero routes through ILT 0x00042B27 to this 30-byte wrapper, whose complete
// destructor route ILT 0x000424BA reaches cleanup body 0x000CBAE0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@Money@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@Money@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000CBAD0Named@@QBEPBDXZ")() throw(...);

class Money
{
protected:
	virtual ~Money();
private:
	friend void forceMoneyDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Money, "?loadPostProcess@Money@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Money, "?name@Rva000CBAD0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Money, "?DoXfer@Money@@MAEXAAVXfer@@@Z" )
};

void forceMoneyDeletingDestructor()
{
	Money value;
}
