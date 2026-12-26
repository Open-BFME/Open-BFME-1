// cl: /O2
// Retail RVA 0x005DE5B0. The wrapper calls the destructor through ILT 0x00027656,
// which routes to the matched body at 0x005DE490.

namespace FXParticleSystem
{
class RenderObjectDrawModuleTemplate
{
public:
	virtual ~RenderObjectDrawModuleTemplate();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it the scalar deleting destructor.
// ?forceRenderObjectDrawModuleTemplateDeletingDestructor@FXParticleSystem@@YAXABVRenderObjectDrawModuleTemplate@1@@Z absent-from-retail
void forceRenderObjectDrawModuleTemplateDeletingDestructor(const RenderObjectDrawModuleTemplate &that)
{
	RenderObjectDrawModuleTemplate value(that);
}
}
