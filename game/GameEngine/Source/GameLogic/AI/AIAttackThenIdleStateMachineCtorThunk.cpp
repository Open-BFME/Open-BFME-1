// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class Object;
class State;
struct StateConditionInfo;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva000A12A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016CB30CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	StateMachine( Object *owner, AsciiString name, bool flag );

protected:
	// retail declares the virtual destructor protected; that access level is
	// part of the mangled name the compiler-emitted cleanup path calls.
	virtual ~StateMachine();
	void defineState( unsigned int id, State *state,
		unsigned int successID, unsigned int failureID,
		const StateConditionInfo *conditions );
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

class AIInternalMoveToState
{
public:
	AIInternalMoveToState( StateMachine *machine, AsciiString name );
};

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );
};

class AttackExitConditionsInterface;

class AIAttackState
{
public:
	AIAttackState( StateMachine *machine, bool follow, bool attackingObject,
		bool forceAttacking, AttackExitConditionsInterface *attackParameters );

private:
	char m_layout[ 0x54 ];
};

extern int g_AIPickUpCrateStateVTable;

class AIPickUpCrateState : public AIInternalMoveToState
{
public:
	AIPickUpCrateState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap0[ 0x4C ];
	volatile int m_field50;
};

AIPickUpCrateState::AIPickUpCrateState( void *machine )
	: AIInternalMoveToState( (StateMachine *)machine, AsciiString( "AIAttackPickUpCrateState" ) )
{
	m_vftable = &g_AIPickUpCrateStateVTable;
	m_field50 = 0;
}

extern int g_AIIdleStateVTable;

class AIIdleState : public Rva000A19E0StateBase
{
public:
	AIIdleState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap0[ 0x20 ];
	volatile unsigned short m_field24;
	volatile unsigned char m_field26;
	volatile unsigned char m_field27;
};

AIIdleState::AIIdleState( void *machine )
	: Rva000A19E0StateBase( machine, AsciiString( "AIIdleState" ) )
{
	m_vftable = &g_AIIdleStateVTable;
	m_field26 = 0;
	m_field27 = 0;
	m_field24 = 0xFFFF;
}

class AIAttackThenIdleStateMachine : public StateMachine
{
public:
	AIAttackThenIdleStateMachine( Object *owner, AsciiString name );
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva000A12A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016CB30CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot04, StateMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot05, StateMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot06, StateMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot07, StateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot08, StateMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( stateMachineSlot09, StateMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot10, StateMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot11, StateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot12, StateMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot13, StateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot14, StateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot15, StateMachine, "?halt@StateMachine@@UAEXXZ" )
};

// ??0AIAttackThenIdleStateMachine@@QAE@PAVObject@@VAsciiString@@@Z
AIAttackThenIdleStateMachine::AIAttackThenIdleStateMachine(
	Object *owner, AsciiString name )
	: StateMachine( owner, name, false )
{
	AIAttackState *attack = new AIAttackState( this, false, true, false, 0 );
	defineState( 10, (State *)attack, 0, 0, 0 );

	AIPickUpCrateState *pickUpCrate = new AIPickUpCrateState( this );
	defineState( 39, (State *)pickUpCrate, 0, 0, 0 );

	AIIdleState *idle = new AIIdleState( this );
	defineState( 0, (State *)idle, 0, 0, 0 );
}
