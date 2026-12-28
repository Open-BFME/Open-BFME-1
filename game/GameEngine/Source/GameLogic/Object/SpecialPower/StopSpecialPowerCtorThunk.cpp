// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: StopSpecialPower module ctor.
// SpecialPowerModule MI + zero at +0x2c.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("??_GSpecialPowerModule@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GStopSpecialPower@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00268060@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@SpecialPowerModule@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@StopSpecialPower@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0026B570Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@SpecialPowerModule@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00269060Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva0026B390Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?eq@Rva002687D0@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCK@BfmeSubCK@@QAEEXZ" )() throw( ... );
extern "C" void __identifier( "?getPercentReady@SpecialPowerModule@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?isPositive@Rva002582B@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getReadyFrame@Rva00268E90Owner@@UBEIXZ" )() throw( ... );
extern "C" void __identifier( "?getPowerName@SpecialPowerModule@@UBE?AVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?getSpecialPowerTemplate@SpecialPowerModule@@UBEPBVSpecialPowerTemplate@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRequiredScience@SpecialPowerModule@@UBE?AW4ScienceType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onSpecialPowerCreation@SpecialPowerModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?pauseCountdown@SpecialPowerModule@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPower@StopSpecialPower@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtObject@SpecialPowerModule@@UAEXPAVObject@@I@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtLocation@SpecialPowerModule@@UAEXPBVCoord3D@@I@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtMultipleLocations@SpecialPowerModule@@UAEXPBVCoord3D@@HI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0026A190@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?startPowerRecharge@SpecialPowerModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00268780BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00268790BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002687A0BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002687B0BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva002582E0ByteClear@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskLF@BfmeThingLF@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00267FE0ByteClear@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002582D0Dword@@QBEIXZ" )() throw( ... );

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerModule.h
class SpecialPowerModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SpecialPowerModuleInterface BehaviorModuleInterface;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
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
	virtual void moduleInterfaceSlot09() = 0;
	virtual void moduleInterfaceSlot10() = 0;
	virtual void moduleInterfaceSlot11() = 0;
	virtual void moduleInterfaceSlot12() = 0;
	virtual void moduleInterfaceSlot13() = 0;
	virtual void moduleInterfaceSlot14() = 0;
	virtual void moduleInterfaceSlot15() = 0;
	virtual void moduleInterfaceSlot16() = 0;
	virtual void moduleInterfaceSlot17() = 0;
	virtual void moduleInterfaceSlot18() = 0;
	virtual void moduleInterfaceSlot19() = 0;
	virtual void moduleInterfaceSlot20() = 0;
	virtual void moduleInterfaceSlot21() = 0;
	virtual void moduleInterfaceSlot22() = 0;
	virtual void moduleInterfaceSlot23() = 0;
	virtual void moduleInterfaceSlot24() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerModule.h
class SpecialPowerModule : public BehaviorModule,
	public SpecialPowerModuleInterface,
	public ModuleInterface
{
public:
	SpecialPowerModule( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~SpecialPowerModule();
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
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GSpecialPowerModule@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, BehaviorModule, "?loadPostProcess@SpecialPowerModule@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva00269060Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_00268060@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@SpecialPowerModule@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
};

class StopSpecialPower : public SpecialPowerModule
{
public:
	StopSpecialPower( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~StopSpecialPower();

private:
	unsigned char m_pad14[0x18];
	unsigned int m_2c;
public:
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GStopSpecialPower@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva0026B390Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva0026B570Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@StopSpecialPower@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?eq@Rva002687D0@@QBE_NH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?bfmeGoCK@BfmeSubCK@@QAEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?getPercentReady@SpecialPowerModule@@UBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?isPositive@Rva002582B@@QBE_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?getReadyFrame@Rva00268E90Owner@@UBEIXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?getPowerName@SpecialPowerModule@@UBE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot06, ModuleInterface, "?getSpecialPowerTemplate@SpecialPowerModule@@UBEPBVSpecialPowerTemplate@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot07, ModuleInterface, "?getRequiredScience@SpecialPowerModule@@UBE?AW4ScienceType@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot08, ModuleInterface, "?onSpecialPowerCreation@SpecialPowerModule@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot09, ModuleInterface, "?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot10, ModuleInterface, "?pauseCountdown@SpecialPowerModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot11, ModuleInterface, "?doSpecialPower@StopSpecialPower@@UAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot12, ModuleInterface, "?doSpecialPowerAtObject@SpecialPowerModule@@UAEXPAVObject@@I@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot13, ModuleInterface, "?doSpecialPowerAtLocation@SpecialPowerModule@@UAEXPBVCoord3D@@I@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot14, ModuleInterface, "?doSpecialPowerAtMultipleLocations@SpecialPowerModule@@UAEXPBVCoord3D@@HI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot15, ModuleInterface, "?invoke@Rva0026A190@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot16, ModuleInterface, "?startPowerRecharge@SpecialPowerModule@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot17, ModuleInterface, "?get@Rva00268780BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot18, ModuleInterface, "?get@Rva00268790BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot19, ModuleInterface, "?get@Rva002687A0BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot20, ModuleInterface, "?get@Rva002687B0BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot21, ModuleInterface, "?clear@Rva002582E0ByteClear@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot22, ModuleInterface, "?bfmeAskLF@BfmeThingLF@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot23, ModuleInterface, "?clear@Rva00267FE0ByteClear@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot24, ModuleInterface, "?get@Rva002582D0Dword@@QBEIXZ" )
};

// ??0StopSpecialPower@@QAE@PAVThing@@PBVModuleData@@@Z
StopSpecialPower::StopSpecialPower( Thing *thing, const ModuleData *moduleData )
	: SpecialPowerModule( thing, moduleData )
{
	m_2c = 0;
}

StopSpecialPower::~StopSpecialPower()
{
}
