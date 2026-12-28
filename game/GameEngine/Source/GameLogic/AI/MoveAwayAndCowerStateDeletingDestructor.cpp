// cl: /DNDEBUG /MD /EHsc
//
// The exact constructor at 0x00180450 installs vtable 0x0109AD88 for
// MoveAwayAndCowerState. Its slot-zero ILT 0x0001B162 identifies the retail
// scalar-deleting wrapper at 0x00185850; the wrapper calls complete-dtor ILT
// 0x0000EA84.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001804a0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B7C0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva00174670State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCLB@BfmeThingCLB@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00174730State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?step@Rva0016B770@@QAE_NXZ" )() throw( ... );

class MoveAwayAndCowerState
{
protected:
	virtual ~MoveAwayAndCowerState();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000ea84@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1MoveAwayAndCowerState@@MAE@XZ=?j_0000ea84@@YAXXZ")

private:
	friend void forceMoveAwayAndCowerStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot01, MoveAwayAndCowerState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot02, MoveAwayAndCowerState, "?m@Gen_001804a0@@QAEIXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot03, MoveAwayAndCowerState, "?bfmeSeed@Gen_0016B7C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot04, MoveAwayAndCowerState, "?onEnter@Rva00174670State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot05, MoveAwayAndCowerState, "?bfmeGoCLB@BfmeThingCLB@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot06, MoveAwayAndCowerState, "?update@Rva00174730State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot07, MoveAwayAndCowerState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot08, MoveAwayAndCowerState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot09, MoveAwayAndCowerState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot10, MoveAwayAndCowerState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot11, MoveAwayAndCowerState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot12, MoveAwayAndCowerState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot13, MoveAwayAndCowerState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot14, MoveAwayAndCowerState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot15, MoveAwayAndCowerState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot16, MoveAwayAndCowerState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( moveAwayAndCowerStateSlot17, MoveAwayAndCowerState, "?step@Rva0016B770@@QAE_NXZ" )
};

void forceMoveAwayAndCowerStateDeletingDestructor()
{
	MoveAwayAndCowerState value;
}
