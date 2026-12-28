// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GGiantBirdSlowDeathBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSlowDeathBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001FFCA0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002077D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@GiantBirdSlowDeathBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SlowDeathBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001FFC00Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva00207D00Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
    static AsciiString TheEmptyString;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
public:
    // ??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z (0x000B2CC0); the two-arg
    // positional ctor retail's ILT 0x00025306 routes to.
    AudioEventRTS(const AsciiString &, int);

private:
    void *m_vtable;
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

class SlowDeathBehavior : public SlowDeathBehaviorPrimary,
    public SlowDeathBehaviorSecondary,
    public SlowDeathBehaviorTertiary,
    public SlowDeathBehaviorDieInterface,
    public SlowDeathBehaviorInterface
{
public:
    SlowDeathBehavior(Thing *, const ModuleData *);
protected:
    virtual ~SlowDeathBehavior();
public:

private:
    unsigned char m_data[0x28];
public:
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( SlowDeathBehaviorPrimary )
	BFME_TABLE_SLOT( moduleSlot00, SlowDeathBehaviorPrimary, "??_GSlowDeathBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, SlowDeathBehaviorPrimary, "?name@Rva00207D00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, SlowDeathBehaviorPrimary, "?bfmeSeed@Gen_002077D0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, SlowDeathBehaviorPrimary, "?getModuleNameKey@SlowDeathBehavior@@UBE?AW4NameKeyType@@XZ" )
};

class GiantBirdSlowDeathBehavior : public SlowDeathBehavior
{
public:
    GiantBirdSlowDeathBehavior(Thing *, const ModuleData *);

private:
    unsigned int m_acceleratedTimeScale;
    AudioEventRTS m_deathSound;
    unsigned char m_pad[0xc];
    unsigned int m_unknownD0;
    unsigned char m_unknownD4;
public:
	BFME_TABLE_SLOT( moduleSlot00, SlowDeathBehaviorPrimary, "??_GGiantBirdSlowDeathBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, SlowDeathBehaviorPrimary, "?name@Rva001FFC00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, SlowDeathBehaviorPrimary, "?bfmeSeed@Gen_001FFCA0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, SlowDeathBehaviorPrimary, "?getModuleNameKey@GiantBirdSlowDeathBehavior@@UBE?AW4NameKeyType@@XZ" )
};

// ??0GiantBirdSlowDeathBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
GiantBirdSlowDeathBehavior::GiantBirdSlowDeathBehavior(Thing *thing, const ModuleData *moduleData)
    : SlowDeathBehavior(thing, moduleData), m_deathSound(AsciiString::TheEmptyString, 0)
{
    unsigned int zero = 0;
    m_acceleratedTimeScale = zero;
    m_unknownD0 = zero;
    m_unknownD4 = (unsigned char)zero;
}
