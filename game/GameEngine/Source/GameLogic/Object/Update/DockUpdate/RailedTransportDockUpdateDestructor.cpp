// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeGoTEC@BfmeThingTEC@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getDockUpdateInterface@RailedTransportDockUpdate@@UAEPAVDockUpdateInterface@@XZ")() throw(...);

class DockUpdate
{
protected:
	virtual ~DockUpdate();

private:
	unsigned int m_objectModuleStorage[2];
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
	virtual void dockAnchor();

private:
	unsigned int m_dockUpdateStorage[25];
};

class RailedTransportDockUpdateInterface
{
public:
	virtual void railedTransportDockAnchor();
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
};

RailedTransportDockUpdate::~RailedTransportDockUpdate()
{
}
