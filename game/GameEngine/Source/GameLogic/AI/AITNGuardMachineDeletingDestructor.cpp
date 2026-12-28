// cl: /DNDEBUG /MD /EHsc
//
// Retail's thunk table orders this class's destructors as public (UAE):
// tools/ilt_oracle.py confirms ??_G/??1 UAE and contradicts MAE. The exact constructor at 0x0018AFB0 installs
// vtable 0x0109B4B0; slot-zero ILT 0x0000889B reaches the retail wrapper at
// 0x00189E10, which calls complete-destructor ILT 0x0003D4C9.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AITNGuardMachine@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva_189b20_constant_return@@YAIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0018A070@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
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

class AITNGuardMachine
{
public:
	virtual ~AITNGuardMachine();

private:
	friend void forceAITNGuardMachineDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aITNGuardMachineSlot01, AITNGuardMachine, "?loadPostProcess@AITNGuardMachine@@MAEXXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot02, AITNGuardMachine, "?rva_189b20_constant_return@@YAIXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot03, AITNGuardMachine, "?bfmeSeed@Gen_0018A070@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot04, AITNGuardMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot05, AITNGuardMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot06, AITNGuardMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot07, AITNGuardMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot08, AITNGuardMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot09, AITNGuardMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot10, AITNGuardMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot11, AITNGuardMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot12, AITNGuardMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot13, AITNGuardMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot14, AITNGuardMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aITNGuardMachineSlot15, AITNGuardMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceAITNGuardMachineDeletingDestructor()
{
	AITNGuardMachine value;
}
