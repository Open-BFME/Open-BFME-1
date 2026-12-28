// cl: /DNDEBUG /MD /EHsc

// HordeMemberCollide's constructor, retail 0x002167A0.
//
// Two rounds of vftable stores rather than one: the BehaviorModule base
// constructor is out of line and sets +0x00 itself, then CollideModule's own
// constructor is INLINE here and writes the two interface pointers it adds at
// +0x0C and +0x10, and only then does the most derived class overwrite all
// three. That second round is what separates this family from the *Create and
// *SpecialPower constructors, where the middle constructor is out of line and
// only one round appears.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GHordeMemberCollide@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@HordeMemberCollide@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002168C0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002162c0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?name@Rva002167F0Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onCollide@HordeMemberCollide@@UAEXPAVObject@@PBVCoord3D@@1@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002161E0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002161F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00216200@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00216210@@QAE_NXZ" )() throw( ... );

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

class InlineCollideModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef InlineCollideModuleInterface BehaviorModuleInterface;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
	virtual void moduleInterfaceSlot02() = 0;
	virtual void moduleInterfaceSlot03() = 0;
	virtual void moduleInterfaceSlot04() = 0;
	virtual void moduleInterfaceSlot05() = 0;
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
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( BehaviorModule )
};

class HordeMemberCollide : public CollideModule
{
public:
	HordeMemberCollide( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_002162c0@@QAEPADXZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GHordeMemberCollide@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva002167F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?invoke@Rva002168C0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@HordeMemberCollide@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?onCollide@HordeMemberCollide@@UAEXPAVObject@@PBVCoord3D@@1@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?Rva002161E0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?Rva002161F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?Rva00216200@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?m@Gen_00216210@@QAE_NXZ" )
};

HordeMemberCollide::HordeMemberCollide( Thing *thing, const ModuleData *moduleData )
	: CollideModule( thing, moduleData )
{
}
