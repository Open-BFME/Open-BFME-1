// cl: /DNDEBUG /MD /EHsc
//
// WorkerStateMachine is declared in WorkerAIUpdate.h with a protected virtual
// destructor.  A friend force function keeps that access shape while asking
// MSVC to emit the retail scalar deleting destructor.

class WorkerStateMachine;
void Force_WorkerStateMachine_Deleting_Destructor(WorkerStateMachine *machine);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/WorkerAIUpdate.h
class WorkerStateMachine
{
	friend void Force_WorkerStateMachine_Deleting_Destructor(WorkerStateMachine *machine);

	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0WorkerStateMachine@@AAE@H@Z absent-from-retail
	explicit WorkerStateMachine(int) {}

protected:
	virtual ~WorkerStateMachine();
};

// The wrapper calls the complete destructor through ILT 0x0003EC0C (pinned),
// which reaches retail's body at 0x002C8120. An empty stand-in defined here
// was a second, non-retail strong definition beside WorkerAIUpdate.cpp's.

void Force_WorkerStateMachine_Deleting_Destructor(WorkerStateMachine *machine)
{
	delete machine;
	WorkerStateMachine value(0);
}
