// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DozerActionState.
// Vtable 0x00CC6F70 slots name this class (?onEnter@DozerActionState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00035AA3 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00030B52 reaches cleanup body 0x002B85C0.

class DozerActionState
{
public:
	virtual ~DozerActionState();
private:
	friend void forceDozerActionStateDeletingDestructor();
public:
	// The constructor supplies these slots.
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

void forceDozerActionStateDeletingDestructor()
{
	DozerActionState value;
}
