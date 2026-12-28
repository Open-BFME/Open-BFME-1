// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for PartitionFilterPolygonTrigger.
// Vtable 0x00C95714 slots name this class (?Allow@PartitionFilterPolygonTrigger@@UBE_NABVObject@@@Z); its slot zero routes
// through ILT 0x000432AC to this 30-byte wrapper, whose complete destructor
// route ILT 0x0000C5F9 reaches cleanup body 0x00149FE0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Allow@PartitionFilterPolygonTrigger@@UBE_NABVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?AllowPlayer@PartitionFilter@@UBEIXZ" )() throw( ... );

class PartitionFilterPolygonTrigger
{
public:
	virtual ~PartitionFilterPolygonTrigger();
private:
	friend void forcePartitionFilterPolygonTriggerDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( partitionFilterPolygonTriggerSlot01, PartitionFilterPolygonTrigger, "?Allow@PartitionFilterPolygonTrigger@@UBE_NABVObject@@@Z" )
	BFME_TABLE_SLOT( partitionFilterPolygonTriggerSlot02, PartitionFilterPolygonTrigger, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

void forcePartitionFilterPolygonTriggerDeletingDestructor()
{
	PartitionFilterPolygonTrigger value;
}
