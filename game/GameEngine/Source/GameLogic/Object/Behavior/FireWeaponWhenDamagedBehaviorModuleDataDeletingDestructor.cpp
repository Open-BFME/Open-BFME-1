// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: FireWeaponWhenDamagedBehaviorModuleData scalar-deleting
// destructor at retail RVA 0x0012ACA0 (30 bytes).  The matching constructor
// at 0x0012A100 installs vtable 0x0108F078, whose slot zero is ILT 0x0001C3EB
// and reaches this wrapper.  Its complete destructor is called through ILT
// 0x00049A1C; that route reaches the 67-byte body at 0x0012ACD0, which tears
// down the module-data base at +0x08 and restores vtable 0x01073744.

// Retail's wrapper calls the complete destructor through ILT 0x00049A1C, i.e.
// ?j_00049a1c@@YAXXZ (its own landed row, a 5-byte jmp to 0x0012ACD0, the
// 67-byte body of ??1Rva0012ACD0@@QAE@XZ). This TU only needs the call the
// wrapper makes, so the virtual dtor stays a declaration and is bound to the
// thunk row retail actually calls: declaring + calling the row's own name is
// impossible here -- the call has to be spelled with this class's virtual
// destructor name (UAE, deleting), which no row defines.
#pragma comment(linker, "/alternatename:??1FireWeaponWhenDamagedBehaviorModuleData@@UAE@XZ=?j_00049a1c@@YAXXZ")

#include "../../../../Include/Common/bfme_module_data_slots.h"

class FireWeaponWhenDamagedBehaviorModuleData
{
public:
	virtual ~FireWeaponWhenDamagedBehaviorModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FireWeaponWhenDamagedBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( FireWeaponWhenDamagedBehaviorModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceFireWeaponWhenDamagedBehaviorModuleDataDeletingDestructor(const FireWeaponWhenDamagedBehaviorModuleData &that)
{
	FireWeaponWhenDamagedBehaviorModuleData value(that);
}
