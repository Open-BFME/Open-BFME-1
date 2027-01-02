// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for
// AIHarvestApproachSiteState at retail RVA 0x0015FD70. AIHarvestMachine's
// constructor at 0x0015FD00 passes the exact state name and installs vtable
// 0x010966F8; that table's slot zero routes through ILT 0x0000F8D5.
// The complete destructor route is ILT 0x000240FA, which reaches the
// canonical AIInternalMoveToState cleanup path.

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

// That ILT reaches 0x0015FDA0, a five-byte jump to the matched
// ??1AIInternalMoveToState (ILT 0x0004AAF7 -> 0x00172430). The derived
// destructor is implicit: the compiler emits it as that jump.
class __declspec(novtable) AIInternalMoveToState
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

// ??1AIHarvestApproachSiteState@@UAE@XZ
class AIHarvestApproachSiteState : public AIInternalMoveToState
{
private:
	friend void forceAIHarvestApproachSiteStateDeletingDestructor();
};

void forceAIHarvestApproachSiteStateDeletingDestructor()
{
	AIHarvestApproachSiteState value;
}
