// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: ModelConditionSpecialAbilityUpdateModuleData ctor - base 0x254.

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

class ModelConditionSpecialAbilityUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	ModelConditionSpecialAbilityUpdateModuleData();
	virtual ~ModelConditionSpecialAbilityUpdateModuleData();

private:
	unsigned int m_whichSpecialPower;
	unsigned char m_generateTerror;
	unsigned char m_generateUncontrollableFear;
	unsigned char m_pad25a[2];
	float m_emotionPulseRadius;
};

// ??0ModelConditionSpecialAbilityUpdateModuleData@@QAE@XZ
ModelConditionSpecialAbilityUpdateModuleData::ModelConditionSpecialAbilityUpdateModuleData()
	: SpecialAbilityUpdateModuleData()
{
	m_generateTerror = 0;
	m_generateUncontrollableFear = 0;
	m_whichSpecialPower = 1;
	m_emotionPulseRadius = 50.0f;
}
