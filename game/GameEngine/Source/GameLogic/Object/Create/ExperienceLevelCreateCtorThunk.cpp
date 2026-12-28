// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: ExperienceLevelCreate module ctor.
// Out-of-line base MI, then three most-derived vtbls at +0/+0xC/+0x10.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GCreateModule@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GExperienceLevelCreate@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_0024F500@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@ExperienceLevelCreate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0024F760Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0024f4b0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0024f5a0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?name@Rva0024F4A0Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?b_0024f5b0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0024F810Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?shouldDoOnBuildComplete@CreateModule@@UBE_NXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

class ExperienceLevelCreateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef ExperienceLevelCreateIface1 BehaviorModuleInterface;

class ExperienceLevelCreateIface2
{
public:
	virtual void experienceLevelCreateIface2Anchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void experienceLevelCreateIface2Slot01() = 0;
	virtual void experienceLevelCreateIface2Slot02() = 0;
};

// The base this constructor initialises is reached through ILT 0x00026CAB,
// whose jump lands on rva 0x0024F450: the 64-byte matched
// CreateModule(Thing *, ModuleData const *) -- the same base ctor
// LockWeaponCreate reaches through the same stub
// (game/GameEngine/Source/GameLogic/Object/Create/LockWeaponCreate.cpp).
// Only its ctor signature is known here; the members this body never touches
// are left to the class's own TU, so no retail header is redeclared.
class CreateModule : public BehaviorModule,
	public ExperienceLevelCreateIface1,
	public ExperienceLevelCreateIface2
{
public:
	CreateModule(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?m@Gen_0024f4b0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( BehaviorModule )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GCreateModule@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva0024F4A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_0024F500@@QAEXPAVBfmeSeedTarget@@@Z" )
};

class ExperienceLevelCreate : public CreateModule
{
public:
	ExperienceLevelCreate(Thing *thing, const ModuleData *moduleData);
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GExperienceLevelCreate@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?m@Gen_0024f5a0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva0024F760Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@ExperienceLevelCreate@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( experienceLevelCreateIface2Anchor, ExperienceLevelCreateIface2, "?b_0024f5b0@@YAXXZ" )
	BFME_TABLE_SLOT( experienceLevelCreateIface2Slot01, ExperienceLevelCreateIface2, "?apply@Rva0024F810Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( experienceLevelCreateIface2Slot02, ExperienceLevelCreateIface2, "?shouldDoOnBuildComplete@CreateModule@@UBE_NXZ" )
};

// ??0ExperienceLevelCreate@@QAE@PAVThing@@PBVModuleData@@@Z
ExperienceLevelCreate::ExperienceLevelCreate(Thing *thing, const ModuleData *moduleData)
	: CreateModule(thing, moduleData)
{
}