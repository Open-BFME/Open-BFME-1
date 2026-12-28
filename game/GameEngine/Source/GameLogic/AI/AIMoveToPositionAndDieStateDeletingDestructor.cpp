// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIMoveToPositionAndDieState scalar-deleting destructor at retail
// RVA 0x001856C0 (30 bytes). Constructor 0x0017FDC0 installs vtable
// 0x0109AB50, whose slot zero routes through ILT 0x00019E7F to this wrapper.
// The exact named update body and matching literal prove class identity; the
// complete destructor chains to AIInternalMoveToState.


// ??1AIMoveToPositionAndDieState@@UAE@XZ is pinned at 0x000324BB, the ILT row ?j_000324bb@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1AIMoveToPositionAndDieState@@UAE@XZ=?j_000324bb@@YAXXZ")
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017FE00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016E140@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveToPositionAndDieState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0017F110@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIMoveToPositionAndDieState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIMoveToPositionAndDieState
{
public:
	virtual ~AIMoveToPositionAndDieState();

private:
	friend void forceAIMoveToPositionAndDieStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot01, AIMoveToPositionAndDieState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot02, AIMoveToPositionAndDieState, "?name@Rva0017FE00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot03, AIMoveToPositionAndDieState, "?bfmeSeed@Gen_0016E140@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot04, AIMoveToPositionAndDieState, "?onEnter@AIMoveToPositionAndDieState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot05, AIMoveToPositionAndDieState, "?method@Rva0017F110@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot06, AIMoveToPositionAndDieState, "?update@AIMoveToPositionAndDieState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot07, AIMoveToPositionAndDieState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot08, AIMoveToPositionAndDieState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot09, AIMoveToPositionAndDieState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot10, AIMoveToPositionAndDieState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot11, AIMoveToPositionAndDieState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot12, AIMoveToPositionAndDieState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot13, AIMoveToPositionAndDieState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot14, AIMoveToPositionAndDieState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot15, AIMoveToPositionAndDieState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot16, AIMoveToPositionAndDieState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToPositionAndDieStateSlot17, AIMoveToPositionAndDieState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIMoveToPositionAndDieStateDeletingDestructor()
{
	AIMoveToPositionAndDieState value;
}
