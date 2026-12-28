// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: CombineHordeSpecialPowerModuleData ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModuleDataBase_CombineHordeSpecialPowerModuleData
{
public:
	ModuleDataBase_CombineHordeSpecialPowerModuleData();
// Nothing defines this name; its pin is the five-byte ILT ?j_00015c44@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base constructor body the
// retail call encodes, so bind it there.
#pragma comment(linker, "/alternatename:??0ModuleDataBase_CombineHordeSpecialPowerModuleData@@QAE@XZ=?j_00015c44@@YAXXZ")
	virtual ~ModuleDataBase_CombineHordeSpecialPowerModuleData();
private:
	unsigned char m_base[524];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleDataBase_CombineHordeSpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleDataBase_CombineHordeSpecialPowerModuleData )
};

class CombineHordeSpecialPowerModuleData : public ModuleDataBase_CombineHordeSpecialPowerModuleData
{
public:
	CombineHordeSpecialPowerModuleData();
	virtual ~CombineHordeSpecialPowerModuleData();
private:
	float m_field;
};

// ??0CombineHordeSpecialPowerModuleData@@QAE@XZ
CombineHordeSpecialPowerModuleData::CombineHordeSpecialPowerModuleData()
	: ModuleDataBase_CombineHordeSpecialPowerModuleData()
{
	m_field = 100.0f;
}
