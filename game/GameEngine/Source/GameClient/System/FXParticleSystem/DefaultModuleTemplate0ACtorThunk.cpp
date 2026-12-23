// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DefaultModuleTemplate (N=0) default constructor.
// The retail body constructs the CategoryModuleTemplate<0> base followed by
// its DefaultColorModuleInfo subobject.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$0A@@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6B@")[];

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
	inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")); }
};

template <int Category>
class CategoryModuleTemplateBase : public ModuleTemplate, public CategoryModuleInfo<Category>
{
public:
	inline CategoryModuleTemplateBase()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@"));
	}
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
	inline CategoryModuleTemplate()
	{
		m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$0A@@FXParticleSystem@@6BModuleTemplate@1@@"));
		m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@"));
	}
};

class DefaultColorModuleInfo
{
public:
	DefaultColorModuleInfo();
	virtual ~DefaultColorModuleInfo();
};

template <int Category>
class DefaultModuleTemplate : public CategoryModuleTemplate<Category>
{
public:
	DefaultColorModuleInfo m_dcmi;
	DefaultModuleTemplate();
	~DefaultModuleTemplate();
};

template <int Category>
DefaultModuleTemplate<Category>::DefaultModuleTemplate()
{
	m_mtVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6BModuleTemplate@1@@"));
	m_cmiVptr = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6B?$CategoryModuleInfo@$0A@@1@@"));
	*(void **)&m_dcmi = const_cast<int *>(__identifier("??_7?$DefaultModuleTemplate@$0A@@FXParticleSystem@@6B@"));
}

template DefaultModuleTemplate<0>::DefaultModuleTemplate();

}
