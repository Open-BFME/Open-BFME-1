// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BE230 installs vtable 0x010C7868.
// Its first slot reaches the scalar deleting destructor at 0x002C1A90;
// that wrapper calls the class destructor through ILT 0x00031ACF.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002BE290Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BE2A0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIGiantBirdSwoopState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIGiantBirdSwoopState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdSwoopState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdSwoopState(int) {}
	virtual ~AIGiantBirdSwoopState();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot01, AIGiantBirdSwoopState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot02, AIGiantBirdSwoopState, "?name@Rva002BE290Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot03, AIGiantBirdSwoopState, "?bfmeSeed@Gen_002BE2A0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot04, AIGiantBirdSwoopState, "?onEnter@AIGiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot05, AIGiantBirdSwoopState, "?onExit@AIGiantBirdSwoopState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot06, AIGiantBirdSwoopState, "?update@GiantBirdSwoopState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot07, AIGiantBirdSwoopState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot08, AIGiantBirdSwoopState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot09, AIGiantBirdSwoopState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot10, AIGiantBirdSwoopState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot11, AIGiantBirdSwoopState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot12, AIGiantBirdSwoopState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot13, AIGiantBirdSwoopState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot14, AIGiantBirdSwoopState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot15, AIGiantBirdSwoopState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGiantBirdSwoopStateSlot16, AIGiantBirdSwoopState, "?rva000A1AE0@State@@UAEXXZ" )
};

// symbols.csv pins this name at ILT 0x00031ACF, the matched thunk
// ?j_00031acf@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdSwoopState@@UAE@XZ=?j_00031acf@@YAXXZ")

void Force_AIGiantBirdSwoopState_Deleting_Destructor(
	AIGiantBirdSwoopState *state)
{
	delete state;
	AIGiantBirdSwoopState value(0);
}
