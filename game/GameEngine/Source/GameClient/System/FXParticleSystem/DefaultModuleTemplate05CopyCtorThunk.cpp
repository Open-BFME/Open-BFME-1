extern "C" void __identifier("??0?$CategoryModuleTemplate@$05@FXParticleSystem@@QAE@ABV01@@Z")() throw(...);
extern "C" void __identifier("??0DefaultDrawModuleInfo@FXParticleSystem@@QAE@ABV01@@Z")() throw(...);
// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: DefaultModuleTemplate (N=6) copy ctor
// Retail: base copy; null-preserving sub at +8; dual outer vtbl + sub vtbl.

namespace FXParticleSystem
{

class DefaultModuleTemplate05BaseCopyShim
{
public:
	__forceinline void construct_from(const void * a0) { union { void (*raw)(); void (DefaultModuleTemplate05BaseCopyShim::*call)(const void *); } u; u.raw = __identifier("??0?$CategoryModuleTemplate@$05@FXParticleSystem@@QAE@ABV01@@Z"); (this->*u.call)(a0); }
};

class DefaultModuleTemplate05SubCopyShim
{
public:
	__forceinline void construct_from(const void * a0) { union { void (*raw)(); void (DefaultModuleTemplate05SubCopyShim::*call)(const void *); } u; u.raw = __identifier("??0DefaultDrawModuleInfo@FXParticleSystem@@QAE@ABV01@@Z"); (this->*u.call)(a0); }
	virtual void dummy();
};

extern "C" char __identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@");
extern "C" char __identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@");
extern "C" char __identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6B@");

template <int N>
class DefaultModuleTemplate
{
public:
	DefaultModuleTemplate(const DefaultModuleTemplate &);

private:
	void *m_v0;
	void *m_v4;
	char m_sub[4];
};

template <int N>
DefaultModuleTemplate<N>::DefaultModuleTemplate(const DefaultModuleTemplate &that)
{
	const void *src = &that;
	((DefaultModuleTemplate05BaseCopyShim *)this)->construct_from(src);
	const void *sub_src = src ? (const char *)src + 8 : 0;
	DefaultModuleTemplate05SubCopyShim *sub =
		(DefaultModuleTemplate05SubCopyShim *)((char *)this + 8);
	sub->construct_from(sub_src);
	*(void **)sub = &__identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6B@");
	m_v0 = &__identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@");
	m_v4 = &__identifier("??_7?$DefaultModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@");
}

template DefaultModuleTemplate<6>::DefaultModuleTemplate(const DefaultModuleTemplate &);
}
