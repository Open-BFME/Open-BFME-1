// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: HordeContainModuleData ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class ModuleDataBase_HordeContainModuleData
{
public:
	ModuleDataBase_HordeContainModuleData();
	virtual ~ModuleDataBase_HordeContainModuleData();
private:
	unsigned char m_base[356];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleDataBase_HordeContainModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleDataBase_HordeContainModuleData )
};

class HordeContainModuleData : public ModuleDataBase_HordeContainModuleData
{
public:
	HordeContainModuleData();
	virtual ~HordeContainModuleData();
private:
	unsigned int m_zero;

public:
	BFME_TABLE_SLOT( moduleDataSlot06, ModuleDataBase_HordeContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
};

// ??0HordeContainModuleData@@QAE@XZ
HordeContainModuleData::HordeContainModuleData()
	: ModuleDataBase_HordeContainModuleData()
{
	m_zero = 0;
}
