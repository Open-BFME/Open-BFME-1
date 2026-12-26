// cl: /O2
// Retail RVA 0x005D6C40. The wrapper calls the destructor through ILT 0x0003612E,
// which routes to the matched body at 0x005D6B60.

namespace FXParticleSystem
{
class LightningEmissionModuleTemplate
{
public:
	virtual ~LightningEmissionModuleTemplate();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it the scalar deleting destructor.
// ?forceLightningEmissionModuleTemplateDeletingDestructor@FXParticleSystem@@YAXABVLightningEmissionModuleTemplate@1@@Z absent-from-retail
void forceLightningEmissionModuleTemplateDeletingDestructor(const LightningEmissionModuleTemplate &that)
{
	LightningEmissionModuleTemplate value(that);
}
}
