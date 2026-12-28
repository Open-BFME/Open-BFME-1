// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIDockMoveToRallyState.
// Vtable 0x00C95DB0 slots name this class (?onEnter@AIDockMoveToRallyState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x0004410C to this 30-byte wrapper, whose complete destructor
// route ILT 0x00031C9B reaches cleanup body 0x00172430.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIDockMoveToRallyState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIDockMoveToRallyState
{
public:
	virtual ~AIDockMoveToRallyState();
private:
	friend void forceAIDockMoveToRallyStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot01, AIDockMoveToRallyState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot02, AIDockMoveToRallyState, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot03, AIDockMoveToRallyState, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot04, AIDockMoveToRallyState, "?onEnter@AIDockMoveToRallyState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot05, AIDockMoveToRallyState, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot06, AIDockMoveToRallyState, "?update@AIInternalMoveToStateUpdateShim@@QAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot07, AIDockMoveToRallyState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot08, AIDockMoveToRallyState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot09, AIDockMoveToRallyState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot10, AIDockMoveToRallyState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot11, AIDockMoveToRallyState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot12, AIDockMoveToRallyState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot13, AIDockMoveToRallyState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot14, AIDockMoveToRallyState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot15, AIDockMoveToRallyState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot16, AIDockMoveToRallyState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIDockMoveToRallyStateSlot17, AIDockMoveToRallyState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIDockMoveToRallyStateDeletingDestructor()
{
	AIDockMoveToRallyState value;
}
