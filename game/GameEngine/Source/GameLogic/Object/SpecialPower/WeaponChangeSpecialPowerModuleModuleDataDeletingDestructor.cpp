// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: WeaponChangeSpecialPowerModuleModuleData scalar-deleting
// destructor at retail RVA 0x0026CEE0 (30 bytes).  The matched constructor at
// 0x0026CE40 and complete virtual destructor at 0x0026CF10 establish the
// module-data class identity; its friend_newModuleData factory supplies the
// independent allocation/vtable ownership witness.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class WeaponChangeSpecialPowerModuleModuleData
{
public:
	virtual ~WeaponChangeSpecialPowerModuleModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( WeaponChangeSpecialPowerModuleModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( WeaponChangeSpecialPowerModuleModuleData )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceWeaponChangeSpecialPowerModuleModuleDataDeletingDestructor(const WeaponChangeSpecialPowerModuleModuleData &that)
{
	WeaponChangeSpecialPowerModuleModuleData value(that);
}
