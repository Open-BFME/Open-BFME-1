// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two pool-backed path movement
// states. Exact named constructors install their dedicated vtables and the
// slot-zero ILTs route to these 30-byte wrappers.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );

class AIMoveToState
{
protected:
	virtual ~AIMoveToState();
private:
	friend void forceAIMoveToStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveToStateSlot01, AIMoveToState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot02, AIMoveToState, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot03, AIMoveToState, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIMoveToStateSlot04, AIMoveToState, "?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot05, AIMoveToState, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIMoveToStateSlot06, AIMoveToState, "?update@AIMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot07, AIMoveToState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot08, AIMoveToState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot09, AIMoveToState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot10, AIMoveToState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot11, AIMoveToState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot12, AIMoveToState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot13, AIMoveToState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot14, AIMoveToState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot15, AIMoveToState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot16, AIMoveToState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSlot17, AIMoveToState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

class AIAttackFollowWaypointPathState
{
public:
	virtual ~AIAttackFollowWaypointPathState();
private:
	friend void forceAIAttackFollowWaypointPathStateDeletingDestructor();
};

void forceAIMoveToStateDeletingDestructor() { AIMoveToState value; }
void forceAIAttackFollowWaypointPathStateDeletingDestructor() { AIAttackFollowWaypointPathState value; }
