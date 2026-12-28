// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: WeaponSetSpecialAbilityUpdateModuleData ctor twin of FellBeastSwoop.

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

// The destructor is implicit: retail ~WeaponSetSpecialAbilityUpdateModuleData
// at 0x0026DDC0 (own ILT 0x000466DC) is a bare tail jump to
// SpecialAbilityUpdateModuleData::~SpecialAbilityUpdateModuleData (ILT
// 0x0001980D) with no vptr reset, the shape VC7.1 gives an implicit virtual
// destructor; both ILTs are ilt_oracle CONFIRMED exact. The constructor below
// emits the vtable and with it the scalar-deleting destructor (0x0026DD90).
class WeaponSetSpecialAbilityUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	WeaponSetSpecialAbilityUpdateModuleData();

private:
	unsigned int m_field254;
	unsigned int m_field258;
};

// ??0WeaponSetSpecialAbilityUpdateModuleData@@QAE@XZ
WeaponSetSpecialAbilityUpdateModuleData::WeaponSetSpecialAbilityUpdateModuleData()
	: SpecialAbilityUpdateModuleData()
{
	m_field254 = 0;
	m_field258 = 0;
}
