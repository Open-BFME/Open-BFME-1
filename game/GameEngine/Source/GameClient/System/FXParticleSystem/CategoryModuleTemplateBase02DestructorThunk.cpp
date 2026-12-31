// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: CategoryModuleTemplateBase<3> empty dual-vtbl dtor.
// Matches CategoryModuleTemplateBase01DestructorThunk.cpp and 03DestructorThunk.cpp:
// reference the existing vftables directly instead of emitting rival copies.

extern "C" const void *__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const void *__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplateBase
{
};

template <>
class __declspec(novtable) CategoryModuleTemplateBase<3>
{
public:
	virtual ~CategoryModuleTemplateBase();
};

// ??1?$CategoryModuleTemplateBase@$02@FXParticleSystem@@UAE@XZ
CategoryModuleTemplateBase<3>::~CategoryModuleTemplateBase()
{
	unsigned char *base = this ? (unsigned char *)this + 4 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}