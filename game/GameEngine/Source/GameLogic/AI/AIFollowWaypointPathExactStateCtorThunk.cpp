// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

// Derives from AIInternalMoveToState, so its own members start at 0x50.
#include "Common/AsciiString.h"

class StateMachine;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0017faf0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C690@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?enter@WaypointPathEntry0017AC30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva0017ADC0State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowWaypointPathExactState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0017FAE0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );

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
	virtual ~AIInternalMoveToState();

private:
	unsigned char m_body[0x2C];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIFollowWaypointPathExactState : public AIInternalMoveToState
{
public:
	AIFollowWaypointPathExactState(StateMachine *machine, bool asGroup);

private:
	int m_50;
	bool m_54;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_0017faf0@@QAEIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016C690@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?enter@WaypointPathEntry0017AC30@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@Rva0017ADC0State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@AIFollowWaypointPathExactState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?get@Rva0017FAE0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( stateSlot17, State, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

// ??0AIFollowWaypointPathExactState@@QAE@PAVStateMachine@@_N@Z
AIFollowWaypointPathExactState::AIFollowWaypointPathExactState(StateMachine *machine, bool asGroup) :
	AIInternalMoveToState(machine, "AIFollowWaypointPathExactState"),
	m_50(0),
	m_54(asGroup)
{
}
