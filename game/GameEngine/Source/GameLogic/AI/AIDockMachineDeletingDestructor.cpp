// cl: /DNDEBUG /MD /EHsc
//
// AIDockMachine's pool glue makes the virtual destructor protected. The
// exact constructor at 0x0014F7C0 installs vtable 0x01095A38; slot-zero ILT
// 0x00041BA5 reaches the retail wrapper at 0x0014F120, which calls complete-
// destructor ILT 0x0000B7C6.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIDockMachine@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014E650Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0014F150@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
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
extern "C" void __identifier( "?halt@AIDockMachine@@UAEXXZ" )() throw( ... );

class AIDockMachine
{
protected:
	virtual ~AIDockMachine();

private:
	friend void forceAIDockMachineDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIDockMachineSlot01, AIDockMachine, "?loadPostProcess@AIDockMachine@@MAEXXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot02, AIDockMachine, "?name@Rva0014E650Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot03, AIDockMachine, "?bfmeSeed@Gen_0014F150@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIDockMachineSlot04, AIDockMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot05, AIDockMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot06, AIDockMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot07, AIDockMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot08, AIDockMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( aIDockMachineSlot09, AIDockMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot10, AIDockMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot11, AIDockMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot12, AIDockMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot13, AIDockMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aIDockMachineSlot14, AIDockMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aIDockMachineSlot15, AIDockMachine, "?halt@AIDockMachine@@UAEXXZ" )
};

void forceAIDockMachineDeletingDestructor()
{
	AIDockMachine value;
}
