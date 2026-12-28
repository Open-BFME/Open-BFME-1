// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ModelConditionUpgradeModuleData dtor. SEH member@+0x8 pin 0x1B97D.

// The +0x08 member's destructor is the body matched as this name; the
// 0x0001B97D ILT fronts it. Spelled as the defining name so the reference
// links.
class AttributeModifierAuraUpdateModuleDataMemberD
{
public:
	~AttributeModifierAuraUpdateModuleDataMemberD();
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModelConditionUpgradeModuleDataBase
{
public:
	virtual ~ModelConditionUpgradeModuleDataBase() {}
private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModelConditionUpgradeModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ModelConditionUpgradeModuleDataBase )
};

class __declspec(novtable) ModelConditionUpgradeModuleData : public ModelConditionUpgradeModuleDataBase
{
public:
	virtual ~ModelConditionUpgradeModuleData();
private:
	AttributeModifierAuraUpdateModuleDataMemberD m_member;
};

// ??1ModelConditionUpgradeModuleData@@UAE@XZ
ModelConditionUpgradeModuleData::~ModelConditionUpgradeModuleData()
{
}
