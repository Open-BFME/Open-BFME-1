// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?m@Gen_0020e500@@QAEPADXZ")() throw(...);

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
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class BfmeDamageModuleInterface
{
public:
	virtual void damageModuleInterfaceAnchor();
};

// DamageModule adds a hidden 4-byte member beyond ObjectModule + the two
// interface vtables; the retail ctor initializes it to 1.0f right after
// installing the three vtable pointers. The vendored Zero Hour header shows
// no such member (BFME-specific drift). A sibling class, DieModule, was
// already proven NOT to carry this store: CreateObjectDieConstructor.cpp
// builds DieModule with this same 3-base shape and no extra field, and its
// 60-byte retail body matches without any [this+0x14] store.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DamageModule.h
class DamageModule : public ObjectModule,
	public BehaviorModuleInterface,
	public BfmeDamageModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	DamageModule( Thing *thing, const ModuleData *moduleData );

private:
	float m_unknown14;
};

DamageModule::DamageModule( Thing *thing, const ModuleData *moduleData )
	: ObjectModule( thing, moduleData )
{
	m_unknown14 = 1.0f;
}
