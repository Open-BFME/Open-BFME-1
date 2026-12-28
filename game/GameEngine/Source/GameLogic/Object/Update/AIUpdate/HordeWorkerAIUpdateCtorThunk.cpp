// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: HordeWorkerAIUpdate module ctor. ModuleFactory's create proc
// 0x0011A720 allocates 0x354 and reaches this body.
//
// Same six-vtable layout as HordeAIUpdate but the base ctor is ILT 0x000254A0
// and +0x340 is written once, so the interface base there is novtable and the
// four fields above it belong to the most-derived class.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva002C41E0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

enum UpdateSleepTime
{
	UPDATE_SLEEP_FIVE = 5
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();
	virtual ~BehaviorModule();

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
};

class __declspec(novtable) HWAI_Iface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef HWAI_Iface1 BehaviorModuleInterface;

class __declspec(novtable) HWAI_Iface2
{
public:
	virtual void hordeWorkerAIIface2Anchor();

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
};

class __declspec(novtable) HWAI_Iface3
{
public:
	virtual void hordeWorkerAIIface3Anchor();
};

class __declspec(novtable) HWAI_Iface4
{
public:
	virtual void hordeWorkerAIIface4Anchor();

	unsigned char m_unreconstructed_28[0x318];	///< retail this+0x28 .. +0x340
};

class __declspec(novtable) HWAI_Iface5
{
public:
	virtual void hordeWorkerAIIface5Anchor();
};

class HordeWorkerAIUpdateBase : public BehaviorModule
{
public:
	HordeWorkerAIUpdateBase(Thing *thing, const ModuleData *moduleData);

protected:
	void setWakeFrame(Object *obj, UpdateSleepTime when);
};

class HordeWorkerAIUpdate : public HordeWorkerAIUpdateBase,
	public HWAI_Iface1,
	public HWAI_Iface2,
	public HWAI_Iface3,
	public HWAI_Iface4,
	public HWAI_Iface5
{
public:
	HordeWorkerAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	Object *getObject(void) const { return m_object; }

private:
	unsigned int m_344;
	unsigned int m_348;
	unsigned int m_34c;
	bool m_350;
public:
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_0027f1f0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?get@Rva0027F1E0Owner@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?get@Rva002C41E0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
};

// ??0HordeWorkerAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
HordeWorkerAIUpdate::HordeWorkerAIUpdate(Thing *thing, const ModuleData *moduleData)
	: HordeWorkerAIUpdateBase(thing, moduleData)
{
	m_344 = 0;
	m_348 = 0;
	m_34c = 0;
	m_350 = false;
	setWakeFrame(getObject(), UPDATE_SLEEP_FIVE);
}
