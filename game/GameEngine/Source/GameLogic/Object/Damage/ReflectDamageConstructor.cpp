// cl: /DNDEBUG /MD /EHsc

// ReflectDamage's constructor, retail 0x002167A0.
//
// Two rounds of vftable stores rather than one: the BehaviorModule base
// constructor is out of line and sets +0x00 itself, then DamageModule's own
// constructor is INLINE here and writes the two interface pointers it adds at
// +0x0C and +0x10, and only then does the most derived class overwrite all
// three. That second round is what separates this family from the *Create and
// *SpecialPower constructors, where the middle constructor is out of line and
// only one round appears.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GGen_dtor_0020e540@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GReflectDamage@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00212790@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@ReflectDamage@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00251830Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0020e500@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva0020E530Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva00251740Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	BehaviorModule( Thing *thing, const ModuleData *moduleData );

	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

class InlineDamageModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef InlineDamageModuleInterface BehaviorModuleInterface;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DamageModule.h
class DamageModule : public BehaviorModule,
	public InlineDamageModuleInterface,
	public ModuleInterface
{
public:
	DamageModule( Thing *thing, const ModuleData *moduleData )
		: BehaviorModule( thing, moduleData )
	{
	}
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( BehaviorModule )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GGen_dtor_0020e540@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva0020E530Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_00212790@@QAEXPAVBfmeSeedTarget@@@Z" )
};

class ReflectDamage : public DamageModule
{
public:
	ReflectDamage( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GReflectDamage@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva00251740Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva00251830Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@ReflectDamage@@UBE?AW4NameKeyType@@XZ" )
};

ReflectDamage::ReflectDamage( Thing *thing, const ModuleData *moduleData )
	: DamageModule( thing, moduleData )
{
}
