// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIExitState.
// Vtable 0x00C98120 slots name this class (?onExit@AIExitState@@UAEXW4StateExitType@@@Z); its slot zero routes
// through ILT 0x0001CDFF to this 30-byte wrapper, whose complete destructor
// route ILT 0x0001B22F reaches cleanup body 0x000A1B30.


// ??1AIExitState@@MAE@XZ is pinned at 0x0001B22F, the ILT row ?j_0001b22f@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1AIExitState@@MAE@XZ=?j_0001b22f@@YAXXZ")
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171660@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016D480@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoE1005@BfmeE1005@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIExitState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva0016FC30AIExitState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIExitState
{
protected:
	virtual ~AIExitState();
private:
	friend void forceAIExitStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIExitStateSlot01, AIExitState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot02, AIExitState, "?m@Gen_00171660@@QAEIXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot03, AIExitState, "?bfmeSeed@Gen_0016D480@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIExitStateSlot04, AIExitState, "?bfmeGoE1005@BfmeE1005@@QAEHXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot05, AIExitState, "?onExit@AIExitState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIExitStateSlot06, AIExitState, "?update@Rva0016FC30AIExitState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIExitStateSlot07, AIExitState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot08, AIExitState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot09, AIExitState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot10, AIExitState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot11, AIExitState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot12, AIExitState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot13, AIExitState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot14, AIExitState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot15, AIExitState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIExitStateSlot16, AIExitState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIExitStateDeletingDestructor()
{
	AIExitState value;
}
