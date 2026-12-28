// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: WoundArrowUpdateModuleData - base + float 100.0f + zero dword.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerModule.h
// The base ctor call goes through ILT 0x0003F503, which jumps to the matched
// SpecialAbilityUpdateModuleData ctor at 0x002A5AA0 (0x254 bytes, vptr first).
class SpecialAbilityUpdateModuleData
{
public:
	SpecialAbilityUpdateModuleData();
	virtual ~SpecialAbilityUpdateModuleData();

private:
	unsigned char m_base[0x250];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialAbilityUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialAbilityUpdateModuleData )
};

class WoundArrowUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	WoundArrowUpdateModuleData();
	// The virtual destructor is implicit: retail only jumps to the base one.

private:
	float m_field254;
	unsigned int m_field258;
};

// ??0WoundArrowUpdateModuleData@@QAE@XZ
WoundArrowUpdateModuleData::WoundArrowUpdateModuleData()
	: SpecialAbilityUpdateModuleData()
{
	m_field254 = 100.0f;
	m_field258 = 0;
}
