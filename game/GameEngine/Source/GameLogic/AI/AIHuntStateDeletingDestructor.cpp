// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIHuntState.
// Vtable 0x00C98330 slots name this class (?onEnter@AIHuntState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x000453EF to this 30-byte wrapper, whose complete destructor
// route ILT 0x000409BC reaches cleanup body 0x0017E3F0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171890@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTakeKU@BfmeThingKU@@QAEXPAVBfmeItemKU@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIHuntState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoWC@BfmeThingWC@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIHuntState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isReady@Rva0016DCB0Outer@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?absent@Rva00171870Probe@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva00171880Tiny@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

class AIHuntState
{
protected:
	virtual ~AIHuntState();
private:
	friend void forceAIHuntStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIHuntStateSlot01, AIHuntState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot02, AIHuntState, "?m@Gen_00171890@@QAEIXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot03, AIHuntState, "?bfmeTakeKU@BfmeThingKU@@QAEXPAVBfmeItemKU@@@Z" )
	BFME_TABLE_SLOT( aIHuntStateSlot04, AIHuntState, "?onEnter@AIHuntState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot05, AIHuntState, "?bfmeGoWC@BfmeThingWC@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIHuntStateSlot06, AIHuntState, "?update@AIHuntState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot07, AIHuntState, "?isReady@Rva0016DCB0Outer@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot08, AIHuntState, "?absent@Rva00171870Probe@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot09, AIHuntState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot10, AIHuntState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot11, AIHuntState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot12, AIHuntState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot13, AIHuntState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot14, AIHuntState, "?m@Rva00171880Tiny@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot15, AIHuntState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIHuntStateSlot16, AIHuntState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIHuntStateDeletingDestructor()
{
	AIHuntState value;
}
