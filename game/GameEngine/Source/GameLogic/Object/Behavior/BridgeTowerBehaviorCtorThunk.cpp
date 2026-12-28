// cl: /DNDEBUG /MD /EHsc
// readable body of ??0BridgeTowerBehavior@@: game/GameEngine/Source/GameLogic/Object/Behavior/BridgeTowerBehavior.cpp

// Open-BFME5: BridgeTowerBehavior module ctor.
//
// Four interface bases, none novtable, so retail writes each interface vtbl
// twice: once at +0xC/+0x10/+0x14/+0x18 as the subobjects are constructed, then
// again with the most-derived set including +0.
//
// The two zeroed words at +0x1C/+0x20 land between those two groups, which is
// where base-subobject member initialisers run -- before the most-derived vtbl
// writes. They therefore belong to the last interface base, not to the body.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GBridgeTowerBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_001F61B0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva001F60B0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva001F60D0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@BridgeTowerBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva001F6080Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onDamage@BridgeTowerBehavior@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?onHealing@BridgeTowerBehavior@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?slot2@Rva001F5FE0@@QAEXIII@Z" )() throw( ... );
extern "C" void __identifier( "?setBridge@BridgeTowerBehavior@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva001F5FC0@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?setHandleToKill@AudioEventRTS@@QAEXI@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void moduleSlot00() = 0;

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
	BFME_MODULE_SLOTS
};

class BridgeTowerBehaviorIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef BridgeTowerBehaviorIface1 BehaviorModuleInterface;

class BridgeTowerBehaviorIface2
{
public:
	virtual void bridgeTowerIface2Anchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void bridgeTowerBehaviorIface2Slot01() = 0;
	virtual void bridgeTowerBehaviorIface2Slot02() = 0;
};

class BridgeTowerBehaviorIface3
{
public:
	virtual void bridgeTowerIface3Anchor();
};

class BridgeTowerBehaviorIface4
{
public:
	BridgeTowerBehaviorIface4() : m_1c(0), m_20(0) {}
	virtual void bridgeTowerIface4Anchor() = 0;

	unsigned int m_1c;							///< retail this+0x1C
	unsigned int m_20;							///< retail this+0x20
public:
	BFME_TABLE_BASE
	virtual void bridgeTowerBehaviorIface4Slot01() = 0;
	virtual void bridgeTowerBehaviorIface4Slot02() = 0;
};

class BridgeTowerBehaviorBase : public BehaviorModule
{
public:
	BridgeTowerBehaviorBase(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( BehaviorModule )
};

class BridgeTowerBehavior : public BridgeTowerBehaviorBase,
	public BridgeTowerBehaviorIface1,
	public BridgeTowerBehaviorIface2,
	public BridgeTowerBehaviorIface3,
	public BridgeTowerBehaviorIface4
{
public:
	BridgeTowerBehavior(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?get@Rva001F60B0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?get@Rva001F60D0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot12, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GBridgeTowerBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva001F6080Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_001F61B0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getClassMemoryPool@BridgeTowerBehavior@@CAPAVMemoryPool@@XZ" )
public:
	BFME_TABLE_SLOT( bridgeTowerIface2Anchor, BridgeTowerBehaviorIface2, "?setBridge@BridgeTowerBehavior@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( bridgeTowerBehaviorIface2Slot01, BridgeTowerBehaviorIface2, "?get@Rva001F5FC0@@QBEIXZ" )
	BFME_TABLE_SLOT( bridgeTowerBehaviorIface2Slot02, BridgeTowerBehaviorIface2, "?setHandleToKill@AudioEventRTS@@QAEXI@Z" )
public:
	BFME_TABLE_SLOT( bridgeTowerIface4Anchor, BridgeTowerBehaviorIface4, "?onDamage@BridgeTowerBehavior@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( bridgeTowerBehaviorIface4Slot01, BridgeTowerBehaviorIface4, "?onHealing@BridgeTowerBehavior@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( bridgeTowerBehaviorIface4Slot02, BridgeTowerBehaviorIface4, "?slot2@Rva001F5FE0@@QAEXIII@Z" )
};

// ??0BridgeTowerBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
BridgeTowerBehavior::BridgeTowerBehavior(Thing *thing, const ModuleData *moduleData)
	: BridgeTowerBehaviorBase(thing, moduleData)
{
}
