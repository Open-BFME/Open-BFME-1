// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for AIPickUpCrateState.
// Vtable 0x00C960D0 slots name this class (?onEnter@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00044599 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0004B213 reaches cleanup body 0x00172430.

// The destructor (0x0015B730) is implicit: a bare jump to the base destructor
// with no table store, the shape VC7.1 gives an implicit virtual destructor.
class AIInternalMoveToState
{
public:
	virtual ~AIInternalMoveToState();
};

class AIPickUpCrateState : public AIInternalMoveToState
{
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the real constructor.
void forceAIPickUpCrateStateDeletingDestructor(const AIPickUpCrateState &that)
{
	AIPickUpCrateState value(that);
}
