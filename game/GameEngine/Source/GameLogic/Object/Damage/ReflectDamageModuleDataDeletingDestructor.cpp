// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ReflectDamageModuleData.
// Constructor 0x002516D0 installs dedicated vtable 0x00CB22E0; its slot
// zero routes through ILT 0x0002F7B1 to this 30-byte wrapper, whose complete
// destructor route ILT 0x000393B0 reaches cleanup body 0x002518A0.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) ReflectDamageModuleDataBase
{
public:
	virtual ~ReflectDamageModuleDataBase();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ReflectDamageModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ReflectDamageModuleDataBase )
};

class ReflectDamageModuleData : public ReflectDamageModuleDataBase
{
public:
	virtual ~ReflectDamageModuleData();
private:
	friend void forceReflectDamageModuleDataDeletingDestructor();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceReflectDamageModuleDataDeletingDestructor(const ReflectDamageModuleData &that)
{
	ReflectDamageModuleData value(that);
}
