// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIDockMoveToEntryState.
// Vtable 0x00C95CC0 slots name this class (?onEnter@AIDockMoveToEntryState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00036476 to this 30-byte wrapper, whose complete destructor
// route ILT 0x000315ED reaches cleanup body 0x00172430.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIDockMoveToEntryState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIDockMoveToEntryState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIDockMoveToEntryState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIDockMoveToEntryState
{
public:
	virtual ~AIDockMoveToEntryState();
private:
	friend void forceAIDockMoveToEntryStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot01, AIDockMoveToEntryState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot02, AIDockMoveToEntryState, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot03, AIDockMoveToEntryState, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot04, AIDockMoveToEntryState, "?onEnter@AIDockMoveToEntryState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot05, AIDockMoveToEntryState, "?onExit@AIDockMoveToEntryState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot06, AIDockMoveToEntryState, "?update@AIDockMoveToEntryState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot07, AIDockMoveToEntryState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot08, AIDockMoveToEntryState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot09, AIDockMoveToEntryState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot10, AIDockMoveToEntryState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot11, AIDockMoveToEntryState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot12, AIDockMoveToEntryState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot13, AIDockMoveToEntryState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot14, AIDockMoveToEntryState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot15, AIDockMoveToEntryState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot16, AIDockMoveToEntryState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIDockMoveToEntryStateSlot17, AIDockMoveToEntryState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIDockMoveToEntryStateDeletingDestructor()
{
	AIDockMoveToEntryState value;
}
