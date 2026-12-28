// cl: /DNDEBUG /MD /EHsc
//
// AIHarvestMachine is allocated through the state-machine pool-glue path,
// which gives it a protected virtual destructor. Its exact constructor at
// 0x0015FE90 installs vtable 0x01096650; slot-zero ILT 0x00014EC5 reaches
// wrapper 0x0015FA60, which calls complete-dtor ILT 0x000289FC.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva0015F750Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0015F740Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0015FA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@StateMachine@@QAEPAXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_000a1250@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isInIdleState@StateMachine@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

class AIHarvestMachine
{
protected:
	virtual ~AIHarvestMachine();

private:
	friend void forceAIHarvestMachineDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIHarvestMachineSlot01, AIHarvestMachine, "?Rva0015F750Noop@@YAXXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot02, AIHarvestMachine, "?name@Rva0015F740Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot03, AIHarvestMachine, "?invoke@Rva0015FA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot04, AIHarvestMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot05, AIHarvestMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot06, AIHarvestMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot07, AIHarvestMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot08, AIHarvestMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot09, AIHarvestMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot10, AIHarvestMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot11, AIHarvestMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot12, AIHarvestMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot13, AIHarvestMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot14, AIHarvestMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aIHarvestMachineSlot15, AIHarvestMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceAIHarvestMachineDeletingDestructor()
{
	AIHarvestMachine value;
}
