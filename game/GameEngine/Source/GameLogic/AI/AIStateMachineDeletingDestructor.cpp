// cl: /DNDEBUG /MD /EHsc
//
// The exact constructor at 0x00185A20 installs AIStateMachine's dedicated
// vtable 0x0109AEF8. Slot-zero ILT 0x0001DA11 reaches the retail 30-byte
// scalar-deleting wrapper at 0x00187240, which calls complete-dtor ILT
// 0x00020D9C and the matched body at 0x00187270.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00181EC0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@AIStateMachine@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@Rva001703C0AIStateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "??1AIStateMachine@@MAE@XZ" )() throw( ... );
extern "C" void __identifier( "?resetToDefaultState@AIStateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@AIStateMachine@@UAE?AW4StateReturnType@@I@Z" )() throw( ... );
extern "C" void __identifier( "?create@Rva00184C00AttackMachineFactory@@QAEPAVAIAttackThenIdleStateMachine@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva0016FAA0@AIStateMachine@@QAEPAVAIGuardMachine@@XZ" )() throw( ... );
extern "C" void __identifier( "?isInIdleState@StateMachine@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?testChildOrOwner@Rva0016AE80Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

class AIStateMachine
{
protected:
	virtual ~AIStateMachine();

private:
	friend void forceAIStateMachineDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIStateMachineSlot01, AIStateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot02, AIStateMachine, "?name@Rva00181EC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot03, AIStateMachine, "?xfer@AIStateMachine@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( aIStateMachineSlot04, AIStateMachine, "?updateStateMachine@Rva001703C0AIStateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot05, AIStateMachine, "??1AIStateMachine@@MAE@XZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot06, AIStateMachine, "?resetToDefaultState@AIStateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot07, AIStateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot08, AIStateMachine, "?setState@AIStateMachine@@UAE?AW4StateReturnType@@I@Z" )
	BFME_TABLE_SLOT( aIStateMachineSlot09, AIStateMachine, "?create@Rva00184C00AttackMachineFactory@@QAEPAVAIAttackThenIdleStateMachine@@XZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot10, AIStateMachine, "?rva0016FAA0@AIStateMachine@@QAEPAVAIGuardMachine@@XZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot11, AIStateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot12, AIStateMachine, "?testChildOrOwner@Rva0016AE80Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot13, AIStateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aIStateMachineSlot14, AIStateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aIStateMachineSlot15, AIStateMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceAIStateMachineDeletingDestructor()
{
	AIStateMachine value;
}
