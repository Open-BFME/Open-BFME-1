// cl: /DNDEBUG /MD /EHsc

// CastleMemberBehavior's two-argument constructor, retail 0x0036CEA0.
//
// The two-round shape of the module constructor family: the BehaviorModule base
// constructor is out of line and writes +0x00, the middle module's constructor
// is inline here and writes the two interface pointers it adds at +0x0C and
// +0x10 followed by its own members, and only then does the leaf overwrite all
// three vftable slots.
//
// The member at +0x20 is the odd one out. It is not in the middle
// constructor's initialiser list - the run of zeroes skips straight from +0x1C
// to +0x24 - and the leaf sets it to one after its vftable stores, so it is
// written in the leaf's body rather than in either initialiser list.
//
// The name was on 0x0036CDD0, which is the no-argument constructor: fifty-eight
// bytes that fill members with 0xFFFFFFFE and never touch a Thing. This body
// takes two arguments and forwards both.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?onLevelStart@CastleMemberBehavior@@UAEXPAVDict@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001b2ad0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?check@Gen_00374800@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva0036BC70@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?run@Rva00370730CastleMemberInterface@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_001b3020@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001B3010Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "??_GCastleMemberBehavior@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?name@Rva0036BC40Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSaveBE@BfmeHostBE@@QAEXPAVBfmeAgentBE@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@CastleMemberBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
};

// Known only by shape: it adds the two interface pointers at +0x0C and +0x10 and
// the members from +0x14 to +0x25.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule,
	public BehaviorModuleInterface,
	public ModuleInterface
{
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	UpdateModule( Thing *thing, const ModuleData *moduleData )
		: BehaviorModule( thing, moduleData ),
			m_14( 0 ),
			m_18( 0 ),
			m_1c( 0 ),
			m_24( false ),
			m_25( false )
	{
	}

protected:
	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
	unsigned int m_20;
	bool m_24;
	bool m_25;
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GGen_dtor_001b3020@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva001B3010Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?m@Gen_0011a120@@QAEIXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

class CastleMemberBehavior : public UpdateModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?onLevelStart@CastleMemberBehavior@@UAEXPAVDict@@@Z" )
	CastleMemberBehavior( Thing *thing, const ModuleData *moduleData );
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GCastleMemberBehavior@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva0036BC40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSaveBE@BfmeHostBE@@QAEXPAVBfmeAgentBE@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getModuleNameKey@CastleMemberBehavior@@UBE?AW4NameKeyType@@XZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?check@Gen_00374800@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?method@Rva0036BC70@@QAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?run@Rva00370730CastleMemberInterface@@QAEXHHH@Z" )
};

// ??0CastleMemberBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
CastleMemberBehavior::CastleMemberBehavior( Thing *thing, const ModuleData *moduleData )
	: UpdateModule( thing, moduleData )
{
	m_20 = 1;
}
