// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DProjectedShadowManager scalar-deleting destructor at retail
// RVA 0x007B4FB0 (30 bytes). The exact constructor at 0x007AF5A0 installs
// vtable 0x01128404, whose slot zero routes through ILT 0x000352D3 to this
// wrapper. The global singleton allocation corroborates identity; the wrapper
// calls the complete destructor through ILT 0x0001412D.

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?addDecal@Rva007B4180Manager@@QAEPAVW3DProjectedShadow@@PAVRenderObjClass@@PAUBFMEShadowTypeInfo@@_N2@Z")() throw(...);
extern "C" void __identifier("?addDecal@W3DProjectedShadowManager@@UAEPAVShadow@@PAUShadowTypeInfo@2@@Z")() throw(...);
extern "C" void __identifier("?createShadowPairRva007B4940@W3DProjectedShadowManager@@UAEPAVRva007B3B80@@HPAVRenderObjClass@@PAUBFMEShadowTypeInfo@@1@Z")() throw(...);
extern "C" void __identifier("?forward@Rva007AE9C0Dispatcher@@QAEXIII@Z")() throw(...);
extern "C" void __identifier("?forwardIf@Rva007AE9C0Dispatcher@@QAEIIPAXII@Z")() throw(...);
extern "C" void __identifier("?rva007B4620@W3DProjectedShadowManager@@UAEXXZ")() throw(...);

class W3DProjectedShadowManager
{
public:
	virtual ~W3DProjectedShadowManager();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DProjectedShadowManager, "?rva007B4620@W3DProjectedShadowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DProjectedShadowManager, "?addDecal@W3DProjectedShadowManager@@UAEPAVShadow@@PAUShadowTypeInfo@2@@Z" )
	BFME_TABLE_SLOT( tableSlot03, W3DProjectedShadowManager, "?addDecal@Rva007B4180Manager@@QAEPAVW3DProjectedShadow@@PAVRenderObjClass@@PAUBFMEShadowTypeInfo@@_N2@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DProjectedShadowManager, "?forward@Rva007AE9C0Dispatcher@@QAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot05, W3DProjectedShadowManager, "?forwardIf@Rva007AE9C0Dispatcher@@QAEIIPAXII@Z" )
	BFME_TABLE_SLOT( tableSlot06, W3DProjectedShadowManager, "?createShadowPairRva007B4940@W3DProjectedShadowManager@@UAEPAVRva007B3B80@@HPAVRenderObjClass@@PAUBFMEShadowTypeInfo@@1@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceW3DProjectedShadowManagerDeletingDestructor(const W3DProjectedShadowManager &that)
{
	W3DProjectedShadowManager value(that);
}
