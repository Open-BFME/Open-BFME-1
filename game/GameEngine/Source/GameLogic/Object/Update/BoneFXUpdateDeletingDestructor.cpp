// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for BoneFXUpdate.
// Vtable 0x00CBCA64 slots name this class (?getModuleNameKey@BoneFXUpdate@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x0000C9BE to this 30-byte wrapper, whose complete destructor
// route ILT 0x0001BCE8 reaches cleanup body 0x00289030.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );

class BoneFXUpdate
{
protected:
	virtual ~BoneFXUpdate();
private:
	friend void forceBoneFXUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( boneFXUpdateSlot01, BoneFXUpdate, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

void forceBoneFXUpdateDeletingDestructor()
{
	BoneFXUpdate value;
}
