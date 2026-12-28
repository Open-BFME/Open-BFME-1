// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: DynamicShroudClearingRangeUpdate scalar-deleting destructor at
// retail RVA 0x0028EBC0 (30 bytes). The exact constructor at 0x0028E410,
// complete destructor at 0x0028E630, factories, pool, and landed grid-decal
// methods establish the class. The destructor ILT is 0x000465E7.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );

class DynamicShroudClearingRangeUpdate
{
protected:
	virtual ~DynamicShroudClearingRangeUpdate();
private:
	// Retail's destructor is protected (ILT 0x000465E7 CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceDynamicShroudClearingRangeUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dynamicShroudClearingRangeUpdateSlot01, DynamicShroudClearingRangeUpdate, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

void forceDynamicShroudClearingRangeUpdateDeletingDestructor()
{
	DynamicShroudClearingRangeUpdate value;
}
