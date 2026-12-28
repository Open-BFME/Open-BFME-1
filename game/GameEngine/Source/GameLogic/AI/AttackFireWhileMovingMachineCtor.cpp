// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class Object;
class AIAttackState;
class State;
struct StateConditionInfo;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GAIAttackFireWeaponState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171310@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva00171320Tiny@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIAttackFireWeaponState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckFX@BfmeOwnerFX@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GAIAttackAimAtTargetState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva001711E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C8C0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackAimAtTargetState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva0017BF00State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva001840D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_0017fea0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001712a0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva001712B0Tiny@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIWaitUntilFinishedFiringState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0016CA00@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?checkReady@Rva0016C990State@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171290@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016AC00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016ABC0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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
	// ??1AttackFireWhileMovingMachine@@UAE@XZ this TU emits calls the wrong name.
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

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase( void *machine, AsciiString name );

	virtual void stateBaseAnchor() = 0;

private:
	unsigned char m_head[ 0x20 ];
public:
	BFME_TABLE_BASE
	virtual void rva000A19E0StateBaseSlot01() = 0;
	virtual void rva000A19E0StateBaseSlot02() = 0;
	virtual void rva000A19E0StateBaseSlot03() = 0;
	virtual void rva000A19E0StateBaseSlot04() = 0;
	virtual void rva000A19E0StateBaseSlot05() = 0;
	virtual void rva000A19E0StateBaseSlot06() = 0;
	virtual void rva000A19E0StateBaseSlot07() = 0;
	virtual void rva000A19E0StateBaseSlot08() = 0;
	virtual void rva000A19E0StateBaseSlot09() = 0;
	virtual void rva000A19E0StateBaseSlot10() = 0;
	virtual void rva000A19E0StateBaseSlot11() = 0;
	virtual void rva000A19E0StateBaseSlot12() = 0;
	virtual void rva000A19E0StateBaseSlot13() = 0;
	virtual void rva000A19E0StateBaseSlot14() = 0;
	virtual void rva000A19E0StateBaseSlot15() = 0;
	virtual void rva000A19E0StateBaseSlot16() = 0;
};

class Rva0014F280StateBase
{
public:
	Rva0014F280StateBase( void *machine, AsciiString name );
};

class AIAttackFireDuringApproachState
{
public:
	AIAttackFireDuringApproachState( StateMachine *machine );

private:
	char m_storage[ 0x70 ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackAimAtTargetState : public Rva000A19E0StateBase
{
public:
	AIAttackAimAtTargetState( StateMachine *machine, bool canTurnInPlace,
		bool setLocomotor );

private:
	bool m_canTurnInPlace;
	bool m_reserved25;
	bool m_reserved26;
	bool m_setLocomotor;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GAIAttackAimAtTargetState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?name@Rva001711E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?bfmeSeed@Gen_0016C8C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@AIAttackAimAtTargetState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@Rva0017BF00State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?go@Rva001840D0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIAttackAimAtTargetState::AIAttackAimAtTargetState(
	StateMachine *machine, bool canTurnInPlace, bool setLocomotor )
	: Rva000A19E0StateBase( machine, AsciiString( "AIAttackAimAtTargetState" ) )
{
	m_canTurnInPlace = canTurnInPlace;
	m_reserved25 = false;
	m_reserved26 = false;
	m_setLocomotor = setLocomotor;
}

class NotifyWeaponFiredInterface;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackFireWeaponState : public Rva000A19E0StateBase
{
public:
	AIAttackFireWeaponState( StateMachine *machine,
		NotifyWeaponFiredInterface *notify );

private:
	NotifyWeaponFiredInterface *m_notify;
	bool m_finished;
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GAIAttackFireWeaponState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?m@Gen_00171310@@QAEIXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?m@Rva00171320Tiny@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?onExit@AIAttackFireWeaponState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?update@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?bfmeCheckFX@BfmeOwnerFX@@QAEDXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIAttackFireWeaponState::AIAttackFireWeaponState(
	StateMachine *machine, NotifyWeaponFiredInterface *notify )
	: Rva000A19E0StateBase( machine, AsciiString( "AIAttackFireWeaponState" ) ),
	  m_notify( notify ),
	  m_finished( false )
{
}

class AIWaitUntilFinishedFiringState : public Rva000A19E0StateBase
{
public:
	AIWaitUntilFinishedFiringState( StateMachine *machine );
public:
	BFME_TABLE_SLOT( stateBaseAnchor, Rva000A19E0StateBase, "??_GGen_dtor_0017fea0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?m@Gen_001712a0@@QAEIXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?m@Rva001712B0Tiny@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?onEnter@AIWaitUntilFinishedFiringState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?method@Rva0016CA00@@UAEXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?checkReady@Rva0016C990State@@QAEHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?m@Gen_00171290@@QAE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

AIWaitUntilFinishedFiringState::AIWaitUntilFinishedFiringState(
	StateMachine *machine )
	: Rva000A19E0StateBase( machine,
		AsciiString( "AIWaitUntilFinishedFiringState" ) )
{
}

class AttackFireWhileMovingMachine : public StateMachine
{
public:
	AttackFireWhileMovingMachine( Object *owner, AIAttackState *attack,
		AsciiString name );

protected:
	// Retail's ??1AttackFireWhileMovingMachine@@MAE@XZ is the 11-byte protected
	// complete-object body (vftable store + tail call), defined in
	// Common/VptrTailJumpDestructors.cpp. Declaration only here: a body in
	// this TU would emit a competing COMDAT.
	virtual ~AttackFireWhileMovingMachine();
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0016AC00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016ABC0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0AttackFireWhileMovingMachine@@QAE@PAVObject@@PAVAIAttackState@@VAsciiString@@@Z
AttackFireWhileMovingMachine::AttackFireWhileMovingMachine(
	Object *owner, AIAttackState *attack, AsciiString name )
	: StateMachine( owner, name, false )
{
	AIAttackFireDuringApproachState *approach =
		new AIAttackFireDuringApproachState( this );
	defineState( 0x12D, (State *)approach, 0x12E, 0x270F, 0 );

	AIAttackAimAtTargetState *aim =
		new AIAttackAimAtTargetState( this, true, false );
	defineState( 0x12E, (State *)aim, 0x12F, 0x12D, 0 );

	AIAttackFireWeaponState *fire =
		new AIAttackFireWeaponState(
			this, attack ? (NotifyWeaponFiredInterface *)((char *)attack + 0x24) : 0 );
	defineState( 0x12F, (State *)fire, 0x130, 0x12D, 0 );

	AIWaitUntilFinishedFiringState *wait =
		new AIWaitUntilFinishedFiringState( this );
	defineState( 0x130, (State *)wait, 0x12D, 0x12D, 0 );
}
