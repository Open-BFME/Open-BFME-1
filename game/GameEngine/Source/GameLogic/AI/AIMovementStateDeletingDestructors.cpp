// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for three pool-backed AI movement
// states. Exact named constructors install their dedicated vtables and each
// slot-zero ILT routes to the corresponding 30-byte wrapper below.

// These destructors are implicit: retail ~AIWanderState at 0x00185570 (own ILT 0x00016095), ~AIPanicState at 0x001855F0 (own ILT 0x0001CA08) are each a bare tail
// jump to AIInternalMoveToState::~AIInternalMoveToState (ILT 0x0004AAF7)
// with no vptr reset, the shape VC7.1 gives an implicit virtual
// destructor; every ILT named here is ilt_oracle CONFIRMED exact.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIInternalMoveToStateOnEnterShim@@QAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIInternalMoveToStateUpdateShim@@QAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?m@Gen_0017fc50@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C860@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIPanicState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCLC@BfmeThingCLC@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIPanicState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0017FA00True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0017fb70@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C790@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?enter@WanderWaypointEntry0017AEC0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeResetHH@BfmeSelfHH@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIWanderState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00180040Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016D180@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIEnterState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIEnterState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIEnterState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

class AIInternalMoveToState
{
public:
	virtual ~AIInternalMoveToState();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot01, AIInternalMoveToState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot02, AIInternalMoveToState, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot03, AIInternalMoveToState, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot04, AIInternalMoveToState, "?onEnter@AIInternalMoveToStateOnEnterShim@@QAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot05, AIInternalMoveToState, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot06, AIInternalMoveToState, "?update@AIInternalMoveToStateUpdateShim@@QAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot07, AIInternalMoveToState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot08, AIInternalMoveToState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot09, AIInternalMoveToState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot10, AIInternalMoveToState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot11, AIInternalMoveToState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot12, AIInternalMoveToState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot13, AIInternalMoveToState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot14, AIInternalMoveToState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot15, AIInternalMoveToState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot16, AIInternalMoveToState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot17, AIInternalMoveToState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

class AIWanderState : public AIInternalMoveToState
{
private:
	friend void forceAIWanderStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot02, AIInternalMoveToState, "?m@Gen_0017fb70@@QAEIXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot03, AIInternalMoveToState, "?bfmeSeed@Gen_0016C790@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot04, AIInternalMoveToState, "?enter@WanderWaypointEntry0017AEC0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot05, AIInternalMoveToState, "?bfmeResetHH@BfmeSelfHH@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot06, AIInternalMoveToState, "?update@AIWanderState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot14, AIInternalMoveToState, "?get@Rva0017FA00True@@QBE_NXZ" )
};

class AIPanicState : public AIInternalMoveToState
{
private:
	friend void forceAIPanicStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot02, AIInternalMoveToState, "?m@Gen_0017fc50@@QAEIXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot03, AIInternalMoveToState, "?bfmeSeed@Gen_0016C860@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot04, AIInternalMoveToState, "?onEnter@AIPanicState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot05, AIInternalMoveToState, "?bfmeGoCLC@BfmeThingCLC@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot06, AIInternalMoveToState, "?update@AIPanicState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot14, AIInternalMoveToState, "?get@Rva0017FA00True@@QBE_NXZ" )
};

class AIEnterState
{
public:
	virtual ~AIEnterState();
private:
	friend void forceAIEnterStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIEnterStateSlot01, AIEnterState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot02, AIEnterState, "?name@Rva00180040Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot03, AIEnterState, "?bfmeSeed@Gen_0016D180@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIEnterStateSlot04, AIEnterState, "?onEnter@AIEnterState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot05, AIEnterState, "?onExit@AIEnterState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIEnterStateSlot06, AIEnterState, "?update@AIEnterState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot07, AIEnterState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot08, AIEnterState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot09, AIEnterState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot10, AIEnterState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot11, AIEnterState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot12, AIEnterState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot13, AIEnterState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot14, AIEnterState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot15, AIEnterState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot16, AIEnterState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIEnterStateSlot17, AIEnterState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIWanderStateDeletingDestructor() { AIWanderState value; }
void forceAIPanicStateDeletingDestructor() { AIPanicState value; }
void forceAIEnterStateDeletingDestructor() { AIEnterState value; }
