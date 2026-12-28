// cl: /DNDEBUG /MD /EHsc

// W3DLightDrawModuleData's constructor, retail 0x00758780. No base constructor
// call: the class writes its own vftable pointer at +0x00 and leaves +0x04 alone.
//
// Two things the store order says. The field at +0x44 is written first, which
// is the member-init list running ahead of the body - it is the only field in
// the list. And the first nine fields come out in DESCENDING order in groups of
// three: +0x10, +0x0C, +0x08, then +0x1C, +0x18, +0x14, then +0x28, +0x24,
// +0x20. That is chained assignment - `a = b = c = 0' assigns right to left -
// not nine statements, which would come out ascending.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class W3DLightDrawModuleDataBase
{
public:
	virtual ~W3DLightDrawModuleDataBase() {}

private:
	unsigned char m_unmodelled_04[4];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class W3DLightDrawModuleData : public W3DLightDrawModuleDataBase
{
public:
	W3DLightDrawModuleData();
	virtual ~W3DLightDrawModuleData();

private:
	float m_unmodelled_08;					// +0x08
	float m_unmodelled_0C;					// +0x0C
	float m_unmodelled_10;					// +0x10
	float m_unmodelled_14;					// +0x14
	float m_unmodelled_18;					// +0x18
	float m_unmodelled_1C;					// +0x1C
	float m_unmodelled_20;					// +0x20
	float m_unmodelled_24;					// +0x24
	float m_unmodelled_28;					// +0x28
	float m_unmodelled_2C;					// +0x2C
	float m_unmodelled_30;					// +0x30
	int m_unmodelled_34;					// +0x34
	int m_unmodelled_38;					// +0x38
	int m_unmodelled_3C;					// +0x3C
	int m_unmodelled_40;					// +0x40
	int m_unmodelled_44;					// +0x44
public:
	BFME_TABLE_SLOT( tableSlot01, W3DLightDrawModuleDataBase, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DLightDrawModuleDataBase, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DLightDrawModuleDataBase, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DLightDrawModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DLightDrawModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DLightDrawModuleDataBase, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DLightDrawModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DLightDrawModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DLightDrawModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DLightDrawModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DLightDrawModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DLightDrawModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DLightDrawModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DLightDrawModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DLightDrawModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DLightDrawModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

W3DLightDrawModuleData::W3DLightDrawModuleData()
	: m_unmodelled_44( 0 )
{
	m_unmodelled_08 = m_unmodelled_0C = m_unmodelled_10 = 0;
	m_unmodelled_14 = m_unmodelled_18 = m_unmodelled_1C = 0;
	m_unmodelled_20 = m_unmodelled_24 = m_unmodelled_28 = 0;

	m_unmodelled_2C = 20.0f;
	m_unmodelled_30 = 1.0f;

	m_unmodelled_34 = 0;
	m_unmodelled_38 = 0;
	m_unmodelled_3C = 0;
	m_unmodelled_40 = 0;
}
