// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// Open-BFME5: CategoryModuleTemplate<7> default constructor. Category 7 owns
// the WindModuleInfo subobject; DefaultModuleTemplate<7> immediately derives
// from this object and replaces the same three vtables.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$06@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B@")[];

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
	inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@")); }
protected:
	~CategoryModuleInfo() {}
};

template <int Category>
class CategoryModuleTemplateBase
	: public ModuleTemplate,
	  public CategoryModuleInfo<Category>
{
public:
	inline CategoryModuleTemplateBase()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$06@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@"));
	}
	~CategoryModuleTemplateBase();
};

class WindModuleInfo
{
public:
	WindModuleInfo();
	virtual ~WindModuleInfo();
};

template <int Category>
class CategoryModuleTemplate
	: public CategoryModuleTemplateBase<Category>
{
public:
	WindModuleInfo m_wmi;
	CategoryModuleTemplate();
	~CategoryModuleTemplate();
};

// MSVC mangles CategoryModuleTemplate<7> as @$06.
template <int Category>
CategoryModuleTemplate<Category>::CategoryModuleTemplate()
	: CategoryModuleTemplateBase<Category>(),
	  m_wmi()
{
	m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6BModuleTemplate@1@@"));
	m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B?$CategoryModuleInfo@$06@1@@"));
	*(void **)&m_wmi = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$06@FXParticleSystem@@6B@"));
}

template CategoryModuleTemplate<7>::CategoryModuleTemplate();

}
