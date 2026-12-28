// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: HordeAIUpdate module ctor.
//
// Same base and layout as AnimalAIUpdate (base ctor ILT 0x000292A3, six vtbls
// with only +0x340 written twice), but this one initialises no members at all:
// the whole body is the wake call, so the interface base at +0x340 needs no
// field split.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva002C41E0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../../Include/GameLogic/Module/UpdateSleepTime.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();
	virtual ~BehaviorModule();

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
};

class __declspec(novtable) HordeAIUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef HordeAIUpdateIface1 BehaviorModuleInterface;

class __declspec(novtable) HordeAIUpdateIface2
{
public:
	virtual void hordeAIIface2Anchor();

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
};

class __declspec(novtable) HordeAIUpdateIface3
{
public:
	virtual void hordeAIIface3Anchor();
};

class __declspec(novtable) HordeAIUpdateIface4
{
public:
	virtual void hordeAIIface4Anchor();

	unsigned char m_unreconstructed_28[0x318];	///< retail this+0x28 .. +0x340
};

class HordeAIUpdateIface5
{
public:
	virtual void hordeAIIface5Anchor();
};

class HordeAIUpdateBase : public BehaviorModule
{
public:
	HordeAIUpdateBase(Thing *thing, const ModuleData *moduleData);

protected:
	void setWakeFrame(Object *obj, UpdateSleepTime when);
};

class HordeAIUpdate : public HordeAIUpdateBase,
	public HordeAIUpdateIface1,
	public HordeAIUpdateIface2,
	public HordeAIUpdateIface3,
	public HordeAIUpdateIface4,
	public HordeAIUpdateIface5
{
public:
	HordeAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	Object *getObject(void) const { return m_object; }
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

// ??0HordeAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
HordeAIUpdate::HordeAIUpdate(Thing *thing, const ModuleData *moduleData)
	: HordeAIUpdateBase(thing, moduleData)
{
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
