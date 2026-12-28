// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: RadiusDecalUpdate scalar-deleting destructor at retail RVA
// 0x002A0720 (30 bytes). Its exact constructor at 0x002A0640, complete
// destructor at 0x002A04E0, factories, pool, and landed decal methods
// establish the class. The destructor ILT is 0x00012EC7.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );

class RadiusDecalUpdate
{
public:
	virtual ~RadiusDecalUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( radiusDecalUpdateSlot01, RadiusDecalUpdate, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

void forceRadiusDecalUpdateDeletingDestructor()
{
	RadiusDecalUpdate value;
}
