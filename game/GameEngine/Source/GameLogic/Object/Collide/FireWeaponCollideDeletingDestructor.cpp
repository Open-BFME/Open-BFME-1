// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: FireWeaponCollide scalar-deleting destructor.
// The matched complete destructor is emitted by
// FireWeaponCollideDestructorThunk.cpp.  This declaration-only TU makes MSVC
// emit the exact retail scalar wrapper and binds its direct call to that
// named class destructor.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002161E0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002161F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00216200@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00216210@@QAE_NXZ" )() throw( ... );

class FireWeaponCollide
{
public:
	virtual ~FireWeaponCollide();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( fireWeaponCollideSlot01, FireWeaponCollide, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( fireWeaponCollideSlot02, FireWeaponCollide, "?Rva002161E0@@YA_NXZ" )
	BFME_TABLE_SLOT( fireWeaponCollideSlot03, FireWeaponCollide, "?Rva002161F0@@YA_NXZ" )
	BFME_TABLE_SLOT( fireWeaponCollideSlot04, FireWeaponCollide, "?Rva00216200@@YA_NXZ" )
	BFME_TABLE_SLOT( fireWeaponCollideSlot05, FireWeaponCollide, "?m@Gen_00216210@@QAE_NXZ" )
};

// ??_GFireWeaponCollide@@UAEPAXI@Z
void forceFireWeaponCollideDeletingDestructor()
{
	FireWeaponCollide value;
}
