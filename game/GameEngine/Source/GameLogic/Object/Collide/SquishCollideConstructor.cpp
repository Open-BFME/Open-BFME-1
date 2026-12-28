// cl: /DNDEBUG /MD /EHsc

// SquishCollide's constructor, retail 0x00216BA0.
//
// Two rounds of vftable stores rather than one: the BehaviorModule base
// constructor is out of line and sets +0x00 itself, then CollideModule's own
// constructor is INLINE here and writes the two interface pointers it adds at
// +0x0C and +0x10, and only then does the most derived class overwrite all
// three. That second round is what separates this family from the *Create and
// *SpecialPower constructors, where the middle constructor is out of line and
// only one round appears.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?m@Gen_002162c0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onCollide@SquishCollide@@UAEXPAVObject@@PBVCoord3D@@1@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002161E0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002161F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00216200@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00216210@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GSquishCollide@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00216BF0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00216B10Caller@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@SquishCollide@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	BehaviorModule( Thing *thing, const ModuleData *moduleData );

	virtual void behaviorModuleAnchor() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleSlot01() = 0;
	virtual void behaviorModuleSlot02() = 0;
	virtual void behaviorModuleSlot03() = 0;
	virtual void behaviorModuleSlot04() = 0;
	virtual void behaviorModuleSlot05() = 0;
	virtual void behaviorModuleSlot06() = 0;
	virtual void behaviorModuleSlot07() = 0;
	virtual void behaviorModuleSlot08() = 0;
	virtual void behaviorModuleSlot09() = 0;
};

// +0x0C holds BehaviorModuleInterface's own 41-slot table (0x0109C9D0) and
// +0x10 CollideModuleInterface's own six-slot one (0x010A1DE4).
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CollideModule.h
class CollideModuleInterface
{
public:
	virtual void collideModuleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void collideModuleInterfaceSlot01() = 0;
	virtual void collideModuleInterfaceSlot02() = 0;
	virtual void collideModuleInterfaceSlot03() = 0;
	virtual void collideModuleInterfaceSlot04() = 0;
	virtual void collideModuleInterfaceSlot05() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/CollideModule.h
class CollideModule : public BehaviorModule,
	public BehaviorModuleInterface,
	public CollideModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	CollideModule( Thing *thing, const ModuleData *moduleData )
		: BehaviorModule( thing, moduleData )
	{
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SquishCollide.h
class SquishCollide : public CollideModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_002162c0@@QAEPADXZ" )
	SquishCollide( Thing *thing, const ModuleData *moduleData );
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GSquishCollide@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva00216BF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?invoke@Rva00216B10Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getClassMemoryPool@SquishCollide@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
public:
	BFME_TABLE_SLOT( collideModuleInterfaceAnchor, CollideModuleInterface, "?onCollide@SquishCollide@@UAEXPAVObject@@PBVCoord3D@@1@Z" )
	BFME_TABLE_SLOT( collideModuleInterfaceSlot01, CollideModuleInterface, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( collideModuleInterfaceSlot02, CollideModuleInterface, "?Rva002161E0@@YA_NXZ" )
	BFME_TABLE_SLOT( collideModuleInterfaceSlot03, CollideModuleInterface, "?Rva002161F0@@YA_NXZ" )
	BFME_TABLE_SLOT( collideModuleInterfaceSlot04, CollideModuleInterface, "?Rva00216200@@YA_NXZ" )
	BFME_TABLE_SLOT( collideModuleInterfaceSlot05, CollideModuleInterface, "?m@Gen_00216210@@QAE_NXZ" )
};

SquishCollide::SquishCollide( Thing *thing, const ModuleData *moduleData )
	: CollideModule( thing, moduleData )
{
}
