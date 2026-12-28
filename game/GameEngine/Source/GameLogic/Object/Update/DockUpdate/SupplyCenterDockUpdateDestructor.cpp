// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?apply@Rva002CF610@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SupplyCenterDockUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002CF1A0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva002CF140Named@@QBEPBDXZ")() throw(...);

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
	virtual void dockAnchor();
};

class SupplyCenterDockUpdate : public DockUpdate,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public DockUpdateInterface
{
protected:
	virtual ~SupplyCenterDockUpdate();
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
	BFME_TABLE_SLOT( moduleSlot02, DockUpdate, "?name@Rva002CF140Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DockUpdate, "?invoke@Rva002CF1A0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DockUpdate, "?getClassMemoryPool@SupplyCenterDockUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, DockUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, DockUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, DockUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, DockUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, DockUpdate, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( moduleSlot10, DockUpdate, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?apply@Rva002CF610@@QAEHXZ" )
	BFME_UPDATE_MODULE_SLOT_01
};

SupplyCenterDockUpdate::~SupplyCenterDockUpdate()
{
}
