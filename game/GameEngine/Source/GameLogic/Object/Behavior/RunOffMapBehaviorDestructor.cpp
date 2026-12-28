// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeGoBJ@BfmeThingBJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@RunOffMapBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002051C0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002050b0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_002050c0@@QAEPADXZ")() throw(...);

class Module { public: virtual ~Module(); private: unsigned int m_storage[2];
public:
	BFME_MODULE_SLOTS
};
class BehaviorModuleInterface { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
class BehaviorModule : public Module, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_SLOTS
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( Module )
};
class RunOffMapBehaviorInterface { public: virtual void anchor(); };
class RunOffMapBehavior : public BehaviorModule, public RunOffMapBehaviorInterface
{
public:
	static void forceDestructorEmission();
protected:
	virtual ~RunOffMapBehavior();
public:
	BFME_TABLE_SLOT( behaviorSlot34, BehaviorModuleInterface, "?m@Gen_002050c0@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot02, Module, "?m@Gen_002050b0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?invoke@Rva002051C0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getModuleNameKey@RunOffMapBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, Module, "?bfmeGoBJ@BfmeThingBJ@@QAEXXZ" )
};

RunOffMapBehavior::~RunOffMapBehavior() {}

// ?forceDestructorEmission@RunOffMapBehavior@@SAXXZ absent-from-retail
void RunOffMapBehavior::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	RunOffMapBehavior value;
}
