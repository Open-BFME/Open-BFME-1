// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: WaterRenderObjClass scalar-deleting destructor at retail RVA
// 0x007A60F0 (30 bytes).  The exact constructor at 0x007A46E0 installs the
// primary vtable at 0x01128148; slot zero is the 5-byte ILT 0x0004614B whose
// first jump reaches this wrapper.  Its complete destructor is the matched
// water-object cleanup body at 0x007A5D10 through ILT 0x00032DCB.

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@WaterRenderObjClass@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva007A4AC0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@WaterRenderObjClass@@MAEXPAVXfer@@@Z")() throw(...);

class WaterRenderObjClass
{
public:
	WaterRenderObjClass();	// matched at 0x007A46E0 in WaterRenderObjConstructor.cpp
	virtual ~WaterRenderObjClass();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, WaterRenderObjClass, "?loadPostProcess@WaterRenderObjClass@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, WaterRenderObjClass, "?name@Rva007A4AC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, WaterRenderObjClass, "?xfer@WaterRenderObjClass@@MAEXPAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) is what makes MSVC emit the
// vftable and with it ??_G; the default constructor stays declared so this TU
// does not emit a second copy of the retail one.
void forceWaterRenderObjClassDeletingDestructor(const WaterRenderObjClass &that)
{
	WaterRenderObjClass value(that);
}
