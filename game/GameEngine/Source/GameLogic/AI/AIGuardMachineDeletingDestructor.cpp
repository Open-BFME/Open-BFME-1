// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: AIGuardMachine scalar-deleting destructor at retail RVA
// 0x0015C030 (30 bytes). The matched constructor at 0x0015D1D0 installs
// vtable 0x01095FE0, and the adjacent literal-name getter independently
// identifies the class. This wrapper calls the pinned complete destructor
// through ILT 0x00035D46 before conditionally invoking scalar operator delete.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIGuardMachine@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0015B9F0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAccept@Gen_002BBD40@@AAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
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

class AIGuardMachine
{
public:
	virtual ~AIGuardMachine();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardMachineSlot01, AIGuardMachine, "?loadPostProcess@AIGuardMachine@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot02, AIGuardMachine, "?name@Rva0015B9F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot03, AIGuardMachine, "?bfmeAccept@Gen_002BBD40@@AAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGuardMachineSlot04, AIGuardMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot05, AIGuardMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot06, AIGuardMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot07, AIGuardMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot08, AIGuardMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( aIGuardMachineSlot09, AIGuardMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot10, AIGuardMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot11, AIGuardMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot12, AIGuardMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot13, AIGuardMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aIGuardMachineSlot14, AIGuardMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aIGuardMachineSlot15, AIGuardMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceAIGuardMachineDeletingDestructor()
{
	AIGuardMachine value;
}
