// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeSeed@Gen_002CDC70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@MonsterDockUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@MonsterDockUpdate@@MAEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToEnter@DockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?onApproachReached@MonsterDockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTGB@BfmeThingTGB@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?rva002CDF00@Rva002CDF00Host@@QAEXPAVRva002CDF00Thing@@@Z" )() throw( ... );
extern "C" void __identifier( "?onExitReached@MonsterDockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?action@MonsterDockUpdate@@UAE_NPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva002CDAC0@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002cdad0@@QAEXD@Z" )() throw( ... );
extern "C" void __identifier( "?check@Rva002CDBF0@@QAE_NPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?setDockCrippled@DockUpdate@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002ccea0@@QAE_NXZ" )() throw( ... );

class DockUpdate
{
protected:
	virtual ~DockUpdate();

private:
	unsigned int m_objectModuleStorage[2];
public:
	BFME_MODULE_SLOTS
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

class DockUpdateInterface
{
public:
	virtual void dockAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void dockUpdateInterfaceSlot01() = 0;
	virtual void dockUpdateInterfaceSlot02() = 0;
	virtual void dockUpdateInterfaceSlot03() = 0;
	virtual void dockUpdateInterfaceSlot04() = 0;
	virtual void dockUpdateInterfaceSlot05() = 0;
	virtual void dockUpdateInterfaceSlot06() = 0;
	virtual void dockUpdateInterfaceSlot07() = 0;
	virtual void dockUpdateInterfaceSlot08() = 0;
	virtual void dockUpdateInterfaceSlot09() = 0;
	virtual void dockUpdateInterfaceSlot10() = 0;
	virtual void dockUpdateInterfaceSlot11() = 0;
	virtual void dockUpdateInterfaceSlot12() = 0;
	virtual void dockUpdateInterfaceSlot13() = 0;
	virtual void dockUpdateInterfaceSlot14() = 0;
	virtual void dockUpdateInterfaceSlot15() = 0;
	virtual void dockUpdateInterfaceSlot16() = 0;
	virtual void dockUpdateInterfaceSlot17() = 0;
	virtual void dockUpdateInterfaceSlot18() = 0;
	virtual void dockUpdateInterfaceSlot19() = 0;
};

class MonsterDockUpdate : public DockUpdate,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public DockUpdateInterface
{
protected:
	virtual ~MonsterDockUpdate();
public:
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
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
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleSlot01, DockUpdate, "?loadPostProcess@DockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, DockUpdate, "?GetSnapshotName@MonsterDockUpdate@@MAEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DockUpdate, "?bfmeSeed@Gen_002CDC70@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DockUpdate, "?getModuleNameKey@MonsterDockUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, DockUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, DockUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, DockUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, DockUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, DockUpdate, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( moduleSlot10, DockUpdate, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DockUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_UPDATE_MODULE_SLOT_01
public:
	BFME_TABLE_SLOT( dockAnchor, DockUpdateInterface, "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot01, DockUpdateInterface, "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot02, DockUpdateInterface, "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot03, DockUpdateInterface, "?isClearToEnter@DockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot04, DockUpdateInterface, "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot05, DockUpdateInterface, "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot06, DockUpdateInterface, "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot07, DockUpdateInterface, "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot08, DockUpdateInterface, "?onApproachReached@MonsterDockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot09, DockUpdateInterface, "?bfmeGoTGB@BfmeThingTGB@@QAEXH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot10, DockUpdateInterface, "?rva002CDF00@Rva002CDF00Host@@QAEXPAVRva002CDF00Thing@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot11, DockUpdateInterface, "?onExitReached@MonsterDockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot12, DockUpdateInterface, "?action@MonsterDockUpdate@@UAE_NPAVObject@@0@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot13, DockUpdateInterface, "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot14, DockUpdateInterface, "?method@Rva002CDAC0@@QBEEXZ" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot15, DockUpdateInterface, "?m@Gen_002cdad0@@QAEXD@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot16, DockUpdateInterface, "?check@Rva002CDBF0@@QAE_NPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot17, DockUpdateInterface, "?setDockCrippled@DockUpdate@@UAEX_N@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot18, DockUpdateInterface, "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot19, DockUpdateInterface, "?m@Gen_002ccea0@@QAE_NXZ" )
};

MonsterDockUpdate::~MonsterDockUpdate()
{
}
