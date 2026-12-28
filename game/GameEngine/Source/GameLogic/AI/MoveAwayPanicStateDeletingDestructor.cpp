// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: MoveAwayPanicState scalar-deleting destructor at retail RVA
// 0x001852D0 (30 bytes). The exact named constructor at 0x0017F4A0 passes
// "AIMoveAwayPanicState" and installs vtable 0x0109A3E0. Its slot zero routes
// through ILT 0x0003EC89 to this wrapper, whose complete destructor chains to
// the exact AIInternalMoveToState destructor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017F3E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva00173B90State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIMoveAwayFromRepulsorsState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00173C70State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?step@Rva0016B400@@QAE_NXZ" )() throw( ... );

class MoveAwayPanicState
{
protected:
	virtual ~MoveAwayPanicState();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003018e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1MoveAwayPanicState@@MAE@XZ=?j_0003018e@@YAXXZ")

private:
	friend void forceMoveAwayPanicStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( moveAwayPanicStateSlot01, MoveAwayPanicState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot02, MoveAwayPanicState, "?name@Rva0017F3E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot03, MoveAwayPanicState, "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot04, MoveAwayPanicState, "?onEnter@Rva00173B90State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot05, MoveAwayPanicState, "?onExit@AIMoveAwayFromRepulsorsState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot06, MoveAwayPanicState, "?update@Rva00173C70State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot07, MoveAwayPanicState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot08, MoveAwayPanicState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot09, MoveAwayPanicState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot10, MoveAwayPanicState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot11, MoveAwayPanicState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot12, MoveAwayPanicState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot13, MoveAwayPanicState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot14, MoveAwayPanicState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot15, MoveAwayPanicState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot16, MoveAwayPanicState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( moveAwayPanicStateSlot17, MoveAwayPanicState, "?step@Rva0016B400@@QAE_NXZ" )
};

void forceMoveAwayPanicStateDeletingDestructor()
{
	MoveAwayPanicState value;
}
