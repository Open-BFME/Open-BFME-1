// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for TintDrawableFXNugget.
// Vtable 0x00CF34F0 slots name this class (?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z); its slot zero routes
// through ILT 0x00028AD3 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00044477 reaches cleanup body 0x00427390.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@TintDrawableFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00429DE0Owner@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

// The complete destructor is implicit: retail's 0x00429E20 (ILT 0x00044477,
// ilt_oracle CONFIRMED ??1TintDrawableFXNugget@@UAE@XZ) is a bare tail jump to
// FXNugget::~FXNugget through ILT 0x000033F0 with no vptr reset, the shape VC7.1
// gives an implicit virtual destructor. The base is novtable so the copy below
// stores no FXNugget table.
class __declspec(novtable) FXNugget
{
public:
	virtual ~FXNugget();
public:
	BFME_TABLE_BASE
	virtual void fXNuggetSlot01() = 0;
	virtual void fXNuggetSlot02() = 0;
	virtual void fXNuggetSlot03() = 0;
	virtual void fXNuggetSlot04() = 0;
};

class TintDrawableFXNugget : public FXNugget
{
private:
	friend void forceTintDrawableFXNuggetDeletingDestructor(const TintDrawableFXNugget &);
public:
	BFME_TABLE_SLOT( fXNuggetSlot01, FXNugget, "?doFXPos@TintDrawableFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@TintDrawableFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot03, FXNugget, "?method@Rva00429DE0Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceTintDrawableFXNuggetDeletingDestructor(const TintDrawableFXNugget &that)
{
	TintDrawableFXNugget value(that);
}
