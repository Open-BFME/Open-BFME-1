// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class Object;
class AIAttackState;
class State;
struct StateConditionInfo;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_001858d0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001805A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016E0C0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIChargeTargetState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva0017EE60State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIChargeTargetState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016AC70Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AC80CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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
	// ??1AttackFireWhileChargingMachine@@UAE@XZ this TU emits calls the wrong name.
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

class AIInternalMoveToState
{
public:
	AIInternalMoveToState( StateMachine *machine, AsciiString name );

	virtual void stateBaseAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void rva0014F280StateBaseSlot01() = 0;
	virtual void rva0014F280StateBaseSlot02() = 0;
	virtual void rva0014F280StateBaseSlot03() = 0;
	virtual void rva0014F280StateBaseSlot04() = 0;
	virtual void rva0014F280StateBaseSlot05() = 0;
	virtual void rva0014F280StateBaseSlot06() = 0;
	virtual void rva0014F280StateBaseSlot07() = 0;
	virtual void rva0014F280StateBaseSlot08() = 0;
	virtual void rva0014F280StateBaseSlot09() = 0;
	virtual void rva0014F280StateBaseSlot10() = 0;
	virtual void rva0014F280StateBaseSlot11() = 0;
	virtual void rva0014F280StateBaseSlot12() = 0;
	virtual void rva0014F280StateBaseSlot13() = 0;
	virtual void rva0014F280StateBaseSlot14() = 0;
	virtual void rva0014F280StateBaseSlot15() = 0;
	virtual void rva0014F280StateBaseSlot16() = 0;
	virtual void rva0014F280StateBaseSlot17() = 0;
};

class AIChargeTargetState : public AIInternalMoveToState
{
public:
	AIChargeTargetState( void *machine );

private:
	char m_gap0[ 0x4C ];
	unsigned char m_field50;
	char m_gap1[ 0x3 ];
	int m_field54;
	unsigned char m_field58;
	unsigned char m_field59;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, AIInternalMoveToState, "??_GGen_dtor_001858d0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot01, AIInternalMoveToState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot02, AIInternalMoveToState, "?name@Rva001805A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot03, AIInternalMoveToState, "?bfmeSeed@Gen_0016E0C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot04, AIInternalMoveToState, "?onEnter@AIChargeTargetState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot05, AIInternalMoveToState, "?onExit@Rva0017EE60State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot06, AIInternalMoveToState, "?update@AIChargeTargetState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot07, AIInternalMoveToState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot08, AIInternalMoveToState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot09, AIInternalMoveToState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot10, AIInternalMoveToState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot11, AIInternalMoveToState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot12, AIInternalMoveToState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot13, AIInternalMoveToState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot14, AIInternalMoveToState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot15, AIInternalMoveToState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot16, AIInternalMoveToState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0014F280StateBaseSlot17, AIInternalMoveToState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

AIChargeTargetState::AIChargeTargetState( void *machine )
	: AIInternalMoveToState( (StateMachine *)machine, AsciiString( "AIChargeTargetState" ) ),
	  m_field50( 0 ),
	  m_field54( 1 ),
	  m_field58( 0 ),
	  m_field59( 0 )
{
}

class AttackFireWhileChargingMachine : public StateMachine
{
public:
	AttackFireWhileChargingMachine( Object *owner, AIAttackState *attack,
		AsciiString name, bool flag );

	// Retail's ??1AttackFireWhileChargingMachine@@UAE@XZ is the 11-byte
	// complete-object body (vftable store + tail call), reproduced in
	// AttackStateMachineDeletingDestructors.cpp. Left implicit this TU emits a
	// 5-byte `jmp ??1StateMachine` COMDAT of the same name that is not retail's;
	// a user-declared empty body emits retail's shape.
	virtual ~AttackFireWhileChargingMachine() {}
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0016AC70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016AC80CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0AttackFireWhileChargingMachine@@QAE@PAVObject@@PAVAIAttackState@@VAsciiString@@_N@Z
AttackFireWhileChargingMachine::AttackFireWhileChargingMachine(
	Object *owner, AIAttackState *attack, AsciiString name, bool flag )
	: StateMachine( owner, name, flag )
{
	AIChargeTargetState *state = new AIChargeTargetState( this );
	defineState( 0, (State *)state, 9998, 9999, 0 );
}
