// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplate<8> destructor, retail 0x0036D6F. Same
// 24-byte body as its CategoryModuleTemplateBase<8> sibling: 0x00CE07D0 at
// `this + 4`, 0x00CE07CC at `this`, each store guarded by the `neg/sbb/and`
// null check that the WorldBuilder `-O1` engine profile emits. The game
// target's twin, CategoryModuleTemplate07DestructorThunk.cpp, is built `-O2`
// and produces the `test/jz` form, so this row needs its own `worldbuilder/`
// TU. MSVC 7.1 spells a specialization's non-type argument as `$0<arg-1>`, so
// the retail `$07` name comes from writing the argument as 8.
extern "C" const char __identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@")[];
extern "C" const char __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplate
{
};

template <>
class __declspec(novtable) CategoryModuleTemplate<8>
{
public:
	virtual ~CategoryModuleTemplate();
};

CategoryModuleTemplate<8>::~CategoryModuleTemplate()
{
	unsigned int *base = this ? (unsigned int *)this + 1 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}
