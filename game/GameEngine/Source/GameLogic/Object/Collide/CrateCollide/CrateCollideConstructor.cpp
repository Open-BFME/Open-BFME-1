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

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onCollide@CrateCollide@@UAEXPAVObject@@PBUCoord3D@@1@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002176c0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002176f0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002176e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002176D0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00216210@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "??_GCrateCollide@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002176B0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00217810@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?isValidToExecute@CrateCollide@@MBE_NPBVObject@@@Z" )() throw( ... );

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
	virtual void behaviorModuleSlot10() = 0;
	virtual void behaviorModuleSlot11() = 0;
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
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GCrateCollide@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva002176B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSeed@Gen_00217810@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?isValidToExecute@CrateCollide@@MBE_NPBVObject@@@Z" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?onCollide@CrateCollide@@UAEXPAVObject@@PBUCoord3D@@1@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?m@Gen_002176c0@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?m@Gen_002176f0@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?m@Gen_002176e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?Rva002176D0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?m@Gen_00216210@@QAE_NXZ" )
};

CrateCollide::CrateCollide( Thing *thing, const ModuleData *moduleData )
	: CollideModule( thing, moduleData ), m_everExecuted( false )
{
}
