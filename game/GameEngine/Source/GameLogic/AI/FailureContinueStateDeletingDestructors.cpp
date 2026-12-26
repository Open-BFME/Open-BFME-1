// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ContinueState's scalar-deleting wrapper, the 30-byte body at retail
// 0x0017F290. It dispatches through the complete destructor ILT 0x000161D0, which
// reduces to State::~State(). FailureState's pair is in FailureStateCtorThunk.cpp.

// The base declaration preserves the State subclass relationship and lets the
// compiler emit each empty derived destructor as the retail tail call to the
// already matched State destructor.
class State
{
public:
	virtual ~State();
};

class ContinueState : public State
{
	friend void forceContinueStateDeletingDestructor();

protected:
	virtual ~ContinueState() {}
};

void forceContinueStateDeletingDestructor()
{
	ContinueState value;
}
