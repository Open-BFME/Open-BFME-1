// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: RunOffMapBehavior module ctor.
// Base call then interim dual iface vtbls at +0xC/+0x10, then three
// most-derived vtbls at +0/+0xC/+0x10.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GRunOffMapBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBJ@BfmeThingBJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@RunOffMapBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002051C0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002050b0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002050c0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
// The base is retail's ObjectModule, whose constructor is the shared
// ObjectModule constructor at 0x00113C60 (a matched body in
// game/GameEngine/Source/Common/Thing/ObjectModuleConstructor.cpp) reached
// through ILT 0x000170E4, the exact rel32 target of this body.  Naming the
// base for the constructor it calls is what makes the call resolve; an
// invented intermediate class left the reference dangling.  Its 0x0C size
// (vptr plus Module::m_moduleData and ObjectModule::m_object) is what puts the
// dual iface subobjects at +0x0C and +0x10.  Retail's own vtable slots hold ILT
// thunks, so no slot name can link and the anchors are left pure: that emits
// no reference and changes no body byte.
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);

private:
	virtual void moduleSlot00() = 0;

	unsigned char m_data[8];
public:
	BFME_OBJECT_MODULE_SLOTS
};

///< RunOffMapBehavior's first base. Retail records the table this constructor
///< installs as ??_7RunOffMapBehavior@@6BRunOffMapBehaviorBase@@@ (0x010A5F8C),
///< so the base is spelled RunOffMapBehaviorBase; its own constructor is inline
///< in the shipped header and forwards to the ObjectModule constructor this
///< body really calls. Spelling the base ObjectModule emitted the retired
///< ??_7RunOffMapBehavior@@6BObjectModule@@@ at that same table.
class RunOffMapBehaviorBase : public ObjectModule
{
public:
	RunOffMapBehaviorBase(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData) {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class RunOffMapBehaviorIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef RunOffMapBehaviorIface1 BehaviorModuleInterface;

class RunOffMapBehaviorIface2
{
public:
	virtual void runOffMapIface2Anchor() = 0;
};

class RunOffMapBehavior : public RunOffMapBehaviorBase,
	public RunOffMapBehaviorIface1,
	public RunOffMapBehaviorIface2
{
public:
	RunOffMapBehavior(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot34, BehaviorModuleInterface, "?m@Gen_002050c0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot37, BehaviorModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( behaviorSlot40, BehaviorModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )
	BFME_TABLE_SLOT( moduleSlot00, ObjectModule, "??_GRunOffMapBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_002050b0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva002051C0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@RunOffMapBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?bfmeGoBJ@BfmeThingBJ@@QAEXXZ" )
};

// ??0RunOffMapBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
RunOffMapBehavior::RunOffMapBehavior(Thing *thing, const ModuleData *moduleData)
	: RunOffMapBehaviorBase(thing, moduleData)
{
}
