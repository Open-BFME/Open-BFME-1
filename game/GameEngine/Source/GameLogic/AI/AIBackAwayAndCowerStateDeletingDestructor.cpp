// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIBackAwayAndCowerState.
// Vtable 0x00C97AF8 slots name this class (?onEnter@AIBackAwayAndCowerState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00014CF9 to this 30-byte wrapper, whose complete destructor
// route ILT 0x000061CC reaches cleanup body 0x00173F30.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001710B0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B510@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIBackAwayAndCowerState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDropCP@BfmeThingCP@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAskCC@BfmeThingCC@@QAEHXZ" )() throw( ... );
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

// The complete destructor lives in Common/R4OwnedPointerDestructors.cpp.
class AIBackAwayAndCowerState
{
public:
	virtual ~AIBackAwayAndCowerState();
	friend void forceAIBackAwayAndCowerStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot01, AIBackAwayAndCowerState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot02, AIBackAwayAndCowerState, "?name@Rva001710B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot03, AIBackAwayAndCowerState, "?bfmeSeed@Gen_0016B510@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot04, AIBackAwayAndCowerState, "?onEnter@AIBackAwayAndCowerState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot05, AIBackAwayAndCowerState, "?bfmeDropCP@BfmeThingCP@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot06, AIBackAwayAndCowerState, "?bfmeAskCC@BfmeThingCC@@QAEHXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot07, AIBackAwayAndCowerState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot08, AIBackAwayAndCowerState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot09, AIBackAwayAndCowerState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot10, AIBackAwayAndCowerState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot11, AIBackAwayAndCowerState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot12, AIBackAwayAndCowerState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot13, AIBackAwayAndCowerState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot14, AIBackAwayAndCowerState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot15, AIBackAwayAndCowerState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIBackAwayAndCowerStateSlot16, AIBackAwayAndCowerState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIBackAwayAndCowerStateDeletingDestructor()
{
	AIBackAwayAndCowerState value;
}
