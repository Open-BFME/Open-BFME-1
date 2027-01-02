// cl: /DNDEBUG /MD /EHsc
//
// The exact constructor at 0x001804B0 passes the AIBackAwayState literal and
// installs vtable 0x0109AE00. Its slot-zero ILT 0x00025E19 identifies the
// retail scalar-deleting wrapper at 0x00185890; the wrapper calls complete-
// destructor ILT 0x0004915C.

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

// That ILT reaches 0x001858C0, a five-byte jump to the matched
// ??1AIInternalMoveToState (ILT 0x0004AAF7 -> 0x00172430): the derived
// complete destructor has nothing of its own to tear down.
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

// The derived destructor is implicit: the compiler emits it as that jump.
// ??1AIBackAwayState@@UAE@XZ
class AIBackAwayState : public AIInternalMoveToState
{
private:
	friend void forceAIBackAwayStateDeletingDestructor();
};

void forceAIBackAwayStateDeletingDestructor()
{
	AIBackAwayState value;
}
