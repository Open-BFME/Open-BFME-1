// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplateBase<0> destructor. The game target has
// the same body at
// game/GameEngine/Source/GameClient/System/FXParticleSystem/CategoryModuleTemplateBase0ADestructorThunk.cpp
// but builds it `-O2`, which keeps the null-checked base store in a test/jz
// form. The WorldBuilder engine profile is `-O1`, and there this source spells
// retail 0x0035FF9 exactly:
//   mov  eax, ecx                     ; this
//   neg  eax / sbb eax, eax / and eax, edx
//                                     ; (this != 0) ? this + 4 : 0
//   mov  dword ptr [eax], ??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@
//   mov  dword ptr [ecx], ??_7ModuleTemplate@FXParticleSystem@@6B@
//   ret
// The two vtable stores are written out rather than left to the compiler so the
// vtable addresses are retail's exported data, and the class itself is
// `__declspec(novtable)` so no other definition is emitted from this unit.
extern "C" void *__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplateBase
{
};

template <>
class __declspec(novtable) CategoryModuleTemplateBase<0>
{
public:
	virtual ~CategoryModuleTemplateBase();
};

CategoryModuleTemplateBase<0>::~CategoryModuleTemplateBase()
{
	unsigned int *base = this ? (unsigned int *)this + 1 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}
