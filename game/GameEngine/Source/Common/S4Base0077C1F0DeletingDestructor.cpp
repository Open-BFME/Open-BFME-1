// cl: /DNDEBUG /MD /EHsc
// Scalar-deleting destructor at retail 0x0077C830.
// The vtable slot and the matched complete destructor at 0x0077C1F0 establish
// the address-derived S4Base0077C1F0 identity without borrowing a W3D name.

#include "../../Include/Common/bfme_table_slot.h"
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

class S4Base0077C1F0
{
public:
	virtual ~S4Base0077C1F0();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, S4Base0077C1F0, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, S4Base0077C1F0, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, S4Base0077C1F0, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, S4Base0077C1F0, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, S4Base0077C1F0, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, S4Base0077C1F0, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, S4Base0077C1F0, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, S4Base0077C1F0, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, S4Base0077C1F0, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, S4Base0077C1F0, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, S4Base0077C1F0, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, S4Base0077C1F0, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, S4Base0077C1F0, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, S4Base0077C1F0, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, S4Base0077C1F0, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, S4Base0077C1F0, "?get@Rva006BFE90@@QBEEXZ" )
};

void Force_S4Base0077C1F0_Deleting_Destructor()
{
	S4Base0077C1F0 value;
}
