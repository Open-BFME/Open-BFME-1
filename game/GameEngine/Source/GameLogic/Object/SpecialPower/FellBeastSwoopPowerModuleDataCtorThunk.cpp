// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: FellBeastSwoopPowerModuleData ctor - base size 0x254, then two dwords.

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
	// vptr (4) + 0x250 = 0x254 total base
	unsigned char m_base[0x250];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialAbilityUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialAbilityUpdateModuleData )
};

class FellBeastSwoopPowerModuleData : public SpecialAbilityUpdateModuleData
{
public:
	FellBeastSwoopPowerModuleData();
	// The virtual destructor is implicit: retail 0x0025D0A0 only jumps to the base one.

private:
	unsigned int m_field254;
	unsigned int m_field258;
};

// ??0FellBeastSwoopPowerModuleData@@QAE@XZ
FellBeastSwoopPowerModuleData::FellBeastSwoopPowerModuleData()
	: SpecialAbilityUpdateModuleData()
{
	m_field254 = 0;
	m_field258 = 0;
}
