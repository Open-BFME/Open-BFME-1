// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ModuleFactory's create proc 0x0011E0B0 allocates 0x30 and
// reaches this body, which identifies AudioLoopUpgrade.
//
// Four vftable slots: the UpdateModule base is inline (+0x0C/+0x10 and the
// three member inits), the UpgradeMux base at +0x20 is a real call to the
// independently matched constructor ILT 0x0003D24E, and the interface base at
// +0x28 is inline. The most-derived class then overwrites all four.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?Rva002D3630Seed@@YGPAHPAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1022F@BfmeF1022@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D35A0@@QAEXPAVBfmeSeedTarget_NT@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?field@Rva002D3170Part@@QAEPAVRva002D3170Field@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@AudioLoopUpgrade@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_002d31b0@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva002D3130Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"

class ALU_DeepBase
{
public:
	ALU_DeepBase(Thing *, const ModuleData *);
	virtual ~ALU_DeepBase();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class ALU_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef ALU_Iface1 BehaviorModuleInterface;
typedef class ALU_Iface2 UpdateModuleInterface;
class ALU_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ALU_UpdateModule : public ALU_DeepBase, public ALU_Iface1, public ALU_Iface2
{
public:
	ALU_UpdateModule(Thing *thing, const ModuleData *moduleData)
		: ALU_DeepBase(thing, moduleData), m_nextCallFrameAndPhase(0), m_f18(-1), m_f1c(-1) {}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	Object *getObject(void) const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( ALU_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

class ALU_UpgradeMux
{
public:
	ALU_UpgradeMux();
	virtual void slot();

private:
	bool m_upgradeExecuted;
};

class ALU_Iface4 { public: virtual void slot(); };

class AudioLoopUpgrade : public ALU_UpdateModule,
	public ALU_UpgradeMux,
	public ALU_Iface4
{
public:
	AudioLoopUpgrade(Thing *, const ModuleData *);

private:
	int m_x2c;
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?field@Rva002D3170Part@@QAEPAVRva002D3170Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot01, ALU_DeepBase, "?loadPostProcess@Gen_002d31b0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ALU_DeepBase, "?name@Rva002D3130Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ALU_DeepBase, "?bfmeSeed@Gen_002D35A0@@QAEXPAVBfmeSeedTarget_NT@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ALU_DeepBase, "?getModuleNameKey@AudioLoopUpgrade@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?bfmeGo1022F@BfmeF1022@@QAEHXZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?Rva002D3630Seed@@YGPAHPAH@Z" )
};

// ??0AudioLoopUpgrade@@QAE@PAVThing@@PBVModuleData@@@Z
AudioLoopUpgrade::AudioLoopUpgrade(Thing *thing, const ModuleData *moduleData)
	: ALU_UpdateModule(thing, moduleData), ALU_UpgradeMux()
{
	m_x2c = 1;
	setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
