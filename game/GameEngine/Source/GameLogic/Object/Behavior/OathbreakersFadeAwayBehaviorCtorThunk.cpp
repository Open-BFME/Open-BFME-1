// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: OathbreakersFadeAwayBehavior module constructor.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?Rva00201B70Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00201B00@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@OathbreakersFadeAwayBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva00201C20Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@Rva00201D70@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
	PB_DeepBase(Thing *, const ModuleData *);
	__forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
	void *m_f04;
	Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class OathbreakersFadeAwayBehaviorIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef OathbreakersFadeAwayBehaviorIface1 BehaviorModuleInterface;

typedef class OathbreakersFadeAwayBehaviorIface2 UpdateModuleInterface;
class OathbreakersFadeAwayBehaviorIface2
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase,
	public OathbreakersFadeAwayBehaviorIface1,
	public OathbreakersFadeAwayBehaviorIface2
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: PB_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

private:
	unsigned int m_f14;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class OathbreakersFadeAwayBehavior : public UpdateModule
{
public:
	OathbreakersFadeAwayBehavior(Thing *, const ModuleData *);
protected:
	virtual ~OathbreakersFadeAwayBehavior();
public:

private:
	bool m_f20;
	float m_f24;
public:
	BFME_TABLE_SLOT( moduleSlot01, PB_DeepBase, "?Rva00201B70Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00201C20Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00201B00@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@OathbreakersFadeAwayBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@Rva00201D70@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0OathbreakersFadeAwayBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
OathbreakersFadeAwayBehavior::OathbreakersFadeAwayBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData), m_f20(false), m_f24(1.0f)
{
}
