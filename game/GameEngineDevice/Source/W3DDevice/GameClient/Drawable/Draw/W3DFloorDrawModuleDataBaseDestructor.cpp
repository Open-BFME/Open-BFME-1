// cl: /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// The matched W3DFloorDrawModuleDataBase constructor leaves an AsciiString at
// +0x08.  Its destructor tears that member down under an EH guard and restores
// the module-data parent vptr.

#include "ascii_string.h"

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

class W3DFloorDrawModuleDataParent
{
public:
	virtual ~W3DFloorDrawModuleDataParent() {}

private:
	unsigned int m_word;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class W3DFloorDrawModuleDataBase : public W3DFloorDrawModuleDataParent
{
public:
	virtual ~W3DFloorDrawModuleDataBase();

private:
	AsciiString m_name;
public:
	BFME_TABLE_SLOT( tableSlot01, W3DFloorDrawModuleDataParent, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DFloorDrawModuleDataParent, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DFloorDrawModuleDataParent, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DFloorDrawModuleDataParent, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DFloorDrawModuleDataParent, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DFloorDrawModuleDataParent, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DFloorDrawModuleDataParent, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DFloorDrawModuleDataParent, "?copyStringAt8@Rva00759500Host@@QAE?AV?$BFMERetailStringBase@D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DFloorDrawModuleDataParent, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DFloorDrawModuleDataParent, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DFloorDrawModuleDataParent, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DFloorDrawModuleDataParent, "?value@Rva007516F0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DFloorDrawModuleDataParent, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DFloorDrawModuleDataParent, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DFloorDrawModuleDataParent, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DFloorDrawModuleDataParent, "?Rva00113AA0@@YA_NXZ" )
};

W3DFloorDrawModuleDataBase::~W3DFloorDrawModuleDataBase()
{
}
