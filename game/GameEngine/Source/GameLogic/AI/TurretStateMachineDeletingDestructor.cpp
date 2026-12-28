// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for TurretStateMachine, 0x0018CF30.
// Slot zero of the vtable the matched constructor (0x0018DB60) installs. Zero
// Hour's pool glue makes this destructor protected; retail's thunk order confirms
// the public spelling and contradicts the protected one.
// Evidence: targets/game/reverse/identity_evidence/0018c2d0-turretstatemachine-dtor.md

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@TurretStateMachine@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0018c2f0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDUI@BfmeThingDUI@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?resetToDefaultState@TurretStateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@TurretStateMachine@@UAE?AW4StateReturnType@@I@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_000a1250@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isInIdleState@StateMachine@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

class TurretStateMachine
{
public:
	virtual ~TurretStateMachine();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( turretStateMachineSlot01, TurretStateMachine, "?loadPostProcess@TurretStateMachine@@MAEXXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot02, TurretStateMachine, "?m@Gen_0018c2f0@@QAEIXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot03, TurretStateMachine, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( turretStateMachineSlot04, TurretStateMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot05, TurretStateMachine, "?bfmeGoDUI@BfmeThingDUI@@QAEXXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot06, TurretStateMachine, "?resetToDefaultState@TurretStateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot07, TurretStateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot08, TurretStateMachine, "?setState@TurretStateMachine@@UAE?AW4StateReturnType@@I@Z" )
	BFME_TABLE_SLOT( turretStateMachineSlot09, TurretStateMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot10, TurretStateMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot11, TurretStateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot12, TurretStateMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot13, TurretStateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( turretStateMachineSlot14, TurretStateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( turretStateMachineSlot15, TurretStateMachine, "?halt@StateMachine@@UAEXXZ" )
};

void forceTurretStateMachineDeletingDestructor()
{
	TurretStateMachine value;
}
