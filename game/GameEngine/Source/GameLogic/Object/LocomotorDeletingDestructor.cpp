// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for Locomotor, 0x001B63B0.
// Slot zero of vtable 0x0109DEF0 routes through ILT 0x0003AFDF to this 30-byte
// wrapper, which calls the complete destructor 0x001B4680 through ILT 0x000474EC
// and then operator delete (pool glue) 0x0081EB0. The ILT oracle CONFIRMS
// ??_GLocomotor@@UAEPAXI@Z (public) at this address.
// Evidence: targets/game/reverse/identity_evidence/001b63b0-locomotor-deleting-dtor.md

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001B6390Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001B6410@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001B63A0Named@@QBEPBDXZ")() throw(...);

class Locomotor
{
public:
	virtual ~Locomotor();
private:
	friend void forceLocomotorDeletingDestructor(const Locomotor &);
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Locomotor, "?Rva001B6390Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Locomotor, "?name@Rva001B63A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Locomotor, "?bfmeSeed@Gen_001B6410@@QAEXPAVBfmeSeedTarget@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceLocomotorDeletingDestructor(const Locomotor &that)
{
	Locomotor value(that);
}
