// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DefaultModuleTemplate (N=3) default constructor.
// The retail body constructs the CategoryModuleTemplate<3> base followed by
// its DefaultPhysicsModuleInfo subobject.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B@")[];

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
	inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleTemplateBase : public ModuleTemplate, public CategoryModuleInfo<Category>
{
public:
	inline CategoryModuleTemplateBase()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@"));
	}
	~CategoryModuleTemplateBase();
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
	inline CategoryModuleTemplate()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@"));
	}
	~CategoryModuleTemplate();
};

class DefaultPhysicsModuleInfo
{
public:
	DefaultPhysicsModuleInfo();
	virtual ~DefaultPhysicsModuleInfo();
};

template <int Category>
class DefaultModuleTemplate : public CategoryModuleTemplate<Category>
{
public:
	DefaultPhysicsModuleInfo m_dpmi;
	DefaultModuleTemplate();
	~DefaultModuleTemplate();
};

template <int Category>
DefaultModuleTemplate<Category>::DefaultModuleTemplate()
{
	m_mtVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@"));
	m_cmiVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@"));
	*(void **)&m_dpmi = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B@"));
}

template DefaultModuleTemplate<3>::DefaultModuleTemplate();

}
