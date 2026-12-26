// cl: /O2
// Retail RVA 0x005DE9E0. The wrapper calls the destructor through ILT 0x00038410,
// which routes to the matched body at 0x005DE870.

namespace FXParticleSystem
{
class TerrainCollisionModuleTemplate
{
public:
	virtual ~TerrainCollisionModuleTemplate();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it the scalar deleting destructor.
// ?forceTerrainCollisionModuleTemplateDeletingDestructor@FXParticleSystem@@YAXABVTerrainCollisionModuleTemplate@1@@Z absent-from-retail
void forceTerrainCollisionModuleTemplateDeletingDestructor(const TerrainCollisionModuleTemplate &that)
{
	TerrainCollisionModuleTemplate value(that);
}
}
