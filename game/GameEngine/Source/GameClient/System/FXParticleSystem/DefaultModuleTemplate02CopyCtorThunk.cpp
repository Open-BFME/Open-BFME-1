// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DefaultModuleTemplate (N=3) copy constructor.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7DefaultPhysicsModuleInfo@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

class ModuleTemplate
{
public:
	void *m_mtVptr;
	inline ModuleTemplate() { m_mtVptr = const_cast<int *>(__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")); }
	inline ModuleTemplate(const ModuleTemplate &) { m_mtVptr = const_cast<int *>(__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")); }
	inline ~ModuleTemplate() { m_mtVptr = const_cast<int *>(__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleInfo
{
public:
	void *m_cmiVptr;
	inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")); }
	inline CategoryModuleInfo(const CategoryModuleInfo &) { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleTemplateBase : public ModuleTemplate, public CategoryModuleInfo<Category>
{
public:
	inline CategoryModuleTemplateBase(const CategoryModuleTemplateBase &that)
		: ModuleTemplate(that), CategoryModuleInfo<Category>(that)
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
	inline CategoryModuleTemplate(const CategoryModuleTemplate &that)
		: CategoryModuleTemplateBase<Category>(that)
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@"));
	}
	~CategoryModuleTemplate();
};

struct GameClientRandomVariable
{
	unsigned int m_type;
	float m_low;
	float m_high;
};

class DefaultPhysicsModuleInfo
{
public:
	DefaultPhysicsModuleInfo(const DefaultPhysicsModuleInfo *that)
		: m_vptr(const_cast<int *>(__identifier("??_7DefaultPhysicsModuleInfo@FXParticleSystem@@6B@"))),
		  m_field0(that->m_field0), m_field1(that->m_field1), m_field2(that->m_field2),
		  m_field3(that->m_field3), m_var1(that->m_var1)
	{
	}
	~DefaultPhysicsModuleInfo();

	void *m_vptr;
private:
	float m_field0;
	float m_field1;
	float m_field2;
	int m_field3;
	GameClientRandomVariable m_var1;
};

template <int Category>
class DefaultModuleTemplate : public CategoryModuleTemplate<Category>
{
public:
	DefaultPhysicsModuleInfo m_dpmi;
	DefaultModuleTemplate(const DefaultModuleTemplate &that);
	~DefaultModuleTemplate();
};

template <int Category>
DefaultModuleTemplate<Category>::DefaultModuleTemplate(const DefaultModuleTemplate &that)
	: CategoryModuleTemplate<Category>(that), m_dpmi(&that ? &that.m_dpmi : 0)
{
	m_mtVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6BModuleTemplate@1@@"));
	m_cmiVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B?$CategoryModuleInfo@$02@1@@"));
	m_dpmi.m_vptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$02@FXParticleSystem@@6B@"));
}

template DefaultModuleTemplate<3>::DefaultModuleTemplate(const DefaultModuleTemplate &);

}
