// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ScoreKeeper scalar-deleting destructor at retail RVA 0x000E9FE0
// (30 bytes). The exact constructor at 0x000EA390 installs vtable 0x01084DF0,
// whose slot zero routes through ILT 0x00026B75 to this wrapper. The complete
// destructor is reached through ILT 0x0002CD7C.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@ScoreKeeper@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000E9B10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@ScoreKeeper@@MAEXPAVXfer@@@Z")() throw(...);

class ScoreKeeper
{
public:
	virtual ~ScoreKeeper();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ScoreKeeper, "?loadPostProcess@ScoreKeeper@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ScoreKeeper, "?name@Rva000E9B10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, ScoreKeeper, "?xfer@ScoreKeeper@@MAEXPAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceScoreKeeperDeletingDestructor(const ScoreKeeper &that)
{
	ScoreKeeper value(that);
}
