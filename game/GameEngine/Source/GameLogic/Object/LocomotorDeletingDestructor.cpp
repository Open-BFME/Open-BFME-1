// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for Locomotor, 0x001B63B0.
// Slot zero of vtable 0x0109DEF0 routes through ILT 0x0003AFDF to this 30-byte
// wrapper, which calls the complete destructor 0x001B4680 through ILT 0x000474EC
// and then operator delete (pool glue) 0x0081EB0. The ILT oracle CONFIRMS
// ??_GLocomotor@@UAEPAXI@Z (public) at this address.
// Evidence: targets/game/reverse/identity_evidence/001b63b0-locomotor-deleting-dtor.md

class Locomotor
{
public:
	virtual ~Locomotor();
private:
	friend void forceLocomotorDeletingDestructor(const Locomotor &);
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceLocomotorDeletingDestructor(const Locomotor &that)
{
	Locomotor value(that);
}
