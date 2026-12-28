// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ObjectTypes.
// Constructor 0x001DC220 installs dedicated vtable 0x00C9FB2C; its slot
// zero routes through ILT 0x0003DFBE to this 30-byte wrapper, whose complete
// destructor route ILT 0x0003EAFE reaches cleanup body 0x001DC400.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@ObjectTypes@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001DC250Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@ObjectTypes@@MAEXPAVXfer@@@Z")() throw(...);

class ObjectTypes
{
protected:
	virtual ~ObjectTypes();
private:
	friend void forceObjectTypesDeletingDestructor(const ObjectTypes &);
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ObjectTypes, "?loadPostProcess@ObjectTypes@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ObjectTypes, "?name@Rva001DC250Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, ObjectTypes, "?xfer@ObjectTypes@@MAEXPAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceObjectTypesDeletingDestructor(const ObjectTypes &that)
{
	ObjectTypes value(that);
}
