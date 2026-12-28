// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift ModuleData dtor __emit thunk to clean C++.
// Retail destroys the member subobject at this+8 under an SEH frame, then
// runs the inlined base dtor (base vtable store) on the normal and unwind
// paths. The derived class emits no vtable store of its own.

class AttributeModifierAuraUpdateModuleDataMemberD
{
public:
    ~AttributeModifierAuraUpdateModuleDataMemberD();
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class UnpauseSpecialPowerUpgradeModuleDataBase
{
public:
    virtual ~UnpauseSpecialPowerUpgradeModuleDataBase() {}

private:
    unsigned int m_04;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( UnpauseSpecialPowerUpgradeModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( UnpauseSpecialPowerUpgradeModuleDataBase )
};

class __declspec(novtable) UnpauseSpecialPowerUpgradeModuleData : public UnpauseSpecialPowerUpgradeModuleDataBase
{
public:
    virtual ~UnpauseSpecialPowerUpgradeModuleData();

private:
    AttributeModifierAuraUpdateModuleDataMemberD m_08;
};

// ??1UnpauseSpecialPowerUpgradeModuleData@@UAE@XZ
UnpauseSpecialPowerUpgradeModuleData::~UnpauseSpecialPowerUpgradeModuleData()
{
}
