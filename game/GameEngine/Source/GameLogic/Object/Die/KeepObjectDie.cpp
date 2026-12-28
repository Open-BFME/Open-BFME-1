// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getClassMemoryPool@KeepObjectDie@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00255A00Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002558c0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual void objectModuleAnchor();
	ObjectModule( Thing *thing, const ModuleData *moduleData );

private:
	unsigned char m_data[8];
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleInterface
{
public:
	virtual void dieModuleInterfaceAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModule : public ObjectModule,
	public BehaviorModuleInterface,
	public DieModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	DieModule( Thing *thing, const ModuleData *moduleData )
		: ObjectModule( thing, moduleData )
	{
	}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/KeepObjectDie.h
class KeepObjectDie : public DieModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	KeepObjectDie( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_002558c0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva00255A00Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@KeepObjectDie@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )
};

KeepObjectDie::KeepObjectDie( Thing *thing, const ModuleData *moduleData )
	: DieModule( thing, moduleData )
{
}
