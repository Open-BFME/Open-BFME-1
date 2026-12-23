// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Open-BFME5: clean-C++ StreakDrawModuleTemplate default constructor.

extern "C" const int __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplateBase@$05@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@")[];
extern "C" const int __identifier("??_7?$CategoryModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@")[];
extern "C" const int __identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" const int __identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6B@")[];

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
    inline CategoryModuleInfo() { m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")); }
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
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$05@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplateBase@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@"));
    }
    ~CategoryModuleTemplateBase();
};

template <int Category>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<Category>
{
public:
    inline CategoryModuleTemplate()
    {
        m_mtVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@"));
        m_cmiVptr = const_cast<int *>(__identifier("??_7?$CategoryModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@"));
    }
    ~CategoryModuleTemplate();
};

class StreakDrawModuleInfo
{
public:
    StreakDrawModuleInfo();
    virtual ~StreakDrawModuleInfo();

private:
    unsigned char m_body[0x2c];
};

class StreakDrawModuleTemplate : public CategoryModuleTemplate<6>
{
public:
    StreakDrawModuleInfo m_info;
    StreakDrawModuleTemplate();
    ~StreakDrawModuleTemplate();
};

// ??0StreakDrawModuleTemplate@FXParticleSystem@@QAE@XZ
StreakDrawModuleTemplate::StreakDrawModuleTemplate()
    : CategoryModuleTemplate<6>(), m_info()
{
    m_mtVptr = const_cast<int *>(__identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6BModuleTemplate@1@@"));
    m_cmiVptr = const_cast<int *>(__identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@"));
    *(void **)&m_info = const_cast<int *>(__identifier("??_7StreakDrawModuleTemplate@FXParticleSystem@@6B@"));
}

}
