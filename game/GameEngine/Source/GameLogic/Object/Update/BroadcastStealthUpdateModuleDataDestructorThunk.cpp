// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: BroadcastStealthUpdateModuleData dtor. dual different members SEH.

// The +0x28 member is destroyed by the inlined StringBase<char> destructor,
// i.e. a direct call to StringBase<char>::releaseBuffer at 0x00887940, so the
// member is the real AsciiString (four bytes, no added data) rather than an
// invented class with an undefined destructor.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class AttributeModifierAuraUpdateModuleDataMemberD
{
public:
	~AttributeModifierAuraUpdateModuleDataMemberD();
private:
	unsigned char m_pad[4];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class BroadcastStealthUpdateModuleDataBase
{
public:
	virtual ~BroadcastStealthUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x24];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( BroadcastStealthUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( BroadcastStealthUpdateModuleDataBase )
};

class __declspec(novtable) BroadcastStealthUpdateModuleData : public BroadcastStealthUpdateModuleDataBase
{
public:
	virtual ~BroadcastStealthUpdateModuleData();
private:
	AsciiString m_a;
	AttributeModifierAuraUpdateModuleDataMemberD m_b;
};

// ??1BroadcastStealthUpdateModuleData@@UAE@XZ
BroadcastStealthUpdateModuleData::~BroadcastStealthUpdateModuleData()
{
}
