// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva002577F0True@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257800ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257850Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257810False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257820Pop4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )() throw( ... );
extern "C" void __identifier( "?eq@Rva00257880@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckXR@BfmeOwnerXR@@QAE_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00298370Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002984F0Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@ModelConditionSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?clearAbilityBits@Rva002985D0Update@@QAEX_N0@Z" )() throw( ... );
extern "C" void __identifier( "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAllows@Gen_002983b0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?triggerAbilityEffect@ModelConditionSpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00257860Dword@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeUpdateVNI@BfmeUpdateVNI@@QAEXXZ" )() throw( ... );

class SpecialAbilityUpdate
{
public:
	virtual ~SpecialAbilityUpdate();

private:
	unsigned int m_behaviorModuleStorage[2];
public:
	BFME_TABLE_BASE
	virtual void specialAbilityUpdateSlot01() = 0;
	virtual void specialAbilityUpdateSlot02() = 0;
	virtual void specialAbilityUpdateSlot03() = 0;
	virtual void specialAbilityUpdateSlot04() = 0;
	virtual void specialAbilityUpdateSlot05() = 0;
	virtual void specialAbilityUpdateSlot06() = 0;
	virtual void specialAbilityUpdateSlot07() = 0;
	virtual void specialAbilityUpdateSlot08() = 0;
	virtual void specialAbilityUpdateSlot09() = 0;
	virtual void specialAbilityUpdateSlot10() = 0;
	virtual void specialAbilityUpdateSlot11() = 0;
	virtual void specialAbilityUpdateSlot12() = 0;
	virtual void specialAbilityUpdateSlot13() = 0;
	virtual void specialAbilityUpdateSlot14() = 0;
	virtual void specialAbilityUpdateSlot15() = 0;
	virtual void specialAbilityUpdateSlot16() = 0;
	virtual void specialAbilityUpdateSlot17() = 0;
	virtual void specialAbilityUpdateSlot18() = 0;
	virtual void specialAbilityUpdateSlot19() = 0;
	virtual void specialAbilityUpdateSlot20() = 0;
};

class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

class UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned int m_updateModuleStorage[3];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ModuleInterface
{
public:
	virtual void moduleAnchor() = 0;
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

class ModelConditionSpecialAbilityUpdate : public SpecialAbilityUpdate,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public ModuleInterface
{
protected:
	virtual ~ModelConditionSpecialAbilityUpdate();
public:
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
public:
	BFME_TABLE_SLOT( specialAbilityUpdateSlot01, SpecialAbilityUpdate, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot02, SpecialAbilityUpdate, "?name@Rva00298370Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot03, SpecialAbilityUpdate, "?invoke@Rva002984F0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot04, SpecialAbilityUpdate, "?getModuleNameKey@ModelConditionSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot05, SpecialAbilityUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot06, SpecialAbilityUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot07, SpecialAbilityUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot08, SpecialAbilityUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot09, SpecialAbilityUpdate, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot10, SpecialAbilityUpdate, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot11, SpecialAbilityUpdate, "?clearAbilityBits@Rva002985D0Update@@QAEX_N0@Z" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot12, SpecialAbilityUpdate, "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot13, SpecialAbilityUpdate, "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot14, SpecialAbilityUpdate, "?bfmeAllows@Gen_002983b0@@QAE_NXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot15, SpecialAbilityUpdate, "?triggerAbilityEffect@ModelConditionSpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot16, SpecialAbilityUpdate, "?clear@Rva00257860Dword@@QAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot17, SpecialAbilityUpdate, "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot18, SpecialAbilityUpdate, "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot19, SpecialAbilityUpdate, "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )
	BFME_TABLE_SLOT( specialAbilityUpdateSlot20, SpecialAbilityUpdate, "?bfmeUpdateVNI@BfmeUpdateVNI@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleAnchor, ModuleInterface, "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?get@Rva002577F0True@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?get@Rva00257800ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?Rva00257850Zero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?get@Rva00257810False@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?Rva00257820Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot06, ModuleInterface, "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot07, ModuleInterface, "?eq@Rva00257880@@QBE_NH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot08, ModuleInterface, "?bfmeCheckXR@BfmeOwnerXR@@QAE_NPAX@Z" )
};

ModelConditionSpecialAbilityUpdate::~ModelConditionSpecialAbilityUpdate()
{
}
