// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for VisPolyClass.
// Constructor 0x007A1750 installs dedicated vtable 0x00D27AC8; its slot
// zero routes through ILT 0x00025A59 to this 30-byte wrapper, whose complete
// destructor route ILT 0x0002880D reaches cleanup body 0x007A00F0.

class VisPolyClass
{
protected:
	virtual ~VisPolyClass();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002880d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1VisPolyClass@@MAE@XZ=?j_0002880d@@YAXXZ")
private:
	friend void forceVisPolyClassDeletingDestructor(const VisPolyClass &);
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceVisPolyClassDeletingDestructor(const VisPolyClass &that)
{
	VisPolyClass value(that);
}
