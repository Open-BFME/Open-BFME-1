// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Authentic constructors for the two worker master-state wrappers.  Their
// definitions come directly from WorkerAIUpdate.cpp; this focused TU keeps the
// retail out-of-line constructor bodies available even though the full source
// inlines them into WorkerStateMachine's constructor.
#include "../../../../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

class StateMachine;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);
	virtual ~State();
};

class ActAsDozerState : public State
{
public:
	ActAsDozerState(StateMachine *machine);
	virtual ~ActAsDozerState();
	virtual void stateSlot01();
	virtual void stateSlot02();
	virtual void stateSlot03();
	virtual void stateSlot04();
	virtual void stateSlot05();
	virtual void stateSlot06();
	virtual void stateSlot07();
	virtual void stateSlot08();
	virtual void stateSlot09();
	virtual void stateSlot10();
	virtual void stateSlot11();
	virtual void stateSlot12();
	virtual void stateSlot13();
	virtual void stateSlot14();
	virtual void stateSlot15();
	virtual void stateSlot16();
};

class ActAsSupplyTruckState : public State
{
public:
	ActAsSupplyTruckState(StateMachine *machine);
	virtual ~ActAsSupplyTruckState();
	virtual void stateSlot01();
	virtual void stateSlot02();
	virtual void stateSlot03();
	virtual void stateSlot04();
	virtual void stateSlot05();
	virtual void stateSlot06();
	virtual void stateSlot07();
	virtual void stateSlot08();
	virtual void stateSlot09();
	virtual void stateSlot10();
	virtual void stateSlot11();
	virtual void stateSlot12();
	virtual void stateSlot13();
	virtual void stateSlot14();
	virtual void stateSlot15();
	virtual void stateSlot16();
};

ActAsDozerState::ActAsDozerState(StateMachine *machine) :
	State(machine, AsciiString("ActAsDozerState"))
{
}

ActAsSupplyTruckState::ActAsSupplyTruckState(StateMachine *machine) :
	State(machine, AsciiString("ActAsSupplyTruckState"))
{
}
