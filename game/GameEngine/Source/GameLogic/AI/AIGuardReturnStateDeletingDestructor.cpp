// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIGuardReturnState.
// Vtable 0x00C962C8 slots name this class (?onEnter@AIGuardReturnState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00015578 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0002EF82 reaches cleanup body 0x00172430.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIGuardReturnState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0015cfb0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0015BB80@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardReturnState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGuardReturnState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIGuardReturnState
{
public:
	virtual ~AIGuardReturnState();
private:
	friend void forceAIGuardReturnStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardReturnStateSlot01, AIGuardReturnState, "?loadPostProcess@AIGuardReturnState@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot02, AIGuardReturnState, "?m@Gen_0015cfb0@@QAEIXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot03, AIGuardReturnState, "?bfmeSeed@Gen_0015BB80@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot04, AIGuardReturnState, "?onEnter@AIGuardReturnState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot05, AIGuardReturnState, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot06, AIGuardReturnState, "?update@AIGuardReturnState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot07, AIGuardReturnState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot08, AIGuardReturnState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot09, AIGuardReturnState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot10, AIGuardReturnState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot11, AIGuardReturnState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot12, AIGuardReturnState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot13, AIGuardReturnState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot14, AIGuardReturnState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot15, AIGuardReturnState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot16, AIGuardReturnState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIGuardReturnStateSlot17, AIGuardReturnState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIGuardReturnStateDeletingDestructor()
{
	AIGuardReturnState value;
}
