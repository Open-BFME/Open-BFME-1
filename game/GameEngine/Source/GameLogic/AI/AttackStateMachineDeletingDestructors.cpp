// cl: /DNDEBUG /MD /EHsc
//
// These empty derived destructors reproduce six retail 30-byte scalar-
// deleting wrappers. Matched constructors install the dedicated vtables
// whose slot-zero ILTs identify each wrapper.

// Retail's own StateMachine scalar-deleting destructor is
// ??1StateMachine@@MAE@XZ (game/GameEngine/Source/Common/StateMachineDestructorThunk.cpp),
// i.e. a PROTECTED virtual destructor.  Spelled public here the reference would
// never link, so keep the retail access specifier.
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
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
extern "C" void __identifier( "?name@Rva0016AB60Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AB20CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016AC00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016ABC0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?GetSnapshotName@AttackContesterStateMachine@@MAEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AC10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016AC70Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AC80CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016B5B0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016B5C0Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva000A12A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016CB30CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );

class __declspec(novtable) StateMachine
{
protected:
	virtual ~StateMachine();
public:
	BFME_TABLE_BASE
	virtual void stateMachineSlot01() = 0;
	virtual void stateMachineSlot02() = 0;
	virtual void stateMachineSlot03() = 0;
	virtual void stateMachineSlot04() = 0;
	virtual void stateMachineSlot05() = 0;
	virtual void stateMachineSlot06() = 0;
	virtual void stateMachineSlot07() = 0;
	virtual void stateMachineSlot08() = 0;
	virtual void stateMachineSlot09() = 0;
	virtual void stateMachineSlot10() = 0;
	virtual void stateMachineSlot11() = 0;
	virtual void stateMachineSlot12() = 0;
	virtual void stateMachineSlot13() = 0;
	virtual void stateMachineSlot14() = 0;
	virtual void stateMachineSlot15() = 0;
};

#define STATE_MACHINE_COMMON_SLOTS(slot02sym, slot03sym) \
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, slot02sym ) \
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, slot03sym ) \
	BFME_TABLE_SLOT( stateMachineSlot04, StateMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot05, StateMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot06, StateMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot07, StateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot08, StateMachine, "?setState@StateMachine@@QAEPAXPAX@Z" ) \
	BFME_TABLE_SLOT( stateMachineSlot09, StateMachine, "?m@Gen_000a1250@@QAEHXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot10, StateMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot11, StateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot12, StateMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot13, StateMachine, "?go@Rva000A0080@@QAEXXZ" ) \
	BFME_TABLE_SLOT( stateMachineSlot14, StateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" ) \
	BFME_TABLE_SLOT( stateMachineSlot15, StateMachine, "?halt@StateMachine@@UAEXXZ" )

#define PUBLIC_STATE_MACHINE_DTOR(name, slot02sym, slot03sym) \
	class name : public StateMachine \
	{ \
	public: \
		virtual ~name() {} \
		STATE_MACHINE_COMMON_SLOTS( slot02sym, slot03sym ) \
	}; \
	void force##name##DeletingDestructor() \
	{ \
		name value; \
	}

// 0x0016E5A0 is AttackMeleeStateMachine's scalar-deleting destructor: slot
// zero of vtable 0x010971D0 (installed by its constructor 0x00180EE0) reaches
// it through ILT 0x0003F67A; its destructor is protected (ILT oracle confirms
// ??_G...@@MAE and ??1...@@MAE, ILT 0x0000F349).
class AttackMeleeStateMachine : public StateMachine
{
	friend void forceAttackMeleeStateMachineDeletingDestructor();

protected:
	virtual ~AttackMeleeStateMachine();
public:
	STATE_MACHINE_COMMON_SLOTS( "?name@Rva0016AB60Named@@QBEPBDXZ", "?invoke@Rva0016AB20CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
};

void forceAttackMeleeStateMachineDeletingDestructor()
{
	AttackMeleeStateMachine value;
}

// 0x0016E600 is AttackFireWhileMovingMachine's scalar-deleting destructor:
// slot zero of vtable 0x010972A0 (installed by its constructor 0x00181670)
// reaches it through ILT 0x0002135A; its destructor is protected (ILT oracle
// confirms ??_G...@@MAE and ??1...@@MAE, ILT 0x0002F8AB).
class AttackFireWhileMovingMachine : public StateMachine
{
	friend void forceAttackFireWhileMovingMachineDeletingDestructor();

protected:
	virtual ~AttackFireWhileMovingMachine();
public:
	STATE_MACHINE_COMMON_SLOTS( "?name@Rva0016AC00Named@@QBEPBDXZ", "?invoke@Rva0016ABC0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
};

void forceAttackFireWhileMovingMachineDeletingDestructor()
{
	AttackFireWhileMovingMachine value;
}

PUBLIC_STATE_MACHINE_DTOR(AttackFireWhileChargingMachine, "?name@Rva0016AC70Named@@QBEPBDXZ", "?invoke@Rva0016AC80CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z")
PUBLIC_STATE_MACHINE_DTOR(BackAwayAndCowerStateMachine, "?name@Rva0016B5B0Named@@QBEPBDXZ", "?invoke@Rva0016B5C0Caller@@QAEXPAVFlagPairTarget@@@Z")

// 0x0016E630 is AttackContesterStateMachine's scalar-deleting destructor: slot
// zero of vtable 0x01097310 (installed by its constructor 0x00171B40, name
// getter "AttackContesterStateMachine") reaches it; its destructor is protected
// (ILT oracle confirms ??_G...@@MAE and ??1...@@MAE, ILT 0x0001BD65).
class AttackContesterStateMachine : public StateMachine
{
	friend void forceAttackContesterStateMachineDeletingDestructor();

protected:
	virtual ~AttackContesterStateMachine();
public:
	STATE_MACHINE_COMMON_SLOTS( "?GetSnapshotName@AttackContesterStateMachine@@MAEPBDXZ", "?invoke@Rva0016AC10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
};

void forceAttackContesterStateMachineDeletingDestructor()
{
	AttackContesterStateMachine value;
}

class AIAttackThenIdleStateMachine : public StateMachine
{
	friend void forceAIAttackThenIdleStateMachineDeletingDestructor();

protected:
	virtual ~AIAttackThenIdleStateMachine();
public:
	STATE_MACHINE_COMMON_SLOTS( "?name@Rva000A12A0Named@@QBEPBDXZ", "?invoke@Rva0016CB30CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
};

void forceAIAttackThenIdleStateMachineDeletingDestructor()
{
	AIAttackThenIdleStateMachine value;
}
