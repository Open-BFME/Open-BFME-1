// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
//
// BFME's MoveOntoWallStateMachine constructor.  The matched
// AIMoveOntoWallState::onEnter and xfer bodies both call this two-argument
// constructor.  Its three child-state vtables and literal names identify the
// enter, exit and move-to sequence below; the middle state deliberately keeps
// an address-neutral class name because its vtable is distinct from the
// canonical AIExitState vtable.

#include "StringInline.h"

class Object;
class State;
struct StateConditionInfo;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016ACF0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016ACB0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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

class StateMachine
{
public:
	StateMachine( Object *owner, AsciiString name, bool flag );
protected:
	virtual ~StateMachine();
public:

protected:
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

extern "C" int __identifier("??_7AIEnterState@@6B@");
#define g_AIEnterStateVTable __identifier("??_7AIEnterState@@6B@")
extern "C" int bfmeVftableAV;
#define g_Rva01098188StateVTable bfmeVftableAV
extern "C" int __identifier("??_7AIMoveToState@@6B@");
#define g_AIMoveToStateVTable __identifier("??_7AIMoveToState@@6B@")

class AIEnterState : public AIInternalMoveToState
{
public:
	AIEnterState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap04[ 0x4C ];
	volatile int m_field50;
};

AIEnterState::AIEnterState( void *machine )
	: AIInternalMoveToState( (StateMachine *)machine, AsciiString( "AIEnterState" ) )
{
	m_vftable = &g_AIEnterStateVTable;
	m_field50 = 0;
}

class Rva01098188State : public Rva000A19E0StateBase
{
public:
	Rva01098188State( void *machine );

private:
	int *volatile m_vftable;
	char m_gap04[ 0x20 ];
	volatile int m_field24;
};

Rva01098188State::Rva01098188State( void *machine )
	: Rva000A19E0StateBase( machine, AsciiString( "AIExitState" ) )
{
	m_field24 = 0;
	m_vftable = &g_Rva01098188StateVTable;
}

class AIMoveToState : public AIInternalMoveToState
{
public:
	AIMoveToState( void *machine );

private:
	int *volatile m_vftable;
	char m_gap04[ 0x4C ];
	volatile bool m_field50;
};

AIMoveToState::AIMoveToState( void *machine )
	: AIInternalMoveToState( (StateMachine *)machine, AsciiString( "AIMoveToState" ) )
{
	m_vftable = &g_AIMoveToStateVTable;
	m_field50 = true;
}

class MoveOntoWallStateMachine : public StateMachine
{
public:
	MoveOntoWallStateMachine( Object *owner, AsciiString name );
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0016ACF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016ACB0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0MoveOntoWallStateMachine@@QAE@PAVObject@@VAsciiString@@@Z
MoveOntoWallStateMachine::MoveOntoWallStateMachine(
	Object *owner, AsciiString name )
	: StateMachine( owner, name, false )
{
	AIEnterState *enter = new AIEnterState( this );
	defineState( 0, (State *)enter, 1, 9999, 0 );

	Rva01098188State *exit = new Rva01098188State( this );
	defineState( 1, (State *)exit, 2, 9999, 0 );

	AIMoveToState *moveTo = new AIMoveToState( this );
	defineState( 2, (State *)moveTo, 9998, 9998, 0 );
}
