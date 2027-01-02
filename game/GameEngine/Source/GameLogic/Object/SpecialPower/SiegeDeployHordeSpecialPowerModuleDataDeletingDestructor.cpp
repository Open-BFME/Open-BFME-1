// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for
// SiegeDeployHordeSpecialPowerModuleData. The exact constructor at 0x00265D90
// installs dedicated vtable 0x010B7240; slot zero routes through ILT
// 0x00025AE5 to this 30-byte wrapper. The wrapper calls the complete
// destructor through ILT 0x000175B7.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData
{
public:
	virtual ~ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData )
};

class SiegeDeployHordeSpecialPowerModuleData : public ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData
{
public:
	virtual ~SiegeDeployHordeSpecialPowerModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000175b7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1SiegeDeployHordeSpecialPowerModuleData@@UAE@XZ=?j_000175b7@@YAXXZ")
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceSiegeDeployHordeSpecialPowerModuleDataDeletingDestructor(const SiegeDeployHordeSpecialPowerModuleData &that)
{
	SiegeDeployHordeSpecialPowerModuleData value(that);
}
