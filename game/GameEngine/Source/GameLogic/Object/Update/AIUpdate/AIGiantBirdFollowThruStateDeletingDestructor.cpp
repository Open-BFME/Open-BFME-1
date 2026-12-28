// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BEC00 installs vtable 0x010C7968.
// Its first slot reaches the scalar deleting destructor at 0x002C1B10;
// that wrapper calls the class destructor through ILT 0x0003EFC2.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002bec50@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BEC60@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@BfmeGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdFollowThruState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002BECC0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

class AIGiantBirdFollowThruState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdFollowThruState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdFollowThruState(int) {}
	virtual ~AIGiantBirdFollowThruState();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot01, AIGiantBirdFollowThruState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot02, AIGiantBirdFollowThruState, "?m@Gen_002bec50@@QAEIXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot03, AIGiantBirdFollowThruState, "?bfmeSeed@Gen_002BEC60@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot04, AIGiantBirdFollowThruState, "?onEnter@BfmeGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot05, AIGiantBirdFollowThruState, "?onExit@AIGiantBirdFollowThruState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot06, AIGiantBirdFollowThruState, "?update@AIGiantBirdFollowThruState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot07, AIGiantBirdFollowThruState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot08, AIGiantBirdFollowThruState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot09, AIGiantBirdFollowThruState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot10, AIGiantBirdFollowThruState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot11, AIGiantBirdFollowThruState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot12, AIGiantBirdFollowThruState, "?Rva002BECC0@@YA_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot13, AIGiantBirdFollowThruState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot14, AIGiantBirdFollowThruState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot15, AIGiantBirdFollowThruState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdFollowThruStateSlot16, AIGiantBirdFollowThruState, "?rva000A1AE0@State@@UAEXXZ" )
};

// symbols.csv pins this name at ILT 0x0003EFC2, the matched thunk
// ?j_0003efc2@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdFollowThruState@@UAE@XZ=?j_0003efc2@@YAXXZ")

void Force_AIGiantBirdFollowThruState_Deleting_Destructor(
	AIGiantBirdFollowThruState *state)
{
	delete state;
	AIGiantBirdFollowThruState value(0);
}
