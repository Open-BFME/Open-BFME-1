// cl: /DNDEBUG /MD /EHsc

// W3DFloorDrawModuleData's constructor, retail 0x007516C0.
//
// The base constructor is 0x00759460, which nothing in the image names; it is
// pinned here under a stand-in and runs to +0x0C, where this class's three
// flags and one dword sit.
//
// Retail writes the vftable pointer LAST, after all four fields - which is what
// MSVC does on its own once there are several independent stores to sink it
// past. Nothing in the source has to ask for that.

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
	W3DFloorDrawModuleDataBase();
	virtual ~W3DFloorDrawModuleDataBase();

private:
	unsigned char m_unmodelled_04[8];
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

class W3DFloorDrawModuleData : public W3DFloorDrawModuleDataBase
{
public:
	W3DFloorDrawModuleData();
	virtual ~W3DFloorDrawModuleData();

private:
	bool m_unmodelled_0C;					// +0x0C
	bool m_unmodelled_0D;					// +0x0D
	bool m_unmodelled_0E;					// +0x0E
	int m_unmodelled_10;					// +0x10
};

W3DFloorDrawModuleData::W3DFloorDrawModuleData()
	: m_unmodelled_0C( false ),
	  m_unmodelled_0D( false ),
	  m_unmodelled_0E( false ),
	  m_unmodelled_10( 0 )
{
}

W3DFloorDrawModuleData::~W3DFloorDrawModuleData()
{
}
