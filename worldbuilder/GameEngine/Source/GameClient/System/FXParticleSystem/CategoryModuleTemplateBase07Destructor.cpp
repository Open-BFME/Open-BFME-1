// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplateBase<8> destructor, retail 0x0036C8C:
// the `$07` category's twin of the `<0>` destructor, with
// 0x00CE07D0 (??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@) stored at
// `this + 4` and 0x00CE07CC (??_7ModuleTemplate@FXParticleSystem@@6B@) at
// `this`, both behind the `neg/sbb/and` null check the WorldBuilder `-O1`
// engine profile emits. The game target's twin is
// LifeEventModuleTemplateDestructorThunk.cpp, built `-O2`, where the same
// source yields the `test/jz` form instead.
// MSVC 7.1 spells a specialization's non-type argument as `$0<arg-1>`, so the
// retail `$07` name comes from writing the argument as 8.
extern "C" const char __identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@")[];
extern "C" const char __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplateBase
{
};

template <>
class __declspec(novtable) CategoryModuleTemplateBase<8>
{
public:
	virtual ~CategoryModuleTemplateBase();
};

CategoryModuleTemplateBase<8>::~CategoryModuleTemplateBase()
{
	unsigned int *base = this ? (unsigned int *)this + 1 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}
