// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIGuardRetaliateReturnState.
// Vtable 0x00C96520 slots name this class (?onEnter@AIGuardRetaliateReturnState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00029820 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0002FD83 reaches cleanup body 0x00172430.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIGuardRetaliateReturnState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0015ec90@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0015E860@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardRetaliateReturnState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGuardRetaliateReturnState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIGuardRetaliateReturnState
{
public:
	virtual ~AIGuardRetaliateReturnState();
private:
	friend void forceAIGuardRetaliateReturnStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot01, AIGuardRetaliateReturnState, "?loadPostProcess@AIGuardRetaliateReturnState@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot02, AIGuardRetaliateReturnState, "?m@Gen_0015ec90@@QAEIXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot03, AIGuardRetaliateReturnState, "?bfmeSeed@Gen_0015E860@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot04, AIGuardRetaliateReturnState, "?onEnter@AIGuardRetaliateReturnState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot05, AIGuardRetaliateReturnState, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot06, AIGuardRetaliateReturnState, "?update@AIGuardRetaliateReturnState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot07, AIGuardRetaliateReturnState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot08, AIGuardRetaliateReturnState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot09, AIGuardRetaliateReturnState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot10, AIGuardRetaliateReturnState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot11, AIGuardRetaliateReturnState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot12, AIGuardRetaliateReturnState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot13, AIGuardRetaliateReturnState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot14, AIGuardRetaliateReturnState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot15, AIGuardRetaliateReturnState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot16, AIGuardRetaliateReturnState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateReturnStateSlot17, AIGuardRetaliateReturnState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIGuardRetaliateReturnStateDeletingDestructor()
{
	AIGuardRetaliateReturnState value;
}
