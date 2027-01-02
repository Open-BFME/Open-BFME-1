// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
//
// Two more move-state constructors, landed as relocation-blind twins of
// game/GameEngine/Source/GameLogic/AI/AIMoveAndTightenStateCtorThunk.cpp
// (0x0017F390).  Each differs in two slots: the state-name literal it passes
// up and its own vtable.  The names are in the binary --
// "AIMoveAwayPanicState" and "AIMoveAwayAndCowerState" -- so unlike most of
// this file's neighbours these two carry real identity.
//
// The two stores stay in the BODY, not the initialiser list, and in retail's
// order: the flag at 0x54 before the word at 0x50.  Member initialisation
// follows declaration order and cannot express that.

#include "Common/AsciiString.h"

class StateMachine;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017F3E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva00173B90State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIMoveAwayFromRepulsorsState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00173C70State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?step@Rva0016B400@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001804a0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B7C0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva00174670State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCLB@BfmeThingCLB@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00174730State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?step@Rva0016B770@@QAE_NXZ" )() throw( ... );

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
	virtual void stateSlot17() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState : public State
{
public:
	AIInternalMoveToState(StateMachine *machine, AsciiString name);
	virtual ~AIInternalMoveToState();	// matched 0x00172430

private:
	unsigned char m_body[0x2C];
};


class MoveAwayPanicState : public AIInternalMoveToState
{
public:
	MoveAwayPanicState(StateMachine *machine);
protected:
	virtual ~MoveAwayPanicState();

private:
	int m_50;
	bool m_54;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0017F3E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@Rva00173B90State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@AIMoveAwayFromRepulsorsState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva00173C70State@@UAE?AW4StateReturnType@@XZ" )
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
	BFME_TABLE_SLOT( stateSlot17, State, "?step@Rva0016B400@@QAE_NXZ" )
};

// @??0MoveAwayPanicState@@QAE@PAVStateMachine@@@Z 0x0017F4A0
MoveAwayPanicState::MoveAwayPanicState(StateMachine *machine) :
	AIInternalMoveToState(machine, "AIMoveAwayPanicState")
{
	m_54 = false;
	m_50 = 0;
}

class MoveAwayAndCowerState : public AIInternalMoveToState
{
public:
	MoveAwayAndCowerState(StateMachine *machine);

private:
	int m_50;
	bool m_54;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_001804a0@@QAEIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016B7C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@Rva00174670State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?bfmeGoCLB@BfmeThingCLB@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva00174730State@@UAE?AW4StateReturnType@@XZ" )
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
	BFME_TABLE_SLOT( stateSlot17, State, "?step@Rva0016B770@@QAE_NXZ" )
};

// @??0MoveAwayAndCowerState@@QAE@PAVStateMachine@@@Z 0x00180450
MoveAwayAndCowerState::MoveAwayAndCowerState(StateMachine *machine) :
	AIInternalMoveToState(machine, "AIMoveAwayAndCowerState")
{
	m_54 = false;
	m_50 = 0;
}
