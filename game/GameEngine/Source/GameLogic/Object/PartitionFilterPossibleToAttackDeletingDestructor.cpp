// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for PartitionFilterPossibleToAttack.
// Constructor 0x004C12B0 installs dedicated vtable 0x00CFD964; its slot
// zero routes through ILT 0x00009B7E to this 30-byte wrapper, whose complete
// destructor route ILT 0x0002C935 reaches cleanup body 0x004C1150.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?slot04@Rva004C1B60Adapter@@UAE?AVRva004C1510Handle@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva004C1160@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCWD@@YAHXZ" )() throw( ... );

class PartitionFilterPossibleToAttack
{
protected:
	virtual ~PartitionFilterPossibleToAttack();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002c935@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1PartitionFilterPossibleToAttack@@MAE@XZ=?j_0002c935@@YAXXZ")
private:
	friend void forcePartitionFilterPossibleToAttackDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( partitionFilterPossibleToAttackSlot01, PartitionFilterPossibleToAttack, "?slot04@Rva004C1B60Adapter@@UAE?AVRva004C1510Handle@@XZ" )
	BFME_TABLE_SLOT( partitionFilterPossibleToAttackSlot02, PartitionFilterPossibleToAttack, "?get@Rva004C1160@@QAEHXZ" )
	BFME_TABLE_SLOT( partitionFilterPossibleToAttackSlot03, PartitionFilterPossibleToAttack, "?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z" )
	BFME_TABLE_SLOT( partitionFilterPossibleToAttackSlot04, PartitionFilterPossibleToAttack, "?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z" )
	BFME_TABLE_SLOT( partitionFilterPossibleToAttackSlot05, PartitionFilterPossibleToAttack, "?bfmeGoCWD@@YAHXZ" )
};

void forcePartitionFilterPossibleToAttackDeletingDestructor()
{
	PartitionFilterPossibleToAttack value;
}
