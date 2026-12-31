// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for ClientUpdateModule. The exact
// constructor at 0x00602ED0 installs vtable 0x01115210; slot zero routes
// through ILT 0x00045A7A to this 30-byte wrapper. The wrapper calls the
// complete destructor through ILT 0x0002EDCA.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva006030B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00602F00Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00603070Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@AnimatedParticleSysBoneClientUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00602eb0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?clientUpdate@AnimatedParticleSysBoneClientUpdate@@UAEXXZ")() throw(...);

// Match retail 0x01115210 (11 slots).
class ClientUpdateModule
{
public:
	virtual ~ClientUpdateModule();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( moduleSlot01, ClientUpdateModule, "?Rva006030B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ClientUpdateModule, "?name@Rva00602F00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ClientUpdateModule, "?invoke@Rva00603070Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ClientUpdateModule, "?getClassMemoryPool@AnimatedParticleSysBoneClientUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ClientUpdateModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, ClientUpdateModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, ClientUpdateModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, ClientUpdateModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ClientUpdateModule, "?m@Gen_00602eb0@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleSlot10, ClientUpdateModule, "?clientUpdate@AnimatedParticleSysBoneClientUpdate@@UAEXXZ" )
};

void forceClientUpdateModuleDeletingDestructor()
{
	ClientUpdateModule value;
}
