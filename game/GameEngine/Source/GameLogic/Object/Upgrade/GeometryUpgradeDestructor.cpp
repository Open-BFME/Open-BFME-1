// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/ini_noinline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport

// BFME's GeometryUpgrade has the four-base UpgradeModule layout independently
// proven by its exact constructor at 0x002D5790.  The most-derived class is
// novtable: retail destroys its AsciiString first, then the inline module bases
// restore their vtables before ObjectModule's out-of-line destructor runs.

#include "PreRTS.h"
#include "Common/AsciiString.h"

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_002D5740@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva001F8A50@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@GeometryUpgrade@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002d5830@@QAEIXZ")() throw(...);

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?slot0@Rva001F8380@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?slot1@Rva001F8390@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002D9AA0@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9ab0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001f8370@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001EE7C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )() throw( ... );
extern "C" void __identifier( "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001F8910ChainedByte@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9b20@@QAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual ~ObjectModule();

private:
	void *m_moduleData;
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

class GeometryUpgradeBehaviorInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef GeometryUpgradeBehaviorInterface BehaviorModuleInterface;

class GeometryUpgradeBehaviorModule : public ObjectModule,
	public GeometryUpgradeBehaviorInterface
{
public:
	virtual ~GeometryUpgradeBehaviorModule() {}
	BFME_BEHAVIOR_MODULE_SLOTS
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class GeometryUpgradeMux
{
public:
	virtual void upgradeMuxAnchor() = 0;

private:
	bool m_upgradeExecuted;
public:
	BFME_TABLE_BASE
	virtual void geometryUpgradeMuxSlot01() = 0;
	virtual void geometryUpgradeMuxSlot02() = 0;
	virtual void geometryUpgradeMuxSlot03() = 0;
	virtual void geometryUpgradeMuxSlot04() = 0;
	virtual void geometryUpgradeMuxSlot05() = 0;
	virtual void geometryUpgradeMuxSlot06() = 0;
	virtual void geometryUpgradeMuxSlot07() = 0;
	virtual void geometryUpgradeMuxSlot08() = 0;
	virtual void geometryUpgradeMuxSlot09() = 0;
	virtual void geometryUpgradeMuxSlot10() = 0;
	virtual void geometryUpgradeMuxSlot11() = 0;
	virtual void geometryUpgradeMuxSlot12() = 0;
	virtual void geometryUpgradeMuxSlot13() = 0;
	virtual void geometryUpgradeMuxSlot14() = 0;
	virtual void geometryUpgradeMuxSlot15() = 0;
};

class GeometryUpgradeModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void geometryUpgradeModuleInterfaceSlot01() = 0;
	virtual void geometryUpgradeModuleInterfaceSlot02() = 0;
};

class GeometryUpgradeBase : public GeometryUpgradeBehaviorModule,
	public GeometryUpgradeMux,
	public GeometryUpgradeModuleInterface
{
public:
	virtual ~GeometryUpgradeBase() {}
public:
	BFME_TABLE_SLOT( upgradeMuxAnchor, GeometryUpgradeMux, "?m@Gen_002d9ab0@@QAEDXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot01, GeometryUpgradeMux, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot02, GeometryUpgradeMux, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot03, GeometryUpgradeMux, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot04, GeometryUpgradeMux, "?m@Gen_001f8370@@QAE_NXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot05, GeometryUpgradeMux, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot06, GeometryUpgradeMux, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot08, GeometryUpgradeMux, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot10, GeometryUpgradeMux, "?getUpgradeActivationMasks@FireWeaponWhenDeadBehavior@@MBEXAAV?$BitFlags@$0IA@@@0@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot11, GeometryUpgradeMux, "?performUpgradeFX@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot12, GeometryUpgradeMux, "?get@Rva001F8910ChainedByte@@QBEEXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot13, GeometryUpgradeMux, "?processUpgradeRemoval@FireWeaponWhenDeadBehavior@@MAEXXZ" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot14, GeometryUpgradeMux, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( geometryUpgradeMuxSlot15, GeometryUpgradeMux, "?m@Gen_002d9b20@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, GeometryUpgradeModuleInterface, "?slot0@Rva001F8380@@QAEXI@Z" )
	BFME_TABLE_SLOT( geometryUpgradeModuleInterfaceSlot01, GeometryUpgradeModuleInterface, "?slot1@Rva001F8390@@QAEXI@Z" )
	BFME_TABLE_SLOT( geometryUpgradeModuleInterfaceSlot02, GeometryUpgradeModuleInterface, "?invoke@Rva002D9AA0@@QAEXHHH@Z" )
};

class __declspec(novtable) GeometryUpgrade : public GeometryUpgradeBase
{
public:
	virtual ~GeometryUpgrade();

private:
	AsciiString m_upgradeName;
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?get@Rva001F8A50@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_002d5830@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002D5740@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@GeometryUpgrade@@UBE?AW4NameKeyType@@XZ" )
};

// ??1GeometryUpgrade@@UAE@XZ
GeometryUpgrade::~GeometryUpgrade()
{
}
