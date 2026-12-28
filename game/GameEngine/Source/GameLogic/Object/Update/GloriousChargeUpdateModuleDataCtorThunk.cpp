// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GloriousChargeUpdateModuleData - SpecialPower base + 3 zero dwords.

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

class GloriousChargeUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	GloriousChargeUpdateModuleData();
	virtual ~GloriousChargeUpdateModuleData();

private:
	unsigned int m_field254;
	unsigned int m_field258;
	unsigned int m_field25c;
};

// ??0GloriousChargeUpdateModuleData@@QAE@XZ
GloriousChargeUpdateModuleData::GloriousChargeUpdateModuleData()
	: SpecialAbilityUpdateModuleData()
{
	m_field254 = 0;
	m_field258 = 0;
	m_field25c = 0;
}
