// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: ManTheWallsSpecialPower scalar deleting destructor.  The
// matched constructor at 0x00260600 installs primary vtable 0x010B5E6C;
// slot zero reaches this wrapper through ILT 0x0003E0A9.  Its destructor
// call follows ILT 0x0002147C and the forwarding thunk at 0x00260B50 to
// the matched SpecialPowerModule destructor body at 0x00268F30.

// The destructor (0x00260B50) is implicit: a bare jump to the base destructor
// with no table store, the shape VC7.1 gives an implicit virtual destructor.
class SpecialPowerModule
{
protected:
	virtual ~SpecialPowerModule();
};

class ManTheWallsSpecialPower : public SpecialPowerModule
{
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the real constructor.
void forceManTheWallsSpecialPowerDeletingDestructor(const ManTheWallsSpecialPower &that)
{
	ManTheWallsSpecialPower value(that);
}
