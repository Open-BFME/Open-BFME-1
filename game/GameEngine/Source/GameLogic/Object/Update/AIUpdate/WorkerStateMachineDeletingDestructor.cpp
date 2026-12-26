// cl: /DNDEBUG /MD /EHsc
//
// WorkerStateMachine's destructor (0x002C8120) stores its own table 0x010CA1F0
// and jumps to ~StateMachine; the compiler emits the scalar deleting destructor
// (0x002C8760) beside it. ilt_oracle confirms both names as public.

class StateMachine
{
protected:
	virtual ~StateMachine();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/WorkerAIUpdate.h
class WorkerStateMachine : public StateMachine
{
public:
	virtual ~WorkerStateMachine();
};

// ??1WorkerStateMachine@@UAE@XZ
WorkerStateMachine::~WorkerStateMachine()
{
}
