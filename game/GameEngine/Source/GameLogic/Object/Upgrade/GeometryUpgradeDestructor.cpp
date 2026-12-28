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
};

class GeometryUpgradeModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
};

class GeometryUpgradeBase : public GeometryUpgradeBehaviorModule,
	public GeometryUpgradeMux,
	public GeometryUpgradeModuleInterface
{
public:
	virtual ~GeometryUpgradeBase() {}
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
