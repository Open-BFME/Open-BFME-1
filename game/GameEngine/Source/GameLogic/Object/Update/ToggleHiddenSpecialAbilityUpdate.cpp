// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva002577F0True@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257800ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257850Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257810False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257820Pop4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )() throw( ... );
extern "C" void __identifier( "?eq@Rva00257880@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?check@Rva0026C260Owner@@QAEEI@Z" )() throw( ... );
extern "C" void __identifier( "??_GToggleHiddenSpecialAbilityUpdate@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0026C020Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0026C210@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@ToggleHiddenSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@SpecialAbilityUpdate@@MAEX_N0@Z" )() throw( ... );
extern "C" void __identifier( "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAllows@Gen_0026c0d0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?process@BfmeThing3E0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00257860Dword@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0026C320Owner@@QAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?maybeApply@ToggleHiddenSpecialAbilityUpdate@@QAEXPAXPAVBfmeZeroFloatArg@@@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0026C430Owner@@QAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0026c060@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva0026c070@@YGEH@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

private:
	unsigned char m_data[8];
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
	virtual void behaviorModuleSlot21() = 0;
	virtual void behaviorModuleSlot22() = 0;
	virtual void behaviorModuleSlot23() = 0;
	virtual void behaviorModuleSlot24() = 0;
	virtual void behaviorModuleSlot25() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned char m_data[12];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;

private:
	unsigned char m_data[196];
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
	virtual void moduleInterfaceSlot02() = 0;
	virtual void moduleInterfaceSlot03() = 0;
	virtual void moduleInterfaceSlot04() = 0;
	virtual void moduleInterfaceSlot05() = 0;
	virtual void moduleInterfaceSlot06() = 0;
	virtual void moduleInterfaceSlot07() = 0;
	virtual void moduleInterfaceSlot08() = 0;
};

class SpecialAbilityUpdate : public BehaviorModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public ModuleInterface
{
public:
	SpecialAbilityUpdate( Thing *thing, const ModuleData *moduleData );
	virtual ~SpecialAbilityUpdate();
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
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
};

class ToggleHiddenSpecialAbilityUpdate : public SpecialAbilityUpdate
{
public:
	ToggleHiddenSpecialAbilityUpdate( Thing *, const ModuleData * );

protected:
	virtual ~ToggleHiddenSpecialAbilityUpdate();

private:
	unsigned int m_hidden;
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GToggleHiddenSpecialAbilityUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva0026C020Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSeed@Gen_0026C210@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getModuleNameKey@ToggleHiddenSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?onExit@SpecialAbilityUpdate@@MAEX_N0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot12, BehaviorModule, "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot13, BehaviorModule, "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot14, BehaviorModule, "?bfmeAllows@Gen_0026c0d0@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot15, BehaviorModule, "?process@BfmeThing3E0@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot16, BehaviorModule, "?clear@Rva00257860Dword@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot17, BehaviorModule, "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot18, BehaviorModule, "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot19, BehaviorModule, "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot20, BehaviorModule, "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot21, BehaviorModule, "?apply@Rva0026C320Owner@@QAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot22, BehaviorModule, "?maybeApply@ToggleHiddenSpecialAbilityUpdate@@QAEXPAXPAVBfmeZeroFloatArg@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot23, BehaviorModule, "?apply@Rva0026C430Owner@@QAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot24, BehaviorModule, "?m@Gen_0026c060@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot25, BehaviorModule, "?rva0026c070@@YGEH@Z" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?get@Rva002577F0True@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?get@Rva00257800ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?Rva00257850Zero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?get@Rva00257810False@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?Rva00257820Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot06, ModuleInterface, "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot07, ModuleInterface, "?eq@Rva00257880@@QBE_NH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot08, ModuleInterface, "?check@Rva0026C260Owner@@QAEEI@Z" )
};

ToggleHiddenSpecialAbilityUpdate::ToggleHiddenSpecialAbilityUpdate(
	Thing *thing, const ModuleData *moduleData )
	: SpecialAbilityUpdate( thing, moduleData ),
	  m_hidden( 0 )
{
}

ToggleHiddenSpecialAbilityUpdate::~ToggleHiddenSpecialAbilityUpdate()
{
}
