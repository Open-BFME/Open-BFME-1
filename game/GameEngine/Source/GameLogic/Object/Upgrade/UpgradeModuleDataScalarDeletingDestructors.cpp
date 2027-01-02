// cl: /O2
// Authentic scalar-deleting destructors for identified Upgrade ModuleData
// classes. Each retail wrapper sits 48 bytes before its already-matched
// destructor and is the unique 30-byte ??_G that calls that destructor.

#define DECLARE_MODULE_DELETING_DESTRUCTOR(ModuleName) \
    class ModuleName { public: __declspec(dllimport) __forceinline ModuleName() {} virtual ~ModuleName(); }; \
    ModuleName *Make##ModuleName() { return new ModuleName; } \
    void Delete##ModuleName(ModuleName *object) { delete object; }

// The constructor unit owns the sixteen inherited ModuleData slots.
class __declspec(novtable) BfmeSpecialPowerModuleDataBase
{
public:
    virtual ~BfmeSpecialPowerModuleDataBase();
    virtual void moduleDataSlot01();
    virtual void moduleDataSlot02();
    virtual void moduleDataSlot03();
    virtual void moduleDataSlot04();
    virtual void moduleDataSlot05();
    virtual void moduleDataSlot06();
    virtual void moduleDataSlot07();
    virtual void moduleDataSlot08();
    virtual void moduleDataSlot09();
    virtual void moduleDataSlot10();
    virtual void moduleDataSlot11();
    virtual void moduleDataSlot12();
    virtual void moduleDataSlot13();
    virtual void moduleDataSlot14();
    virtual void moduleDataSlot15();
    virtual void moduleDataSlot16();

private:
    unsigned char m_baseData[0x210 - 4];
};

class ProductionSpeedBonusModuleData : public BfmeSpecialPowerModuleDataBase
{
public:
    virtual ~ProductionSpeedBonusModuleData();

private:
    unsigned char m_bonusData[0x224 - 0x210];
};

void forceProductionSpeedBonusDeletingDestructor(const ProductionSpeedBonusModuleData &source)
{
    ProductionSpeedBonusModuleData value(source);
}

DECLARE_MODULE_DELETING_DESTRUCTOR(BaseUpgradeModuleData)
DECLARE_MODULE_DELETING_DESTRUCTOR(CostModifierUpgradeModuleData)
DECLARE_MODULE_DELETING_DESTRUCTOR(ExperienceScalarUpgradeModuleData)
DECLARE_MODULE_DELETING_DESTRUCTOR(GeometryUpgradeModuleData)
DECLARE_MODULE_DELETING_DESTRUCTOR(ObjectCreationUpgradeModuleData)
DECLARE_MODULE_DELETING_DESTRUCTOR(UnpauseSpecialPowerUpgradeModuleData)
