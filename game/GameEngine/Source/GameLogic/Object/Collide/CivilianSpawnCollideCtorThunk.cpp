// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: CivilianSpawnCollide module ctor.
// Base call then interim dual iface vtbls at +0xC/+0x10, then three
// most-derived vtbls at +0/+0xC/+0x10.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GCivilianSpawnCollide@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@CivilianSpawnCollide@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00217550Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002162c0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00217430@@QAEIXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGo1026F@BfmeF1026@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002161E0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002161F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00216200@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00216210@@QAE_NXZ" )() throw( ... );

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

///< CivilianSpawnCollide's first base. Retail records the table this
///< constructor installs as ??_7CivilianSpawnCollide@@6BCivilianSpawnCollideBase@@@
///< (0x010AA21C), so the base is spelled CivilianSpawnCollideBase; its own
///< constructor is inline in the shipped header and forwards to the
///< ObjectModule constructor this body really calls. Spelling the base
///< ObjectModule emitted the retired
///< ??_7CivilianSpawnCollide@@6BObjectModule@@@ at that same table.
class CivilianSpawnCollideBase : public ObjectModule
{
public:
	CivilianSpawnCollideBase(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData) {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class CivilianSpawnCollideIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef CivilianSpawnCollideIface1 BehaviorModuleInterface;

class CivilianSpawnCollideIface2
{
public:
	virtual void civilianSpawnCollideIface2Anchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void civilianSpawnCollideIface2Slot01() = 0;
	virtual void civilianSpawnCollideIface2Slot02() = 0;
	virtual void civilianSpawnCollideIface2Slot03() = 0;
	virtual void civilianSpawnCollideIface2Slot04() = 0;
	virtual void civilianSpawnCollideIface2Slot05() = 0;
};

class CivilianSpawnCollide : public CivilianSpawnCollideBase,
	public CivilianSpawnCollideIface1,
	public CivilianSpawnCollideIface2
{
public:
	CivilianSpawnCollide(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_002162c0@@QAEPADXZ" )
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
	BFME_TABLE_SLOT( moduleSlot00, ObjectModule, "??_GCivilianSpawnCollide@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_00217430@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva00217550Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@CivilianSpawnCollide@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Anchor, CivilianSpawnCollideIface2, "?bfmeGo1026F@BfmeF1026@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Slot01, CivilianSpawnCollideIface2, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Slot02, CivilianSpawnCollideIface2, "?Rva002161E0@@YA_NXZ" )
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Slot03, CivilianSpawnCollideIface2, "?Rva002161F0@@YA_NXZ" )
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Slot04, CivilianSpawnCollideIface2, "?Rva00216200@@YA_NXZ" )
	BFME_TABLE_SLOT( civilianSpawnCollideIface2Slot05, CivilianSpawnCollideIface2, "?m@Gen_00216210@@QAE_NXZ" )
};

// ??0CivilianSpawnCollide@@QAE@PAVThing@@PBVModuleData@@@Z
CivilianSpawnCollide::CivilianSpawnCollide(Thing *thing, const ModuleData *moduleData)
	: CivilianSpawnCollideBase(thing, moduleData)
{
}
