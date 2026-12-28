// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BF6D0 installs vtable 0x010C7A60.
// Its first slot reaches the scalar deleting destructor at 0x002C1B90;
// that wrapper calls the complete destructor through ILT 0x00030FD0.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BF7C0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BBAE0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTBB@BfmeThingTBB@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@GiantBirdAttackMoveToState@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

class GiantBirdAttackMoveToState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0GiantBirdAttackMoveToState@@QAE@H@Z absent-from-retail
	explicit GiantBirdAttackMoveToState(int) {}
	virtual ~GiantBirdAttackMoveToState();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot01, GiantBirdAttackMoveToState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot02, GiantBirdAttackMoveToState, "?name@Rva002BF7C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot03, GiantBirdAttackMoveToState, "?bfmeSeed@Gen_002BBAE0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot04, GiantBirdAttackMoveToState, "?onEnter@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot05, GiantBirdAttackMoveToState, "?bfmeGoTBB@BfmeThingTBB@@QAEXH@Z" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot06, GiantBirdAttackMoveToState, "?update@GiantBirdAttackMoveToState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot07, GiantBirdAttackMoveToState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot08, GiantBirdAttackMoveToState, "?isAttack@GiantBirdAttackMoveToState@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot09, GiantBirdAttackMoveToState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot10, GiantBirdAttackMoveToState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot11, GiantBirdAttackMoveToState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot12, GiantBirdAttackMoveToState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot13, GiantBirdAttackMoveToState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot14, GiantBirdAttackMoveToState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot15, GiantBirdAttackMoveToState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( giantBirdAttackMoveToStateSlot16, GiantBirdAttackMoveToState, "?rva000A1AE0@State@@UAEXXZ" )
};

// The complete destructor is retail's 0x002BF7D0, matched as ??1Rva002BF7D0@@UAE@XZ
// (R4OwnedPointerDestructors.cpp) and reached through ILT 0x00030FD0, where
// symbols.csv pins this name. An empty stand-in defined here was a non-retail
// strong copy; bind the name to the ILT thunk instead.
#pragma comment(linker, "/alternatename:??1GiantBirdAttackMoveToState@@UAE@XZ=?j_00030fd0@@YAXXZ")

void Force_GiantBirdAttackMoveToState_Deleting_Destructor(
	GiantBirdAttackMoveToState *state)
{
	delete state;
	GiantBirdAttackMoveToState value(0);
}
