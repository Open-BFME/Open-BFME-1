// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: HLodPrototypeClass scalar-deleting destructor at retail RVA
// 0x0014ABA0 (30 bytes). The exact constructor at 0x00149F60 installs vtable
// 0x010956F4, whose slot zero routes through ILT 0x00017E68 to this wrapper.
// The HLod loader's concrete allocation corroborates identity; the complete
// destructor is called through ILT 0x000390F9.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?AllowPlayer@PartitionFilter@@UBEIXZ")() throw(...);
extern "C" void __identifier("?contains@BfmeThingD02@@QAE_NPAVBfmeFinderD02@@@Z")() throw(...);

class HLodPrototypeClass
{
public:
	virtual ~HLodPrototypeClass();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000390f9@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1HLodPrototypeClass@@UAE@XZ=?j_000390f9@@YAXXZ")
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, HLodPrototypeClass, "?contains@BfmeThingD02@@QAE_NPAVBfmeFinderD02@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, HLodPrototypeClass, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

void forceHLodPrototypeClassDeletingDestructor()
{
	HLodPrototypeClass value;
}
