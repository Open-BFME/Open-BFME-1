// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: SiegeDeployHordeSpecialPowerModuleData ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData
{
public:
	ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00023fe7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData@@QAE@XZ=?j_00023fe7@@YAXXZ")
	virtual ~ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData();
private:
	unsigned char m_base[460];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData )
};

class SiegeDeployHordeSpecialPowerModuleData : public ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData
{
public:
	SiegeDeployHordeSpecialPowerModuleData();
	virtual ~SiegeDeployHordeSpecialPowerModuleData();
private:
	unsigned char m_flag;
};

// ??0SiegeDeployHordeSpecialPowerModuleData@@QAE@XZ
SiegeDeployHordeSpecialPowerModuleData::SiegeDeployHordeSpecialPowerModuleData()
	: ModuleDataBase_SiegeDeployHordeSpecialPowerModuleData()
{
	m_flag = 0;
}
