// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeGoTEC@BfmeThingTEC@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getDockUpdateInterface@RailedTransportDockUpdate@@UAEPAVDockUpdateInterface@@XZ")() throw(...);

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToEnter@RailedTransportDockUpdate@@UBE_NPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )() throw( ... );
extern "C" void __identifier( "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?onApproachReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onDockReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?onExitReached@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?action@RailedTransportDockUpdate@@UAE_NPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002cce80@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?setDockOpen@DockUpdate@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?setDockCrippled@DockUpdate@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002ccea0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isLoadingOrUnloading@RailedTransportDockUpdate@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?unloadAll@RailedTransportDockUpdate@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unloadSingleObject@RailedTransportDockUpdate@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@DockUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002CE310Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@RailedTransportDockUpdate@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@RailedTransportDockUpdate@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?getRailedTransportDockUpdateInterface@RailedTransportDockUpdate@@UAEPAVRailedTransportDockUpdateInterface@@XZ" )() throw( ... );

class DockUpdate
{
protected:
	virtual ~DockUpdate();

private:
	unsigned int m_objectModuleStorage[2];
public:
	BFME_TABLE_BASE
	virtual void dockUpdateSlot01() = 0;
	virtual void dockUpdateSlot02() = 0;
	virtual void dockUpdateSlot03() = 0;
	virtual void dockUpdateSlot04() = 0;
	virtual void dockUpdateSlot05() = 0;
	virtual void dockUpdateSlot06() = 0;
	virtual void dockUpdateSlot07() = 0;
	virtual void dockUpdateSlot08() = 0;
	virtual void dockUpdateSlot09() = 0;
	virtual void dockUpdateSlot10() = 0;
	virtual void dockUpdateSlot11() = 0;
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

private:
	unsigned int m_dockUpdateStorage[25];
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

class RailedTransportDockUpdateInterface
{
public:
	virtual void railedTransportDockAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void railedTransportDockUpdateInterfaceSlot01() = 0;
	virtual void railedTransportDockUpdateInterfaceSlot02() = 0;
};

class RailedTransportDockUpdate : public DockUpdate,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public DockUpdateInterface,
	public RailedTransportDockUpdateInterface
{
protected:
	virtual ~RailedTransportDockUpdate();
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
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?getDockUpdateInterface@RailedTransportDockUpdate@@UAEPAVDockUpdateInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?bfmeGoTEC@BfmeThingTEC@@QAEHXZ" )
	BFME_UPDATE_MODULE_SLOT_01
public:
	BFME_TABLE_SLOT( dockUpdateSlot01, DockUpdate, "?loadPostProcess@DockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot02, DockUpdate, "?name@Rva002CE310Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot03, DockUpdate, "?xfer@RailedTransportDockUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( dockUpdateSlot04, DockUpdate, "?getClassMemoryPool@RailedTransportDockUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( dockUpdateSlot05, DockUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot06, DockUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot07, DockUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot08, DockUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot09, DockUpdate, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( dockUpdateSlot10, DockUpdate, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( dockUpdateSlot11, DockUpdate, "?getRailedTransportDockUpdateInterface@RailedTransportDockUpdate@@UAEPAVRailedTransportDockUpdateInterface@@XZ" )
public:
	BFME_TABLE_SLOT( railedTransportDockAnchor, RailedTransportDockUpdateInterface, "?isLoadingOrUnloading@RailedTransportDockUpdate@@UAE_NXZ" )
	BFME_TABLE_SLOT( railedTransportDockUpdateInterfaceSlot01, RailedTransportDockUpdateInterface, "?unloadAll@RailedTransportDockUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( railedTransportDockUpdateInterfaceSlot02, RailedTransportDockUpdateInterface, "?unloadSingleObject@RailedTransportDockUpdate@@UAEXPAVObject@@@Z" )
public:
	BFME_TABLE_SLOT( dockAnchor, DockUpdateInterface, "?isClearToApproach@DockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot01, DockUpdateInterface, "?reserveApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot02, DockUpdateInterface, "?advanceApproachPosition@DockUpdate@@UAE_NPAVObject@@PAUCoord3D@@PAH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot03, DockUpdateInterface, "?isClearToEnter@RailedTransportDockUpdate@@UBE_NPBVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot04, DockUpdateInterface, "?isClearToAdvance@DockUpdate@@UBE_NPBVObject@@H@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot05, DockUpdateInterface, "?getEnterPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot06, DockUpdateInterface, "?getDockPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot07, DockUpdateInterface, "?getExitPosition@DockUpdate@@UAEXPAVObject@@PAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot08, DockUpdateInterface, "?onApproachReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot09, DockUpdateInterface, "?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot10, DockUpdateInterface, "?onDockReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot11, DockUpdateInterface, "?onExitReached@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot12, DockUpdateInterface, "?action@RailedTransportDockUpdate@@UAE_NPAVObject@@0@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot13, DockUpdateInterface, "?cancelDock@DockUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot14, DockUpdateInterface, "?m@Gen_002cce80@@QAEDXZ" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot15, DockUpdateInterface, "?setDockOpen@DockUpdate@@UAEX_N@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot16, DockUpdateInterface, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot17, DockUpdateInterface, "?setDockCrippled@DockUpdate@@UAEX_N@Z" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot18, DockUpdateInterface, "?isAllowPassthroughType@DockUpdate@@UAE_NXZ" )
	BFME_TABLE_SLOT( dockUpdateInterfaceSlot19, DockUpdateInterface, "?m@Gen_002ccea0@@QAE_NXZ" )
};

RailedTransportDockUpdate::~RailedTransportDockUpdate()
{
}
