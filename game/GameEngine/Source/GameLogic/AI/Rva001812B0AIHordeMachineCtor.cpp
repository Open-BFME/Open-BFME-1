// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// AttackHordeStateMachine constructor, retail 0x001812B0, 767 bytes.
// AIAttackState::createAttackMachine (0x00184110) builds it through ILT
// 0x000268DC with the debug name "AIHordeMachine". The class is
// AttackHordeStateMachine: slot 2 of its vtable 0x01097238 returns that literal
// (0x0016ABB0).
// Evidence: targets/game/reverse/identity_evidence/001812b0-attackhordestatemachine.md
// Shape follows the matched sibling AttackMeleeStateMachine constructor
// (AttackMeleeStateMachineCtor.cpp, 0x00180EE0): StateMachine base, then
// states newed and defined in order; the horde branch is taken when the
// owner's template carries kind bit 0x400000 and the current weapon's
// template byte is set. The fire and wait states construct inline with the
// same vtables (0x01097DC0, 0x01097D40) the sibling installs.

#include "StringInline.h"

class Object;
class AIAttackState;
class State;
struct StateConditionInfo;
class NotifyWeaponFiredInterface;

#include "../../../Include/Common/bfme_table_slot.h"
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
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0016ABB0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0016AB70CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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
	// retail's StateMachine destructor is protected: ??1StateMachine@@MAE@XZ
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

class AIAttackMeleeSquishState
{
public:
	AIAttackMeleeSquishState( StateMachine *machine );

private:
	unsigned char m_storage[ 0x6c ];
};

// Retail vftable 0x01097DC0 is ??_7AIAttackFireWeaponState@@6B@, so the class
// keeps that name outside an anonymous namespace (whose decorated name changes
// with the source path).  Retail 0x001812B0 inlines the ctor; the out-of-line
// ctor and the destructor belong to AIAttackActionStates.cpp.
class AIAttackFireWeaponState : public State
{
public:
	AIAttackFireWeaponState( StateMachine *machine,
		NotifyWeaponFiredInterface *notify );
	virtual ~AIAttackFireWeaponState();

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

inline AIAttackFireWeaponState::AIAttackFireWeaponState(
	StateMachine *machine, NotifyWeaponFiredInterface *notify )
	: State( machine, AsciiString( "AIAttackFireWeaponState" ) ),
	  m_notify( notify ),
	  m_finished( false )
{
}


class AIWaitUntilFinishedFiringState : public State
{
public:
	AIWaitUntilFinishedFiringState( StateMachine *machine );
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

// ??0AIWaitUntilFinishedFiringState@@QAE@PAVStateMachine@@@Z absent-from-retail
AIWaitUntilFinishedFiringState::AIWaitUntilFinishedFiringState(
	StateMachine *machine )
	: State( machine, AsciiString( "AIWaitUntilFinishedFiringState" ) )
{
}


// Object template / weapon views the horde test reads.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if ( m_nextOverride )
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *m_vftable;
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
template <class T>
class OVERRIDE
{
public:
	const T *operator->() const
	{
		if ( !m_overridable )
			return 0;
		return (T *)m_overridable->getFinalOverride();
	}
	const T *m_overridable;
};

class ThingTemplate : public Overridable
{
public:
	char m_08[ 0xd4 - 8 ];
	unsigned int m_kindof;
};

enum WeaponSlotType
{
	PRIMARY_WEAPON = 0
};

class Rva001E1770ByteField
{
public:
	unsigned char get() const;
};

class Weapon
{
public:
	void *m_vftable;
	Rva001E1770ByteField *m_template;
};

class Object
{
public:
	Weapon *getCurrentWeapon( WeaponSlotType *slot );
	void *m_vftable;
	OVERRIDE<ThingTemplate> m_template;
	const ThingTemplate *getTemplate() const { return m_template.operator->(); }
};

class AIAttackMeleeHordeApproachTargetState
{
public:
	AIAttackMeleeHordeApproachTargetState( StateMachine *machine );

private:
	unsigned char m_storage[ 0x64 ];
};

class Rva001710C0State
{
public:
	Rva001710C0State( void *machine );

private:
	unsigned char m_storage[ 0x28 ];
};

class Rva00171120State
{
public:
	Rva00171120State( void *machine );

private:
	unsigned char m_storage[ 0x2c ];
};

class AIAttackApproachTargetState
{
public:
	AIAttackApproachTargetState( StateMachine *machine, bool a, bool b, bool c );

private:
	unsigned char m_storage[ 0x78 ];
};

class AttackHordeStateMachine : public StateMachine
{
public:
	AttackHordeStateMachine( Object *owner, AIAttackState *attack,
		AsciiString name );

protected:
	// Defined in Common/VptrTailJumpDestructors.cpp (0x0016ABA0).
	virtual ~AttackHordeStateMachine();
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0016ABB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0016AB70CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0AttackHordeStateMachine@@QAE@PAVObject@@PAVAIAttackState@@VAsciiString@@@Z
AttackHordeStateMachine::AttackHordeStateMachine(
	Object *owner, AIAttackState *attack, AsciiString name )
	: StateMachine( owner, name, false )
{
	Weapon *weapon;
	if ( ( owner->getTemplate()->m_kindof & 0x400000 ) &&
		( weapon = owner->getCurrentWeapon( 0 ) ) != 0 &&
		weapon->m_template->get() )
	{
		AIAttackMeleeSquishState *squish = new AIAttackMeleeSquishState( this );
		defineState( 0xc8, (State *)squish, 0xc9, 0x270f, 0 );
		AIAttackMeleeHordeApproachTargetState *approach =
			new AIAttackMeleeHordeApproachTargetState( this );
		defineState( 0xc9, (State *)approach, 0xcb, 0x270f, 0 );
		Rva001710C0State *first = new Rva001710C0State( this );
		defineState( 0xcb, (State *)first, 0x270e, 0xcc, 0 );
		Rva00171120State *second = new Rva00171120State( this );
		defineState( 0xcc, (State *)second, 0x270e, 0xc9, 0 );
	}
	else
	{
		AIAttackMeleeSquishState *squish = new AIAttackMeleeSquishState( this );
		defineState( 0xc8, (State *)squish, 0xc9, 0x270f, 0 );
		AIAttackApproachTargetState *approach =
			new AIAttackApproachTargetState( this, false, true, false );
		defineState( 0xc9, (State *)approach, 0xca, 0x270f, 0 );
		AIAttackFireWeaponState *fire =
			new AIAttackFireWeaponState(
				this, attack ? (NotifyWeaponFiredInterface *)((char *)attack + 0x24) : 0 );
		defineState( 0xca, (State *)fire, 0xcb, 0xc9, 0 );
		AIWaitUntilFinishedFiringState *wait =
			new AIWaitUntilFinishedFiringState( this );
		defineState( 0xcb, (State *)wait, 0xc9, 0xc9, 0 );
	}
}
