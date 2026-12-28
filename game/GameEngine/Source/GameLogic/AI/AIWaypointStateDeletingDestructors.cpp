// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two pool-backed waypoint states.
// Exact named constructors install their dedicated vtables and the slot-zero
// ILTs route to these 30-byte wrappers.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0017faf0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C690@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?enter@WaypointPathEntry0017AC30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva0017ADC0State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowWaypointPathExactState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0017FAE0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0017fbd0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C7F0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIWanderInPlaceState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCLA@BfmeThingCLA@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIWanderInPlaceState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );

class AIFollowWaypointPathExactState
{
public:
	virtual ~AIFollowWaypointPathExactState();
private:
	friend void forceAIFollowWaypointPathExactStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot01, AIFollowWaypointPathExactState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot02, AIFollowWaypointPathExactState, "?m@Gen_0017faf0@@QAEIXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot03, AIFollowWaypointPathExactState, "?bfmeSeed@Gen_0016C690@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot04, AIFollowWaypointPathExactState, "?enter@WaypointPathEntry0017AC30@@QAEHXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot05, AIFollowWaypointPathExactState, "?onExit@Rva0017ADC0State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot06, AIFollowWaypointPathExactState, "?update@AIFollowWaypointPathExactState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot07, AIFollowWaypointPathExactState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot08, AIFollowWaypointPathExactState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot09, AIFollowWaypointPathExactState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot10, AIFollowWaypointPathExactState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot11, AIFollowWaypointPathExactState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot12, AIFollowWaypointPathExactState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot13, AIFollowWaypointPathExactState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot14, AIFollowWaypointPathExactState, "?get@Rva0017FAE0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot15, AIFollowWaypointPathExactState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot16, AIFollowWaypointPathExactState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathExactStateSlot17, AIFollowWaypointPathExactState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

class AIWanderInPlaceState
{
public:
	virtual ~AIWanderInPlaceState();
private:
	friend void forceAIWanderInPlaceStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot01, AIWanderInPlaceState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot02, AIWanderInPlaceState, "?m@Gen_0017fbd0@@QAEIXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot03, AIWanderInPlaceState, "?bfmeSeed@Gen_0016C7F0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot04, AIWanderInPlaceState, "?onEnter@AIWanderInPlaceState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot05, AIWanderInPlaceState, "?bfmeGoCLA@BfmeThingCLA@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot06, AIWanderInPlaceState, "?update@AIWanderInPlaceState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot07, AIWanderInPlaceState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot08, AIWanderInPlaceState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot09, AIWanderInPlaceState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot10, AIWanderInPlaceState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot11, AIWanderInPlaceState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot12, AIWanderInPlaceState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot13, AIWanderInPlaceState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot14, AIWanderInPlaceState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot15, AIWanderInPlaceState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot16, AIWanderInPlaceState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIWanderInPlaceStateSlot17, AIWanderInPlaceState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIFollowWaypointPathExactStateDeletingDestructor() { AIFollowWaypointPathExactState value; }
void forceAIWanderInPlaceStateDeletingDestructor() { AIWanderInPlaceState value; }
