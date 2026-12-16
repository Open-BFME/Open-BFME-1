// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: MoveAwayPanicState scalar-deleting destructor at retail RVA
// 0x001852D0 (30 bytes). The exact named constructor at 0x0017F4A0 passes
// "AIMoveAwayPanicState" and installs vtable 0x0109A3E0. Its slot zero routes
// through ILT 0x0003EC89 to this wrapper, whose complete destructor chains to
// the exact AIInternalMoveToState destructor.

class MoveAwayPanicState
{
protected:
	virtual ~MoveAwayPanicState();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003018e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1MoveAwayPanicState@@MAE@XZ=?j_0003018e@@YAXXZ")

private:
	friend void forceMoveAwayPanicStateDeletingDestructor();
};

void forceMoveAwayPanicStateDeletingDestructor()
{
	MoveAwayPanicState value;
}
