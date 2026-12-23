// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DefaultModuleTemplate (N=2) default constructor.
// The retail body constructs the CategoryModuleTemplate<2> base followed by
// its DefaultUpdateModuleInfo subobject.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$01@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$01@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

class ModuleTemplate
{
public:
	void *m_mtVptr;
	inline ModuleTemplate() { m_mtVptr = const_cast<int *>(__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")); }
	inline ~ModuleTemplate() { m_mtVptr = const_cast<int *>(__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleInfo
{
public:
	void *m_cmiVptr;
	inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleTemplateBase : public ModuleTemplate, public CategoryModuleInfo<Category>
{
public:
	inline CategoryModuleTemplateBase()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$01@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@"));
	}
	~CategoryModuleTemplateBase();
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
	inline CategoryModuleTemplate()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$01@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@"));
	}
	~CategoryModuleTemplate();
};

class DefaultUpdateModuleInfo
{
public:
	DefaultUpdateModuleInfo();
	virtual ~DefaultUpdateModuleInfo();
};

template <int Category>
class DefaultModuleTemplate : public CategoryModuleTemplate<Category>
{
public:
	DefaultUpdateModuleInfo m_dumi;
	DefaultModuleTemplate();
	~DefaultModuleTemplate();
};

template <int Category>
DefaultModuleTemplate<Category>::DefaultModuleTemplate()
{
	m_mtVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6BModuleTemplate@1@@"));
	m_cmiVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6B?$CategoryModuleInfo@$01@1@@"));
	*(void **)&m_dumi = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$01@FXParticleSystem@@6B@"));
}

template DefaultModuleTemplate<2>::DefaultModuleTemplate();

}
