// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class Object;
class State;
struct StateConditionInfo;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016B5B0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016B5C0Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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

	// Retail's StateMachine destructor is protected (??1StateMachine@@MAE@XZ,
	// ILT oracle confirmed by AttackStateMachineDeletingDestructors.cpp); spelled
	// public it mangles ??1StateMachine@@UAE@XZ and the implicit
	// ??1BackAwayAndCowerStateMachine@@UAE@XZ this TU emits calls the wrong name.
protected:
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

class Rva00170460GoalHelper
{
public:
	void setGoalObject( const Object *object );
};

#pragma comment(linker, "/alternatename:?setGoalObject@Rva00170460GoalHelper@@QAEXPBVObject@@@Z=?j_00027b42@@YAXXZ")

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

extern int g_AIBackAwayStateVTable;
extern int g_AICowerStateVTable;

class AIBackAwayState : public AIInternalMoveToState
{
public:
	AIBackAwayState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap0[ 0x4C ];
	volatile int m_field50;
	volatile unsigned char m_field54;
	char m_gap1[ 0x3 ];
	volatile unsigned char m_field58;
};

AIBackAwayState::AIBackAwayState( void *machine )
	: AIInternalMoveToState( (StateMachine *)machine, AsciiString( "AIBackAwayState" ) )
{
	m_field54 = 0;
	m_field50 = 0;
	m_vftable = &g_AIBackAwayStateVTable;
	m_field58 = 0;
}

class AICowerState : public Rva000A19E0StateBase
{
public:
	AICowerState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap0[ 0x20 ];
};

AICowerState::AICowerState( void *machine )
	: Rva000A19E0StateBase( machine, AsciiString( "AICowerState" ) )
{
	m_vftable = &g_AICowerStateVTable;
}

class BackAwayAndCowerStateMachine : public StateMachine
{
public:
	BackAwayAndCowerStateMachine( Object *owner, Object *goal, AsciiString name );

	// Retail's ??1BackAwayAndCowerStateMachine@@UAE@XZ is the 11-byte
	// complete-object body (vftable store + tail call), reproduced in
	// AttackStateMachineDeletingDestructors.cpp. Left implicit this TU emits a
	// 5-byte `jmp ??1StateMachine` COMDAT of the same name that is not retail's;
	// a user-declared empty body emits retail's shape.
	virtual ~BackAwayAndCowerStateMachine() {}
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0016B5B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016B5C0Caller@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0BackAwayAndCowerStateMachine@@QAE@PAVObject@@0VAsciiString@@@Z
BackAwayAndCowerStateMachine::BackAwayAndCowerStateMachine(
	Object *owner, Object *goal, AsciiString name )
	: StateMachine( owner, name, false )
{
	((Rva00170460GoalHelper *)this)->setGoalObject( goal );

	AIBackAwayState *backAway = new AIBackAwayState( this );
	defineState( 0, (State *)backAway, 1, 9999, 0 );

	AICowerState *cower = new AICowerState( this );
	defineState( 1, (State *)cower, 9998, 9999, 0 );
}
