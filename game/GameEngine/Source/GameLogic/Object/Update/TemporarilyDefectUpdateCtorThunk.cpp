// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift TemporarilyDefectUpdate ctor __emit thunk to clean C++.
// ICF-identical to the PoisonedBehavior ctor: deep base ctor (out-of-line),
// UpdateModule's inline ctor stores the two interface subobjects' vtables at
// +0x0C/+0x10 and inits its three scalars; the most-derived vtable batch, four
// member zeroings, then setWakeFrame(getObject(), 0x3fffffff).

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@TemporarilyDefectUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva002B0B90Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?process@Gen002B0C60@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?update@TemporarilyDefectUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
    PB_DeepBase(Thing *, const ModuleData *);
    __forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
    void *m_p4;
    Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class PB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef PB_Iface1 BehaviorModuleInterface;
typedef class PB_Iface2 UpdateModuleInterface;
class PB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public PB_Iface1, public PB_Iface2
{
public:
    UpdateModule(Thing *thing, const ModuleData *moduleData)
        : PB_DeepBase(thing, moduleData), m_f14(0), m_indexInLogic(-1), m_f1C(-1) {}

protected:
    void setWakeFrame(Object *, UpdateSleepTime);
    Object *getObject() const { return m_object; }

private:
    unsigned int m_f14;
    int m_indexInLogic;
    int m_f1C;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class TemporarilyDefectUpdate : public UpdateModule
{
public:
    TemporarilyDefectUpdate(Thing *, const ModuleData *);

private:
    unsigned int m_f20;
    unsigned int m_f24;
    unsigned int m_f28;
    unsigned char m_f2C;
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva002B0B90Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?process@Gen002B0C60@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@TemporarilyDefectUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@TemporarilyDefectUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@AutoHealBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??0TemporarilyDefectUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
TemporarilyDefectUpdate::TemporarilyDefectUpdate(Thing *thing, const ModuleData *moduleData)
    : UpdateModule(thing, moduleData), m_f20(0), m_f24(0), m_f28(0), m_f2C(0)
{
    setWakeFrame(getObject(), (UpdateSleepTime)0x3fffffff);
}
