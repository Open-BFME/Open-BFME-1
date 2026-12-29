// cl: /DNDEBUG /MD /EHsc

// W3DFloorDrawModuleDataBase's constructor, retail 0x00759460.
// The derived W3DFloorDrawModuleData constructor remains in its original TU;
// this focused TU keeps that call opaque to MSVC while supplying the real
// BFME base layout.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?copyStringAt8@Rva00759500Host@@QAE?AV?$BFMERetailStringBase@D@@H@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva007516F0@@QAEPAXXZ")() throw(...);

class W3DFloorDrawModuleDataBase
{
public:
	__declspec(noinline) W3DFloorDrawModuleDataBase();
	virtual ~W3DFloorDrawModuleDataBase();

private:
	unsigned char m_unmodelled_04[4];
	unsigned int m_unmodelled_08;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DFloorDrawModuleDataBase, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DFloorDrawModuleDataBase, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DFloorDrawModuleDataBase, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DFloorDrawModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DFloorDrawModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DFloorDrawModuleDataBase, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DFloorDrawModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DFloorDrawModuleDataBase, "?copyStringAt8@Rva00759500Host@@QAE?AV?$BFMERetailStringBase@D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DFloorDrawModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DFloorDrawModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DFloorDrawModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DFloorDrawModuleDataBase, "?value@Rva007516F0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DFloorDrawModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DFloorDrawModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DFloorDrawModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DFloorDrawModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

__declspec(noinline) W3DFloorDrawModuleDataBase::W3DFloorDrawModuleDataBase()
	: m_unmodelled_08( 0 )
{
}
