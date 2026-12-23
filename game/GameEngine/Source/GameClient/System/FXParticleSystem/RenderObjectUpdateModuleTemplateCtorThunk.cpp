// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: clean-C++ RenderObjectUpdateModuleTemplate default constructor.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$00@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$00@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$00@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$00@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$00@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@")[];
extern "C" const int __identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ModuleFactory.h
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
    inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$00@FXParticleSystem@@6B@")); }
protected:
    ~CategoryModuleInfo() {}
};

template <int Category>
class CategoryModuleTemplateBase : public ModuleTemplate,
    public CategoryModuleInfo<Category>
{
public:
    inline CategoryModuleTemplateBase()
    {
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$00@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$00@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@"));
    }
    ~CategoryModuleTemplateBase();
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
    inline CategoryModuleTemplate()
    {
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$00@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$00@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@"));
    }
    ~CategoryModuleTemplate();
};

class RenderObjectUpdateModuleInfo
{
public:
    RenderObjectUpdateModuleInfo();
    virtual ~RenderObjectUpdateModuleInfo();
};

class RenderObjectUpdateModuleTemplate : public CategoryModuleTemplate<1>
{
public:
    RenderObjectUpdateModuleInfo m_info;
    RenderObjectUpdateModuleTemplate();
    ~RenderObjectUpdateModuleTemplate();
};

// ??0RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAE@XZ
RenderObjectUpdateModuleTemplate::RenderObjectUpdateModuleTemplate()
    : CategoryModuleTemplate<1>(), m_info()
{
    m_mtVptr = const_cast<int *>(__identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@"));
    m_cmiVptr = const_cast<int *>(__identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$00@1@@"));
    *(void **)&m_info = const_cast<int *>(__identifier("??_7RenderObjectUpdateModuleTemplate@FXParticleSystem@@6B@"));
}

}
