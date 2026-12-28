// cl: /DNDEBUG /MD /EHsc

// CrateCollide's constructor, retail 0x00217660.
//
// Two rounds of vftable stores rather than one: the BehaviorModule base
// constructor is out of line and sets +0x00 itself, then CollideModule's own
// constructor is INLINE here and writes the two interface pointers it adds at
// +0x0C and +0x10, and only then does the most derived class overwrite all
// three. That second round is what separates this family from the *Create and
// *SpecialPower constructors, where the middle constructor is out of line and
// only one round appears.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?m@Gen_002162c0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	BehaviorModule( Thing *thing, const ModuleData *moduleData );

	virtual void behaviorModuleAnchor();

private:
	unsigned char m_data[8];
};

class InlineCollideModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef InlineCollideModuleInterface BehaviorModuleInterface;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CollideModule.h
class CollideModule : public BehaviorModule,
	public InlineCollideModuleInterface,
	public ModuleInterface
{
public:
	CollideModule( Thing *thing, const ModuleData *moduleData )
		: BehaviorModule( thing, moduleData )
	{
	}
	BFME_BEHAVIOR_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CrateCollide.h
class CrateCollide : public CollideModule
{
public:
	CrateCollide( Thing *thing, const ModuleData *moduleData );

private:
	bool m_everExecuted;			// +0x14, right after the three module bases
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_002162c0@@QAEPADXZ" )
};

CrateCollide::CrateCollide( Thing *thing, const ModuleData *moduleData )
	: CollideModule( thing, moduleData ), m_everExecuted( false )
{
}
