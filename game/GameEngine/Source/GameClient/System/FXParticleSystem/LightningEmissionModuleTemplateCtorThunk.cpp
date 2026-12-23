// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Open-BFME5: clean-C++ LightningEmissionModuleTemplate default constructor.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$04@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$04@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$04@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$04@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@")[];
extern "C" const int __identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6B@")[];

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
    inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@")); }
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
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$04@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$04@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@"));
    }
    ~CategoryModuleTemplateBase();
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
    inline CategoryModuleTemplate()
    {
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$04@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$04@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@"));
    }
    ~CategoryModuleTemplate();
};

class LightningEmissionInfo
{
public:
    LightningEmissionInfo();
    virtual ~LightningEmissionInfo();

private:
    unsigned char m_body[0x7c];
};

class LightningEmissionModuleTemplate : public CategoryModuleTemplate<5>
{
public:
    LightningEmissionInfo m_info;
    LightningEmissionModuleTemplate();
    ~LightningEmissionModuleTemplate();
};

// ??0LightningEmissionModuleTemplate@FXParticleSystem@@QAE@XZ
LightningEmissionModuleTemplate::LightningEmissionModuleTemplate()
    : CategoryModuleTemplate<5>(), m_info()
{
    m_mtVptr = const_cast<int *>(__identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@"));
    m_cmiVptr = const_cast<int *>(__identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$04@1@@"));
    *(void **)&m_info = const_cast<int *>(__identifier("??_7LightningEmissionModuleTemplate@FXParticleSystem@@6B@"));
}

}
