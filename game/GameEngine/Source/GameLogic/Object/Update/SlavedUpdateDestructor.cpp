// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?onObjectCreated@SlavedUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SlavedUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@SlavedUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002a42f0@@QAEIXZ")() throw(...);

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?readOffset04@Rva002A4200@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002A4780@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onSlaverDie@MobMemberSlavedUpdate@@UAEXPBVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo922F@BfmeThing922F@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002a4210@@QAE_NXZ" )() throw( ... );

class Module
{
public:
	virtual ~Module();

private:
	unsigned int m_moduleStorage[2];
public:
	BFME_MODULE_SLOTS
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class BehaviorModule : public Module, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( Module )
};

class UpdateModuleInterface
{
public:
	virtual void updateAnchor();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_updateModuleStorage[3];
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( Module )
	BFME_UPDATE_MODULE_SLOT_01
};

class SlavedUpdateInterface
{
public:
	virtual void slavedUpdateAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void slavedUpdateInterfaceSlot01() = 0;
	virtual void slavedUpdateInterfaceSlot02() = 0;
	virtual void slavedUpdateInterfaceSlot03() = 0;
	virtual void slavedUpdateInterfaceSlot04() = 0;
};

class SlavedUpdate : public UpdateModule, public SlavedUpdateInterface
{
public:
	static void forceDestructorEmission();

protected:
	virtual ~SlavedUpdate();
public:
	BFME_TABLE_SLOT( moduleSlot02, Module, "?m@Gen_002a42f0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?xfer@SlavedUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getClassMemoryPool@SlavedUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, Module, "?onObjectCreated@SlavedUpdate@@UAEXXZ" )
public:
	BFME_TABLE_SLOT( slavedUpdateAnchor, SlavedUpdateInterface, "?readOffset04@Rva002A4200@@QAEHXZ" )
	BFME_TABLE_SLOT( slavedUpdateInterfaceSlot01, SlavedUpdateInterface, "?invoke@Rva002A4780@@QAEXXZ" )
	BFME_TABLE_SLOT( slavedUpdateInterfaceSlot02, SlavedUpdateInterface, "?onSlaverDie@MobMemberSlavedUpdate@@UAEXPBVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( slavedUpdateInterfaceSlot03, SlavedUpdateInterface, "?bfmeGo922F@BfmeThing922F@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( slavedUpdateInterfaceSlot04, SlavedUpdateInterface, "?m@Gen_002a4210@@QAE_NXZ" )
};

SlavedUpdate::~SlavedUpdate()
{
}

// ?forceDestructorEmission@SlavedUpdate@@SAXXZ absent-from-retail
void SlavedUpdate::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	SlavedUpdate value;
}
