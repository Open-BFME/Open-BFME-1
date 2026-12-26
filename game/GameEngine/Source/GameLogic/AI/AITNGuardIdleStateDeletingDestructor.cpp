// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for AITNGuardIdleState.
// Vtable 0x00C9B5E0 slots name this class (?onEnter@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00041D62 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00022FB1 reaches cleanup body 0x000A1B30.

// The destructor (0x0018AF60) is implicit: a bare jump to the base destructor
// with no table store, the shape VC7.1 gives an implicit virtual destructor.
class State
{
public:
	virtual ~State();
};

class AITNGuardIdleState : public State
{
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the real constructor.
void forceAITNGuardIdleStateDeletingDestructor(const AITNGuardIdleState &that)
{
	AITNGuardIdleState value(that);
}
