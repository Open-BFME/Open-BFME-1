// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
#include "Common/AsciiString.h"

// readable body of ?onEnter@AIDockState@@UAE?AW4StateReturnType@@XZ: game/GameEngine/Source/GameLogic/AI/AIStates.cpp
//
// AIDockState::onEnter — retail 0x0016CDB0 (183B).
// AIDockState::onExit  — retail 0x0016CEA0 (75B).
//
// Construction, onEnter/onExit, and scalar deletion share one state layout.
// The machine pointer at +0x24 is initialized by construction, populated by
// onEnter, then halted and deleted by onExit. The +0x28 bool remains opaque.
//
// ZH onEnter: require a goal object with a dock interface, ignoreObstacle it,
// new AIDockMachine, setGoalObject, initDefaultState.
//
// onExit is constructor-owned vtable 0x00C97F08 slot 5. Slot 2 is the literal
// name getter for "AIDockState". halt is machine vslot +0x3C; deleteInstance
// is the scalar deleting dtor. setCanPathThroughUnits(false) is the byte at
// AIUpdateInterface+0x328; ignoreObstacle(NULL) is a tail call.

#include "../../../Include/Common/Enums/StateReturnType.h"






#include "../../../Include/Common/Enums/StateExitType.h"




class Object;
class DockUpdateInterface;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
public:
	void ignoreObstacle(const Object *obstacle);

	unsigned char m_pad[0x328];
	unsigned char m_canPathThroughUnits;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	AIUpdateInterface *getAI() { return m_ai; }
	DockUpdateInterface *getDockUpdateInterface();

	unsigned char m_objectFields00[0x204];
	AIUpdateInterface *m_ai;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual StateReturnType initDefaultState();
	virtual StateReturnType setState(int id);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void setGoalObject(Object *goalObject);

	Object *getOwner() { return m_owner; }

	unsigned char m_machineFields04[0x0c];
	Object *m_owner;
};

// Retail reaches the goal-object getter through the ILT thunk at 0x0000E570,
// so the call site names the thunk directly instead of a stand-in member.
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);

// Slot 0 is the scalar deleting destructor onExit's `delete` goes through, and
// halt sits one slot past setGoalObject, at +0x3C.
class AIDockMachine
{
public:
	AIDockMachine(Object *owner);

	virtual ~AIDockMachine();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual StateReturnType initDefaultState();
	virtual StateReturnType setState(int id);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void setGoalObject(Object *goalObject);
	virtual void halt();

	unsigned char m_machineFields04[0x44];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);
	virtual ~State();

protected:
	unsigned char m_stateFields04[0x18];
	StateMachine *m_machine;
	unsigned char m_stateFields20[4];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIDockState : public State
{
public:
	AIDockState(StateMachine *machine);
	virtual StateReturnType onEnter();
	virtual void onExit(StateExitType status);

	Object *getMachineOwner() { return m_machine->getOwner(); }
	Object *getMachineGoalObject()
	{
		typedef Object *(StateMachine::*Fn)();
		union { void (*fn)(); Fn call; } u = { __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ") };
		return (m_machine->*u.call)();
	}

protected:
	virtual ~AIDockState();

private:
	// name_oracle witnesses +0x24; matched onEnter/onExit use this machine.
	AIDockMachine *m_dockMachine;
	bool m_28;
};

// Constructor 0x00171420 installs vtable 0x01097F08. Its protected scalar
// wrapper 0x0017FF90 calls the complete teardown through ILT 0x0002FB1C.
AIDockState::AIDockState(StateMachine *machine) :
	State(machine, "AIDockState"), m_dockMachine(0), m_28(false)
{
}

StateReturnType AIDockState::onEnter()
{
	Object *dockWithMe = getMachineGoalObject();
	if (dockWithMe == 0)
		return STATE_FAILURE;
	if (dockWithMe->getDockUpdateInterface() == 0)
		return STATE_FAILURE;

	AIUpdateInterface *ai = getMachineOwner()->getAI();
	if (ai)
		ai->ignoreObstacle(dockWithMe);

	m_dockMachine = new AIDockMachine(getMachineOwner());
	m_dockMachine->setGoalObject(dockWithMe);
	return m_dockMachine->initDefaultState();
}

void AIDockState::onExit(StateExitType status)
{
	if (m_dockMachine)
	{
		m_dockMachine->halt();
		if (m_dockMachine)
			delete m_dockMachine;
		m_dockMachine = 0;
	}

	AIUpdateInterface *ai = m_machine->m_owner->m_ai;
	if (ai)
	{
		ai->m_canPathThroughUnits = 0;
		ai->ignoreObstacle(0);
	}
}
