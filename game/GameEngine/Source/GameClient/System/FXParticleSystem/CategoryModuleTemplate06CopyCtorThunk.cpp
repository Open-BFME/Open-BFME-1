extern "C" void __identifier("??0?$CategoryModuleTemplateBase@$06@FXParticleSystem@@QAE@ABV01@@Z")() throw(...);
extern "C" void __identifier("??0WindModuleInfo@FXParticleSystem@@QAE@ABV01@@Z")() throw(...);
// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: CategoryModuleTemplate (N=7 / $06) copy ctor
// Retail: base copy; null-preserving sub at +8; dual outer vtbl + sub vtbl.

namespace FXParticleSystem
{

class CategoryModuleTemplate06BaseCopyShim
{
public:
	__forceinline void construct_from(const void * a0) { union { void (*raw)(); void (CategoryModuleTemplate06BaseCopyShim::*call)(const void *); } u; u.raw = __identifier("??0?$CategoryModuleTemplateBase@$06@FXParticleSystem@@QAE@ABV01@@Z"); (this->*u.call)(a0); }
};

class CategoryModuleTemplate06SubCopyShim
{
public:
	__forceinline void construct_from(const void * a0) { union { void (*raw)(); void (CategoryModuleTemplate06SubCopyShim::*call)(const void *); } u; u.raw = __identifier("??0WindModuleInfo@FXParticleSystem@@QAE@ABV01@@Z"); (this->*u.call)(a0); }
	virtual void dummy();
};

extern "C" char __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6BModuleTemplate@1@@");
extern "C" char __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@");
extern "C" char __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B@");

template <int N>
class CategoryModuleTemplate
{
public:
	CategoryModuleTemplate(const CategoryModuleTemplate &);

private:
	void *m_v0;
	void *m_v4;
	char m_sub[4];
};

template <int N>
CategoryModuleTemplate<N>::CategoryModuleTemplate(const CategoryModuleTemplate &that)
{
	const void *src = &that;
	((CategoryModuleTemplate06BaseCopyShim *)this)->construct_from(src);
	const void *sub_src = src ? (const char *)src + 8 : 0;
	CategoryModuleTemplate06SubCopyShim *sub =
		(CategoryModuleTemplate06SubCopyShim *)((char *)this + 8);
	sub->construct_from(sub_src);
	*(void **)sub = &__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B@");
	m_v0 = &__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6BModuleTemplate@1@@");
	m_v4 = &__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@");
}

template CategoryModuleTemplate<7>::CategoryModuleTemplate(const CategoryModuleTemplate &);
}
