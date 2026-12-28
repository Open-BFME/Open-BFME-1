// cl: /DNDEBUG /MD /EHsc

// W3DBuffDrawModuleData's constructor, retail 0x00750410. No base constructor
// call: this class's own vftable pointer at +0x00, the base's word at +0x04 left
// alone, and two fields of its own zeroed off one cleared register.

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
extern "C" void __identifier("?value@Rva00750430Self@@QAEPAXXZ")() throw(...);

// Retail base vftable 0x01073744 is ??_7BfmeBaseVUQ@@6B@ (dtor-only); the
// derived vftable 0x01121DF8 holds just the scalar deleting destructor.
class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() {}

private:
	unsigned char m_unmodelled_04[4];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class W3DBuffDrawModuleData : public BfmeBaseVUQ
{
public:
	W3DBuffDrawModuleData();
	virtual ~W3DBuffDrawModuleData();

private:
	int m_unmodelled_08;					// +0x08
	bool m_unmodelled_0C;					// +0x0C
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseVUQ, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseVUQ, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseVUQ, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseVUQ, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseVUQ, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseVUQ, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseVUQ, "?value@Rva00750430Self@@QAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseVUQ, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseVUQ, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseVUQ, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseVUQ, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseVUQ, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, BfmeBaseVUQ, "?Rva00113AA0@@YA_NXZ" )
};

W3DBuffDrawModuleData::W3DBuffDrawModuleData()
	: m_unmodelled_08( 0 ), m_unmodelled_0C( false )
{
}
