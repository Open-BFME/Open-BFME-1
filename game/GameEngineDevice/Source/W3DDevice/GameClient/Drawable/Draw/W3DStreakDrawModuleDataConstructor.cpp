// cl: /DNDEBUG /MD /EHsc

// W3DStreakDrawModuleData's constructor, retail 0x0077D450. No base constructor
// call: the class writes its own vftable pointer at +0x00 and leaves +0x04 alone.
//
// The field at +0x20 is written FIRST, before the six below it. That is the
// member-init list running before the constructor body - it is the only field
// in the list, and the rest are statements.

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

class W3DStreakDrawModuleDataBase
{
public:
	virtual ~W3DStreakDrawModuleDataBase() {}

private:
	unsigned char m_unmodelled_04[4];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class W3DStreakDrawModuleData : public W3DStreakDrawModuleDataBase
{
public:
	W3DStreakDrawModuleData();
	virtual ~W3DStreakDrawModuleData();

private:
	float m_unmodelled_08;					// +0x08
	float m_unmodelled_0C;					// +0x0C
	float m_unmodelled_10;					// +0x10
	float m_unmodelled_14;					// +0x14
	float m_unmodelled_18;					// +0x18
	int m_unmodelled_1C;					// +0x1C
	int m_unmodelled_20;					// +0x20
public:
	BFME_TABLE_SLOT( tableSlot01, W3DStreakDrawModuleDataBase, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DStreakDrawModuleDataBase, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DStreakDrawModuleDataBase, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DStreakDrawModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DStreakDrawModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DStreakDrawModuleDataBase, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DStreakDrawModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DStreakDrawModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DStreakDrawModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DStreakDrawModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DStreakDrawModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DStreakDrawModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DStreakDrawModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DStreakDrawModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DStreakDrawModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DStreakDrawModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

W3DStreakDrawModuleData::W3DStreakDrawModuleData()
	: m_unmodelled_20( 0 )
{
	m_unmodelled_08 = 50.0f;
	m_unmodelled_0C = 0.5f;
	m_unmodelled_10 = 1.0f;
	m_unmodelled_14 = 1.0f;
	m_unmodelled_18 = 1.0f;
	m_unmodelled_1C = 5;
}
