// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

#include "Common/AsciiString.h"

class StateMachine;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00171810Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@Rva0016D9C0State@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AITunnelNetworkGuardState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAlsoHE@BfmeThingHE@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1001D@BfmeC1001@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva00171800Tiny@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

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

// The guard sub-machine: its scalar deleting destructor owns slot 0 and the
// destructor below calls slot 15 (0x3C) before deleting it -- Zero Hour's
// m_guardMachine->halt(). The fourteen slots between are spacers, as in
// Q4OwnedPtrDtors.cpp, not recovered methods.
class Callee00171DB0
{
public:
	virtual ~Callee00171DB0();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void shutdown();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AITunnelNetworkGuardState : public State
{
public:
	AITunnelNetworkGuardState(StateMachine *machine);
	virtual ~AITunnelNetworkGuardState();

private:
	Callee00171DB0 *m_guardMachine;
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva00171810Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?xfer@Rva0016D9C0State@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AITunnelNetworkGuardState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?bfmeAlsoHE@BfmeThingHE@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?bfmeGo1001D@BfmeC1001@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?m@Rva00171800Tiny@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

// ??0AITunnelNetworkGuardState@@QAE@PAVStateMachine@@@Z
AITunnelNetworkGuardState::AITunnelNetworkGuardState(StateMachine *machine) :
	State(machine, "AITunnelNetworkGuardState"),
	m_guardMachine(0)
{
}

// ??1AITunnelNetworkGuardState@@UAE@XZ
AITunnelNetworkGuardState::~AITunnelNetworkGuardState()
{
	if( m_guardMachine )
	{
		m_guardMachine->shutdown();
		delete m_guardMachine;
		m_guardMachine = 0;
	}
}
