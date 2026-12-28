// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BE400 installs vtable 0x010C78D8.
// Its first slot reaches the scalar deleting destructor at 0x002C1AD0;
// that wrapper calls the class destructor through ILT 0x00002EA0.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE450Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BE460@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdAttackState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIGiantBirdAttackState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdAttackState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdAttackState(int) {}
	virtual ~AIGiantBirdAttackState();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot01, AIGiantBirdAttackState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot02, AIGiantBirdAttackState, "?name@Rva002BE450Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot03, AIGiantBirdAttackState, "?bfmeSeed@Gen_002BE460@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot04, AIGiantBirdAttackState, "?onEnter@GiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot05, AIGiantBirdAttackState, "?onExit@AIGiantBirdAttackState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot06, AIGiantBirdAttackState, "?update@AIGiantBirdAttackState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot07, AIGiantBirdAttackState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot08, AIGiantBirdAttackState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot09, AIGiantBirdAttackState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot10, AIGiantBirdAttackState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot11, AIGiantBirdAttackState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot12, AIGiantBirdAttackState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot13, AIGiantBirdAttackState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot14, AIGiantBirdAttackState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot15, AIGiantBirdAttackState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdAttackStateSlot16, AIGiantBirdAttackState, "?rva000A1AE0@State@@UAEXXZ" )
};

// symbols.csv pins this name at ILT 0x00002EA0, the matched thunk
// ?j_00002ea0@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdAttackState@@UAE@XZ=?j_00002ea0@@YAXXZ")

void Force_AIGiantBirdAttackState_Deleting_Destructor(
	AIGiantBirdAttackState *state)
{
	delete state;
	AIGiantBirdAttackState value(0);
}
