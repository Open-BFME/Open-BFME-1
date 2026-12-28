// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIDockAdvancePositionState.
// Vtable 0x00C95C68 slots name this class (?onEnter@AIDockAdvancePositionState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x0004B3D0 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00016F31 reaches cleanup body 0x00172430.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIDockAdvancePositionState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIDockAdvancePositionState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIDockAdvancePositionState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIDockAdvancePositionState
{
public:
	virtual ~AIDockAdvancePositionState();
private:
	friend void forceAIDockAdvancePositionStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot01, AIDockAdvancePositionState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot02, AIDockAdvancePositionState, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot03, AIDockAdvancePositionState, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot04, AIDockAdvancePositionState, "?onEnter@AIDockAdvancePositionState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot05, AIDockAdvancePositionState, "?onExit@AIDockAdvancePositionState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot06, AIDockAdvancePositionState, "?update@AIDockAdvancePositionState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot07, AIDockAdvancePositionState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot08, AIDockAdvancePositionState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot09, AIDockAdvancePositionState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot10, AIDockAdvancePositionState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot11, AIDockAdvancePositionState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot12, AIDockAdvancePositionState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot13, AIDockAdvancePositionState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot14, AIDockAdvancePositionState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot15, AIDockAdvancePositionState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot16, AIDockAdvancePositionState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIDockAdvancePositionStateSlot17, AIDockAdvancePositionState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIDockAdvancePositionStateDeletingDestructor()
{
	AIDockAdvancePositionState value;
}
