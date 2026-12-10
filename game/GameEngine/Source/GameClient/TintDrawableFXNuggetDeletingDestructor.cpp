// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for TintDrawableFXNugget.
// Vtable 0x00CF34F0 slots name this class (?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z); its slot zero routes
// through ILT 0x00028AD3 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00044477 reaches cleanup body 0x00427390.

// The complete destructor is implicit: retail's 0x00429E20 (ILT 0x00044477,
// ilt_oracle CONFIRMED ??1TintDrawableFXNugget@@UAE@XZ) is a bare tail jump to
// FXNugget::~FXNugget through ILT 0x000033F0 with no vptr reset, the shape VC7.1
// gives an implicit virtual destructor. The base is novtable so the copy below
// stores no FXNugget table.
class __declspec(novtable) FXNugget
{
public:
	virtual ~FXNugget();
};

class TintDrawableFXNugget : public FXNugget
{
private:
	friend void forceTintDrawableFXNuggetDeletingDestructor(const TintDrawableFXNugget &);
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceTintDrawableFXNuggetDeletingDestructor(const TintDrawableFXNugget &that)
{
	TintDrawableFXNugget value(that);
}
