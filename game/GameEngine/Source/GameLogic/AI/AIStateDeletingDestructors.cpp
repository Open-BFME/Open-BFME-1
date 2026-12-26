// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor of AIWaitState. Its exact named
// constructor installs a dedicated vtable whose slot-zero ILT routes to this
// wrapper; the complete destructor reduces to State cleanup.

class AIWaitState
{
public:
	virtual ~AIWaitState();
private:
	friend void forceAIWaitStateDeletingDestructor();
};

void forceAIWaitStateDeletingDestructor()
{
	AIWaitState value;
}
