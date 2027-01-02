// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for AIPickUpCrateState.
// Vtable 0x00C960D0 slots name this class (?onEnter@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00044599 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0004B213 reaches cleanup body 0x00172430.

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
extern "C" void __identifier( "?name@Rva0015CDC0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C040@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?computePath@Rva00178D90State@@QAE_NXZ" )() throw( ... );

// The destructor (0x0015B730) is implicit: a bare jump to the base destructor
// with no table store, the shape VC7.1 gives an implicit virtual destructor.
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

class AIPickUpCrateState : public AIInternalMoveToState
{
public:
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot02, AIInternalMoveToState, "?name@Rva0015CDC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot03, AIInternalMoveToState, "?bfmeSeed@Gen_0016C040@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot04, AIInternalMoveToState, "?onEnter@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot06, AIInternalMoveToState, "?update@AIPickUpCrateState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIInternalMoveToStateSlot17, AIInternalMoveToState, "?computePath@Rva00178D90State@@QAE_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the real constructor.
void forceAIPickUpCrateStateDeletingDestructor(const AIPickUpCrateState &that)
{
	AIPickUpCrateState value(that);
}
