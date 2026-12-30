// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIAttackSwoopThenIdleStateMachine scalar-deleting destructor at
// retail RVA 0x002BC920 (30 bytes).  The class identity is established by the
// matched constructor at 0x002BF480, which installs vtable 0x010C7460, and by
// the two independently matched factories at 0x002BFA80 and 0x002C0370,
// whose return type names this exact state-machine class.  Vtable slot zero
// is ILT 0x00030F21 and routes directly to this wrapper.  The wrapper invokes
// the complete destructor through ILT 0x000298D9, whose retail target is the
// matched 11-byte derived dtor body at 0x002BBAC0; that body re-seats its
// vftable before tail-jumping to StateMachine's destructor.

// The complete dtor body is already recovered in VptrTailJumpDestructors.cpp
// under an address-derived name.  This alias keeps the authentic class name
// on the wrapper while routing the declaration-only dtor to that exact body.
#pragma comment(linker, "/alternatename:??1AIAttackSwoopThenIdleStateMachine@@MAE@XZ=??1Rva002BBAC0TailDtor@@UAE@XZ")

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?GetSnapshotName@AIAttackSwoopThenIdleStateMachine@@MAEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002BBA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@StateMachine@@QAEPAXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_000a1250@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva002BC870@AIAttackSwoopThenIdleStateMachine@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

class AIAttackSwoopThenIdleStateMachine
{
protected:
	virtual ~AIAttackSwoopThenIdleStateMachine();
private:
	// Retail's destructor is protected: ILT 0x000298D9 CONFIRMS the @@MAE
	// spelling and contradicts @@UAE. Only a friend can instantiate the class to
	// make MSVC emit the scalar-deleting destructor; a friend changes no code.
	friend void forceAIAttackSwoopThenIdleStateMachineDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot01, AIAttackSwoopThenIdleStateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot02, AIAttackSwoopThenIdleStateMachine, "?GetSnapshotName@AIAttackSwoopThenIdleStateMachine@@MAEPBDXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot03, AIAttackSwoopThenIdleStateMachine, "?invoke@Rva002BBA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot04, AIAttackSwoopThenIdleStateMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot05, AIAttackSwoopThenIdleStateMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot06, AIAttackSwoopThenIdleStateMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot07, AIAttackSwoopThenIdleStateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot08, AIAttackSwoopThenIdleStateMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot09, AIAttackSwoopThenIdleStateMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot10, AIAttackSwoopThenIdleStateMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot11, AIAttackSwoopThenIdleStateMachine, "?rva002BC870@AIAttackSwoopThenIdleStateMachine@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot12, AIAttackSwoopThenIdleStateMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot13, AIAttackSwoopThenIdleStateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot14, AIAttackSwoopThenIdleStateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( aIAttackSwoopThenIdleStateMachineSlot15, AIAttackSwoopThenIdleStateMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceAIAttackSwoopThenIdleStateMachineDeletingDestructor()
{
	AIAttackSwoopThenIdleStateMachine value;
}
