// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: HeroDie module ctor.
// Base call then interim dual iface vtbls at +0xC/+0x10, then three
// most-derived vtbls at +0/+0xC/+0x10.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GHeroDie@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@HeroDie@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002557C0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002556c0@@QAEIXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
// The base is retail's HeroDieBase, whose constructor is the shared
// ObjectModule constructor at 0x00113C60 (a matched body in
// game/GameEngine/Source/Common/Thing/ObjectModuleConstructor.cpp) reached
// through ILT 0x000170E4, the exact rel32 target of this body.  Spelling the
// base HeroDieBase both names the primary vftable ??_7HeroDie@@6BHeroDieBase@@@
// (the dir32-recorded owner of 0x010B312C, retiring the ??_7HeroDie@@6BObjectModule@@@
// gate debt) and, via the symbols.csv pin on ??0HeroDieBase@@QAE@..., keeps the
// call resolving to the matched constructor through its ILT.  Its 0x0C size
// (vptr plus Module::m_moduleData and ObjectModule::m_object) is what puts the
// dual iface subobjects at +0x0C and +0x10.  Retail's own vtable slots hold ILT
// thunks, so no slot name can link and the anchors are left pure: that emits
// no reference and changes no body byte.
class HeroDieBase
{
public:
	HeroDieBase(Thing *thing, const ModuleData *moduleData);

private:
	virtual void moduleSlot00() = 0;

	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

class HeroDieIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef HeroDieIface1 BehaviorModuleInterface;

class HeroDieIface2
{
public:
	virtual void heroDieIface2Anchor() = 0;
};

class HeroDie : public HeroDieBase,
	public HeroDieIface1,
	public HeroDieIface2
{
public:
	HeroDie(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( HeroDieBase )
	BFME_TABLE_SLOT( moduleSlot00, HeroDieBase, "??_GHeroDie@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, HeroDieBase, "?m@Gen_002556c0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, HeroDieBase, "?invoke@Rva002557C0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, HeroDieBase, "?getModuleNameKey@HeroDie@@UBE?AW4NameKeyType@@XZ" )
};

// ??0HeroDie@@QAE@PAVThing@@PBVModuleData@@@Z
HeroDie::HeroDie(Thing *thing, const ModuleData *moduleData)
	: HeroDieBase(thing, moduleData)
{
}
