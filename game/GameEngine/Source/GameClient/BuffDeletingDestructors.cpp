// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5 scalar-deleting destructors for the matched BuffManager family.
// The complete destructors restore class-specific vtables, and the matched
// manager constructor plus embedded BuffEntry layout establish both owners.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00409840Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00409B00Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo9A@BfmeObj9A@@QAEXPAVBfmeSrc9A@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0040aea0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?name@Rva0040AFE0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?transfer@BuffTransfer0040A260@@QAEXPAVXfer@@@Z")() throw(...);

class BuffEntry
{
public:
	virtual ~BuffEntry();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, BuffEntry, "?Rva00409840Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot02, BuffEntry, "?m@Gen_0040aea0@@QAEIXZ" )
	BFME_TABLE_SLOT( table2Slot03, BuffEntry, "?transfer@BuffTransfer0040A260@@QAEXPAVXfer@@@Z" )
};

class BuffManager
{
public:
	virtual ~BuffManager();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BuffManager, "?Rva00409B00Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BuffManager, "?name@Rva0040AFE0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BuffManager, "?bfmeGo9A@BfmeObj9A@@QAEXPAVBfmeSrc9A@@@Z" )
};

void forceBuffDeletingDestructors()
{
	BuffEntry entry;
	BuffManager manager;
}
