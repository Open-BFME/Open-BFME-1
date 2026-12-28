// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class Object;
class State;
class AIAttackState;
struct StateConditionInfo;
class NotifyWeaponFiredInterface;

bool __cdecl rva00171b20FlagCheck(const void *object);
class Rva0016AF70State;
bool __cdecl rva0016AF70(Rva0016AF70State *state, void *userData);

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0016ac50@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AC10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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
extern "C" void __identifier( "?m@Gen_001712a0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva001712B0Tiny@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIWaitUntilFinishedFiringState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0016CA00@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?checkReady@Rva0016C990State@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171290@@QAE_NXZ" )() throw( ... );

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State( StateMachine *machine, AsciiString name );
	virtual ~State();

private:
	unsigned char m_head[ 0x20 ];
public:
	BFME_TABLE_BASE
	virtual void stateSlot01() = 0;
	virtual void stateSlot02() = 0;
	virtual void stateSlot03() = 0;
	virtual void stateSlot04() = 0;
	virtual void stateSlot05() = 0;
	virtual void stateSlot06() = 0;
	virtual void stateSlot07() = 0;
	virtual void stateSlot08() = 0;
	virtual void stateSlot09() = 0;
	virtual void stateSlot10() = 0;
	virtual void stateSlot11() = 0;
	virtual void stateSlot12() = 0;
	virtual void stateSlot13() = 0;
	virtual void stateSlot14() = 0;
	virtual void stateSlot15() = 0;
	virtual void stateSlot16() = 0;
};

typedef bool (*Rva00171B40StateTransFunc)( State *state,
	void *userData );

struct StateConditionInfo
{
	Rva00171B40StateTransFunc test;
	unsigned int toStateID;
	void *userData;

	StateConditionInfo( Rva00171B40StateTransFunc t, unsigned int id,
		void *ud )
		: test( t ), toStateID( id ), userData( ud )
	{
	}
};

class Rva00171B40AIAttackFireWeaponState : public State
{
public:
	Rva00171B40AIAttackFireWeaponState(
		StateMachine *machine, NotifyWeaponFiredInterface *notify );

private:
	NotifyWeaponFiredInterface *m_notify;
	bool m_finished;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_00171310@@QAEIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?m@Rva00171320Tiny@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@AIAttackFireWeaponState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@AIAttackFireWeaponState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?bfmeCheckFX@BfmeOwnerFX@@QAEDXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

// ??0Rva00171B40AIAttackFireWeaponState@@QAE@XZ absent-from-retail
Rva00171B40AIAttackFireWeaponState::Rva00171B40AIAttackFireWeaponState(
StateMachine *machine, NotifyWeaponFiredInterface *notify )
	: State( machine, AsciiString( "AIAttackFireWeaponState" ) ),
	  m_notify( notify ),
	  m_finished( false )
{
}

class Rva00171B40AIWaitUntilFinishedFiringState : public State
{
public:
	Rva00171B40AIWaitUntilFinishedFiringState(
		StateMachine *machine );
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_001712a0@@QAEIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?m@Rva001712B0Tiny@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIWaitUntilFinishedFiringState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?method@Rva0016CA00@@UAEXI@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?checkReady@Rva0016C990State@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?m@Gen_00171290@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

Rva00171B40AIWaitUntilFinishedFiringState::
	Rva00171B40AIWaitUntilFinishedFiringState(
		StateMachine *machine )
	: State( machine,
		AsciiString( "AIWaitUntilFinishedFiringState" ) )
{
}

// AttackContesterStateMachine (identity_evidence/0x00171b40-contester-identity.md):
// the factory's ATTACK_MACHINE_HORDE_CONTESTER case builds it as
// "AIAttackContesterMachine"; the vtable this constructor installs, 0x01097310,
// has the name getter 0x0016AC50 returning "AttackContesterStateMachine", and
// its protected complete destructor is 0x0016AC40 (ILT oracle: MAE).
class AttackContesterStateMachine : public StateMachine
{
public:
	AttackContesterStateMachine(
		Object *owner, AIAttackState *attack, AsciiString name );

protected:
	virtual ~AttackContesterStateMachine();
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?m@Gen_0016ac50@@QAEIXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016AC10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0AttackContesterStateMachine@@QAE@PAVObject@@PAVAIAttackState@@VAsciiString@@@Z
AttackContesterStateMachine::AttackContesterStateMachine(
	Object *owner, AIAttackState *attack, AsciiString name )
: StateMachine( owner, name, false )
{
	static const StateConditionInfo conditions[] =
	{
		StateConditionInfo(
			(Rva00171B40StateTransFunc)rva00171b20FlagCheck, 0x270f, 0 ),
		StateConditionInfo(
			reinterpret_cast<Rva00171B40StateTransFunc>(rva0016AF70), 0x270f, (void *)2 ),
		StateConditionInfo( 0, 0, 0 )
	};

	Rva00171B40AIAttackFireWeaponState *fire =
		new Rva00171B40AIAttackFireWeaponState(
			this, attack ? (NotifyWeaponFiredInterface *)((char *)attack + 0x24) : 0 );
	defineState( 0x1f4, (State *)fire, 0x1f5, 0x270f,
		(const StateConditionInfo *)conditions );

	Rva00171B40AIWaitUntilFinishedFiringState *wait =
		new Rva00171B40AIWaitUntilFinishedFiringState( this );
	defineState( 0x1f5, (State *)wait, 0x1f4, 0x270f,
		(const StateConditionInfo *)conditions );
}
