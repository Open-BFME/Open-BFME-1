// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for HeroDieModuleData.
// The exact constructor at 0x00255600 installs dedicated vtable 0x010B3010;
// slot zero routes through ILT 0x000253EC to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x00026F67.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) ModuleData
{
public:
	virtual ~ModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class HeroDieModuleData : public ModuleData
{
public:
	virtual ~HeroDieModuleData();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceHeroDieModuleDataDeletingDestructor(const HeroDieModuleData &that)
{
	HeroDieModuleData value(that);
}
