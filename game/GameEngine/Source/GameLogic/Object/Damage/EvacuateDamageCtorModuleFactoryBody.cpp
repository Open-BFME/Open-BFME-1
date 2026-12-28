// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// stlport
// The registration-named ModuleFactory entry allocates the 0x18-byte BFME
// EvacuateDamage and reaches this constructor through ILT 0x0003BD40.

#include <list>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00212790@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00250A80@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@EvacuateDamage@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_0020e500@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva0020E530Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva00251140Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

private:
    const ModuleData *m_moduleData;
    void *m_object;
public:
	BFME_MODULE_SLOTS
};

class PB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef PB_Iface1 BehaviorModuleInterface;
class EvacuateDamageInterface { public: virtual void slot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DamageModule.h
class DamageModule : public PB_DeepBase,
                     public PB_Iface1,
                     public EvacuateDamageInterface
{
public:
    DamageModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData) {}
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( PB_DeepBase )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva0020E530Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00212790@@QAEXPAVBfmeSeedTarget@@@Z" )
};

struct EvacuationRecord
{
    unsigned int m_data[2];
};

class EvacuateDamage : public DamageModule
{
public:
    EvacuateDamage(Thing *, const ModuleData *);

private:
    std::list<EvacuationRecord> m_pendingEvacuations;
public:
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00251140Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00250A80@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@EvacuateDamage@@UBE?AW4NameKeyType@@XZ" )
};

// ??0EvacuateDamage@@QAE@PAVThing@@PBVModuleData@@@Z
EvacuateDamage::EvacuateDamage(Thing *thing, const ModuleData *moduleData)
    : DamageModule(thing, moduleData)
{
    m_pendingEvacuations.clear();
}
