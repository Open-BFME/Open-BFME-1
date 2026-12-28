// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DSupplyDrawModuleData scalar-deleting destructor at retail RVA
// 0x0077DFD0 (30 bytes). The exact constructor at 0x0077DD50 installs vtable
// 0x01125808, whose slot zero routes through ILT 0x00014132 to this wrapper.
// The named module-data factory at 0x006BF3E0 corroborates identity; the
// wrapper calls the complete destructor through ILT 0x00037CB8.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class W3DSupplyDrawModuleData
{
public:
	virtual ~W3DSupplyDrawModuleData();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DSupplyDrawModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DSupplyDrawModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DSupplyDrawModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DSupplyDrawModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DSupplyDrawModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DSupplyDrawModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DSupplyDrawModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DSupplyDrawModuleData, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DSupplyDrawModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DSupplyDrawModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DSupplyDrawModuleData, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DSupplyDrawModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DSupplyDrawModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DSupplyDrawModuleData, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DSupplyDrawModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DSupplyDrawModuleData, "?get@Rva006BFE90@@QBEEXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceW3DSupplyDrawModuleDataDeletingDestructor(const W3DSupplyDrawModuleData &that)
{
	W3DSupplyDrawModuleData value(that);
}
