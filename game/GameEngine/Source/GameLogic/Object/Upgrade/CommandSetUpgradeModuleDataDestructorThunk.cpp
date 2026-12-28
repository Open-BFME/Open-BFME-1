// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: clean C++ lift of the ModuleData destructor.
//
// The object has a primary eight-byte base, a secondary polymorphic base at
// +0x08, and an AsciiString at +0x70.  The derived vtable is suppressed by
// novtable; the primary base's inline destructor restores the base vtable.

#include "../../../../Include/Common/bfme_table_slot.h"

class CommandSetUpgradeModuleDataPrimaryBase
{
public:
	virtual ~CommandSetUpgradeModuleDataPrimaryBase() {}

private:
	unsigned int m_04;
public:
	BFME_TABLE_BASE
	virtual void commandSetUpgradeModuleDataPrimaryBaseSlot01() = 0;
	virtual void commandSetUpgradeModuleDataPrimaryBaseSlot02() = 0;
	virtual void commandSetUpgradeModuleDataPrimaryBaseSlot03() = 0;
};

class AttributeModifierAuraUpdateModuleDataMemberD
{
public:
	~AttributeModifierAuraUpdateModuleDataMemberD();

private:
	unsigned char m_data[0x68];
};

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


class __declspec(novtable) CommandSetUpgradeModuleDataIntermediateBase
	: public CommandSetUpgradeModuleDataPrimaryBase
{
public:
	virtual ~CommandSetUpgradeModuleDataIntermediateBase() {}

private:
	AttributeModifierAuraUpdateModuleDataMemberD m_base;
};

class __declspec(novtable) CommandSetUpgradeModuleData
	: public CommandSetUpgradeModuleDataIntermediateBase
{
public:
	virtual ~CommandSetUpgradeModuleData();

private:
	AsciiString m_member;
};

// ??1CommandSetUpgradeModuleData@@UAE@XZ
CommandSetUpgradeModuleData::~CommandSetUpgradeModuleData()
{
}
