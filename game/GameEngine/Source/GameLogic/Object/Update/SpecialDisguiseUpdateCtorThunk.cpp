// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SpecialDisguiseUpdate module ctor.
//
// Five vtbls at +0/+0xC/+0x10/+0x20/+0xE8. Only the one at +0xE8 is written
// twice, so that interface base alone is non-novtable, and the two members it
// zeroes at +0xEC/+0xF0 land between the two writes -- base-subobject
// initialisers, which is why the derived body is empty.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00267640@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00267670Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBX@BfmeSubBX@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00267660False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva002577F0True@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257800ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257850Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257810False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257820Pop4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )() throw( ... );
extern "C" void __identifier( "?eq@Rva00257880@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckXR@BfmeOwnerXR@@QAE_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "??_GSpecialDisguiseUpdate@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00267630Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSaveAT@BfmeHostAT@@QAEXPAVBfmeAgentAT@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@SpecialDisguiseUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCRB@BfmeThingCRB@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAllows@Gen_00267680@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?triggerAbilityEffect@SpecialDisguiseUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00257860Dword@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@Rva00267930Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleSlot01() = 0;
	virtual void behaviorModuleSlot02() = 0;
	virtual void behaviorModuleSlot03() = 0;
	virtual void behaviorModuleSlot04() = 0;
	virtual void behaviorModuleSlot05() = 0;
	virtual void behaviorModuleSlot06() = 0;
	virtual void behaviorModuleSlot07() = 0;
	virtual void behaviorModuleSlot08() = 0;
	virtual void behaviorModuleSlot09() = 0;
	virtual void behaviorModuleSlot10() = 0;
	virtual void behaviorModuleSlot11() = 0;
	virtual void behaviorModuleSlot12() = 0;
	virtual void behaviorModuleSlot13() = 0;
	virtual void behaviorModuleSlot14() = 0;
	virtual void behaviorModuleSlot15() = 0;
	virtual void behaviorModuleSlot16() = 0;
	virtual void behaviorModuleSlot17() = 0;
	virtual void behaviorModuleSlot18() = 0;
	virtual void behaviorModuleSlot19() = 0;
	virtual void behaviorModuleSlot20() = 0;
};

class __declspec(novtable) SpecialDisguiseUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SpecialDisguiseUpdateIface1 BehaviorModuleInterface;

typedef class SpecialDisguiseUpdateIface2 UpdateModuleInterface;
class __declspec(novtable) SpecialDisguiseUpdateIface2
{
public:
	virtual void updateSlot00() = 0;

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class __declspec(novtable) SpecialDisguiseUpdateIface3
{
public:
	virtual void specialDisguiseIface3Anchor() = 0;

	unsigned char m_unreconstructed_24[0xC4];	///< retail this+0x24 .. +0xE8
public:
	BFME_TABLE_BASE
	virtual void specialDisguiseUpdateIface3Slot01() = 0;
	virtual void specialDisguiseUpdateIface3Slot02() = 0;
	virtual void specialDisguiseUpdateIface3Slot03() = 0;
	virtual void specialDisguiseUpdateIface3Slot04() = 0;
	virtual void specialDisguiseUpdateIface3Slot05() = 0;
	virtual void specialDisguiseUpdateIface3Slot06() = 0;
	virtual void specialDisguiseUpdateIface3Slot07() = 0;
	virtual void specialDisguiseUpdateIface3Slot08() = 0;
};

class SpecialDisguiseUpdateIface4
{
public:
	SpecialDisguiseUpdateIface4() : m_ec(0), m_f0(false) {}
	virtual void specialDisguiseIface4Anchor() = 0;

	unsigned int m_ec;							///< retail this+0xEC
	bool m_f0;									///< retail this+0xF0
public:
	BFME_TABLE_BASE
	virtual void specialDisguiseUpdateIface4Slot01() = 0;
	virtual void specialDisguiseUpdateIface4Slot02() = 0;
};

class SpecialDisguiseUpdateBase : public BehaviorModule
{
public:
	SpecialDisguiseUpdateBase(Thing *thing, const ModuleData *moduleData);
};

class SpecialDisguiseUpdate : public SpecialDisguiseUpdateBase,
	public SpecialDisguiseUpdateIface1,
	public SpecialDisguiseUpdateIface2,
	public SpecialDisguiseUpdateIface3,
	public SpecialDisguiseUpdateIface4
{
public:
	SpecialDisguiseUpdate(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?get@Rva00267640@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ" )
	BFME_UPDATE_MODULE_SLOT_01
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GSpecialDisguiseUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva00267630Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSaveAT@BfmeHostAT@@QAEXPAVBfmeAgentAT@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getModuleNameKey@SpecialDisguiseUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?bfmeGoCRB@BfmeThingCRB@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot12, BehaviorModule, "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot13, BehaviorModule, "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot14, BehaviorModule, "?bfmeAllows@Gen_00267680@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot15, BehaviorModule, "?triggerAbilityEffect@SpecialDisguiseUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot16, BehaviorModule, "?clear@Rva00257860Dword@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot17, BehaviorModule, "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot18, BehaviorModule, "?update@Rva00267930Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot19, BehaviorModule, "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot20, BehaviorModule, "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( specialDisguiseIface3Anchor, SpecialDisguiseUpdateIface3, "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot01, SpecialDisguiseUpdateIface3, "?get@Rva002577F0True@@SA_NXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot02, SpecialDisguiseUpdateIface3, "?get@Rva00257800ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot03, SpecialDisguiseUpdateIface3, "?Rva00257850Zero@@YAHXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot04, SpecialDisguiseUpdateIface3, "?get@Rva00257810False@@SA_NXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot05, SpecialDisguiseUpdateIface3, "?Rva00257820Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot06, SpecialDisguiseUpdateIface3, "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot07, SpecialDisguiseUpdateIface3, "?eq@Rva00257880@@QBE_NH@Z" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface3Slot08, SpecialDisguiseUpdateIface3, "?bfmeCheckXR@BfmeOwnerXR@@QAE_NPAX@Z" )
public:
	BFME_TABLE_SLOT( specialDisguiseIface4Anchor, SpecialDisguiseUpdateIface4, "?Rva00267670Noop@@YAXXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface4Slot01, SpecialDisguiseUpdateIface4, "?bfmeGoBX@BfmeSubBX@@QAEXXZ" )
	BFME_TABLE_SLOT( specialDisguiseUpdateIface4Slot02, SpecialDisguiseUpdateIface4, "?get@Rva00267660False@@SA_NXZ" )
};

// ??0SpecialDisguiseUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SpecialDisguiseUpdate::SpecialDisguiseUpdate(Thing *thing, const ModuleData *moduleData)
	: SpecialDisguiseUpdateBase(thing, moduleData)
{
}
