// cl: /DNDEBUG /MD /EHsc
// GiantBirdSlowDeathBehavior complete destructor 0x001FFC10 also emits
// scalar wrapper 0x001FFDE0. Matched constructor 0x001FFB40 and the
// named behavior factory independently establish this class identity.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GGiantBirdSlowDeathBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001FFCA0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@GiantBirdSlowDeathBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001FFC00Named@@QBEPBDXZ")() throw(...);

class Gen_dtor_000b33c0
{
public:
    virtual ~Gen_dtor_000b33c0();

private:
    unsigned char m_data[0x6c];
};

class SlowDeathBehaviorPrimary
{
public:
    virtual void moduleSlot00() = 0;

private:
    unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

class SlowDeathBehaviorSecondary
{
public:
    
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SlowDeathBehaviorSecondary BehaviorModuleInterface;

class SlowDeathBehaviorTertiary
{
public:
    virtual void slowDeathBehaviorTertiaryAnchor();

private:
    unsigned char m_data[0xc];
};

class SlowDeathBehaviorDieInterface
{
public:
    virtual void slowDeathBehaviorDieAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SlowDeathBehavior.h
class SlowDeathBehaviorInterface
{
public:
    virtual void slowDeathBehaviorAnchor();
};

class Gen_dtor_00207da0 : public SlowDeathBehaviorPrimary,
    public SlowDeathBehaviorSecondary,
    public SlowDeathBehaviorTertiary,
    public SlowDeathBehaviorDieInterface,
    public SlowDeathBehaviorInterface
{
public:
    virtual ~Gen_dtor_00207da0();

private:
    unsigned char m_data[0x28];
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( SlowDeathBehaviorPrimary )
};

class GiantBirdSlowDeathBehavior : public Gen_dtor_00207da0
{
protected:
    virtual ~GiantBirdSlowDeathBehavior();

private:
    unsigned int m_acceleratedTimeScale;
    Gen_dtor_000b33c0 m_deathSound;
    unsigned char m_pad[0xc];
    unsigned int m_unknownD0;
    unsigned char m_unknownD4;
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot00, SlowDeathBehaviorPrimary, "??_GGiantBirdSlowDeathBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, SlowDeathBehaviorPrimary, "?name@Rva001FFC00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, SlowDeathBehaviorPrimary, "?bfmeSeed@Gen_001FFCA0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, SlowDeathBehaviorPrimary, "?getModuleNameKey@GiantBirdSlowDeathBehavior@@UBE?AW4NameKeyType@@XZ" )
};

// ??1GiantBirdSlowDeathBehavior@@MAE@XZ
GiantBirdSlowDeathBehavior::~GiantBirdSlowDeathBehavior()
{
}
