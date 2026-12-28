// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// stlport
//
// Near-twin of AutoAbilityBehaviorDestructorThunk.cpp's
// ??1AutoAbilityBehavior@@UAE@XZ (0x001ED6E0): same three-vtable-install,
// destroy-one-member, reinstall-and-call-base-dtor shape, but the member at
// offset 0x14 is EvacuateDamage's own std::list<EvacuationRecord>
// m_pendingEvacuations (see EvacuateDamageCtorModuleFactoryBody.cpp,
// 0x00251060) instead of an AsciiString at 0x20. Hierarchy mirrors that
// constructor's; the vtables installed (0x010B220C/0x010B2148/0x010B2138
// then 0x010B1DC4) are confirmed by tools/vtable_lookup.py to belong to
// EvacuateDamage's own ctor.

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
class DamageModuleBase : public PB_DeepBase,
                          public PB_Iface1
{
public:
	virtual ~DamageModuleBase() {}
	BFME_BEHAVIOR_MODULE_SLOTS
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( PB_DeepBase )
};

class DamageModule : public DamageModuleBase,
                      public EvacuateDamageInterface
{
public:
	virtual ~DamageModule() {}
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva0020E530Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00212790@@QAEXPAVBfmeSeedTarget@@@Z" )
};

struct EvacuationRecord
{
	unsigned int m_data[2];
};

class EvacuateDamage : public DamageModule
{
protected:
	virtual ~EvacuateDamage();

private:
	std::list<EvacuationRecord> m_pendingEvacuations;
public:
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00251140Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00250A80@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@EvacuateDamage@@UBE?AW4NameKeyType@@XZ" )
};

// ??1EvacuateDamage@@MAE@XZ
EvacuateDamage::~EvacuateDamage()
{
}
