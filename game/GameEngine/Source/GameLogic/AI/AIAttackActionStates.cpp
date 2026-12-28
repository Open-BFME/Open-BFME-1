// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// Constructors and protected scalar-deleting wrappers for the two attack-action
// states share these exact layouts. Constructor-installed vtables 0x01097C60
// and 0x01097DC0 route slot zero to wrappers 0x0017FE20 and 0x0017FEE0;
// their complete destructors remain reached through ILTs 0x0000C0C7/0x00028DD0.

// AIStateMachine.h names the two bool arguments and four fields. Retail ctor
// 0x001711B7/+0x24 and 0x001711BA/+0x27 store attackingObject/forceAttacking.
// Independent onEnter 0x00183E40 clears setLocomotor at +0x26 (0x00183E96),
// sets canTurnInPlace at +0x25 (0x00183EBA), and tests +0x24 before passing
// +0x27 to setTurretTargetObject. The constructor zeroes both transient flags.
#include "Common/AsciiString.h"

class StateMachine;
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
extern "C" void __identifier( "?name@Rva001711E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C8C0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackAimAtTargetState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva0017BF00State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva001840D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);

	virtual ~State();

private:
	unsigned char m_head[0x20];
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackAimAtTargetState : public State
{
public:
	AIAttackAimAtTargetState(StateMachine *machine, bool attackingObject, bool forceAttacking);

	// Implicit destructor: retail 0x0017FE50 (own ILT 0x0000C0C7, ilt_oracle CONFIRMED
	// exact) is a bare jmp to State::~State (ILT 0x00016725) with no vptr reset.

private:
	bool m_isAttackingObject;
	bool m_canTurnInPlace;
	bool m_setLocomotor;
	bool m_isForceAttacking;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva001711E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016C8C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIAttackAimAtTargetState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@Rva0017BF00State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?go@Rva001840D0@@QAEXXZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

// ??0AIAttackAimAtTargetState@@QAE@PAVStateMachine@@_N1@Z
AIAttackAimAtTargetState::AIAttackAimAtTargetState(StateMachine *machine, bool attackingObject, bool forceAttacking) :
	State(machine, "AIAttackAimAtTargetState")
{
	m_canTurnInPlace = false;
	m_setLocomotor = false;
	m_isAttackingObject = attackingObject;
	m_isForceAttacking = forceAttacking;
}

// The typed NotifyWeaponFiredInterface* argument is stored at this+0x24 by
// retail 0x001712EB; AIStateMachine.h names this non-owning member m_att.
// The BFME-only bool at +0x28 remains unnamed.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackFireWeaponState : public State
{
public:
	AIAttackFireWeaponState(StateMachine *machine, NotifyWeaponFiredInterface * notify);

	// Implicit destructor: retail 0x0017FF10 (own ILT 0x00028DD0, ilt_oracle CONFIRMED
	// exact) is a bare jmp to State::~State (ILT 0x00016725) with no vptr reset.

private:
	NotifyWeaponFiredInterface * m_att;
	bool m_28;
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

// ??0AIAttackFireWeaponState@@QAE@PAVStateMachine@@PAVNotifyWeaponFiredInterface@@@Z
AIAttackFireWeaponState::AIAttackFireWeaponState(StateMachine *machine, NotifyWeaponFiredInterface * notify) :
	State(machine, "AIAttackFireWeaponState"),
	m_att(notify),
	m_28(false)
{
}
