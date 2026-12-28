// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ParkingPlaceBehavior.
// The exact constructor at 0x001F59F0 installs dedicated vtable 0x010A2A1C;
// slot zero routes through ILT 0x0002F80B to this 30-byte wrapper, whose
// protected complete destructor is reached through ILT 0x0000DEA9.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?setMotion@BridgeScaffoldBehavior@@UAEXW4ScaffoldTargetMotion@@@Z" )() throw( ... );
extern "C" void __identifier( "?getCurrentMotion@BridgeScaffoldBehavior@@UAE?AW4ScaffoldTargetMotion@@XZ" )() throw( ... );
extern "C" void __identifier( "?reverseMotion@BridgeScaffoldBehavior@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setLateralSpeed@BridgeScaffoldBehavior@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?setVerticalSpeed@BridgeScaffoldBehavior@@UAEXM@Z" )() throw( ... );

class ParkingPlaceBehavior
{
protected:
	virtual ~ParkingPlaceBehavior();
private:
	friend void forceParkingPlaceBehaviorDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( parkingPlaceBehaviorSlot01, ParkingPlaceBehavior, "?setMotion@BridgeScaffoldBehavior@@UAEXW4ScaffoldTargetMotion@@@Z" )
	BFME_TABLE_SLOT( parkingPlaceBehaviorSlot02, ParkingPlaceBehavior, "?getCurrentMotion@BridgeScaffoldBehavior@@UAE?AW4ScaffoldTargetMotion@@XZ" )
	BFME_TABLE_SLOT( parkingPlaceBehaviorSlot03, ParkingPlaceBehavior, "?reverseMotion@BridgeScaffoldBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( parkingPlaceBehaviorSlot04, ParkingPlaceBehavior, "?setLateralSpeed@BridgeScaffoldBehavior@@UAEXM@Z" )
	BFME_TABLE_SLOT( parkingPlaceBehaviorSlot05, ParkingPlaceBehavior, "?setVerticalSpeed@BridgeScaffoldBehavior@@UAEXM@Z" )
};

void forceParkingPlaceBehaviorDeletingDestructor()
{
	ParkingPlaceBehavior value;
}
