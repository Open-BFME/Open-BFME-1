// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

// The second argument is not stored anywhere -- retail zeroes both members and ignores it.
#include "Common/AsciiString.h"

class StateMachine;

class AttackExitConditionsInterface;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);

	virtual ~State();

private:
	unsigned char m_head[0x20];
};

// The attack sub-machine: its scalar deleting destructor owns slot 0 and the
// destructor below calls slot 15 (0x3C) before deleting it -- Zero Hour's
// m_attackSquadMachine->halt(). The fourteen slots between are spacers, as in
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
class AIAttackSquadState : public State
{
public:
	AIAttackSquadState(StateMachine *machine, AttackExitConditionsInterface *exitConditions);
	virtual ~AIAttackSquadState();

private:
	Callee00171DB0 *m_24;
	bool m_28;
};

// ??0AIAttackSquadState@@QAE@PAVStateMachine@@PAVAttackExitConditionsInterface@@@Z
AIAttackSquadState::AIAttackSquadState(StateMachine *machine, AttackExitConditionsInterface *exitConditions) :
	State(machine, "AIAttackSquadState"),
	m_24(0),
	m_28(false)
{
}

// ??1AIAttackSquadState@@UAE@XZ
AIAttackSquadState::~AIAttackSquadState()
{
	if( m_24 )
	{
		m_24->shutdown();
		delete m_24;
		m_24 = 0;
	}
}
