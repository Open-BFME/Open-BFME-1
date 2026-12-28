// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ModuleFactory's create proc 0x001142A0 allocates 0x3C and
// reaches this body through ILT 0x00003B5C, which identifies
// GettingBuiltBehavior.
//
// Two rounds of vftable stores: the UpdateModule base is inline, so its own
// +0x0C/+0x10 stores and its three member inits come first, then the fourth
// interface base stores +0x20, then the most-derived class overwrites all
// four slots.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeGo940C@BfmeThing940C@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001FE050@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?invokeIgnoringArgument@EmbeddedVirtualSlot2CallOwner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@GettingBuiltBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_001fe480@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva001FE470Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onDelete@GettingBuiltBehavior@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@GettingBuiltBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class GBB_DeepBase
{
public:
	GBB_DeepBase(Thing *, const ModuleData *);
	virtual ~GBB_DeepBase();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class GBB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef GBB_Iface1 BehaviorModuleInterface;
typedef class GBB_Iface2 UpdateModuleInterface;
class GBB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class GBB_UpdateModule : public GBB_DeepBase, public GBB_Iface1, public GBB_Iface2
{
public:
	GBB_UpdateModule(Thing *thing, const ModuleData *moduleData)
		: GBB_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_f18(-1), m_f1c(-1) {}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	Object *getObject(void) const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( GBB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class GBB_Iface3 { public: virtual void slot(); };

class GettingBuiltBehavior : public GBB_UpdateModule, public GBB_Iface3
{
public:
	GettingBuiltBehavior(Thing *, const ModuleData *);

private:
	int m_x24;
	unsigned int m_x28;
	unsigned int m_x2c;
	bool m_x30;
	bool m_x31;
	bool m_x32;
	bool m_x33;
	bool m_x34;
	bool m_x35;
	bool m_x36;
	unsigned int m_x38;
public:
	BFME_TABLE_SLOT( behaviorSlot31, BehaviorModuleInterface, "?m@Gen_001fe480@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?invokeIgnoringArgument@EmbeddedVirtualSlot2CallOwner@@QAEXH@Z" )
	BFME_TABLE_SLOT( moduleSlot01, GBB_DeepBase, "?bfmeGo940C@BfmeThing940C@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, GBB_DeepBase, "?name@Rva001FE470Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, GBB_DeepBase, "?bfmeSeed@Gen_001FE050@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, GBB_DeepBase, "?getModuleNameKey@GettingBuiltBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, GBB_DeepBase, "?onDelete@GettingBuiltBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@GettingBuiltBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0GettingBuiltBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
GettingBuiltBehavior::GettingBuiltBehavior(
	Thing *thing, const ModuleData *moduleData)
	: GBB_UpdateModule(thing, moduleData)
{
	m_x24 = 1;
	m_x2c = 0;
	m_x34 = false;
	m_x35 = false;
	m_x36 = false;
	m_x38 = 0;
	m_x30 = false;
	m_x28 = 0;
	m_x31 = false;
	m_x32 = false;
	m_x33 = false;
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
