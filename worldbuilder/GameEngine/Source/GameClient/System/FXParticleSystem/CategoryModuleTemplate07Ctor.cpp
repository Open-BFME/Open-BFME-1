// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplate<8> default constructor, retail
// 0x0036D49: the interim CategoryModuleInfo<8> vtable at this+4, the two
// leading bools set to 1 at this+8/+9, then the two most-derived vtable stores
// (0x00CE0A38 at this, 0x00CE0A34 at this+4). The game target's twin,
// CategoryModuleTemplate8CtorThunk.cpp, reaches the same bytes through stand-in
// `extern "C"` vtable symbols and then aliases them at link time; this unit
// names retail's exported vtable data directly, which the WorldBuilder
// verifier requires, and spells the stores `volatile` so `-O1` keeps the
// interim-then-final order instead of hoisting the pair ahead of the bools.
// The class is `__declspec(novtable)` so the compiler emits no vtable stores of
// its own and this unit defines exactly one `PROC`.
extern "C" const char __identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@")[];
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@")[];

namespace FXParticleSystem
{

template <int N>
class __declspec(novtable) CategoryModuleTemplate
{
public:
	CategoryModuleTemplate();

private:
	void *m_v0;
	void *m_v4;
	volatile bool m_a;
	volatile bool m_b;
};

template <int N>
CategoryModuleTemplate<N>::CategoryModuleTemplate()
{
	*(volatile unsigned int *)&m_v4 = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@");
	m_a = true;
	m_b = true;
	*(volatile unsigned int *)&m_v0 = (unsigned int)__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@");
	*(volatile unsigned int *)&m_v4 = (unsigned int)__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@");
}

template CategoryModuleTemplate<8>::CategoryModuleTemplate();

}
