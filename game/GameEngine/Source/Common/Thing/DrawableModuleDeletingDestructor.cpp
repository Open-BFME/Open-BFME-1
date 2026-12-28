// cl: /DNDEBUG /MD /EHsc
// DrawableModule scalar-deleting destructor at retail 0x00113F50.
// Its primary vtable is installed by the matched DrawableModule constructor
// at 0x00113DA0; slot zero reaches this wrapper through ILT 0x00005DAD.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113990Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00113E50Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);

class DrawableModule
{
protected:
	__declspec(noinline) virtual ~DrawableModule();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, DrawableModule, "?Rva00113990Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, DrawableModule, "?name@Rva00113E50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, DrawableModule, "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
};

DrawableModule::~DrawableModule()
{
}
