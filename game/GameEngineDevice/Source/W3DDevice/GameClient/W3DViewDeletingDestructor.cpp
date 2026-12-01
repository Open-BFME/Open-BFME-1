// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for W3DView.
// Vtable 0x00D217A0 slots name this class (?init@W3DView@@UAEXXZ); its slot zero routes
// through ILT 0x00041191 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00044684 reaches cleanup body 0x007461B0.

// Retail's destructor is public: the ILT slot window CONFIRMS
// ??_GW3DView@@UAEPAXI@Z at 0x007463F0 (exact, p=1.57e-03) and CONTRADICTS
// ??_GW3DView@@MAEPAXI@Z, so this stand-in's protected digit was a guess.  A
// public destructor needs no friend bridge: the free function below still forces
// the 30-byte deleting destructor, which is the row.
class W3DView
{
public:
	virtual ~W3DView();
};

void forceW3DViewDeletingDestructor()
{
	W3DView value;
}
