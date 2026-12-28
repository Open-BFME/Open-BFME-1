// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME layout reconstruction for the AIAttackState destructor at 0x0017CA40.
// Its emitted scalar-deleting wrapper is retail 0x001840E0; the matched
// constructor at 0x0017C910 independently establishes the class identity.
// Both lifecycle bodies share this complete declaration and teardown.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIAttackState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017CA30Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@AIAttackState@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@BfmeAIAttackState@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskBD@BfmeThingBD@@QAEEXZ" )() throw( ... );
extern "C" void __identifier( "?absent@Rva0017CA20Probe@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBFD@BfmeThingBFD@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva0016CB10@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0017C9F0ByteAt46@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskBF@BfmeThingBF@@QAEEXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	virtual ~State();

	char m_stateFields[ 0x20 ];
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
	virtual void stateSlot17() = 0;
	virtual void stateSlot18() = 0;
};

class NotifyWeaponFiredInterface
{
public:
	virtual void notifyFired() = 0;
	virtual void notifyNewVictimChosen( void *victim ) = 0;
	virtual bool isWeaponSlotOkToFire( int slot ) const = 0;
	virtual bool isAttackingObject() const = 0;
	virtual const void *getOriginalVictimPos() const = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameMemory.h
class MemoryPoolObject
{
protected:
	virtual ~MemoryPoolObject();

public:
	void deleteInstance()
	{
		if ( this )
			delete this;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AttackStateMachine : public MemoryPoolObject
{
public:
	virtual void unused00();
	virtual void unused01();
	virtual void unused02();
	virtual void unused03();
	virtual void unused04();
	virtual void unused05();
	virtual void unused06();
	virtual void unused07();
	virtual void unused08();
	virtual void unused09();
	virtual void unused10();
	virtual void unused11();
	virtual void unused12();
	virtual void unused13();
	virtual void halt();
};

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackState : public State, public NotifyWeaponFiredInterface
{
public:
	virtual ~AIAttackState();
protected:

	AttackStateMachine *m_attackMachine;
	void *m_attackParameters;
	void *m_victimTeam;
	char m_originalVictimPos[ 0x0C ];
	AsciiString m_lockedWeaponName;
	bool m_follow;
	bool m_isAttackingObject;
	bool m_isForceAttacking;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?loadPostProcess@AIAttackState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0017CA30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?xfer@AIAttackState@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@BfmeAIAttackState@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@AIAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?bfmeAskBD@BfmeThingBD@@QAEEXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?absent@Rva0017CA20Probe@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?bfmeGoBFD@BfmeThingBFD@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?go@Rva0016CB10@@QAEXXZ" )
	BFME_TABLE_SLOT( stateSlot17, State, "?get@Rva0017C9F0ByteAt46@@QBEEXZ" )
	BFME_TABLE_SLOT( stateSlot18, State, "?bfmeAskBF@BfmeThingBF@@QAEEXZ" )
};

AIAttackState::~AIAttackState()
{
	if ( m_attackMachine )
	{
		m_attackMachine->halt();
		m_attackMachine->deleteInstance();
		m_attackMachine = 0;
	}
}
