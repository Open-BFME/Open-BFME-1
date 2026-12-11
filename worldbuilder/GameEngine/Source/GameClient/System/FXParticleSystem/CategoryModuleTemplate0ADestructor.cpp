// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplate<0> destructor, retail 0x00360D7. Same
// 24-byte body as its CategoryModuleTemplateBase<0> sibling (two
// null-checked vtable stores and `ret`), and the game target's twin at
// CategoryModuleTemplate0ADestructorThunk.cpp is built `-O2`, where the base
// store comes out as `test/jz` instead of the `neg/sbb/and` form retail holds.
// The `worldbuilder/` engine profile is `-O1`, so this source reproduces the
// retail bytes directly.
//   (this != 0) ? this + 4 : 0 -> ??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@
//   this                       -> ??_7ModuleTemplate@FXParticleSystem@@6B@
// The class carries no bases and is `__declspec(novtable)` so the two vtable
// addresses are the only external references this unit makes and no other
// definition is emitted from it.
extern "C" const char __identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")[];
extern "C" const char __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplate
{
};

template <>
class __declspec(novtable) CategoryModuleTemplate<0>
{
public:
	virtual ~CategoryModuleTemplate();
};

CategoryModuleTemplate<0>::~CategoryModuleTemplate()
{
	unsigned int *base = this ? (unsigned int *)this + 1 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}
