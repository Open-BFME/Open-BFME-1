// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GWargBehavior@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@WargBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0020DA90Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0020D9C0Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual void moduleSlot00() = 0;
	ObjectModule( Thing *thing, const ModuleData *moduleData );

private:
	unsigned char m_data[8];
public:
	BFME_OBJECT_MODULE_SLOTS
};

class ModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef ModuleInterface BehaviorModuleInterface;

class WargBehavior : public ObjectModule, public ModuleInterface
{
public:
	WargBehavior( Thing *thing, const ModuleData *moduleData );
	BFME_BEHAVIOR_MODULE_SLOTS
	BFME_MODULE_PRIMARY_COMMON_SLOTS( ObjectModule )
	BFME_TABLE_SLOT( moduleSlot00, ObjectModule, "??_GWargBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0020D9C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva0020DA90Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@WargBehavior@@UBE?AW4NameKeyType@@XZ" )
};

WargBehavior::WargBehavior( Thing *thing, const ModuleData *moduleData )
	: ObjectModule( thing, moduleData )
{
}
