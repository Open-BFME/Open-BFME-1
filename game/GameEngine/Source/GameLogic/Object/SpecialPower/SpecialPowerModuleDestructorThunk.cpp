// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/asciistring8outofline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib

#include "Common/AsciiString.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@SpecialPowerModule@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00268060@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00269060Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@SpecialPowerModule@@MAEXXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

typedef int ObjectID;




class Object
{
public:
    ObjectID getID() const { return m_id; }
    class Player *getControllingPlayer() const;

private:
    char m_padding[0x74];
    ObjectID m_id;
};

class Player
{
public:
    int getPlayerIndexLocal() const { return m_playerIndex; }

private:
    char m_padding[0x24];
    int m_playerIndex;
};

class Overridable
{
public:
    virtual ~Overridable();
    virtual void anchor();

    Overridable *friend_getFinalOverride()
    {
        if (m_nextOverride)
            return m_nextOverride->friend_getFinalOverride();
        return this;
    }

    const Overridable *friend_getFinalOverride() const
    {
        if (m_nextOverride)
            return m_nextOverride->friend_getFinalOverride();
        return this;
    }

protected:
    Overridable *m_nextOverride;
    Bool m_isOverride;
    char m_padding[3];
};

class SpecialPowerTemplate : public Overridable
{
public:
    AsciiString getName() const;

    Bool hasPublicTimer() const
    {
        const SpecialPowerTemplate *finalTemplate = getFO();
        return finalTemplate->m_publicTimer;
    }

private:
    const SpecialPowerTemplate *getFO() const
    {
        return (const SpecialPowerTemplate *)friend_getFinalOverride();
    }

    AsciiString m_name;
    char m_padding[0x104];
    Bool m_publicTimer;
};

class SpecialPowerModuleData
{
private:
    char m_padding[8];

public:
    const SpecialPowerTemplate *m_specialPowerTemplate;
};

class Module
{
public:
    virtual ~Module();

protected:
    const SpecialPowerModuleData *m_moduleData;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class BehaviorModuleInterface
{
public:
    BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class BehaviorModule : public Module, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS

protected:
    virtual ~BehaviorModule() {}

public:
    virtual void behaviorAnchor();
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( Module )
};

class SpecialPowerModuleInterface
{
public:
    virtual AsciiString getPowerName() const = 0;
};

class InGameUI
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0a();
    virtual void slot0b();
    virtual void slot0c();
    virtual void slot0d();
    virtual void slot0e();
    virtual void slot0f();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot1a();
    virtual void slot1b();
    virtual void slot1c();
    virtual void slot1d();
    virtual void slot1e();
    virtual void slot1f();
    virtual void slot20();
    virtual void slot21();
    virtual Bool removeSuperweapon(int, const AsciiString &, ObjectID, const SpecialPowerTemplate *);
};

extern InGameUI *TheInGameUI;

class SpecialPowerModule : public BehaviorModule,
    public SpecialPowerModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
    AsciiString getPowerName() const
    {
        return getSpecialPowerModuleData()->m_specialPowerTemplate->getName();
    }

#ifdef SPECIAL_POWER_ALIAS
public:
#else
protected:
#endif
    virtual ~SpecialPowerModule();

private:
    const SpecialPowerModuleData *getSpecialPowerModuleData() const { return m_moduleData; }
    Object *getObject() const { return m_object; }
public:
	BFME_TABLE_SLOT( moduleSlot01, Module, "?loadPostProcess@SpecialPowerModule@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, Module, "?name@Rva00269060Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?bfmeSeed@Gen_00268060@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getModuleNameKey@SpecialPowerModule@@UBE?AW4NameKeyType@@XZ" )
};

SpecialPowerModule::~SpecialPowerModule()
{
    if (getSpecialPowerModuleData()->m_specialPowerTemplate->hasPublicTimer() == 1 &&
        getObject()->getControllingPlayer())
        TheInGameUI->removeSuperweapon(
            getObject()->getControllingPlayer()->getPlayerIndexLocal(),
            getPowerName(),
            getObject()->getID(),
            getSpecialPowerModuleData()->m_specialPowerTemplate);
}
